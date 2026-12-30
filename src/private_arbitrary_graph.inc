/* Explicit arbitrary strict graph preview, not a game event runner.
 * User clipboard input is data-only. No persistence, automatic navigation,
 * hooks, native actions or unverified narration rendering. */
#include "private_role_envelope.h"
#include "native_current_npc_filter.inc"
#define PBG_MAX_ROLES 4
#define PBG_MAX_NODES 128
static PJParse *pbgScratch;
static PJGraph *pbgGraph;
static NSData *pbgData;
static PBState pbgState;
static PBNativeHost pbgHost;
static PBReceipt pbgReceipt;
static int pbgIDs[PBG_MAX_ROLES],pbgBound,pbgPhase;
static BOOL pbgEnvelopeMode;
static PREConfig pbgRoleConfig;
static NRAContext pbgRoleTickets[PBG_MAX_ROLES];
static unsigned long long pbgRoleSeed;
static BOOL pbgBusy,pbgHadReceipt;
static U pbgEpoch;
static P pbgRoot;
static U pbgRun;
static int pbgKing,pbgYear,pbgMonth;
static S pbgMessage;
static NSMutableArray *pbgLog;
static void pbgPage(void),pbgPrompt(void);
static void pbgFail(S why);
/* Private VM lease. A rendered native clone is not a committed graph step. */
typedef struct {BOOL owned,pending;unsigned handle;P object,event,dismissTarget,dismissMethod;
 NNContext owner;PJGraph*graph;U epoch;PBState trial;int oldPos,oldSteps;PB64 oldNonce;} PBGNarrationLease;
