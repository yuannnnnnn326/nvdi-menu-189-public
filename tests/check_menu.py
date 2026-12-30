"""Run with python -B tests/check_menu.py <unsigned.ipa> <DYLIB_LINK_DIFF.json>."""
import json
import plistlib
from pathlib import Path
import sys
from zipfile import ZipFile
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from integrate import MAIN, UNITY, HOST, ENGINE, MENU, INFO, sha, library
from menu_policy import verify_delta

def verify(ipa,report):
    check=json.loads(Path(report).read_text(encoding='utf8'))
    verify_delta(check)
    cases = [
        ('baseline_sha256','unexpected'), ('baseline_import_count',90),
        ('candidate_import_count',91), ('removed_imports',[]),
        ('sdk_audit',{'all_valid':False,'matched':0,'failed':['_unresolved']}),
        ('added_imports',['bad']), ('changed_bindings',['bad']),
        ('added_dependencies',['bad']), ('removed_dependencies',['bad'])]
    for key, bad in cases:
        try:
            verify_delta(dict(check,**{key:bad}))
        except ValueError:
            continue
        raise AssertionError(key)
    with ZipFile(ipa) as z:
        if z.testzip() or sha(z.read(MAIN))!=HOST or sha(z.read(UNITY))!=ENGINE:
            raise ValueError('Archive or host mismatch')
        info=plistlib.loads(z.read(INFO))
        if info['CFBundleIdentifier']!='local.zouzhe.nvdi189.test1c' or int(info['CFBundleVersion'])<154:
            raise ValueError('Unexpected version or identifier')
        lib=z.read(MENU)
        raw=(Path(report).parent/'_link_output/Menu-OpenSource.dylib').read_bytes()
        if sha(raw)!=check['candidate_sha256'] or lib!=library(raw):
            raise ValueError('Packaged menu differs from this run')
        removed = ['返回 DLC 管理','DLC 管理','dlc_test_request','dlc_route_v1','nv_receive','nv_switch','ZZSTORY2']
        if int(info['CFBundleVersion'])>=152:
            removed.extend(['NV189BlockMenu2.plist','NV189BlockMenuDesign1.plist','积木作品列表'])
            for marker in ['ZZSelection124','GEN-P01']:
                if not any(marker.encode(enc) in lib for enc in ('utf8','utf-16le')):
                    raise ValueError('Missing candidate generation marker: '+marker)
        for label in removed:
            if any(label.encode(enc) in lib for enc in ('utf8','utf-16le')):
                raise ValueError('Unexpected legacy marker: '+label)
        for symbol in [b'_nv_match',b'_nv_catalog_check']:
            if symbol in lib:
                raise ValueError('Unexpected story catalog export')
    print(f'PASS: archive, host, story-runtime exclusion, {len(removed)} removed markers, {len(cases)} rejected policy mutations')
if __name__=='__main__':
    import argparse
    parser=argparse.ArgumentParser(description='Verify a build154 unsigned IPA against its same-run SDK import report.')
    parser.add_argument('ipa',help='Unsigned IPA produced by this repository build')
    parser.add_argument('report',help='DYLIB_LINK_DIFF.json from the same build run')
    args=parser.parse_args()
    verify(args.ipa,args.report)
