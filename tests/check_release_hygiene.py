from pathlib import Path
import re
root=Path(__file__).resolve().parents[1]
for forbidden in ('native189.txt','Run-Build153-WithClipboard.ps1','Collect-Native-Source-References.ps1'):
    if (root/forbidden).exists(): raise SystemExit('Stale script remains: '+forbidden)
scan=[]
for p in root.rglob('*'):
    if not p.is_file() or any(x in p.parts for x in ('.git','runs','output','_link_output','sdk_stubs','__pycache__')): continue
    if p.suffix.lower()=='.log': continue
    if p.suffix.lower() in ('.p12','.pem','.key','.mobileprovision','.ipa','.dylib','.o','.pyc','.zip'): raise SystemExit('Build artifact in source tree: '+str(p.relative_to(root)))
    try: text=p.read_text(encoding='utf-8-sig')
    except UnicodeDecodeError: continue
    scan.append((p,text))
for p,text in scan:
    for bad in (r'D:\\qqlt\\',r'D:\\nvdi\\',r'C:\\Users\\huawei\\'):
        if re.search(bad,text,re.I): raise SystemExit(f'Personal machine path in {p.relative_to(root)}: {bad}')
script=(root/'Run-Build154-WithClipboard.ps1').read_text(encoding='utf-8-sig')
for required in ('$env:NVDI_SOURCE_IPA','$env:NVDI_ZIG_EXE','$env:NVDI_IOS_SDK','$env:NVDI_NATIVE_PATCH_FILE','Set-Clipboard'):
    if required not in script: raise SystemExit('Build wrapper missing portable input/log feature: '+required)
if 'BUILD153 OPEN-SOURCE DYLIB LINK' in (root/'build_dylib.ps1').read_text(encoding='utf-8-sig'):
    raise SystemExit('Stale build153 stage label')
print(f'PASS: release hygiene scanned {len(scan)} text files; no personal machine paths or stale build scripts')