static PBGNarrationLease pbgNarration;
static BOOL pbgNarrationOwns(void){return pbgNarration.owned;}
static BOOL pbgNarrationSameLease(void){
 PBGNarrationLease*a=&pbgNarration;
 return a->owned&&a->handle&&nnHandle==a->handle&&managed(nnHandle)==a->object&&a->object&&
  nnButtonEvent==a->event&&nnDismissTarget==a->dismissTarget&&nnDismissMethod==a->dismissMethod&&
  nnOwner.root==a->owner.root&&nnOwner.source==a->owner.source&&nnOwner.parent==a->owner.parent&&nnOwner.sourceEvent==a->owner.sourceEvent&&
  nnOwner.campaign0==a->owner.campaign0&&nnOwner.year==a->owner.year&&nnOwner.month==a->owner.month&&nnOwner.king0==a->owner.king0&&nnOwner.sourceCount==a->owner.sourceCount&&!fault;
}
static BOOL pbgNarrationAbandon(void){
 if(!pbgNarration.owned)return YES;
 if(nnHandle&&(!pbgNarrationSameLease()||!nnClose()))return NO;
 pbgNarration=(PBGNarrationLease){0};return YES;
}
static void pbgReset(void){
 int saved=fault;fault=0;BOOL released=pbgNarrationAbandon();fault=saved;
 if(!released){pbgFail(@"PG-NN10 FAIL owned narration cleanup unverified; graph not reset");return;}
 void(*release)(P)=dlsym((P)(long)-2,"free");
 if(release){if(pbgScratch)release(pbgScratch);if(pbgGraph)release(pbgGraph);}
 pbgScratch=0;pbgGraph=0;pbgData=nil;pbgHost.keys=nil;pbgHost.count=0;pbgState=(PBState){.blocked=1};
 pbgEnvelopeMode=NO;pbgRoleConfig=(PREConfig){0};pbgRoleSeed=0;for(int i=0;i<PBG_MAX_ROLES;i++)pbgRoleTickets[i]=(NRAContext){0};
 pbgBound=pbgPhase=0;pbgRoot=0;pbgRun=0;pbgMessage=nil;pbgLog=nil;pbgEpoch++;
}
static S pbgDecode(PJSlice x){
 if(!pbgGraph||!pbgData||pbgGraph->source!=pbgData.bytes||x.at<1||x.len<0||x.at>=pbgGraph->size||x.len>pbgGraph->size-x.at-1||
  pbgGraph->source[x.at-1]!='"'||pbgGraph->source[x.at+x.len]!='"')return nil;
 NSData*d=[NSData dataWithBytes:pbgGraph->source+x.at length:x.len];
 S raw=[[NSString alloc]initWithData:d encoding:4];if(!raw)return nil;
 id v=v4json([fmt(@"[\"%@\"]",raw)dataUsingEncoding:4]);
 return storyArray(v,1,1)&&[v[0]isKindOfClass:[NSString class]]?v[0]:nil;
}
static BOOL pbgText(S s,U cap,BOOL empty){
 if(!s||(!empty&&!s.length)||s.length>cap)return NO;
 for(U i=0;i<s.length;i++){unsigned short c=[s characterAtIndex:i];if((c<32&&c!=10)||c==127||(c>=128&&c<=159))return NO;}return YES;
}
static BOOL pbgNameKeys(RNTKey*keys){
 if(!pbgGraph||pbgGraph->plan.roles<0||pbgGraph->plan.roles>RNT_MAX_ROLES)return NO;
 for(int i=0;i<pbgGraph->plan.roles;i++){S s=pbgDecode(pbgGraph->roles[i]);const char*id=s.UTF8String;if(!id||s.length<1||s.length>64)return NO;*(&keys[i])=(RNTKey){0};for(U j=0;j<s.length;j++){unsigned short c=[s characterAtIndex:j];if(!rntIDChar(c)||!id[j]||(unsigned char)id[j]!=c)return NO;keys[i].id[j]=(char)c;}if(id[s.length])return NO;}return rntKeys(keys,pbgGraph->plan.roles);
}
static BOOL pbgNameTemplate(S text,const RNTKey*keys){if(![text containsString:@"{"]&&![text containsString:@"}"])return ndpLiteral(text);int refs=0;return nrnPreflight(text,keys,pbgGraph->plan.roles,&refs)&&refs>0;}
static S pbgNameResolve(S text,int target,S*why){RNTKey keys[RNT_MAX_ROLES]={0};if(!pbgNameKeys(keys)||pbgHost.count!=pbgGraph->plan.roles){*why=@"RN02 invalid role table";return nil;}NRNWorld world={.root=pbgRoot,.run=pbgRun,.king=pbgKing,.year=pbgYear,.month=pbgMonth,.target=target};return nrnResolve(world,keys,pbgHost.roles,pbgHost.count,text,why);}
static BOOL pbgPreflight(void){
 if(!pbgGraph||pbgGraph->plan.count>PBG_MAX_NODES||pbgGraph->plan.roles>PBG_MAX_ROLES)return NO;
 RNTKey names[RNT_MAX_ROLES]={0};if(!pbgNameKeys(names))return NO;
 for(int i=0;i<pbgGraph->plan.count;i++){
  PBNode*n=&pbgGraph->nodes[i];
  if((n->op==PB_DIALOGUE||n->op==PB_NARRATE)&&!pbgNameTemplate(pbgDecode(pbgGraph->text[i]),names))return NO;
  if(n->op==PB_CHOICE){
   if(!pbgText(pbgDecode(pbgGraph->text[i]),600,YES))return NO;
   for(int j=0;j<n->nchoices;j++)if(!pbgText(pbgDecode(pbgGraph->choiceLabels[i][j]),80,NO))return NO;
  }
 }return YES;
}
static BOOL pbgWorld(BOOL actors){
 P r=0;if(panel||stateNow(&r)!=3||r!=pbgRoot||campaign!=pbgRun||king()!=pbgKing||
  val(r,"get_year")!=pbgYear||val(r,"get_month")!=pbgMonth||fault)return NO;
 if(actors)for(int i=0;i<pbgHost.count;i++)if(!nraScope(pbgHost.roles[i]))return NO;return !fault;
}
/* Only the current private preview role-confirmation stage may pick a live
 * canonical NPC. Random input is local system RNG, not Unity/game RNG. */
