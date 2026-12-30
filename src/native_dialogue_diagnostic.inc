/* Private one-shot diagnostic, not a DLC execution path. The existing speech
 * sampler is bypassed only for this exact manually modified face page, until
 * the user leaves it or the actor/scope changes. This excludes unknown partial
 * render as well and never disables ordinary gameplay or saves. */
static NDPContext ndpAttempt;
static BOOL ndpAttemptActive,ndpDiagBusy;
static S ndpDiagResult;
static BOOL ndpSkipOwnedSpeech(P r){
 if(!ndpAttemptActive)return NO;
 int saved=fault;fault=0;
 BOOL same=r==ndpAttempt.root&&campaign==ndpAttempt.actor.run&&rootInt(r,"tofaceid")==ndpAttempt.actor.pid&&
  find("Canvas/infotoface")==ndpAttempt.face&&find("Canvas/infotoface/face/talk/Text")==ndpAttempt.container;
 if(fault){fault=saved;return YES;}
 BOOL active=NO;
 if(same){
  BOOL faceActive=bdMailActive(ndpAttempt.face);
  if(fault){fault=saved;return YES;}
  BOOL containerActive=bdMailActive(ndpAttempt.container);
  if(fault){fault=saved;return YES;}
  active=faceActive&&containerActive;
 }
 if(!same||!active){
  ndpAttemptActive=NO;ndpAttempt=(NDPContext){0};fault=saved;return NO;
 }
 fault=saved;return YES;
}
static void ndpManualDiagnostic(void){
 if(ndpDiagBusy)return;
 if(ndpDiagResult){
  S result=ndpDiagResult;
  Box b=box(@"原生对白验收",result);
  item(b,@"复制验收结果",^{UIPasteboard.generalPasteboard.string=result;});
  item(b,@"清除结果（不执行）",^{ndpDiagResult=nil;diagnose();});
  closeBox(b,@"关闭");return;
 }
 int saved=fault;fault=0;ndpDiagBusy=YES;
 @try{
  P root=0;
  if(stateNow(&root)!=3||!root||fault){ndpDiagResult=@"NDP01 FAIL stable native game unavailable";return;}
  int pid=rootInt(root,"tofaceid"),year=val(root,"get_year"),month=val(root,"get_month"),owner=king();U run=campaign;
  P actor=pid>0?person(pid):0,face=find("Canvas/infotoface"),container=find("Canvas/infotoface/face/talk/Text");
  if(!actor||!bdMailActive(face)||!bdMailActive(container)||fault){ndpDiagResult=@"NDP02 FAIL open native NPC conversation first";return;}
  fold();NDPContext c={0};
  if(panel||!ndpCapture(pid,&c)){ndpDiagResult=@"NDP03 FAIL menu closed but current native face context unavailable";return;}
  if(c.root!=root||c.actor.actor!=actor||c.actor.run!=run||c.actor.year!=year||c.actor.month!=month||c.actor.king!=owner||c.face!=face||c.container!=container){
   ndpDiagResult=@"NDP04 FAIL original face identity changed";return;
  }
  if(ndpAttemptActive){ndpDiagResult=@"NDP05 FAIL previous display still owns this page; leave NPC page before new test";return;}
  // Arm sampler exclusion before any potentially partial rendering.
  ndpAttempt=c;ndpAttemptActive=YES;
  NDPResult result=ndpPresent(c,@"好久不见。");
  if(result==NDP_REJECT||result==NDP_ALREADY_VISIBLE){ndpAttemptActive=NO;ndpAttempt=(NDPContext){0};}
  ndpDiagResult=result==NDP_RENDERED?@"NDP00 PASS native TMP exact readback; original face left visible":result==NDP_ALREADY_VISIBLE?@"NDP06 ALREADY_VISIBLE no invocation":result==NDP_REJECT?@"NDP07 FAIL native text precondition; no invocation":@"NDP08 UNVERIFIED attempted once; do not replay";
 }@catch(id ex){ndpDiagResult=@"NDP09 EXCEPTION aborted; no automatic retry";}
 @finally{ndpDiagBusy=NO;fault=saved;if(panel)diagnose();}
}
