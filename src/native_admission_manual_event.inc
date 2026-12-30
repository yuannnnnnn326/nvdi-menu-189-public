/* Optional manual original admission event observation. Reuses the existing
 * single BE10 sentinel lease helpers, not the chat/flirt/party resolution
 * functions. No action dispatch, no native listener replacement, no gameplay
 * state write. Native action is performed ONLY if user separately presses it.
 * root.takewifeact calls refreshtofacebt, which clears/rebuilds the content;
 * if original button ownership/event cannot be re-proven, refuse a receipt.
 */
static NPAContext npaManualBefore;
static P npaManualOriginal,npaOldCalls,npaOldRuntime;
static U npaManualEpoch;
static BOOL npaManualWaiting,npaManualBusy;
static int npaManualRank;
static S npaManualResult;
static BOOL npaOriginalDelegate(P call0,NPAContext a){
 static const unsigned char cb6[]={NV189_VERIFY_009};
 static const unsigned char cb19[]={NV189_VERIFY_010};
 P d=nbeDelegate(call0),target=d?swDelegateGet(d,"m_target"):0;if(!target||target!=invoke(d,"get_Target",0,0)||fault||!candidateClosure(target,a.actor.root,"<>c__DisplayClass437_0"))return NO;
 U rva=a.rank==6?0xd4b090:a.rank==19?0xd4b0cc:0;
 P m=rva?nbeMethod(object_get_class(target),a.rank==6?"<refreshtofacebt>b__8":"<refreshtofacebt>b__9",rva,a.rank==6?cb6:cb19,60):0;
 unsigned char*b=nraBase();P mp=swDelegateGet(d,"method_ptr");
 return m&&b&&swDelegateGet(d,"method")==m&&mp==(P)(b+rva)&&swDelegateGet(d,"invoke_impl")==mp&&!fault;
}
static BOOL npaManualButtonScope(NPAContext a,BOOL requireActive){
 if(!npaFields(a.actor)||!npaAlive(a.actor)||!a.button||!existsUnity(a.button)||fault)return NO;
 int selected=0;if(!candidateInt(a.actor.root,"tofaceid",&selected)||selected!=a.actor.pid)return NO;
 P l=storyNativePage(a.actor.root,"Canvas","infotoface"),q=l?childObj(v4nTr(l),"bts/mask/content"):0;
 P obj=invoke(a.button,"get_gameObject",0,0),tr=v4nTr(obj);
 if(!l||!q||!obj||!tr||!bdMailActive(l)||invoke(tr,"get_parent",0,0)!=v4nTr(q)||invoke(a.button,"get_onClick",0,0)!=a.event||fault)return NO;
 return !requireActive||(usable(obj)==a.button&&!fault);
}
/* Original UnityEvent.Invoke keeps PrepareInvoke list in x20 and traverses in
 * registration order. root.clearobj hides/renames "old"/destroys GameObjects,
 * no listener mutation. Closed old managed Button remains held by gchandle;
 * read only its verified managed m_OnClick reference, not a Unity native API.
 * New native buttons/events must be demonstrably independent before old-event
 * cleanup. Only remove our sentinel delegate through the exact old event. */
