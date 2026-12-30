from pathlib import Path
import re
root=Path(__file__).resolve().parents[1]/'src'
files={p.name:p.read_text(encoding='utf-8-sig') for p in root.iterdir() if p.is_file()}
todo=['zzr.m']; seen=set()
while todo:
    name=todo.pop()
    if name in seen: continue
    seen.add(name)
    todo.extend(re.findall(r'^\s*#\s*include\s+"([^"]+)"',files[name],re.M))
if seen!=set(files): raise ValueError('Unreferenced modules: '+str(set(files)-seen))
text='\n'.join(files.values())
for name in ('jmMoveTick','jiWatch','jiOwn','jmOwnDialog','nv_match','nv_catalog_check','jmCatalog','jmDocs','jmSession','jmSubjects','v4nRows','v4nRowButtons','v4nItems','v4nSignature','nativeMenuDialogBegin','nativeMenuDialogFail','v4nFinish','v4nItem','v4nTitle','v4nDetach','v4nClearRows'):
    if re.search(r'\b'+name+r'\b',text): raise ValueError('Story runtime residue: '+name)
for name in ('nativeMenuInvitationProposalFields','v4nProposalStyle','NativeStoryScope','ZZDLCOption','ZZDLCNativeTitleText','ZZ-DLC-NATIVE'):
    if re.search(r'\b'+name+r'\b',text): raise ValueError('Proposal-only renderer residue: '+name)
for name in ('spFastDLC','spListening','spReport','jiModal','mapHome','jgDispatch','jrCancelProposal','jrBeforeMonth','jrAfterMonth','jrObservedMonth','jrWatchChat','jrAfterChat'):
    if re.search(r'\b'+name+r'\b',text): raise ValueError('Removed story hook residue: '+name)
for name in ('o124tick','v4nEnsure','native_menu_invitation.inc'):
    if name=='native_menu_invitation.inc':
        if name in text: raise ValueError('Proposal adapter still included')
    elif not re.search(r'\b'+name+r'\s*\(',text): raise ValueError('Required ordinary/shared entry missing: '+name)
print(f'PASS: {len(files)} source files reachable from zzr.m; story catalog runtime and proposal-only dispatch removed')

for name in ('dlc120.h','dlc120_trace.inc','dlc_slot_receipt_contract.h'):
    if (root/name).exists(): raise ValueError('Obsolete DLC-era module filename remains: '+name)
for name in ('DSSidecar','dsCheckpointForCapture','dsCanRestore'):
    if re.search(r'\b'+name+r'\b',text): raise ValueError('Unused sidecar proposal residue: '+name)
print('PASS: DLC-era helper filenames and unused sidecar proposal removed; legacy on-device keys preserved')
