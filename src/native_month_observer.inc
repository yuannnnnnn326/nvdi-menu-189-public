/* Explicit user-armed, ephemeral same-session receipt.
 * Requires original confirmation, both native annual confirmations (December),
 * original saveover callback, AND stable unfiltered report. Does not invoke
 * any game action. Does not modify native save or original listeners.
 * Existing BE10 owned native sentinel is the sole observation mechanism.
 */
#include "native_month_observer_contract.h"
#include "native_month_panel_pause_contract.h"
typedef struct {P root,ruler,canvas,report,reportList;U run,nonce;int king,reportN,reportV,reportSeen;NMPlan plan;} NMRContext;
static NMRContext nmOwner;
static U nmEpoch,nmCounter;
static BOOL nmRunning,nmOwnSentinel,nmBusy;
static S nmStatus,nmBranch;
static NSArray*nmReceipt;
static unsigned nmRootH,nmRulerH;
static double nmDeadline;
static S nmGate;
/* Only the PM-owned reader may reserve the exact one menu panel. The UIKit
 * card is NOT fullscreen/modal: never trust a native event during a pause. */
static NMPPStamp nmPMPause;
/* Retain only our existing removed card until resume/reset; no new view
 * and no weak-reference ABI/import dependency. */
static UIView*nmPMPanel;
static unsigned nmPMButtonH,nmPMEventH,nmPMOriginalH,nmPMSentinelH,nmPMTargetH;
static P nmPMReport,nmPMReportList;
static int nmPMReportN,nmPMReportV;
static void nmPMReset(void){nmPMPause=(NMPPStamp){0};nmPMPanel=nil;nmPMButtonH=nmPMEventH=nmPMOriginalH=nmPMSentinelH=nmPMTargetH=0;nmPMReport=nmPMReportList=0;nmPMReportN=nmPMReportV=0;}

