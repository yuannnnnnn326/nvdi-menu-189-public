/* Actual menu-only success boundary adapter. No original save/load invocation,
 * no native or DLC writes, no timer or hook. Diagnostic and receipt in memory
 * only; MUST NOT gate original success or otherwise modify original behavior. */
static DSSlotKey dssBoundaryChosen;
static BOOL dssBoundaryChosenValid,dssBoundaryInProgress;
static P dssBoundaryTarget; // identity only; original dualTarget owns the object, never dereferenced
static int dssBoundaryOp,dssBoundarySlot;
static DSSlotReceipt dssBoundaryLast;
static S dssBoundaryStatus;
static void dssBoundaryClearChosen(void){dssBoundaryChosen=(DSSlotKey){0};dssBoundaryChosenValid=NO;dssBoundaryTarget=0;}
static void dssBoundaryClear(void){dssBoundaryClearChosen();dssBoundaryLast=(DSSlotReceipt){0};dssBoundaryInProgress=NO;dssBoundaryOp=dssBoundarySlot=0;dssBoundaryStatus=nil;}
static void dssBoundaryAbort(void){
 dssBoundaryClearChosen();if(dssBoundaryInProgress){dssBoundaryInProgress=NO;dssBoundaryLast=(DSSlotReceipt){0};dssBoundaryStatus=@"DSR30 no original exact final boundary; no current receipt";}
}
static void dssBoundaryBegin(int op,int slot){
 dssBoundaryClearChosen();dssBoundaryLast=(DSSlotReceipt){0};dssBoundaryInProgress=YES;dssBoundaryOp=op;dssBoundarySlot=slot;dssBoundaryStatus=@"DSR31 waiting for original menu operation to finish; no receipt yet";
}
static void dssBoundaryBeginCapture(int slot){if(slot>=1&&slot<=3)dssBoundaryBegin(DS_SLOT_CAPTURE,slot);}
static void dssBoundaryPrepareRead(int slot,NSArray*index,NSArray*record,DSSlotKey*out,BOOL*prepared){
 if(!out||!prepared)return;*out=(DSSlotKey){0};*prepared=NO;dssBoundaryBegin(DS_SLOT_RESTORE,slot);
 int old=fault;S reason=slotLabReason;
 @try{
  if(old)return;S why=nil;P r=field("root0");BOOL ok=r&&!fault&&dssPrepareRestore(r,slot,index,record,out,&why)&&!fault;
  if(ok)*prepared=YES;
  else {*out=(DSSlotKey){0};dssBoundaryStatus=why?:@"DSR32 exact selected archive unavailable; original may still restore";}
 }@catch(id e){*out=(DSSlotKey){0};*prepared=NO;dssBoundaryStatus=@"DSR99 restore preflight exception; original unaffected";}
 @finally{fault=old;slotLabReason=reason;}
}
static void dssBoundaryReadStarted(DSSlotKey key,BOOL prepared,NSArray*record){
 // Only the explicit user-confirmation call retains the token, after actual
 // existing slotLabRestore starts the original mode4/phase1 transaction.
 int old=fault;S reason=slotLabReason;
 @try{
  if(!dssBoundaryInProgress||dssBoundaryOp!=DS_SLOT_RESTORE)return;
  if(!dualTarget||dualTarget!=record||dualPhase!=1||slotLabArm!=4||!slotLabAuto||slotLabLoading||fault){dssBoundaryAbort();return;}
   NSArray *expected=prepared&&dsKeyValid(key)?@[fmt(@"slot-%d-gen-%s.plist",key.slot,key.generation)]:nil;
 if(prepared&&dsKeyValid(key)&&key.slot==dssBoundarySlot&&key.campaign==campaign&&slotLabCampaign==campaign&&expected&&[expected isEqual:slotLabReadArray(slotLabIndex(key.slot))]&&!fault){
   dssBoundaryChosen=key;dssBoundaryChosenValid=YES;dssBoundaryTarget=(__bridge P)dualTarget;dssBoundaryStatus=@"DSR10 exact user-confirmed generation retained; waiting for original restore completion";
  }else {dssBoundaryClearChosen();dssBoundaryStatus=@"DSR32 original restore started without verifiable chosen generation; no verified receipt will be issued";}
 }@catch(id e){dssBoundaryClearChosen();dssBoundaryStatus=@"DSR99 restore token capture failed; original unaffected";}
 @finally{fault=old;slotLabReason=reason;}
}
static void dssBoundaryCaptureFinal(P r,int slot,NSArray *index,NSArray *record){
 // This exact caller is after both existing original prodTrialRecord successes.
 int old=fault;S reason=slotLabReason;DSSlotReceipt receipt={0};
 @try{
  BOOL was=dssBoundaryInProgress;dssBoundaryClearChosen();dssBoundaryLast=(DSSlotReceipt){0};dssBoundaryInProgress=NO;
  if(!was||dssBoundaryOp!=DS_SLOT_CAPTURE||dssBoundarySlot!=slot||slot<1||slot>3||old){dssBoundaryStatus=@"DSR33 no explicit menu capture token";return;}
  S why=nil;BOOL ok=dssCaptureFinal(r,slot,index,record,&receipt,&why)&&!fault&&receipt.valid&&receipt.operation==DS_SLOT_CAPTURE;
  if(ok)dssBoundaryLast=receipt;dssBoundaryStatus=why?:@"DSR34 capture receipt not verified; original unaffected";
 }@catch(id e){dssBoundaryLast=(DSSlotReceipt){0};dssBoundaryStatus=@"DSR99 capture verification exception; original unaffected";}
 @finally{fault=old;slotLabReason=reason;}
}
static void dssBoundaryRestoreFinal(void){
 // Caller is after all original mode5 dualAfterSave success/readback checks and
 // prodTrialResolve, before original clears dualTarget/dualCapture/dualGen.
 int old=fault;S reason=slotLabReason;DSSlotReceipt receipt={0};
 @try{
  BOOL was=dssBoundaryInProgress&&dssBoundaryOp==DS_SLOT_RESTORE;if(!was)return;
  dssBoundaryLast=(DSSlotReceipt){0};dssBoundaryInProgress=NO;
  if(old||dssBoundaryOp!=DS_SLOT_RESTORE||!dssBoundaryChosenValid||!dssBoundaryTarget||dssBoundaryTarget!=(__bridge P)dualTarget||dssBoundaryChosen.slot!=dssBoundarySlot||dssBoundaryChosen.campaign!=campaign){dssBoundaryStatus=@"DSR35 no exact retained user-selected generation; original restore unaffected";return;}
  S why=nil;P root=field("root0");BOOL ok=root&&!fault&&dssRestoreFinal(root,dssBoundaryChosen,&receipt,&why)&&!fault&&receipt.valid&&receipt.operation==DS_SLOT_RESTORE;
  if(ok)dssBoundaryLast=receipt;dssBoundaryStatus=why?:@"DSR36 restore receipt not verified; original unaffected";
 }@catch(id e){dssBoundaryLast=(DSSlotReceipt){0};dssBoundaryStatus=@"DSR99 restore verification exception; original unaffected";}
 @finally{dssBoundaryClearChosen();fault=old;slotLabReason=reason;}
}
static void dssBoundaryDiagnostic(void){
 // Only technical result/mode/slot, no native digest, UUID, names, date or game
 // save contents. Past memory result is diagnostic only, never authorizes
 // attachment after subsequent unrelated actions. No persistent history.
 S mode=dssBoundaryOp==DS_SLOT_CAPTURE?@"菜单存档":dssBoundaryOp==DS_SLOT_RESTORE?@"菜单读档":@"尚无本次菜单验证";
 S s=fmt(@"%@ · 槽位=%d · 只读收据=%d · 等待=%d\n%@\n最近一次菜单事务的内存诊断，不代表随后游戏进度。此版本未启用剧情进度同步。",mode,dssBoundarySlot,dssBoundaryLast.valid,dssBoundaryInProgress?1:0,dssBoundaryStatus?:@"DSR00 no observed menu transaction");
 Box b=box(@"菜单槽位收据验收",s);item(b,@"复制匿名技术结果",^{UIPasteboard.generalPasteboard.string=s;});closeBox(b,@"关闭");
}
