/* Optional scheduler-facing interface for an already owned local scene.
 * No code in the existing 3T VS20 manual acceptance calls these functions.
 * Caller key must be package-qualified and exactly match the active scene key.
 * One scheduler owner per scene lease; no public JSON/native pointer access.
 * No new timer or hook. The caller explicitly arms a bounded scene lease
 * and polls it; probability, story progression, and all gameplay remain
 * outside this adapter.
 *
 * Receipt means one observed native UnityAction on the owned local WALK
 * button (sentinel transitioned active->inactive), NOT native 漫步/nowpos.
 * A boolean sentinel coalesces taps made before it can be consumed/rearmed;
 * never fabricate a count. Return, timeout, lost scope, or wrong owner
 * can never mint a receipt. */
typedef enum {
 VS_WALK_REJECT=-1, VS_WALK_NONE=0, VS_WALK_TAKEN=1,
 VS_WALK_RETURNED=2, VS_WALK_SCOPE_LOST=3, VS_WALK_INACTIVE=4,
 VS_WALK_DEFERRED=5
} VSWalkResult;
typedef struct {
 U leaseEpoch,ordinal; /* process-local; never persist or treat as native ID */
} VSWalkReceipt;
static U vsWalkEpoch,vsWalkOrdinal;
static S vsWalkKey;
static BOOL vsWalkEnabled,vsWalkBusy;
static S vsWalkReason;
static BOOL vsWalkExactOwner(S key,U epoch){
 return key&&epoch&&vsWalkEnabled&&epoch==vsWalkEpoch&&vsWalkKey&&[key isEqual:vsWalkKey];
}
static BOOL vsWalkLiveLease(S key,U epoch){
 return key&&vsKey&&[key isEqual:vsKey]&&epoch&&epoch==vsLeaseSerial&&vsLeaseMode==2&&
  vsRootH&&vsSentinelH&&vsWalkH&&vsReturnH&&vsTitleH;
}
static BOOL vsWalkNotExpired(void){
 return vsLeaseBudget>0&&[NSDate.date timeIntervalSinceReferenceDate]<vsLeaseDeadline;
}
static VSWalkResult vsWalkAbort(S key,U epoch,S why){
 // Called only after key+epoch match the current owned scene lease.
 // The existing safe cleanup deactivates the owned blocker and removes
 // its own controls/sentinel; it never changes the original native scene.
 vsWalkEnabled=NO;vsWalkReason=why;
 if(vsWalkLiveLease(key,epoch))vsFailLease(why);
 return VS_WALK_SCOPE_LOST;
}
/* Explicitly arm one exact scene key. Idempotent for the same lease, even
 * after the scheduler temporarily stopped polling it. The ordinal is not
 * reset when rearming observation for the same live scene. */
static __attribute__((used)) BOOL vsOpenWalkReceiptSession(S key,U*epochOut){
 if(!epochOut)return NO;*epochOut=0;
 if(vsWalkBusy||!key||!vsWalkLiveLease(key,vsLeaseSerial)||!vsWalkNotExpired()||
   panel||UIApplication.sharedApplication.applicationState||!ready||!thread_current()){
  vsWalkReason=@"VSW01 no active exact scene lease or unavailable UI";return NO;
 }
 int saved=fault;fault=0;vsWalkBusy=YES;BOOL ok=NO;
 @try{
  U epoch=vsLeaseSerial;BOOL pending=NO,returned=NO;
  vsWalkReason=@"VSW02 exact scene/action preflight";
  if(!vsReadReceipt(key,&pending,&returned)||fault){
   // Exact activation was requested; only its own still-current scene may
   // be closed on failed ownership/raycast preflight.
   if(vsWalkLiveLease(key,epoch))vsWalkAbort(key,epoch,@"VSW02 scene receipt preflight failed");
   return NO;
  }
  if(returned||!vsWalkLiveLease(key,epoch)||!vsWalkNotExpired())return NO;
  if(vsWalkEpoch==epoch){
   if(!vsWalkKey||![key isEqual:vsWalkKey])return NO;
  }else{
   vsWalkEpoch=epoch;vsWalkOrdinal=0;vsWalkKey=[key copy];
  }
  vsWalkEnabled=YES;*epochOut=epoch;vsWalkReason=pending?@"VSW00 armed; one pending owned walk":@"VSW00 armed; no pending walk";
  ok=YES;return YES;
 }@finally{
  vsWalkBusy=NO;fault=saved;if(!ok)*epochOut=0;
 }
}
/* Pause watching without touching the local scene or forgetting numbers.
 * Reopening same epoch cannot repeat an already returned ordinal. */
static __attribute__((used)) BOOL vsPauseWalkReceiptSession(S key,U epoch){
 if(vsWalkBusy||!vsWalkExactOwner(key,epoch))return NO;
 vsWalkEnabled=NO;vsWalkReason=@"VSW03 paused by exact lease owner";return YES;
}
/* A single scheduler poll. No-pending is cheap and has no writes.
 * A pending native button dispatch is consumed only while the scene is
 * still valid; rearm of OWN invisible sentinel is synchronous. A receipt
 * is assigned only after rearm plus full original/owned/action readback.
 * A failed rearm is fail-closed, no retry/replay. */
