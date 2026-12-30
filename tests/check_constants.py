"""Exercise the same marker validation used by Build-Menu without a game file."""
from pathlib import Path
from tempfile import TemporaryDirectory
import sys,json
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from prepare_constants import render, sha, ROOT, TOKEN
rows=json.loads((ROOT/'verification_ranges.json').read_text())
markers=[key.decode() for p in (ROOT/'src').iterdir() for key in TOKEN.findall(p.read_bytes())]
if sorted(rows)!=sorted(markers) or len(markers)!=60:
    raise ValueError('Unexpected marker list')
with TemporaryDirectory() as tmp:
    src=Path(tmp)
    p=src/'sample.h'
    key='NV189_VERIFY_001'
    p.write_text(key)
    row=dict(file=p.name,offset=0,size=2,sha256=sha(b'ab'))
    if render(src,{key:row},b'ab')[p]!=b'0x61,0x62':
        raise AssertionError('wrong output')
    for marker,change in [(key,dict(offset=-1)),(key,dict(size=3)),(key,dict(sha256='bad')),
                           (key,dict(file='other.h')),('',{}),(key+' '+key,{}),('NV189_VERIFY_999',{})]:
        p.write_text(marker)
        try:
            render(src,{key:dict(row,**change)},b'ab')
        except ValueError:
            continue
        raise AssertionError((marker,change))
print('PASS: 60 markers, synthetic conversion, 7 invalid cases rejected')
