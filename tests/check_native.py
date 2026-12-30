"""Verify the actual object files and reject changes to layout or code."""
import json
import sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from assemble_native import MODULES,pack,text_section

def verify(run):
    layout=json.loads((run/'native/layout.json').read_text(encoding='utf8'))
    obj={n:(run/'native_objects'/(n+'.o')).read_bytes() for n in MODULES}
    blocks={n:text_section(data) for n,data in obj.items()}
    if pack(layout,blocks)!=(run/'native189.txt').read_bytes():
        raise AssertionError('run output differs from assembled sources')
    sites=layout['sites']['offsets']
    changed=bytes([blocks['filter'][0]^1])+blocks['filter'][1:]
    cases=[
        lambda:pack(layout,dict(blocks,filter=changed)),
        lambda:pack(layout,dict(blocks,filter=changed[:-4])),
        lambda:pack(dict(layout,sites={'offsets':sites[:-1]}),blocks),
        lambda:pack(dict(layout,sites={'offsets':[sites[1]]+sites[1:]}),blocks),
        lambda:pack(dict(layout,sites={'offsets':[sites[0]+1]+sites[1:]}),blocks),
        lambda:pack(layout,{k:v for k,v in blocks.items() if k!='sites'}),
        lambda:text_section(bytes(4)+obj['filter'][4:]),
        lambda:text_section(obj['sites'][:32])]
    for i,test in enumerate(cases):
        try:
            test()
        except ValueError:
            continue
        raise AssertionError(f'Invalid native fixture {i} was accepted')
    print(f'PASS: {len(blocks)} native objects, {len(cases)} rejected mutations')

if __name__=='__main__':
    verify(Path(sys.argv[1]) if len(sys.argv)>1 else Path(__file__).resolve().parents[1])