static __attribute__((used)) VSWalkResult vsTakeWalkReceipt(S key,U epoch,VSWalkReceipt*out){
 if(!out)return VS_WALK_REJECT;*out=(VSWalkReceipt){0};
 if(!vsWalkExactOwner(key,epoch)){vsWalkReason=@"VSW04 wrong receipt owner/key/epoch";return VS_WALK_REJECT;}
 if(vsWalkBusy){vsWalkReason=@"VSW05 observer busy";return VS_WALK_DEFERRED;}
 if(!vsWalkLiveLease(key,epoch)){
  vsWalkEnabled=NO;vsWalkReason=@"VSW06 old/closed lease; no receipt";return VS_WALK_INACTIVE;
 }
 if(panel||UIApplication.sharedApplication.applicationState||!ready||!thread_current()){
  vsWalkReason=@"VSW05 observer deferred while menu/app/runtime unavailable";return VS_WALK_DEFERRED;
 }
 int saved=fault;fault=0;vsWalkBusy=YES;VSWalkResult result=VS_WALK_SCOPE_LOST;
 @try{
  if(!vsWalkNotExpired()){result=vsWalkAbort(key,epoch,@"VSW07 local scene lease expired");return result;}
  if(!vsLeaseCore(vsOwner.native,vsOwner.raw)||fault){result=vsWalkAbort(key,epoch,@"VSW08 original native root/date/location changed");return result;}
  P root=managed(vsRootH),sentinel=managed(vsSentinelH),walk=managed(vsWalkH),back=managed(vsReturnH);
  if(!root||!sentinel||!walk||!back||!existsUnity(root)||!existsUnity(sentinel)||!existsUnity(walk)||!existsUnity(back)||fault){
   result=vsWalkAbort(key,epoch,@"VSW09 owned scene/control no longer exists");return result;
  }
  P rt=v4nTr(root);
  if(!rt||invoke(rt,"get_parent",0,0)||childObj(rt,"ZZLocalWalk")!=walk||childObj(rt,"ZZLocalReturn")!=back||
   !vsExactAction(walk,sentinel,vsWalkAction)||!vsExactAction(back,root,vsCloseAction)||fault){
   result=vsWalkAbort(key,epoch,@"VSW10 owned walk/return event identity changed");return result;
  }
  BOOL active=boolean(invoke(root,"get_activeSelf",0,0)),waiting=boolean(invoke(sentinel,"get_activeSelf",0,0));
  if(fault){result=vsWalkAbort(key,epoch,@"VSW11 local visibility unreadable");return result;}
  if(!active){
   BOOL pending=NO,returned=NO;
   if(!vsReadReceipt(key,&pending,&returned)||!returned||fault){
    result=vsWalkAbort(key,epoch,@"VSW12 closed scene receipt unverifiable");return result;
   }
   vsWalkEnabled=NO;vsWalkReason=@"VSW13 owned return observed; no walk receipt";
   // Existing bounded scene lease performs its own normal cleanup.
   result=VS_WALK_RETURNED;return result;
  }
  if(waiting){vsWalkReason=@"VSW14 no pending owned walk";result=VS_WALK_NONE;return result;}
  // Only a hidden sentinel enters the full native/owned scope and real
  // EventSystem raycast revalidation. No new native action is invoked.
  BOOL pending=NO,returned=NO;
  if(!vsReadReceipt(key,&pending,&returned)||!pending||returned||fault||!vsWalkLiveLease(key,epoch)){
   result=vsWalkAbort(key,epoch,@"VSW15 pending walk/action/original scope unverified");return result;
  }
  if(vsWalkOrdinal>=0x7fffffffull){result=vsWalkAbort(key,epoch,@"VSW16 receipt ordinal exhausted");return result;}
  U next=vsWalkOrdinal+1;
  // Main-thread synchronous activation of our own non-UI sentinel only.
  // No original GameObject, original movement callback, or world state touched.
  if(!v4nActive(sentinel,YES)||fault){result=vsWalkAbort(key,epoch,@"VSW17 owned rearm failed; no receipt");return result;}
  pending=returned=NO;
  if(!vsReadReceipt(key,&pending,&returned)||pending||returned||fault||
    !vsWalkLiveLease(key,epoch)||!vsWalkNotExpired()||managed(vsSentinelH)!=sentinel){
   result=vsWalkAbort(key,epoch,@"VSW18 rearm readback/scope unverified; no receipt");return result;
  }
  // No interleaving on the Unity main thread between rearm and commit.
  // The next call sees active sentinel and cannot return the same edge.
  vsWalkOrdinal=next;*out=(VSWalkReceipt){epoch,next};
  vsWalkReason=fmt(@"VSW20 local walk receipt %lu/%lu; owned sentinel rearmed",epoch,next);
  result=VS_WALK_TAKEN;return result;
 }@catch(id ex){
  *out=(VSWalkReceipt){0};result=vsWalkAbort(key,epoch,@"VSW19 exception; no receipt/replay");return result;
 }@finally{
  if(result!=VS_WALK_TAKEN)*out=(VSWalkReceipt){0};
  vsWalkBusy=NO;fault=saved;
 }
}