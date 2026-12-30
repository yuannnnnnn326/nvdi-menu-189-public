"""Build an unsigned menu IPA from the exact supported 1.89 input."""
from pathlib import Path
import argparse, copy, hashlib, json, os, plistlib, struct, zipfile
from normalize import normalize
from align_linkedit import align_unsigned_dylib

ROOT = Path(__file__).resolve().parent
APP = 'Payload/ProductName.app/'
MAIN, UNITY, INFO, MENU = [APP+x for x in ('ProductName','Frameworks/UnityFramework.framework/UnityFramework','Info.plist','Frameworks/Zouzhe.dylib')]
SOURCE = 'b9b3e173420819de8b3081d6ca8226b0334b51d35841cdf89d32b98fc7aa4aa2'
HOST = '9b43255feff2e85c5ccbf945a22c218008e8aed544c1c90be7d9a55441fdf98f'
ENGINE = '0f1ea2ba8413ff6a9367507a2bb67e9ed4ea05db25c62ffbab18bdd4a2702533'
NATIVE_PATCH_SHA256 = '158cc277ebe2c44fc59bf8e3f493c24f735c9d8adc2fc9c27d152888c1d60faf'
def sha(data):
    return hashlib.sha256(data).hexdigest()
def require(ok, reason):
    if not ok:
        raise ValueError(reason)
def host(data):
    m = bytearray(data)
    name = b'@executable_path/Frameworks/Zouzhe.dylib\0'
    size = (len(name)+31)&~7
    cmd = struct.pack('<6I',0x80000018,size,24,2,65536,65536)+name.ljust(size-24,b'\0')
    count, total = struct.unpack_from('<II',m,16)
    end = 32+total
    require(struct.unpack_from('<II',m,end-16)==(29,16) and m[end:end+size]==bytes(size),'unexpected host layout')
    m[end-16:end+size] = cmd+m[end-16:end]
    struct.pack_into('<II',m,16,count+1,total+size)
    require(sha(m)==HOST,'unexpected host result')
    return bytes(m)
def engine(data, patch_path):
    patch_path = Path(patch_path)
    require(patch_path.is_file(),f'native patch input not found: {patch_path}')
    patch_bytes = patch_path.read_bytes()
    require(sha(patch_bytes)==NATIVE_PATCH_SHA256,'wrong native patch manifest; expected the reviewed build154 patch SHA-256')
    m = bytearray(data)
    for line in patch_bytes.decode('utf-8-sig').splitlines():
        fields=line.partition('#')[0].split()
        if fields:
            pos, word = (int(x,16) for x in fields)
            struct.pack_into('<I',m,pos,word)
    require(sha(m)==ENGINE,'native changes do not match reference')
    return bytes(m)
def library(raw):
    require(__debug__,'use standard Python without -O')
    lib,pad = align_unsigned_dylib(normalize(raw))
    start=32+struct.unpack_from('<I',raw,20)[0]
    require(lib[start:len(raw)]==raw[start:] and not any(lib[len(raw):]),'unexpected code change')
    pos=32
    segments=[]
    for _ in range(struct.unpack_from('<I',lib,16)[0]):
        kind,size=struct.unpack_from('<II',lib,pos)
        require(kind!=29,'expected unsigned dylib')
        if kind==25:
            va,vs,off,length=struct.unpack_from('<4Q',lib,pos+24)
            name=lib[pos+8:pos+24].rstrip(b'\0')
            require(all(x%16384==0 for x in (va,vs,off)) and (name==b'__LINKEDIT' or length%16384==0),'segment alignment')
            if segments:
                require(segments[-1][1]<=va and segments[-1][2]<=off,'segment overlap')
            segments.append((name,va+vs,off+length))
        pos+=size
    require(segments[-1][0]==b'__LINKEDIT' and segments[-1][2]==len(lib) and len(lib)%16==0,'invalid end')
    return lib
def build(source,output,version,patch_path):
    require(version>=153,'choose a build above 152')
    require(not output.exists() and output.suffix.lower()=='.ipa','choose a new .ipa output')
    require(sha(source.read_bytes())==SOURCE,'wrong IPA, expected original 1.89')
    raw=(ROOT/'_link_output/Menu-OpenSource.dylib').read_bytes()
    report=json.loads((ROOT/'DYLIB_LINK_DIFF.json').read_text())
    from menu_policy import verify_delta
    require(report['candidate_sha256']==sha(raw),'rebuild and audit first')
    verify_delta(report)
    lib=library(raw)
    tmp=output.with_suffix('.ipa.partial')
    with zipfile.ZipFile(source) as base:
        info=plistlib.loads(base.read(INFO))
        info.update(CFBundleName='奏折',CFBundleIdentifier='local.zouzhe.nvdi189.test1c',CFBundleVersion=str(version))
        changed={MAIN:host(base.read(MAIN)),UNITY:engine(base.read(UNITY),patch_path),INFO:plistlib.dumps(info,fmt=plistlib.FMT_BINARY)}
        with zipfile.ZipFile(tmp,'x') as out:
            for entry in base.infolist():
                key=entry.filename
                out.writestr(copy.copy(entry),changed[key] if key in changed else base.read(entry))
            zi=zipfile.ZipInfo(MENU,base.getinfo(MAIN).date_time)
            zi.create_system=3
            zi.external_attr=0o100755<<16
            out.writestr(zi,lib,compress_type=zipfile.ZIP_DEFLATED)
        with zipfile.ZipFile(tmp) as test:
            require(test.namelist()==base.namelist()+[MENU] and test.testzip() is None,'invalid archive')
            for key in base.namelist():
                require(test.read(key)==(changed[key] if key in changed else base.read(key)),key)
            require(test.read(MENU)==lib,'menu mismatch')
    os.link(tmp,output)
    tmp.unlink()
    print(json.dumps(dict(build=version,source=SOURCE,host=HOST,engine=ENGINE,raw=sha(raw),menu=sha(lib),unsigned_ipa=sha(output.read_bytes()),device_verified=False),indent=2))
if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('source',type=Path)
    p.add_argument('output',type=Path)
    p.add_argument('--build',type=int,default=154)
    default_patch = str(ROOT/'native189.txt')
    p.add_argument('--native-patch',type=Path,default=Path(default_patch),help='Reviewed build154 patch manifest supplied locally; SHA-256 is enforced')
    args=p.parse_args()
    build(args.source,args.output,args.build,args.native_patch)
