"""Build the fixed 1.89 game adapter from ARM64 assembly. No third-party parser."""
from pathlib import Path
import json
import os
import struct
import subprocess
from integrate import NATIVE_PATCH_SHA256, sha, require

ROOT = Path(__file__).resolve().parent
MODULES = ('filter','callbacks','aging','attribute','visual','context','sync','state','portrait','sites')

def text_section(data):
    magic, cpu, _, kind, commands, size = struct.unpack_from('<6I', data)
    require((magic,cpu,kind)==(0xfeedfacf,0x0100000c,1), 'expected an arm64 Mach-O object')
    pos=32
    end=pos+size
    require(end<=len(data), 'truncated load commands')
    result=None
    for _ in range(commands):
        tag,length=struct.unpack_from('<II', data, pos)
        require(length>=8 and pos+length<=end, 'invalid load command')
        if tag==0x19:
            require(length>=72, 'truncated segment')
            sections=struct.unpack_from('<I',data,pos+64)[0]
            require(length==72+80*sections, 'invalid section count')
            for i in range(sections):
                section=pos+72+80*i
                name,segment,addr,n,offset,_,_,relocs=struct.unpack_from('<16s16sQQ4I',data,section)
                if name.rstrip(b'\0')!=b'__text':
                    continue
                require(segment.rstrip(b'\0')==b'__TEXT' and result is None, 'ambiguous text')
                require(addr==0 and relocs==0, 'assembly still needs relocation')
                require(n>0 and n%4==0 and end<=offset<=len(data)-n, 'invalid code bounds')
                result=data[offset:offset+n]
        pos+=length
    require(pos==end and result is not None, 'missing code')
    return result

def pack(layout, objects):
    require(set(layout)==set(objects)==set(MODULES), 'unexpected assembly modules')
    rows={}
    for name in MODULES:
        entry=layout[name]
        code=objects[name]
        if name=='sites':
            addresses=entry['offsets']
            require(len(addresses)==23, 'unexpected entry count')
        else:
            require(entry['count']*4==len(code), 'wrong block length: '+name)
            addresses=range(entry['start'],entry['start']+len(code),4)
        require(len(addresses)*4==len(code), 'wrong section length: '+name)
        for addr,(word,) in zip(addresses,struct.iter_unpack('<I',code)):
            require(addr not in rows and addr>=0 and addr%4==0, 'overlap or misalignment')
            rows[addr]=word
    require(len(rows)==1127, 'wrong word count')
    data=''.join(f'{a:08x} {v:08x}\n' for a,v in sorted(rows.items())).encode('ascii')
    require(sha(data)==NATIVE_PATCH_SHA256, 'native assembly differs from verified 154')
    return data

def assemble():
    require(ROOT.parent.name=='runs', 'use Build-Menu.ps1')
    native=ROOT/'native'
    layout=json.loads((native/'layout.json').read_text(encoding='utf8'))
    dest=ROOT/'native_objects'
    dest.mkdir()
    objects={}
    for name in MODULES:
        path=dest/(name+'.o')
        subprocess.run([os.environ['ZIG_EXE'],'clang','-target','arm64-apple-ios15.6',
                        '-c',native/(name+'.s'),'-o',path],check=True)
        objects[name]=text_section(path.read_bytes())
    data=pack(layout,objects)
    with (ROOT/'native189.txt').open('xb') as f:
        f.write(data)
    print('PASS: 9 ARM64 blocks and 23 sites, 1127 verified words',sha(data))

if __name__=='__main__':
    assemble()
