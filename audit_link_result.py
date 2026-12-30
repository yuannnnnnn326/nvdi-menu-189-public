import hashlib, json, sys
from pathlib import Path
root=Path(sys.argv[1]); candidate=Path(sys.argv[2])
from sdk_import_audit import audit
old=json.loads((root/'imports148.json').read_text())
new=audit(candidate)
oldmap={x['symbol']:x for x in old['imports']}; newmap={x['symbol']:x for x in new['imports']}
oldlibs={x['name'] for x in old['libraries']}; newlibs={x['name'] for x in new['libraries']}
delta={
 'baseline_sha256':old['sha256'],'candidate_sha256':new['sha256'],
 'baseline_import_count':len(oldmap),'candidate_import_count':len(newmap),
 'added_imports':sorted(set(newmap)-set(oldmap)),
 'removed_imports':sorted(set(oldmap)-set(newmap)),
 'changed_bindings':[{'symbol':s,'old_ordinal':oldmap[s]['ordinal'],'old_library':oldmap[s]['bound_library'],'new_ordinal':newmap[s]['ordinal'],'new_library':newmap[s]['bound_library']} for s in sorted(set(oldmap)&set(newmap)) if (oldmap[s]['ordinal'],oldmap[s]['bound_library'])!=(newmap[s]['ordinal'],newmap[s]['bound_library'])],
 'added_dependencies':sorted(newlibs-oldlibs),'removed_dependencies':sorted(oldlibs-newlibs),
 'sdk_audit':new['summary']}
(root/'IMPORT_SYMBOL_AUDIT.json').write_text(json.dumps(new,ensure_ascii=False,indent=2),encoding='utf-8')
(root/'DYLIB_LINK_DIFF.json').write_text(json.dumps(delta,ensure_ascii=False,indent=2),encoding='utf-8')
print(json.dumps(delta,ensure_ascii=False,indent=2))
if not new['summary']['all_valid']:
    raise SystemExit('SDK_IMPORT_AUDIT_FAILED')
print('PASS: every candidate import resolves against the selected iOS SDK.')
from menu_policy import verify_delta
verify_delta(delta)
print('PASS: SDK imports and bindings match reviewed build154.')