static BOOL nmNo(S code){nmGate=code;return NO;}
static BOOL nmObservationActive(void){return nmRunning||nmOwnSentinel||nmReceipt!=nil;}
static P nmOptionalField(P target,const char *name){P f=target?class_get_field_from_name(object_get_class(target),name):0,p=0;if(!f){fault=1;return 0;}field_get_value(target,f,&p);return p;}
static BOOL nmFlagClear(P r){return saveTraceFlag(r,"onsave")==0&&saveTraceFlag(r,"onConfigSave")==0&&saveTraceFlag(r,"onskip")==0&&!bdMailDB()&&!fault;}
static BOOL nmScope(void){
 if(!ready||!thread_current())return nmNo(@"NMS01 runtime/thread");P r=field("root0");if(!r||fault)return nmNo(@"NMS02 root missing/fault");
 if(r!=nmOwner.root||managed(nmRootH)!=r)return nmNo(@"NMS03 root handle changed");if(campaign!=nmOwner.run)return nmNo(@"NMS04 campaign changed");
 if(king()!=nmOwner.king||fault)return nmNo(@"NMS05 ruler ID mismatch");if(person(nmOwner.king)!=nmOwner.ruler||managed(nmRulerH)!=nmOwner.ruler||fault)return nmNo(@"NMS06 ruler object mismatch");
 if(slotLabLocked())return nmNo(@"NMS07 slot locked");if(nrrCount||nrrDiagArmed)return nmNo(@"NMS08 report diagnostic occupied");if(artPick||studio||panel)return nmNo(@"NMS09 overlay still active");if(UIApplication.sharedApplication.applicationState)return nmNo(@"NMS10 app not active");
 if(!(nmBranch==privateGeneration||[nmBranch isEqual:privateGeneration])||fault)return nmNo(@"NMS11 private branch changed");if(!nraBaseIdentity())return nmNo(@"NMS12 original method identity");
 if(nmOptionalField(r,"this1")!=nmOwner.canvas||fault)return nmNo(@"NMS13 root.this1 changed");if(saveTraceFlag(r,"onskip")!=0||fault)return nmNo(@"NMS14 onskip active/unreadable");if(saveTraceFlag(r,"onConfigSave")!=0||fault)return nmNo(@"NMS15 configsave active/unreadable");if(bdMailDB()||fault)return nmNo(@"NMS16 native DB busy");
 const char*no[]={"Canvas1/config","Canvas1/startgame","Canvas1/chooseking","Canvas1/memorylist","Canvas1/blackevent","Canvas1/punish","Canvas1/movelist","Canvas/applydetail",0};
 for(int i=0;no[i];i++)if(find(no[i])||fault)return nmNo(fmt(@"NMS17 blocked native page index=%d",i));if(!nmDate(nmOwner.plan,val(r,"get_year"),val(r,"get_month"))||fault)return nmNo(@"NMS18 month scope mismatch");return YES;
}
static P nmPage(int stage){P tr=v4nTr(nmOwner.canvas);if(!tr||fault){nmGate=@"NMP01 root.this1 transform unreadable";return 0;}const char*path=stage==NM_YES?"yesorno":stage==NM_SAVE?"helps1":"enterwithrect";P p=childObj(tr,path);if(!p||fault){nmGate=@"NMP02 exact original page absent";return 0;}if(!bdMailActive(p)){nmGate=@"NMP03 original page inactive/unreadable";return 0;}return p;}
static P nmButton(int stage,P page){if(!page){nmGate=@"NMB01 original page missing";return 0;}P obj=page;if(stage!=NM_SAVE){P tr=v4nTr(page);if(!tr||fault){nmGate=@"NMB02 page transform unavailable";return 0;}obj=childObj(tr,stage==NM_YES?"Image/yesbt":"Image/enterbt");}if(!obj||fault){nmGate=@"NMB03 exact native button object absent";return 0;}if(!bdMailActive(obj)){nmGate=@"NMB04 native button inactive";return 0;}P b=component(obj,"Button");if(!b||fault){nmGate=@"NMB05 native Button component absent";return 0;}if(!boolean(invoke(b,"IsInteractable",0,0))||fault){nmGate=@"NMB06 native Button not interactable";return 0;}return b;}
static BOOL nmNativeEvent(int stage,P page,P btn,P inv){
 static const unsigned char cb[]={NV189_VERIFY_037};
 static const unsigned char save[]={NV189_VERIFY_038};
 P d=nbeDelegate(inv);if(!d||fault)return nmNo(@"NME01 exact single UnityAction delegate");P t=swDelegateGet(d,"m_target");if(!t||fault)return nmNo(@"NME02 delegate target missing");if(invoke(d,"get_Target",0,0)!=t||fault)return nmNo(@"NME03 delegate target readback");
 const char*cn=stage==NM_YES?"<>c__DisplayClass539_0":stage==NM_SAVE?"<>c__DisplayClass565_0":"<>c__DisplayClass534_0";
 const char*mn=stage==NM_YES?"<showask>b__0":stage==NM_SAVE?"<savegame>b__0":"<showenterwithrect>b__0";
 U rva=stage==NM_YES?0xd4bcc0:stage==NM_SAVE?0xd4c838:0xd4b8a4;
 P cls=object_get_class(t),m=nbeMethod(cls,mn,rva,stage==NM_SAVE?save:cb,16);unsigned char*b=nraBase();P mp=swDelegateGet(d,"method_ptr");
 if(!cls||strcmp(class_get_name(cls),cn))return nmNo(@"NME04 original closure class mismatch");if(!m||!b||fault)return nmNo(@"NME05 native method address/prefix mismatch");if(!candidateClosure(t,nmOwner.root,cn)||fault)return nmNo(@"NME06 closure root mismatch");if(swDelegateGet(d,"method")!=m||fault)return nmNo(@"NME07 delegate MethodInfo mismatch");if(mp!=(P)(b+rva)||fault)return nmNo(@"NME08 delegate method_ptr mismatch");if(swDelegateGet(d,"invoke_impl")!=mp||fault)return nmNo(@"NME09 delegate invoke_impl mismatch");
 P tr=v4nTr(page);if(!tr||fault)return nmNo(@"NME10 actual page transform unreadable");
 if(stage==NM_YES){
  if(nmOptionalField(t,"t1")!=tr||fault)return nmNo(@"NME11 closure t1 mismatch");if(nmOptionalField(t,"yeselm")||fault)return nmNo(@"NME12 yeselm not null/unreadable");if(nmOptionalField(t,"noelm")||fault)return nmNo(@"NME13 noelm not null/unreadable");if(![asText(nmOptionalField(t,"yesfunc"))isEqual:@"shownext"]||fault)return nmNo(@"NME14 yesfunc not shownext");if(![asText(nmOptionalField(t,"nofunc"))isEqual:@""]||fault)return nmNo(@"NME15 nofunc not empty");if(saveTraceFlag(nmOwner.root,"cannext")!=1||fault)return nmNo(@"NME16 cannext not true");
 }else if(stage==NM_SAVE){
  if(nmOptionalField(t,"t99")!=tr||nmOptionalField(t,"a1")!=btn||![asText(nmOptionalField(t,"func2"))isEqual:@"showalllog0"]||!nmFlagClear(nmOwner.root))return NO;
 }else if(nmOptionalField(t,"t0")!=tr||![asText(nmOptionalField(t,"func"))isEqual:stage==NM_YEAR1?@"showyearmoney1":@"showyearmoney2"])return NO;
 return !fault;
}
static BOOL nmClean(void){if(!nmOwnSentinel)return YES;BOOL ok=nbeDetach();nmOwnSentinel=nbeSentinelH||nbeEventH||nbeButtonH||nbeOriginalH||nbeTargetH;return ok&&!nmOwnSentinel;}
static void nmRelease(void){nmPMReset();if(nmRootH)gchandle_free(nmRootH);if(nmRulerH)gchandle_free(nmRulerH);nmRootH=nmRulerH=0;nmOwner=(NMRContext){0};nmBranch=nil;}
static void nmStop(S why){DT("month.stop",@"phase=%d reason=%@ seen=%d gate=%@",nmOwner.plan.phase,why,nmOwner.reportSeen,nmGate);S gate=nmGate;int phase=nmOwner.plan.phase,seen=nmOwner.reportSeen,wasRunning=nmRunning?1:0,hadReceipt=nmReceipt?1:0;BOOL clean=YES;@try{clean=nmClean();}@catch(id ex){clean=NO;nmOwnSentinel=nbeSentinelH||nbeEventH||nbeButtonH||nbeOriginalH||nbeTargetH;}nmRunning=NO;nmEpoch++;nmReceipt=nil;nmStatus=fmt(@"%@; gate=%@ phase=%d report_seen=%d running=%d had_receipt=%d cleanup=%d; no month receipt",why?:@"NM99 stopped",gate?:@"none",phase,seen,wasRunning,hadReceipt,clean?1:0);nmRelease();}
/* Failure-only inspection, same fields as nbeCalls; no listener mutation. */
static S nmDescribeCalls(P e){int old=fault;fault=0;S why=@"NMA02 unknown listener readback";@try{
 P base=startTraceCore("UnityEngine.Events","UnityEventBase"),list=startTraceCore("UnityEngine.Events","InvokableCallList"),group=startTraceCore("UnityEngine.Events","PersistentCallGroup");if(!e||!base||!list||!group||fault)return @"NMA02A event/Unity event class unreadable";
 P calls=startTraceField(base,e,"m_Calls"),pg=startTraceField(base,e,"m_PersistentCalls");if(!calls||!pg||fault)return @"NMA02B event call/persistent groups absent";
 P serial=startTraceField(group,pg,"m_Calls"),rebuilt=startTraceField(list,calls,"m_PersistentCalls"),runtime=startTraceField(list,calls,"m_RuntimeCalls");if(!serial||!rebuilt||!runtime||fault)return @"NMA02C serialized/rebuilt/runtime list absent";
 int ns=val(serial,"get_Count"),nb=val(rebuilt,"get_Count"),nr=val(runtime,"get_Count");if(fault)return @"NMA02D listener counts unreadable";
 if(ns!=0||nb!=0||nr<0||nr>2)return fmt(@"NMA02E serialized=%d rebuilt=%d runtime=%d (expected 0/0/1)",ns,nb,nr);
 for(int i=0;i<nr;i++){P item0=invoke(runtime,"get_Item",1,(P[]){&i});if(!item0||fault)return fmt(@"NMA02F runtime call index=%d unreadable",i);}
 return why;
 }@finally{fault=old;}}