typedef struct {P content;int n;P buttons[32],events[32],calls[32],runtime[32],listeners[32][16];int counts[32];} NPAClosedView;
static BOOL npaEventLists(P ev,P *calls,P *runtime){
 P base=startTraceCore("UnityEngine.Events","UnityEventBase"),list=startTraceCore("UnityEngine.Events","InvokableCallList");
 *calls=ev&&base?startTraceField(base,ev,"m_Calls"):0;*runtime=*calls&&list?startTraceField(list,*calls,"m_RuntimeCalls"):0;
 return *calls&&*runtime&&!fault;
}
static BOOL npaEventEvidence(void){
 const unsigned char invoke0[]={NV189_VERIFY_011};
 const unsigned char prepare[]={NV189_VERIFY_012};
 const unsigned char remove[]={NV189_VERIFY_013};
 const unsigned char clear[]={NV189_VERIFY_014};
 const unsigned char refresh[]={NV189_VERIFY_015};
 P e=startTraceCore("UnityEngine.Events","UnityEvent"),b=startTraceCore("UnityEngine.Events","UnityEventBase"),l=startTraceCore("UnityEngine.Events","InvokableCallList");
 return e&&b&&l&&npaExactMethod(e,"Invoke",0,0x28d5f84,invoke0)&&npaExactMethod(b,"PrepareInvoke",0,0x28d5c14,prepare)&&
 npaExactMethod(l,"PrepareInvoke",0,0x28d5304,prepare)&&npaExactMethod(b,"RemoveListener",2,0x28d5be4,remove)&&
 npaExactMethod(l,"RemoveListener",2,0x28d4ea0,invoke0)&&b==swEventBase&&npaExactMethod(game,"clearobj",1,0xfc9c50,clear)&&npaExactMethod(game,"refreshtofacebt",0,0xfd601c,refresh)&&!fault;
}
static BOOL npaOldManagedEvent(NPAContext a){
 static const unsigned char getter[]={0x00,0x80,0x40,0xf9,0xc0,0x03,0x5f,0xd6};
 P bt=managed(nbeButtonH),ev=managed(nbeEventH),cls=bt?object_get_class(bt):0,field0=cls?class_get_field_from_name(cls,"m_OnClick"):0;
 U(*offset)(P)=dlsym(handle,"il2cpp_field_get_offset");unsigned char *base=nraBase();
 if(!bt||bt!=a.button||!ev||ev!=a.event||!cls||strcmp(class_get_name(cls),"Button")||!field0||!offset||!base||(U)offset-(U)base!=0xc7e6e4||offset(field0)!=0x100||
 !nbeMethod(cls,"get_onClick",0x2961c7c,getter,sizeof(getter))||fault)return NO;
 P value=0;field_get_value(bt,field0,&value);return value==ev&&!fault;
}
static BOOL npaHeldEvent(NPAContext a){
 P calls=0,runtime=0,items[2]={0};
 return npaOldManagedEvent(a)&&npaEventLists(a.event,&calls,&runtime)&&calls==npaOldCalls&&runtime==npaOldRuntime&&
 nbeCalls(a.event,items,2)==2&&items[0]==npaManualOriginal&&npaOriginalDelegate(items[0],a)&&nbeOwn(items[1])&&!fault;
}
static BOOL npaClosedView(NPAContext a,NPAClosedView*out){
 if(!out||!npaFields(a.actor)||!npaAlive(a.actor)||!npaOldManagedEvent(a))return NO;*out=(NPAClosedView){0};
 int selected=0;if(!candidateInt(a.actor.root,"tofaceid",&selected)||selected!=a.actor.pid)return NO;
 P l=storyNativePage(a.actor.root,"Canvas","infotoface"),q=l?childObj(v4nTr(l),"bts/mask/content"):0,tr=v4nTr(q);
 if(!l||!q||!tr||!bdMailActive(q)||fault)return NO;
 // Native clearobj makes old object inactive and names its Transform "old";
 // ordinarily it is already destroyed. Never accept a still-active old button
 // here; that is handled by the original current-event BE10 branch.
 BOOL oldLive=existsUnity(a.button);if(fault)return NO;
 if(oldLive){P obj=invoke(a.button,"get_gameObject",0,0);if(!obj||bdMailActive(obj)||![asText(invoke(obj,"get_name",0,0))isEqual:@"old"]||fault)return NO;}
 out->content=q;int n=val(tr,"get_childCount");if(n<1||n>32||fault)return NO;
 for(int i=0;i<n;i++){
  P child=invoke(tr,"GetChild",1,(P[]){&i}),obj=child?invoke(child,"get_gameObject",0,0):0;if(!obj||fault)return NO;
  P bt=component(obj,"Button");if(fault)return NO;if(!bt||bt==a.button)continue;
  P ev=invoke(bt,"get_onClick",0,0),calls=0,runtime=0;
  if(!ev||ev==a.event||!npaEventLists(ev,&calls,&runtime)||calls==npaOldCalls||runtime==npaOldRuntime||fault)return NO;
  int j=out->n++;out->buttons[j]=bt;out->events[j]=ev;out->calls[j]=calls;out->runtime[j]=runtime;out->counts[j]=nbeCalls(ev,out->listeners[j],16);if(out->counts[j]<0||fault)return NO;
 }
 return out->n>0&&!fault;
}
static BOOL npaClosedEqual(NPAClosedView a,NPAClosedView b){
 if(a.content!=b.content||a.n!=b.n)return NO;
  for(int i=0;i<a.n;i++){
  if(a.buttons[i]!=b.buttons[i]||a.events[i]!=b.events[i]||a.calls[i]!=b.calls[i]||a.runtime[i]!=b.runtime[i]||a.counts[i]!=b.counts[i])return NO;
  for(int j=0;j<a.counts[i];j++)if(a.listeners[i][j]!=b.listeners[i][j])return NO;
 }return YES;
}
static BOOL npaClosedDetach(NPAContext a,NPAClosedView baseline){
 NPAClosedView before={0},after={0};if(!npaHeldEvent(a)||!npaClosedView(a,&before)||!npaClosedEqual(before,baseline))return NO;
 P target=managed(nbeTargetH),ev=managed(nbeEventH);P(*get)(P,P)=dlsym(handle,"il2cpp_method_get_object");P reflect=target&&get?get(nbeMethodInfo,object_get_class(target)):0;
 if(!target||!ev||!reflect||fault)return NO;
 // Remove only our exact owned sentinel from the old, held, independent event.
 // No operation on current new buttons or their events. Verify old original
 // delegate list and all new event/call-list identities immediately afterward.
 call(swEventBase,ev,"RemoveListener",2,(P[]){target,reflect});P items[2]={0};
 BOOL ok=!fault&&nbeCalls(ev,items,2)==1&&items[0]==npaManualOriginal&&npaOriginalDelegate(items[0],a)&&npaClosedView(a,&after)&&npaClosedEqual(before,after)&&!fault;
 if(!ok)return NO;
 P sentinel=managed(nbeSentinelH);if(!sentinel||!existsUnity(sentinel)||!v4nActive(sentinel,NO)||fault)return NO;
 call(unityObj,0,"Destroy",1,(P[]){sentinel});if(fault)return NO;nbeRelease();return YES;
}
static BOOL npaManualFreeLease(void){
 return !nbeArmed&&!nbeButtonH&&!nbeEventH&&!nbeOriginalH&&!nbeSentinelH&&!nbeTargetH&&!nbeDiagWaiting;
}
static BOOL npaManualCleanup(void){
 if(npaManualBefore.button&&nbeButtonH&&managed(nbeButtonH)==npaManualBefore.button&&managed(nbeEventH)==npaManualBefore.event)return nbeDetach();
 // Don't touch any other existing diagnostic lease. No caller-supplied event.
 return npaManualFreeLease();
}
static BOOL npaManualArm(int pid,int rank,S *why){
 if(!why||!npaManualFreeLease())return NO;NPAContext a={0};if(!npaCapture(pid,rank,&a,why)||!swClasses()||fault)return NO;
 P calls[2]={0};*why=@"NPA-BE01 exact original active event/delegate unavailable";
 if(!npaEventEvidence()||!npaEventLists(a.event,&npaOldCalls,&npaOldRuntime)||nbeCalls(a.event,calls,2)!=1||!npaOriginalDelegate(calls[0],a)||fault)return NO;
 npaManualBefore=a;npaManualOriginal=calls[0];
 // Exclusively borrow the already-tested BE10 sentinel object/handles. Existing
 // diagnostic checks the same handles so no other BE10 can arm simultaneously.
 nbeButtonH=gchandle_new(a.button,0);nbeEventH=gchandle_new(a.event,0);nbeOriginalH=gchandle_new(calls[0],0);
 BOOL ok=NO;
 @try{
  *why=@"NPA-BE02 unable to allocate owned invisible sentinel";
  if(!nbeButtonH||!nbeEventH||!nbeOriginalH||!nbeMakeSentinel()||fault)return NO;
  P action=nbeNewAction();*why=@"NPA-BE03 exact original listener changed before attach";
  if(!action||!npaManualButtonScope(a,YES)||nbeCalls(a.event,calls,2)!=1||calls[0]!=npaManualOriginal||!npaOriginalDelegate(calls[0],a)||fault)return NO;
  // Exactly same append-only native UnityAction as BE10. Never invoke it.
  *why=@"NPA-BE04 append/readback failed";invoke(a.event,"AddListener",1,(P[]){action});
  if(fault||!npaManualButtonScope(a,YES)||nbeCalls(a.event,calls,2)!=2||calls[0]!=npaManualOriginal||!npaOriginalDelegate(calls[0],a)||!nbeOwn(calls[1])||fault)return NO;
  nbeArmed=YES;ok=YES;*why=@"NPA-BE00 ARMED; manually press original button only if desired";return YES;
 }@finally{if(!ok){fault=0;BOOL clean=nbeDetach();if(!clean)*why=@"NPA-BE05 setup cleanup unverified";npaManualBefore=(NPAContext){0};npaManualOriginal=0;}}
}
static S npaManualRead(void){
 int saved=fault;fault=0;BOOL observed=NO,clean=NO,closed=NO;int active=-1,scope=-1,eventOK=-1,originalOK=-1,observerOK=-1;
 NPAContext a=npaManualBefore;NPAClosedView closedView={0};S why=nil;NPAResult result=NPA_UNVERIFIED;
 @try{
  if(!nbeArmed||!a.button||managed(nbeButtonH)!=a.button||managed(nbeEventH)!=a.event)return @"NPA-BE11 no exact observation lease";
  P o=managed(nbeSentinelH),calls[2]={0};if(o&&existsUnity(o)&&!fault){BOOL v=boolean(invoke(o,"get_activeSelf",0,0));if(!fault)active=v?1:0;}
  fault=0;BOOL scoped=npaManualButtonScope(a,YES);if(!fault)scope=scoped?1:0;
  if(scoped){P now=invoke(a.button,"get_onClick",0,0);if(!fault)eventOK=now==a.event?1:0;
   if(eventOK==1&&nbeCalls(a.event,calls,2)==2){BOOL v=calls[0]==npaManualOriginal&&npaOriginalDelegate(calls[0],a);if(!fault)originalOK=v?1:0;
    if(!fault){v=nbeOwn(calls[1]);if(!fault)observerOK=v?1:0;}
   }
  }
  observed=active==0&&scope==1&&eventOK==1&&originalOK==1&&observerOK==1&&!fault;
  if(!observed&&active==0){fault=0;closed=npaEventEvidence()&&npaHeldEvent(a)&&npaClosedView(a,&closedView)&&!fault;observed=closed;}
  if(observed){fault=0;result=npaAfter(a,YES,0,&why);}
 }@finally{fault=0;if(closed&&observed)clean=npaClosedDetach(a,closedView);if(!clean){fault=0;BOOL fallback=npaManualCleanup();if(!closed)clean=fallback;}fault=saved;}
 if(!observed||!clean)return fmt(@"NPA-BE12 AMBIGUOUS/NOT OBSERVED; active=%d scope=%d event=%d original=%d owned=%d closed=%d cleanup=%d; no admission or refusal receipt",active,scope,eventOK,originalOK,observerOK,closed?1:0,clean?1:0);
 return fmt(@"%@; closed_old=%d; %@",result==NPA_ADMITTED?@"NPA-BE20 PASS observed native admission":@"NPA-BE13 observed event only; outcome not certified",closed?1:0,why?:@"unknown");
}
static void npaManualResultBox(void){
 S result=npaManualResult?:@"NPA-BE14 no receipt";Box b=box(@"原生入宫验收",result);item(b,@"复制技术结果",^{UIPasteboard.generalPasteboard.string=result;});closeBox(b,@"关闭");
}
static void npaManualStart(int rank){
 int saved=fault;fault=0;
 @try{
  if(npaManualWaiting||!npaManualFreeLease()){npaManualResult=@"NPA-BE15 another observation pending";npaManualResultBox();return;}
  P r=0;int pid=0;if(stateNow(&r)!=3||!r||!candidateInt(r,"tofaceid",&pid)||pid<=0||fault){npaManualResult=@"NPA-BE01 open actual original NPC interaction first";npaManualResultBox();return;}
  fold();S why=nil;if(panel||!npaManualArm(pid,rank,&why)){npaManualResult=why?:@"NPA-BE01 precondition failed";npaManualResultBox();return;}
  npaManualRank=rank;npaManualWaiting=YES;npaManualResult=nil;U epoch=++npaManualEpoch;
  [NSTimer scheduledTimerWithTimeInterval:60 repeats:NO block:^(NSTimer*tm){if(trialUIBlocked())return;
   if(epoch!=npaManualEpoch||!npaManualWaiting)return;npaManualWaiting=NO;npaManualEpoch++;
   int old=fault;fault=0;BOOL clean=npaManualCleanup();npaManualBefore=(NPAContext){0};npaManualOriginal=0;fault=old;
   npaManualResult=fmt(@"NPA-BE16 TIMEOUT; no event claimed; cleanup=%d",clean?1:0);
  }];
 }@catch(id error){fault=0;BOOL clean=npaManualCleanup();npaManualResult=fmt(@"NPA-BE17 exception; no replay; cleanup=%d",clean?1:0);npaManualResultBox();}
 @finally{fault=saved;}
}
static void npaManualDiagnostic(int rank){
 if(npaManualBusy||(rank!=6&&rank!=19))return;npaManualBusy=YES;int saved=fault;fault=0;
 @try{
  if(npaManualWaiting){
   if(npaManualRank!=rank){note(@"另一项入宫观察尚未结束，请返回对应验收项。",^{diagnose();});return;}
   npaManualWaiting=NO;npaManualEpoch++;fold();npaManualResult=npaManualRead();npaManualBefore=(NPAContext){0};npaManualOriginal=0;npaManualResultBox();return;
  }
  if(npaManualResult&&npaManualRank==rank){npaManualResultBox();return;}
  Box b=box(@"原生入宫 · 可选实机验收",@"只准备监听，不代替你操作。你随后手动点原生纳入宫按钮，可能真的改变该人物身份；不愿改变存档请取消。验收只识别原版成功证据，不强制纳入，不自动重试。原版按钮重建可能导致无法确认。 ");
  item(b,@"仅准备监听",^{npaManualRank=rank;npaManualStart(rank);});closeBox(b,@"取消");
 }@finally{npaManualBusy=NO;fault=saved;}
}
static __attribute__((used)) void npaManualRank6(void){npaManualDiagnostic(6);}
static __attribute__((used)) void npaManualRank19(void){npaManualDiagnostic(19);}