static BOOL pbgBoundTickets(void){
 if(!pbgEnvelopeMode)return YES;
 if(!pbgWorld(NO)||pbgBound<0||pbgBound>pbgRoleConfig.count)return NO;
 for(int i=0;i<pbgBound;i++){
  if(pbgIDs[i]!=pbgRoleTickets[i].pid||!nraScope(pbgRoleTickets[i]))return NO;
  PRERole cfg=pbgRoleConfig.item[i];if(cfg.mode==PRE_RANDOM_ALL&&cfg.filter.flags){
   BOOL match=NO;if(!nrcMatchesCurrentNative(pbgRoleTickets[i].actor,pbgIDs[i],cfg.filter,&match)||!match||fault)return NO;
  }
 }
 return !fault;
}
static BOOL pbgRoleUsed(int pid){for(int i=0;i<pbgBound;i++)if(pbgIDs[i]==pid)return YES;return NO;}
static BOOL pbgRoleMatch(P person0,int pid,PRERole cfg,BOOL *match){
 if(cfg.mode==PRE_RANDOM_ALL)return nrcMatchesCurrentNative(person0,pid,cfg.filter,match);
 if(cfg.mode!=PRE_RANDOM_CATEGORIES||!cfg.categoryMask||(cfg.categoryMask&~62u))return NO;
 *match=NO;
 for(int k=NRAS_HOUGONG;k<=NRAS_ZONGSHI;k++)if(cfg.categoryMask&(1u<<k)){BOOL x=NO;if(!nrasMatches(person0,pid,k,&x))return NO;if(x){*match=YES;return YES;}}
 return !fault;
}
static BOOL pbgPickRandom(int index,NRAContext*out,int*poolCount,S*why){
 *out=(NRAContext){0};*poolCount=0;*why=@"PR01 current session";
 if(!pbgEnvelopeMode||index!=pbgBound||index<0||index>=pbgRoleConfig.count||!pbgBoundTickets()||fault)return NO;
 PRERole cfg=pbgRoleConfig.item[index];
 P lives=field("liveperson"),persons=field("persons");*why=@"PR02 native pool";
 if(!lives||!persons||fault||strcmp(class_get_name(object_get_class(lives)),"List`1")||strcmp(class_get_name(object_get_class(persons)),"Dictionary`2"))return NO;
 int pc=val(persons,"get_Count"),hits=0;NSArray *snapshot=revLabList(lives,-1,&hits);if(!snapshot||fault||pc<1||snapshot.count>(U)pc)return NO;
 // No truncation or biased category sampling. Reject an unsupported size.
 NSMutableDictionary *seen=[NSMutableDictionary new];NSMutableArray *pool=[NSMutableArray new];
 *why=@"PR03 live canonical pool";
 for(U i=0;i<snapshot.count;i++){
  NSNumber *num=snapshot[i];int pid=num.intValue;if(pid<=0||seen[num])return NO;seen[num]=@1;
  if(pid==pbgKing||pbgRoleUsed(pid))continue;
  P person0=person(pid);BOOL match=NO;
  if(!person0||!pbgRoleMatch(person0,pid,cfg,&match)||fault)return NO;
  if(match)[pool addObject:num];
 }
 *why=@"PR04 pool changed";
 NSArray *again=revLabList(lives,-1,&hits);
 if(!again||![again isEqual:snapshot]||field("liveperson")!=lives||field("persons")!=persons||val(persons,"get_Count")!=pc||!pbgBoundTickets()||fault)return NO;
 *poolCount=(int)pool.count;*why=@"PR05 EMPTY eligible canonical NPCs";if(!pool.count)return NO;
 NSArray *ordered=[pool sortedArrayUsingSelector:@selector(compare:)];unsigned ix=0;
 *why=@"PR06 random selection";if(!nrasRandomIndex(pbgRoleSeed^(0x9e3779b97f4a7c15ULL*(unsigned long long)(index+1)),(unsigned)ordered.count,&ix))return NO;
 int pid=[ordered[ix]intValue];NRAContext a={0};BOOL match=NO;
 *why=@"PR07 selected identity";
 if(pbgRoleUsed(pid)||!nraCapture(pid,&a)||!pbgRoleMatch(a.actor,pid,cfg,&match)||!match||!pbgBoundTickets()||!nraScope(a)||fault)return NO;
 *out=a;*why=@"PR00 verified current NPC";return YES;
}
static void pbgRecord(S line){if(!pbgLog)pbgLog=[NSMutableArray new];if(pbgLog.count<256)[pbgLog addObject:line?:@"(empty)"];pbgMessage=line;}
static void pbgFail(S why){pbgState.blocked=1;pbgPhase=3;pbgRecord(why);}
static int pbgRead(void*raw,const PBReceipt*q,PBReceipt*r){
 if(!pbNativeRead(raw,q,r))return 0;pbgReceipt=*r;pbgHadReceipt=YES;return 1;
}
static void pbgStart(void){
 int saved=fault;fault=0;fold();
 @try{
  if(!pbgWorld(NO)||!pbgGraph||pbgBound!=pbgGraph->plan.roles||!pbgBoundTickets()){pbgFail(@"PG03 FAIL current save/role confirmation changed");return;}
  if(!pbNativeStartJSON(&pbgState,&pbgHost,pbgScratch,pbgGraph,pbgData,pbgEpoch,pbgIDs,pbgBound)||!pbgWorld(YES)){
   pbgFail(@"PG04 FAIL actual existing actor binding or strict parser");return;}
  if(pbgEnvelopeMode)for(int i=0;i<pbgBound;i++)if(pbgHost.roles[i].actor!=pbgRoleTickets[i].actor||!nraScope(pbgRoleTickets[i])){pbgFail(@"PR08 role identity changed before preview start");return;}
  pbgPhase=2;pbgRecord(fmt(@"PG00 PASS imported %d nodes; %d confirmed current roles; no game writes",pbgGraph->plan.count,pbgBound));
 }@catch(id ex){pbgFail(@"PG05 EXCEPTION start stopped");}
 @finally{fault=saved;pbgPage();}
}
static void pbgPrompt(void){
 if(pbgPhase!=1||!pbgGraph)return;
 if(pbgBound==pbgGraph->plan.roles){pbgStart();return;}
 int at=pbgBound;U epoch=pbgEpoch;S role=pbgDecode(pbgGraph->roles[at]);
 if([role isEqual:@"emperor"]){
  int saved=fault;fault=0;fold();NRAContext a={0};BOOL ok=epoch==pbgEpoch&&pbgWorld(NO)&&pbgBoundTickets()&&nraCapture(pbgKing,&a)&&a.pid==a.king&&a.king==pbgKing&&nraScope(a)&&!fault;fault=saved;
  if(!ok){pbgFail(@"PH01 FAIL current ruler read-only binding");pbgPage();return;}pbgIDs[at]=a.pid;pbgRoleTickets[at]=a;pbgBound++;pbgRecord(@"PH00 PASS current ruler bound; no private ID exported");pbgPrompt();return;
 }
 if(pbgEnvelopeMode&&pbgRoleConfig.item[at].mode!=PRE_MANUAL){
  if(pbgBusy)return;pbgBusy=YES;int saved=fault;fault=0;fold();
  @try{
   NRAContext a={0};int count=0;S why=nil;
   if(epoch!=pbgEpoch||!pbgPickRandom(at,&a,&count,&why)){pbgFail(fmt(@"PR FAIL %@; no binding",why?:@"PR99"));return;}
   pbgIDs[at]=a.pid;pbgRoleTickets[at]=a;pbgBound++;
   pbgRecord(fmt(@"PR00 PASS role %@ random pool=%d current NPC bound (no private ID logged)",role,count));
  }@catch(id ex){pbgFail(@"PR09 EXCEPTION stopped; no role replay");}
  @finally{fault=saved;pbgBusy=NO;pbgPage();}
  return;
 }

 ask(@"确认本存档角色编号",fmt(@"角色位 %@（%d/%d）。输入目前存档已有的正整数人物编号；不会生成或按姓名匹配。",role,at+1,pbgGraph->plan.roles),@"",YES,^(S input0){
  if(epoch!=pbgEpoch||pbgPhase!=1||pbgBound!=at)return;
  int pid=number(input0,1,2147483647);if(pid<1){note(@"无效人物编号",^{pbgPage();});return;}
  for(int j=0;j<at;j++)if(pbgIDs[j]==pid){note(@"不同角色位需独立人物编号",^{pbgPage();});return;}
  if(pbgEnvelopeMode){
   int saved=fault;fault=0;fold();NRAContext a={0};BOOL eligible=NO;
   BOOL ok=pbgBoundTickets()&&pid!=pbgKing&&!pbgRoleUsed(pid)&&nraCapture(pid,&a)&&nrasMatches(a.actor,pid,NRAS_ALL,&eligible)&&eligible&&pbgBoundTickets()&&!fault;
   fault=saved;if(!ok){pbgFail(@"PR07 manual current NPC invalid; no binding");pbgPage();return;}
   pbgRoleTickets[at]=a;
  }
  pbgIDs[at]=pid;pbgBound++;pbgPrompt();
 });
}
static void pbgImport(void){
 if(pbgPhase||pbgBusy)return;
 if(nnHandle){pbgFail(@"PG-NN01 FAIL another narration lease active");pbgPage();return;}
 pbgBusy=YES;int saved=fault;fault=0;
 @try{
  S text=UIPasteboard.generalPasteboard.string;NSData*d=text.length<=262144?[text dataUsingEncoding:4]:nil;
  P r=0;if(!d.length||d.length>262144||stateNow(&r)!=3||!r||fault){pbgFail(@"PG01 FAIL clipboard missing/too large or original game not stable");return;}
  P(*allocate)(U,U)=dlsym((P)(long)-2,"calloc");void(*release)(P)=dlsym((P)(long)-2,"free");
  if(!allocate||!release){pbgFail(@"PG02 FAIL local allocator");return;}
  pbgScratch=allocate(1,sizeof(PJParse));pbgGraph=allocate(1,sizeof(PJGraph));pbgData=d;
  pbgEnvelopeMode=NO;pbgRoleConfig=(PREConfig){0};pbgRoleSeed=0;
  if(pbgScratch&&pbgGraph){
   unsigned char*inner=allocate(1,PRE_MAX_BYTES);int length=0;PREConfig cfg={0};
   if(!inner){pbgFail(@"PG02 FAIL role envelope buffer");return;}
   BOOL envelope=preEnvelope(pbgScratch,pbgGraph,d.bytes,(int)d.length,inner,PRE_MAX_BYTES,&length,&cfg);
   if(envelope)pbgData=[NSData dataWithBytes:inner length:length];
   release(inner);
   if(envelope){
    if(!pbgData||pbgData.length!=(U)length){pbgFail(@"PG02 FAIL role envelope decoded graph");return;}
    pbgEnvelopeMode=YES;pbgRoleConfig=cfg;BOOL random=NO;
    for(int i=0;i<cfg.count;i++)if(cfg.item[i].mode==PRE_RANDOM_ALL||cfg.item[i].mode==PRE_RANDOM_CATEGORIES)random=YES;
    if(random){void(*rng)(P,U)=dlsym((P)(long)-2,"arc4random_buf");if(!rng){pbgFail(@"PR06 FAIL local system RNG unavailable");return;}rng(&pbgRoleSeed,sizeof(pbgRoleSeed));}
   }
  }
  if(!pbgScratch||!pbgGraph||!pjGraph(pbgScratch,pbgGraph,pbgData.bytes,(int)pbgData.length)||!pbgPreflight()){pbgFail(@"PG02 FAIL strict graph or private preview limits; unsupported content rejected before execution");return;}
  pbgRoot=r;pbgRun=campaign;pbgYear=val(r,"get_year");pbgMonth=val(r,"get_month");pbgKing=king();
  if(fault||!pbgRun||pbgKing<1||pbgYear<1||pbgMonth<1||pbgMonth>12){pbgFail(@"PG03 FAIL original identity");return;}
  pbgBound=0;pbgEpoch++;pbgPhase=1;
  pbgRecord(fmt(@"PG00 parsed %d nodes/%d roles; no native call or deployment yet",pbgGraph->plan.count,pbgGraph->plan.roles));
 }@catch(id ex){pbgFail(@"PG05 EXCEPTION import stopped");}
 @finally{fault=saved;pbgBusy=NO;pbgPage();}
}
static BOOL pbgOwnedSpeech(NDPContext c){
 return ndpAttemptActive&&ndpAttempt.root==c.root&&ndpAttempt.face==c.face&&ndpAttempt.container==c.container&&
  ndpAttempt.actor.actor==c.actor.actor&&ndpAttempt.actor.pid==c.actor.pid&&ndpAttempt.actor.run==c.actor.run&&
  ndpAttempt.actor.year==c.actor.year&&ndpAttempt.actor.month==c.actor.month&&ndpAttempt.actor.king==c.actor.king;
}
static BOOL pbgNarrationWorld(void){
 if(!pbgWorld(YES)||!pbgGraph||pbgHost.count!=pbgBound||pbgBound!=pbgGraph->plan.roles||pbgState.plan!=&pbgGraph->plan||pbgState.context!=pbgHost.context)return NO;
 for(int i=0;i<pbgBound;i++)if(pbgIDs[i]!=pbgHost.roles[i].pid||pbgIDs[i]!=pbgState.pid[i])return NO;
 return !fault;
}
static BOOL pbgNarrationTicket(void){
 PBGNarrationLease*a=&pbgNarration;
 if(!a->owned||!a->pending||a->epoch!=pbgEpoch||a->graph!=pbgGraph||!pbgNarrationWorld()||pbgState.blocked||pbgState.done||pbgState.waiting>=0||
  pbgState.pos!=a->oldPos||pbgState.steps!=a->oldSteps||pbgState.nonce!=a->oldNonce||a->trial.plan!=&pbgGraph->plan||
  a->trial.context!=pbgState.context||a->trial.nonce!=pbgState.nonce||a->trial.steps!=pbgState.steps+1||
  !pbIndex(a->oldPos,pbgGraph->plan.count)||pbgGraph->nodes[a->oldPos].op!=PB_NARRATE||a->trial.pos!=pbgGraph->nodes[a->oldPos].next)return NO;
 for(int i=0;i<pbgBound;i++)if(a->trial.pid[i]!=pbgIDs[i])return NO;return !fault;
}
static void pbgNarrationPin(PBState trial){
 if(!nnHandle)return;
 pbgNarration=(PBGNarrationLease){.owned=YES,.handle=nnHandle,.object=managed(nnHandle),
  .event=nnButtonEvent,.dismissTarget=nnDismissTarget,.dismissMethod=nnDismissMethod,.owner=nnOwner,
  .graph=pbgGraph,.epoch=pbgEpoch,.trial=trial,.oldPos=pbgState.pos,.oldSteps=pbgState.steps,.oldNonce=pbgState.nonce};
}
/* Failure-only graph identity readback; no names, IDs or pointers in status. */
static S pbgNarrationTicketWhy(void){int saved=fault;fault=0;@try{
 PBGNarrationLease*a=&pbgNarration;if(!a->owned||!a->pending)return @"NNG01 graph lease not pending";if(a->epoch!=pbgEpoch||a->graph!=pbgGraph||!pbgGraph)return @"NNG02 graph epoch/identity mismatch";if(panel)return @"NNG03 mod menu still active";
 P r=0;int st=stateNow(&r);if(st!=3||r!=pbgRoot||fault)return fmt(@"NNG04 native state=%d rootMatch=%d fault=%d",st,r==pbgRoot,fault);if(campaign!=pbgRun||king()!=pbgKing||val(r,"get_year")!=pbgYear||val(r,"get_month")!=pbgMonth||fault)return @"NNG05 current campaign/ruler/date mismatch";
 if(pbgHost.count!=pbgBound||pbgBound!=pbgGraph->plan.roles)return @"NNG06 role table size changed";for(int i=0;i<pbgBound;i++){if(!nraScope(pbgHost.roles[i])||fault)return fmt(@"NNG07 bound role scope index=%d",i);if(pbgIDs[i]!=pbgHost.roles[i].pid||pbgIDs[i]!=pbgState.pid[i])return fmt(@"NNG08 bound role identity index=%d",i);}
 if(pbgState.plan!=&pbgGraph->plan||pbgState.context!=pbgHost.context||pbgState.blocked||pbgState.done||pbgState.waiting>=0)return @"NNG09 graph plan/context/state changed";
 if(pbgState.pos!=a->oldPos||pbgState.steps!=a->oldSteps||pbgState.nonce!=a->oldNonce)return @"NNG10 previous graph position/steps/nonce changed";
 if(a->trial.plan!=&pbgGraph->plan||a->trial.context!=pbgState.context||a->trial.nonce!=pbgState.nonce||a->trial.steps!=pbgState.steps+1)return @"NNG11 tentative graph transition mismatch";
 if(!pbIndex(a->oldPos,pbgGraph->plan.count)||pbgGraph->nodes[a->oldPos].op!=PB_NARRATE||a->trial.pos!=pbgGraph->nodes[a->oldPos].next)return @"NNG12 tentative narration next node mismatch";
 for(int i=0;i<pbgBound;i++)if(a->trial.pid[i]!=pbgIDs[i])return fmt(@"NNG13 tentative role identity index=%d",i);return @"NNG99 ticket changed during readback";
 }@finally{fault=saved;}}
