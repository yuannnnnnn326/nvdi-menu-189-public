"""Read-only audit of Mach-O undefined imports against local iOS SDK exports."""
import json, hashlib, struct, sys
from pathlib import Path
import yaml
ROOT=Path(__file__).resolve().parent
import os
SDK=Path(os.environ['IOS_SDK'])
TARGET='arm64-ios'
ZIG_TBD=Path(os.environ['ZIG_EXE']).parent/'lib/libc/darwin/libSystem.tbd'
def sha(p): return hashlib.sha256(Path(p).read_bytes()).hexdigest()
class Loader(getattr(yaml,'CSafeLoader',yaml.SafeLoader)): pass
Loader.add_multi_constructor('!',lambda loader,tag,node:loader.construct_mapping(node,deep=True))
def docs(path):
    return [x for x in yaml.load_all(path.read_text(encoding='utf-8'),Loader=Loader) if x]
NAMES=['objc','UIKit','Foundation','CoreFoundation','CoreGraphics','ImageIO','System']
PATHS={'objc':SDK/'usr/lib/libobjc.A.tbd','System':SDK/'usr/lib/libSystem.B.tbd'}
PATHS.update({x:SDK/f'System/Library/Frameworks/{x}.framework/{x}.tbd' for x in NAMES if x not in PATHS})
def sdk_db():
    roots={}; db={}
    for short,p in PATHS.items():
        ds=docs(p)
        roots[short]=ds[0]['install-name']
        for d in ds:
            if TARGET not in d.get('targets',[]):continue
            name=d['install-name']
            rec=db.setdefault(name,{'direct':{},'reexports':set()})
            for kind in ('exports','reexports'):
                for group in d.get(kind,[]):
                    if TARGET not in group.get('targets',[]):continue
                    for field in ('symbols','weak-symbols','thread-local-symbols'):
                        for sym in group.get(field,[]):
                            rec['direct'].setdefault(sym,[]).append({'file':str(p),'document':name,'field':kind+'.'+field,'target':TARGET})
                    for field,prefixes in [('objc-classes',('_OBJC_CLASS_$_','_OBJC_METACLASS_$_')),('objc-eh-types',('_OBJC_EHTYPE_$_',)),('objc-ivars',('_OBJC_IVAR_$_',))]:
                        for val in group.get(field,[]):
                            for prefix in prefixes:
                                rec['direct'].setdefault(prefix+val,[]).append({'file':str(p),'document':name,'field':kind+'.'+field,'entry':val,'target':TARGET})
            for group in d.get('reexported-libraries',[]):
                if TARGET in group.get('targets',[]):
                    rec['reexports'].update(group.get('libraries',[]))
    return roots,db
def providers(db,root,symbol,seen=()):
    if root in seen or root not in db:return []
    rec=db[root]
    found=[dict(e,chain=list(seen)+[root]) for e in rec['direct'].get(symbol,[])]
    for reexport in sorted(rec['reexports']):found.extend(providers(db,reexport,symbol,seen+(root,)))
    return found
def macho(path):
    data=Path(path).read_bytes()
    magic,cpu,sub,filetype,ncmd,cmdsize,flags,res=struct.unpack_from('<IiiIIIII',data,0)
    assert magic==0xfeedfacf and cpu==0x100000c and filetype==6, 'Not ARM64 Mach-O dylib'
    cursor=32; libs=[]; id_name=None; symtab=None; dys=None; build=None
    for i in range(ncmd):
        c,size=struct.unpack_from('<II',data,cursor)
        assert size>=8 and cursor+size<=32+cmdsize
        if c in (0xc,0x80000018,0x8000001f,0x80000023,0x20,0xd):
            off=struct.unpack_from('<I',data,cursor+8)[0]
            name=data[cursor+off:cursor+size].split(b'\0',1)[0].decode('utf-8')
            if c==0xd:id_name=name
            else:libs.append({'name':name,'cmd':hex(c)})
        elif c==2:symtab=struct.unpack_from('<IIII',data,cursor+8)
        elif c==0xb:dys=struct.unpack_from('<18I',data,cursor+8)
        elif c==0x32:
            platform,minimum,sdk,n=struct.unpack_from('<IIII',data,cursor+8)
            build={'platform':platform,'minimum':minimum,'sdk':sdk}
        cursor+=size
    assert cursor==32+cmdsize and symtab and dys and build and build['platform']==2
    symoff,nsyms,stroff,strsize=symtab
    assert symoff+nsyms*16<=len(data) and stroff+strsize<=len(data)
    imports=[]
    # LC_DYSYMTAB undefined range must agree with complete nlist traversal.
    for i in range(nsyms):
        strx,typ,sect,desc,val=struct.unpack_from('<IBBHQ',data,symoff+16*i)
        if typ&0xe0 or not typ&1 or typ&0x0e or val:continue
        assert strx<strsize
        end=data.index(b'\0',stroff+strx,stroff+strsize)
        name=data[stroff+strx:end].decode('utf-8')
        ordinal=(desc>>8)&0xff
        imports.append({'symbol':name,'ordinal':ordinal,'bound_library':libs[ordinal-1]['name'] if 1<=ordinal<=len(libs) else None,'symbol_index':i})
    assert len(imports)==dys[5] and all(dys[4]<=x['symbol_index']<dys[4]+dys[5] for x in imports), 'Nlist and dysymtab disagree'
    assert len({x['symbol'] for x in imports})==len(imports)
    return {'sha256':sha(path),'bytes':len(data),'id':id_name,'libraries':libs,'build_version':build,'imports':imports}
def audit(path):
    roots,db=sdk_db()
    b=macho(path)
    for imp in b['imports']:
        s=imp['symbol']; binding=imp['bound_library']; matches=providers(db,binding,s) if binding else []
        imp['direct_or_reexport_evidence']=matches
        imp['direct_sdk_definitions']=[r for r in sorted(db) if s in db[r]['direct']]
        imp['pass']=bool(matches)
    versions=json.loads((SDK/'SDKSettings.json').read_text(encoding='utf-8'))
    b['sdk_proof']={'directory':str(SDK),'canonical_name':versions.get('CanonicalName'),'version':versions.get('Version'),'sdk_settings_sha256':sha(SDK/'SDKSettings.json'),'target':TARGET,'sdk_tbd_files':{k:{'path':str(v),'sha256':sha(v),'root_install_name':roots[k]} for k,v in PATHS.items()},'zig_bundled_libsystem':{'path':str(ZIG_TBD),'sha256':sha(ZIG_TBD),'targets':docs(ZIG_TBD)[0].get('targets',[])}}
    b['summary']={'imports':len(b['imports']),'matched':sum(x['pass'] for x in b['imports']),'failed':[x['symbol'] for x in b['imports'] if not x['pass']],'all_valid':all(x['pass'] for x in b['imports'])}
    return b
if __name__=='__main__':
    a=audit(sys.argv[1])
    Path(sys.argv[2]).write_text(json.dumps(a,ensure_ascii=False,indent=2),encoding='utf-8')
    print(json.dumps(a['summary'],ensure_ascii=False))
    for x in a['imports']:
        if not x['pass']:print('UNVERIFIED:',x['symbol'],x['bound_library'])
    sys.exit(0 if a['summary']['all_valid'] else 1)
