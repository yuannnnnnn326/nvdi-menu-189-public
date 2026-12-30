/* Manual-only chat sentinel acceptance. The player alone presses original
 * chat. One cleanup timer prevents leaving a live observer forgotten. */
static U nbeDiagEpoch;
static BOOL nbeDiagBusy,nbeDiagWaiting;
static S nbeDiagResult;
static int nbeDiagKind;
static BOOL nbeDiagCleanup(void){
 if(!nbeArmed&&!nbeSentinelH&&!nbeEventH&&!nbeButtonH&&!nbeOriginalH&&!nbeTargetH)return YES;
 @try{return nbeDetach();}@catch(id ex){return NO;}
}
static void nbeResultBox(void){
 S receipt=nbeDiagResult?:@"BE13 FAIL no receipt";S result=fmt(@"%@; action=%@",receipt,nbeDiagKind==NBE_FLIRT?@"act:1":@"act:0");
 Box b=box(nbeDiagKind==NBE_FLIRT?@"原生调情事件验收":@"原生聊天事件验收",result);
 item(b,@"复制技术结果",^{UIPasteboard.generalPasteboard.string=result;});
 if(nbeArmed||nbeSentinelH||nbeEventH){
  item(b,@"仅重试移除本次监听（不聊天）",^{BOOL clean=nbeDiagCleanup();nbeDiagResult=fmt(@"%@\ncleanup_retry=%d",receipt,clean?1:0);nbeResultBox();});
 }
 closeBox(b,@"关闭");
}
static void nbeManualNPCEvent(int kind){
 if(nbeDiagBusy||!nbeNPCAction(kind))return;
 nbeDiagBusy=YES;int saved=fault;fault=0;BOOL show=YES;
 @try{
  if(nbeDiagWaiting&&nbeDiagKind!=kind){show=NO;note(@"另一项事件仍在等待，请返回对应验收按钮获取结果。",^{diagnose();});return;}
  if(nbeDiagWaiting){
   nbeDiagWaiting=NO;nbeDiagEpoch++;fold();
   if(nbeArmed){nbeReadDetach();nbeDiagResult=nbeStatus;}
   else nbeDiagResult=@"BE12 AMBIGUOUS no active observation lease";
   return;
  }
  if(nbeDiagResult&&nbeDiagKind==kind)return;
  if(nbeArmed||nbeSentinelH||nbeEventH){nbeDiagResult=@"BE06 FAIL another observer requires cleanup";return;}
  nbeDiagResult=nil;nbeDiagKind=kind;
  P root=0;if(stateNow(&root)!=3||!root||fault){nbeDiagResult=@"BE01 FAIL stable native game unavailable";return;}
  int pid=rootInt(root,"tofaceid"),year=val(root,"get_year"),month=val(root,"get_month"),owner0=king(),pos=rootInt(root,"nowpos");
  U run=campaign;P actor=pid>0?person(pid):0,face=find("Canvas/infotoface"),btn=usable(find(nbeNPCPath(kind)));
  if(!actor||!bdMailActive(face)||!btn||fault){nbeDiagResult=@"BE01 FAIL open actual native NPC dialogue and selected action button first";return;}
  fold();P r=0;
  if(panel||stateNow(&r)!=3||r!=root||campaign!=run||king()!=owner0||val(r,"get_year")!=year||val(r,"get_month")!=month||
   rootInt(r,"nowpos")!=pos||person(pid)!=actor||rootInt(r,"tofaceid")!=pid||find("Canvas/infotoface")!=face||
   usable(find(nbeNPCPath(kind)))!=btn||fault){
   nbeDiagResult=@"BE01 FAIL original actor/button changed when menu closed";return;}
  if(!nbeArm(kind,pid)){nbeDiagResult=nbeStatus?:@"BE01 FAIL arm rejected";return;}
  nbeDiagWaiting=YES;U epoch=++nbeDiagEpoch;
  [NSTimer scheduledTimerWithTimeInterval:60 repeats:NO block:^(NSTimer*tm){if(trialUIBlocked())return;
   if(epoch!=nbeDiagEpoch||!nbeDiagWaiting)return;nbeDiagWaiting=NO;nbeDiagEpoch++;
   int old=fault;fault=0;BOOL clean=nbeDiagCleanup();fault=old;
   nbeDiagResult=fmt(@"BE14 TIMEOUT; no event receipt; cleanup=%d",clean?1:0);
  }];
  show=NO;
 }@catch(id ex){nbeDiagWaiting=NO;nbeDiagEpoch++;BOOL clean=nbeDiagCleanup();nbeDiagResult=fmt(@"BE15 EXCEPTION stopped; cleanup=%d",clean?1:0);}
 @finally{fault=saved;nbeDiagBusy=NO;if(show)nbeResultBox();}
}

static void nbeManualChat(void){nbeManualNPCEvent(NBE_CHAT);}
static void nbeManualFlirt(void){nbeManualNPCEvent(NBE_FLIRT);}
