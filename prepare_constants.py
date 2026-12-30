"""Materialize expected menu validation constants in an isolated build directory."""
import json
import re
import sys
import zipfile
from pathlib import Path
from integrate import SOURCE, UNITY, engine, require, sha

ROOT = Path(__file__).resolve().parent
TOKEN = re.compile(rb'\bNV189_VERIFY_\d+\b')

def render(src, manifest, image):
    pending = {}
    seen = set()
    for path in src.iterdir():
        data = path.read_bytes()
        def substitute(match):
            key = match[0].decode('ascii')
            require(key in manifest and key not in seen, 'missing or duplicate marker: '+key)
            row = manifest[key]
            require(row['file']==path.name, 'unexpected file for '+key)
            start, size = row['offset'], row['size']
            require(0<=start and size>0 and start+size<=len(image), 'range: '+key)
            raw = image[start:start+size]
            require(sha(raw)==row['sha256'], 'verification data mismatch: '+key)
            seen.add(key)
            return b','.join(b'0x%02x'%v for v in raw)
        result = TOKEN.sub(substitute,data)
        if result!=data:
            pending[path]=result
    require(seen and seen==set(manifest), 'manifest does not match source markers')
    return pending

def prepare(source):
    require(ROOT.parent.name=='runs', 'use Build-Menu.ps1 to create an isolated run')
    require(sha(source.read_bytes())==SOURCE, 'wrong IPA')
    with zipfile.ZipFile(source) as archive:
        image=engine(archive.read(UNITY),ROOT/'native189.txt')
    manifest=json.loads((ROOT/'verification_ranges.json').read_text(encoding='utf8'))
    pending=render(ROOT/'src',manifest,image)
    for path,data in pending.items():
        path.write_bytes(data)
    print('PASS: verified %d local constants in %d source files'%(len(manifest),len(pending)))

if __name__=='__main__':
    prepare(Path(sys.argv[1]))