static S nmDescribeState(int state,P r,int observedFault){int old=fault;fault=0;@try{
 int ons=-1,conf=-1,skip=-1,tut=-1;if(r){ons=saveTraceFlag(r,"onsave");conf=saveTraceFlag(r,"onConfigSave");skip=saveTraceFlag(r,"onskip");if(!fault&&ons==0&&conf==0&&skip==0)tut=tutor();}
 return fmt(@"NMI01 state=%d ready=%d thread=%d game=%d root=%d locked=%d save=%d config=%d skip=%d tutor=%d fault=%d",state,ready?1:0,thread_current()?1:0,inGame()?1:0,r!=0,slotLabLocked()?1:0,ons,conf,skip,tut,observedFault);
 }@finally{fault=old;}}
/* Return 1 armed, 0 wait (native phase not yet shown), -1 invalid. */
static int nmAttach(void){
 int stage=nmOwner.plan.phase;P page=nmPage(stage);if(fault)return -1;if(!page)return 0;
 P btn=nmButton(stage,page);if(fault)return -1;if(!btn)return 0;
 P ev=invoke(btn,"get_onClick",0,0),calls[2]={0};int count=nbeCalls(ev,calls,2);
 if(!ev||fault){nmGate=@"NMA01 onClick missing/fault";return -1;}if(count<0){nmGate=nmDescribeCalls(ev);return -1;}if(count==0&&stage==NM_SAVE)return 0;
 if(count!=1){nmGate=fmt(@"NMA03 original runtime listener count=%d",count);return -1;}if(!nmNativeEvent(stage,page,btn,calls[0])||fault)return -1;
 P original=calls[0];if(nbeArmed||nbeSentinelH||nbeEventH||nbeButtonH||nbeOriginalH||nbeTargetH){nmGate=@"NMA04 observer occupied";return -1;}if(!swClasses()){nmGate=@"NMA05 Unity event class lookup";return -1;}
 nmOwnSentinel=YES;nbeButtonH=gchandle_new(btn,0);nbeEventH=gchandle_new(ev,0);nbeOriginalH=gchandle_new(original,0);
 if(!nbeButtonH||!nbeEventH||!nbeOriginalH){nmGate=@"NMA06 managed handle allocation";return -1;}if(!nbeMakeSentinel()||fault){nmGate=fmt(@"NMA07 owned sentinel stage object=%d target=%d method=%d",nbeSentinelH!=0,nbeTargetH!=0,nbeMethodInfo!=0);return -1;}
 P act=nbeNewAction();if(!act||fault){nmGate=@"NMA08 native sentinel UnityAction construction";return -1;}if(!nmScope())return -1;if(nmPage(stage)!=page||nmButton(stage,page)!=btn){nmGate=fmt(@"NMA09 page/button changed: %@",nmGate?:@"mismatch");return -1;}if(invoke(btn,"get_onClick",0,0)!=ev||fault){nmGate=@"NMA10 onClick changed";return -1;}if(nbeCalls(ev,calls,2)!=1||calls[0]!=original||fault){nmGate=@"NMA11 original listener changed";return -1;}if(!nmNativeEvent(stage,page,btn,original)||fault)return -1;
 invoke(ev,"AddListener",1,(P[]){act});if(fault){nmGate=@"NMA12 AddListener fault";return -1;}if(nbeCalls(ev,calls,2)!=2||calls[0]!=original||fault){nmGate=@"NMA13 appended count/original readback";return -1;}if(!nmNativeEvent(stage,page,btn,original)||fault)return -1;if(!nbeOwn(calls[1])||fault){nmGate=@"NMA14 owned listener readback";return -1;}
 nbeArmed=YES;nmStatus=fmt(@"NM02 phase=%d original event armed; player action only",stage);return 1;
}
static BOOL nmReport(void){
 P r=nmOwner.root;if(!nmFlagClear(r))return nmNo(@"NMR01 native busy flags");if(inGame())return nmNo(@"NMR02 native report not yet shown");if(!nrrUnfiltered()||!nrrEvidence()||fault)return nmNo(@"NMR03 unfiltered/report evidence unavailable");
 FullReportState s={0};if(!fullSnapshot(&s)||s.root!=r||s.run!=nmOwner.run||fault)return nmNo(@"NMR04 full report snapshot identity");
 P tr=v4nTr(r),page=tr?childObj(tr,"alllog"):0,content=tr?childObj(tr,"alllog/rect/content"):0;
 if(!page||!content||page!=visibleReport()||!bdMailActive(page)||!bdMailActive(content)||rootInt(r,"alllogpagenum")!=0||fault)return nmNo(@"NMR05 report page/content or page index");
 P ct=v4nTr(content);int expected=s.count<10?s.count:10;
 if(!ct||val(ct,"get_childCount")!=expected||fault)return nmNo(@"NMR06 original report rows mismatch");
 for(int i=0;i<expected;i++){P child=invoke(ct,"GetChild",1,(P[]){&i}),obj=child?invoke(child,"get_gameObject",0,0):0;if(!obj||!existsUnity(obj)||!bdMailActive(obj)||fault)return nmNo(@"NMR07 original report row inactive");}
 if(nmOwner.reportSeen){BOOL same=page==nmOwner.report&&s.list==nmOwner.reportList&&s.count==nmOwner.reportN&&s.version==nmOwner.reportV&&!fault;return same?YES:nmNo(@"NMR08 stable report second read changed");}
 nmOwner.report=page;nmOwner.reportList=s.list;nmOwner.reportN=s.count;nmOwner.reportV=s.version;nmOwner.reportSeen=1;return nmNo(@"NMR09 first exact report read; waiting for second");
}
/* Exact pre/post pause proof for an armed, as-yet-undispatched native
 * callback. We refuse inactive sentinel: a click behind the nonmodal panel
 * cannot be attributed to the observed original phase. No invocation. */