static S pbgNarrationLeaseWhy(void){int saved=fault;fault=0;@try{
 PBGNarrationLease*a=&pbgNarration;if(!a->owned||!a->handle||nnHandle!=a->handle)return @"NNL01 graph/native handle mismatch";if(!a->object||managed(nnHandle)!=a->object||fault)return @"NNL02 managed clone mismatch";
 if(nnButtonEvent!=a->event||nnDismissTarget!=a->dismissTarget||nnDismissMethod!=a->dismissMethod)return @"NNL03 native event/target/method changed";
 if(nnOwner.root!=a->owner.root||nnOwner.source!=a->owner.source||nnOwner.parent!=a->owner.parent||nnOwner.sourceEvent!=a->owner.sourceEvent)return @"NNL04 source/root/parent identity changed";
 if(nnOwner.campaign0!=a->owner.campaign0||nnOwner.year!=a->owner.year||nnOwner.month!=a->owner.month||nnOwner.king0!=a->owner.king0||nnOwner.sourceCount!=a->owner.sourceCount)return @"NNL05 owner date/campaign/ruler/count changed";return @"NNL99 lease changed during readback";
 }@finally{fault=saved;}}
static void pbgNarrationResume(U epoch){
 if(epoch!=pbgEpoch||pbgPhase!=2||pbgBusy||!pbgNarration.pending)return;
 int saved=fault;fault=0;BOOL leaveVisible=NO;pbgBusy=YES;fold();
 @try{
  if(!pbgNarrationTicket()){pbgFail(fmt(@"PG-NN11A FAIL %@; no local progress",pbgNarrationTicketWhy()));return;}if(!pbgNarrationSameLease()){pbgFail(fmt(@"PG-NN11B FAIL %@; no local progress",pbgNarrationLeaseWhy()));return;}
  NNReceipt receipt=nnPoll();
  if(receipt==NN_VISIBLE){pbgRecord(@"PG-NN12 PENDING touch native narration to dismiss, then reopen this preview; not committed");leaveVisible=YES;return;}
  if(receipt!=NN_DISMISSED){pbgFail(fmt(@"PG-NN13A FAIL dismissal receipt=%d; %@; no local progress",receipt,nnStage?:@"NNP99"));return;}
  if(!pbgNarrationTicket()){pbgFail(fmt(@"PG-NN13B FAIL %@ after exact dismissal; no local progress",pbgNarrationTicketWhy()));return;}
  if(!pbgNarrationSameLease()){pbgFail(fmt(@"PG-NN13C FAIL %@ after exact dismissal; no local progress",pbgNarrationLeaseWhy()));return;}
  if(!nnClose()||nnHandle||fault){pbgFail(@"PG-NN10 FAIL owned clone cleanup unverified; no local progress");return;}
  if(!pbgNarrationTicket()||fault){pbgFail(fmt(@"PG-NN14 FAIL %@ after owned cleanup; no local progress",pbgNarrationTicketWhy()));return;}
  PBState trial=pbgNarration.trial;S id0=pbgDecode(pbgGraph->ids[pbgNarration.oldPos]);
  if(!id0||!pbgNarrationTicket()){pbgFail(@"PG-NN14 FAIL graph node changed; no local progress");return;}
  pbgNarration=(PBGNarrationLease){0};pbgState=trial;pbgRecord(fmt(@"%@ NARRATION NATIVE_RENDERED_DISMISSED_CLEANUP (one committed step)",id0));
 }@catch(id ex){pbgFail(@"PG-NN15 EXCEPTION stopped; no replay");}
 @finally{fault=saved;pbgBusy=NO;if(!leaveVisible)pbgPage();}
}
static void pbgStepOnce(U epoch){
 if(epoch!=pbgEpoch||pbgPhase!=2||pbgBusy||pbgNarration.owned||pbgState.waiting>=0)return;
 int saved=fault;fault=0;BOOL leaveVisible=NO;pbgBusy=YES;fold();
 @try{
  if(!pbgWorld(YES)){pbgFail(@"PG06 FAIL world or actor changed; stopped");return;}
  PBState trial=pbgState;PBStage stage={0};pbgHadReceipt=NO;
  if(trial.context!=pbgHost.context||!pbStep(&trial,pbgRead,&pbgHost,&stage)||!pbIndex(stage.node,pbgGraph->plan.count)||
   !pbgWorld(YES)){pbgFail(@"PG07 FAIL step/native receipt; no local progress");return;}
  PBNode*n=&pbgGraph->nodes[stage.node];S id0=pbgDecode(pbgGraph->ids[stage.node]);S line=nil;
  if(stage.op==PB_DIALOGUE){
   NDPContext c={0};if(!pbIndex(n->role,pbgHost.count)||!ndpCapture(pbgIDs[n->role],&c)||c.actor.actor!=pbgHost.roles[n->role].actor||
    c.actor.run!=pbgRun||c.actor.year!=pbgYear||c.actor.month!=pbgMonth||c.actor.king!=pbgKing||c.root!=pbgRoot){
    pbgFail(@"PG08 FAIL open exact bound NPC original conversation before this stage; no auto navigation or progress");return;}
   S why=nil,text=pbgNameResolve(pbgDecode(pbgGraph->text[stage.node]),NRN_DIALOGUE,&why);if(!text){pbgFail(why?:@"RN99 resolver rejected");return;}
   BOOL reused=pbgOwnedSpeech(c);if(ndpAttemptActive&&!reused){pbgFail(@"PG09 FAIL another diagnostic owns the face page");return;}
   if(!reused){ndpAttempt=c;ndpAttemptActive=YES;}
   NDPResult result=ndpPresent(c,text);
   if(!reused&&(result==NDP_REJECT||result==NDP_ALREADY_VISIBLE)){ndpAttemptActive=NO;ndpAttempt=(NDPContext){0};}
   if(result!=NDP_RENDERED&&result!=NDP_ALREADY_VISIBLE){pbgFail(@"PG10 FAIL native dialogue unverified; no local progress; do not replay");return;}
   if(!pbgWorld(YES)){pbgFail(@"PG11 FAIL scope changed after presentation; no local progress");return;}
   line=fmt(@"%@ DIALOGUE %@, actor #%d",id0,result==NDP_RENDERED?@"NATIVE_RENDERED":@"ALREADY_VISIBLE",c.actor.pid);leaveVisible=YES;
  }else if(stage.op==PB_NARRATE){
   S why=nil,text=pbgNameResolve(pbgDecode(pbgGraph->text[stage.node]),NRN_NARRATION,&why);if(!text){pbgFail(why?:@"RN99 resolver rejected");return;}
   if(nnHandle||!nnLiteral(text)||!pbgNarrationWorld()){pbgFail(@"PG-NN01 FAIL narration literal or existing lease; no local progress");return;}
   NNReceipt receipt=nnPresent(text);
   /* Pin residual owned handle even on renderer rejection so explicit graph
      cancellation can clean only its own object; never replay render. */
   if(nnHandle)pbgNarrationPin(trial);
   if(receipt!=NN_VISIBLE||!pbgNarration.owned||!pbgNarrationSameLease()||!pbgNarrationWorld()){
    pbgFail(fmt(@"PG-NN02 FAIL native narration unverified: %@; no local progress",nnStage?:@"NN99"));return;
   }
   pbgNarration.pending=YES;
   if(!pbgNarrationTicket()){pbgFail(@"PG-NN11 FAIL pending graph ticket; no local progress");return;}
   pbgRecord(fmt(@"%@ NARRATION NATIVE_RENDERED_PENDING_DISMISS",id0));leaveVisible=YES;return;
  }
  else if(stage.op==PB_CHOICE)line=fmt(@"%@ CHOICE LOCAL_ONLY\n%@",id0,pbgDecode(pbgGraph->text[stage.node]));
  else if(stage.op==PB_TEST_NATIVE){
   if(!pbgHadReceipt||pbgReceipt.context!=trial.context||pbgReceipt.nonce!=trial.nonce){pbgFail(@"PG07 FAIL missing exact native receipt");return;}
   line=fmt(@"%@ NATIVE_READ %@ actor #%d actual=%.8g branch=%d",id0,pbgHost.keys[n->key],pbgReceipt.pid,pbgReceipt.value,stage.branch);
  }else if(stage.op==PB_TEST_STATE)line=fmt(@"%@ LOCAL_STATE_TEST branch=%d",id0,stage.branch);
  else if(stage.op==PB_SET)line=fmt(@"%@ LOCAL_STATE value=%.0f (not native)",id0,n->expected);
  else if(stage.op==PB_FINISH)line=fmt(@"%@ PG FINAL PASS manual preview ended, no automatic gameplay or save",id0);
  else{pbgFail(@"PG12 FAIL unsupported stage");return;}
  if(!line||!pbgWorld(YES)){pbgFail(@"PG11 FAIL context or stage changed");leaveVisible=NO;return;}
  pbgState=trial;pbgRecord(line);if(trial.done)pbgPhase=3;
 }@catch(id ex){pbgFail(@"PG05 EXCEPTION stopped; no replay");leaveVisible=NO;}
 @finally{fault=saved;pbgBusy=NO;if(!leaveVisible)pbgPage();}
}
static void pbgChooseOnce(U epoch,int index,int node){
 if(epoch!=pbgEpoch||pbgPhase!=2||pbgBusy||pbgNarration.owned||pbgState.waiting!=node)return;
 int saved=fault;fault=0;pbgBusy=YES;fold();
 @try{
  PBState t=pbgState;if(!pbgWorld(YES)||!pbNativeChoose(&t,index)||!pbgWorld(YES)){pbgFail(@"PG13 FAIL local choice/context");return;}
  pbgState=t;pbgRecord(fmt(@"%@ LOCAL_CHOICE %@",pbgDecode(pbgGraph->ids[node]),pbgDecode(pbgGraph->choiceLabels[node][index])));
 }@catch(id ex){pbgFail(@"PG05 EXCEPTION choice stopped");}
 @finally{fault=saved;pbgBusy=NO;pbgPage();}
}
static void pbgPage(void){
 U epoch=pbgEpoch;S msg=pbgMessage?:@"仅用于手动预览符合 NV189_PORTABLE_READONLY_GRAPH1 的 JSON。旁白由原生专属克隆显示，关闭后手动确认；选择仅本地预览，不冒充原版事件，不写存档。";
 Box b=box(@"原生积木JSON预览",msg);
 if(!pbgPhase)item(b,@"读取剪贴板并严格验证",^{if(epoch==pbgEpoch)pbgImport();});
 if(pbgPhase==1)item(b,@"继续确认人物编号",^{if(epoch==pbgEpoch)pbgPrompt();});
 if(pbgPhase==2){
  if(pbgNarration.pending)item(b,@"确认原生旁白已关闭",^{pbgNarrationResume(epoch);});
  else if(pbgState.waiting>=0&&pbgGraph&&pbIndex(pbgState.waiting,pbgGraph->plan.count)){
   int node=pbgState.waiting;PBNode*n=&pbgGraph->nodes[node];for(int i=0;i<n->nchoices;i++){
    S label=pbgDecode(pbgGraph->choiceLabels[node][i]);item(b,label,^{pbgChooseOnce(epoch,i,node);});
   }
  }else item(b,@"手动执行下一步",^{pbgStepOnce(epoch);});
 }
 if(pbgLog.count)item(b,@"复制本次技术回执",^{if(epoch==pbgEpoch)UIPasteboard.generalPasteboard.string=[pbgLog componentsJoinedByString:@"\n"];});
 if(pbgPhase)item(b,@"结束并清除本地预览",^{if(epoch==pbgEpoch){pbgReset();pbgPage();}});
 closeBox(b,@"关闭");
}