static BOOL nmPMActiveSentinel(void){
 if(!nmOwnSentinel||!nbeArmed||!nbeButtonH||!nbeEventH||!nbeOriginalH||!nbeSentinelH||!nbeTargetH)return nmNo(@"NMPA02 no exact armed sentinel");
 int stage=nmOwner.plan.phase;if(stage<NM_YES||stage>=NM_REPORT||fault)return nmNo(@"NMPA03 phase not awaiting an exact event");
 P o=managed(nbeSentinelH),page=nmPage(stage),btn=nmButton(stage,page),ev=managed(nbeEventH),calls[2]={0};
 if(!o||!existsUnity(o)||!boolean(invoke(o,"get_activeSelf",0,0))||fault)return nmNo(@"NMPA04 sentinel not active/unreadable; do not accept while panel open");
 if(!page||!btn||btn!=managed(nbeButtonH)||invoke(btn,"get_onClick",0,0)!=ev||nbeCalls(ev,calls,2)!=2||calls[0]!=managed(nbeOriginalH)||!nmNativeEvent(stage,page,btn,calls[0])||!nbeOwn(calls[1])||fault)return nmNo(@"NMPA05 original event/listener no longer exactly armed");
 return YES;
}
static BOOL nmPMHoldPanel(void){
 // Pure local checks only: never observe a Unity event while our card is up.
 return panel&&nmPMPanel==panel&&nmppHold(nmPMPause,pmMonthOwnerMatches(),1,generation,nmEpoch,nmOwner.nonce,[NSDate.date timeIntervalSinceReferenceDate]<=nmDeadline)&&
  ready&&thread_current()&&!studio&&!artPick&&!slotLabLocked()&&!nrrCount&&!nrrDiagArmed&&!UIApplication.sharedApplication.applicationState;
}
static BOOL nmPMResume(void){
 if(!nmPMPause.mode)return YES;
 NMPPStamp p=nmPMPause;
 if(panel||!pmMonthOwnerMatches()||!nmScope()){nmPMReset();return nmNo(@"NMPA06 pause resume original scope lost");}
 int y=val(nmOwner.root,"get_year"),m=val(nmOwner.root,"get_month");if(fault){nmPMReset();return nmNo(@"NMPA07 resume date unreadable");}
 if(!nmppResume(p,pmMonthOwnerMatches(),!panel,generation,nmEpoch,nmOwner.nonce,nmOwner.plan.phase,y,m,[NSDate.date timeIntervalSinceReferenceDate]<=nmDeadline,p.mode==NMPP_SENTINEL,p.mode==NMPP_REPORT)){nmPMReset();return nmNo(@"NMPA08A paused identity/phase/date/menu generation/deadline changed");}
 BOOL sentinel=NO,report=NO;
 if(p.mode==NMPP_SENTINEL){
  sentinel=nmPMButtonH==nbeButtonH&&nmPMEventH==nbeEventH&&nmPMOriginalH==nbeOriginalH&&nmPMSentinelH==nbeSentinelH&&nmPMTargetH==nbeTargetH&&nmPMActiveSentinel();
 }else if(p.mode==NMPP_REPORT){
  report=nmOwner.reportSeen&&nmOwner.report==nmPMReport&&nmOwner.reportList==nmPMReportList&&nmOwner.reportN==nmPMReportN&&nmOwner.reportV==nmPMReportV&&nmReport();
 }
 BOOL ok=nmppResume(p,pmMonthOwnerMatches(),!panel,generation,nmEpoch,nmOwner.nonce,nmOwner.plan.phase,y,m,[NSDate.date timeIntervalSinceReferenceDate]<=nmDeadline,sentinel,report)&&!fault;
 nmPMReset();
 if(!ok)return nmNo(@"NMPA08 paused phase/date/menu generation/event/report changed; no receipt");
 if(report){nmOwner.reportSeen=0;nmOwner.report=nmOwner.reportList=0;nmOwner.reportN=nmOwner.reportV=0;}
 // Require two fresh actual native report reads after resume, as normal.
 nmGate=@"NMPA09 exact pause resumed; normal guard rechecks";return YES;
}
static void nmPoll(void){
 if(!nmRunning||nmBusy)return;nmBusy=YES;int saved=fault;fault=0;
 @try{
  if([NSDate.date timeIntervalSinceReferenceDate]>nmDeadline){nmGate=@"NMT01 deadline expired";nmStop(@"NM03 timeout");return;}
  if(nmPMPause.mode){if(nmPMHoldPanel())return;if(!nmPMResume()){nmStop(@"NM03 owned menu pause could not safely resume");return;}}
  if(!nmScope()){nmStop(@"NM03 session/scope changed");return;}
  int stage=nmOwner.plan.phase;int y=val(nmOwner.root,"get_year"),m=val(nmOwner.root,"get_month");if(fault){nmStop(@"NM04 date unreadable");return;}
  if(stage==NM_REPORT){
   if(!nmReport()){if(fault||(nmOwner.reportSeen&&visibleReport()!=nmOwner.report))nmStop(@"NM05 report changed before confirmation");return;}
   if(!nmAdvance(&nmOwner.plan,1,y,m)){nmStop(@"NM05 report date mismatch");return;}
   DT("month.settled",@"year=%d month=%d",y,m);nmReceipt=@[@"native_month_settled_observed",@(nmOwner.nonce),@(nmOwner.run),@(nmOwner.king),@(nmOwner.plan.oldYear),@(nmOwner.plan.oldMonth),@(y),@(m)];nmRunning=NO;nmEpoch++;nmStatus=@"NM00 exact confirm + annual if applicable + native saveover + stable report; awaiting stable normal game; no disk commit claim";nmDeadline=[NSDate.date timeIntervalSinceReferenceDate]+180.0;return;
  }
  if(nmOwnSentinel){
   P o=managed(nbeSentinelH);if(!o||!existsUnity(o)||fault){nmStop(@"NM06 owned sentinel unavailable");return;}
   BOOL active=boolean(invoke(o,"get_activeSelf",0,0));if(fault){nmStop(@"NM06 sentinel unreadable");return;}
   if(active){P page=nmPage(stage),btn=nmButton(stage,page),ev=managed(nbeEventH),calls[2]={0};
    if(!page){nmStop(@"NM07 original page disappeared without dispatch");return;}
    if(btn!=managed(nbeButtonH)){nmGate=@"NMC07B observed button handle changed";nmStop(@"NM07 original button disappeared without dispatch");return;}
    if(invoke(btn,"get_onClick",0,0)!=ev){nmGate=@"NMC07C observed event changed";nmStop(@"NM07 original event disappeared without dispatch");return;}
    if(nbeCalls(ev,calls,2)!=2||calls[0]!=managed(nbeOriginalH)){nmGate=@"NMC07D listener count/original changed";nmStop(@"NM07 original event listeners disappeared without dispatch");return;}
    if(!nmNativeEvent(stage,page,btn,calls[0])){nmStop(@"NM07 original native closure changed without dispatch");return;}
    if(!nbeOwn(calls[1])||fault){nmGate=@"NMC07E own observer delegate changed/fault";nmStop(@"NM07 observer no longer exact");}
    return;}
   if(!nmClean()){nmGate=@"NMC08A exact listener cleanup unverified";nmStop(@"NM08 observed callback cleanup failed");return;}if(!nmScope()){nmStop(@"NM08 observed callback scope changed");return;}if(!nmAdvance(&nmOwner.plan,1,y,m)){nmGate=@"NMC08B exact observed phase/date mismatch";nmStop(@"NM08 observed callback not followed by exact next month");return;}
   stage=nmOwner.plan.phase;
  }
  if(stage==NM_REPORT)return;
  // Once the next-month transition was observed, returning to a regular main
  // scene without the expected native completion is not a successful receipt.
  if(visibleReport()){nmStop(@"NM09 report arrived without observed saveover callback");return;}
  int ar=nmAttach();if(ar<0)nmStop(fmt(@"NM10 exact expected native callback unavailable: %@",nmGate?:@"NMA99"));
 }@catch(id ex){nmStop(@"NM11 observer exception");}@finally{fault=saved;nmBusy=NO;}
}
static void nmSchedule(U epoch){[NSTimer scheduledTimerWithTimeInterval:0.12 repeats:NO block:^(NSTimer*t){if(epoch!=nmEpoch||!nmRunning)return;if(trialUIBlocked()){nmSchedule(epoch);return;}nmPoll();if(epoch==nmEpoch&&nmRunning)nmSchedule(epoch);}];}
static __attribute__((used)) BOOL nmBegin(void){
 if(nrrCount||nrrDiagArmed||nmRunning||nmReceipt||nmBusy||nbeArmed||nbeSentinelH||nbeEventH||nbeButtonH||nbeOriginalH||nbeTargetH){nmStatus=@"NMI00 another observation/receipt active; no month receipt";return NO;}nmGate=@"NMI01 not entered";
 int saved=fault;fault=0;BOOL ok=NO;
 @try{
  P r=0;int state=stateNow(&r);if(state!=3||!r||fault){nmGate=nmDescribeState(state,r,fault);return NO;}if(!campaign){nmGate=@"NMI02 no campaign";return NO;}if(!nmFlagClear(r)){nmGate=fmt(@"NMI03 save=%d config=%d skip=%d db=%d fault=%d",saveTraceFlag(r,"onsave"),saveTraceFlag(r,"onConfigSave"),saveTraceFlag(r,"onskip"),bdMailDB()?1:0,fault);return NO;}if(panel||fault){nmGate=@"NMI04 menu not closed/fault";return NO;}
  int k=king(),y=val(r,"get_year"),m=val(r,"get_month");P ruler=person(k),canvas=nmOptionalField(r,"this1");NMPlan plan={0};
  if(!ruler||fault){nmGate=@"NMI05 original ruler missing";return NO;}if(!canvas||fault){nmGate=@"NMI06 root.this1 absent";return NO;}if(!nmInit(&plan,y,m)||nmCounter==(U)-1||fault){nmGate=@"NMI07 invalid date/nonce";return NO;}
  nmOwner=(NMRContext){.root=r,.ruler=ruler,.canvas=canvas,.run=campaign,.nonce=++nmCounter,.king=k,.plan=plan};nmBranch=[privateGeneration copy];nmRootH=gchandle_new(r,0);nmRulerH=gchandle_new(ruler,0);
  if(!nmRootH||!nmRulerH){nmGate=@"NMI08 root/ruler handle allocation failed";return NO;}if(!nmScope()||nmAttach()!=1)return NO;
  nmRunning=YES;ok=YES;nmDeadline=[NSDate.date timeIntervalSinceReferenceDate]+180.0;U epoch=++nmEpoch;
  nmSchedule(epoch);return YES;
 }@finally{if(!ok)nmStop(fmt(@"NM01 initial gate: %@",nmGate?:@"NMI99 unknown"));fault=saved;}
}
static __attribute__((used)) void nmCancel(void){if(nmRunning||nmOwnSentinel||nmReceipt)nmStop(@"NM12 user canceled observation");}
static __attribute__((used)) NSArray*nmTakeReceipt(void){if(!nmReceipt)return nil;int saved=fault;fault=0;NSArray*out=nil;@try{if([NSDate.date timeIntervalSinceReferenceDate]>nmDeadline){nmGate=@"NMT01 final receipt deadline expired";nmStop(@"NM13 final receipt stale");return nil;}if(!nmScope()){nmStop(@"NM13 final receipt scope stale");return nil;}P r=0;if(stateNow(&r)!=3||r!=nmOwner.root||fault||visibleReport())return nil;out=nmReceipt;nmReceipt=nil;nmRelease();return out;}@finally{fault=saved;}}

/* Manual capability acceptance only. This button does not advance the game. */
static void nmManualDiagnostic(void){
 if(nmRunning){fold();return;}
 if(!nmStatus){fold();if(nmBegin())return;}
 if(nmReceipt){fold();NSArray*receipt=nmTakeReceipt();if(receipt)nmStatus=fmt(@"NM00 PASS native month receipt exactly once; %@/%@ -> %@/%@; no disk commit claim",receipt[4],receipt[5],receipt[6],receipt[7]);}
 S status=nmStatus?:@"NM01 no receipt";Box b=box(@"原版月切换验收",status);
 item(b,@"复制检测结果",^{UIPasteboard.generalPasteboard.string=status;});
 if(nmReceipt)item(b,@"先关闭原版密报，回到正常游戏后再次进入",^{fold();});
 else item(b,@"重新布置（先打开原版下月确认框）",^{nmCancel();nmStatus=nil;fold();if(!nmBegin())nmManualDiagnostic();});
 if(nmOwnSentinel)item(b,@"重试移除自有观察器",^{nmCancel();nmManualDiagnostic();});
 closeBox(b,@"关闭");
}
