
/* Isolated 3X request READ-ONLY observer candidate.
 * No registration, no menu, no original/native save writes, no native gameplay
 * (no addapply/approve/refuse), no hook or listener mutation. Receives only an
 * already active original NM observation, owned and consumed elsewhere.
 * Include AFTER native_month_observer.inc and native_admission_receipt.inc. */
#include "native_request_observer_contract.h"
#define NQO_ROWS_MAX 512
typedef struct {P list;NQOListFacts facts;} NQOLive;
typedef struct {NRAContext actor;NQOLive before;U nonce,epoch,run;int king;double deadline;} NQOLease;
static NQOLease nqoLease;
static NSArray*nqoOldRows;
static S nqoOldBranch;
static unsigned nqoActorH,nqoListH,nqoRowH[NQO_ROWS_MAX];
static unsigned nqoPins;
static U nqoGeneration;
static BOOL nqoActive;
static BOOL nqoSameBranch(S a,S b){return a==b||(a&&b&&[a isEqual:b]);}
static BOOL nqoNativeScope(NRAContext a){
 if(privateFault||slotLabLocked()||!nraScope(a)||!nmFlagClear(a.root)||visibleReport()||fault||a.pid==a.king)return NO;
 return nraMethod(dns,"dns","checklive",1)&&nraMethod(object_get_class(a.actor),"person","get_id",0)&&
 val(a.actor,"get_id")==a.pid&&boolean(call(dns,0,"checklive",1,(P[]){&a.pid}))&&!fault;
}
static BOOL nqoVersion(P list,int*out){
 if(!list||!out||fault||strcmp(class_get_name(object_get_class(list)),"List`1"))return NO;
 P f=class_get_field_from_name(object_get_class(list),"_version");U(*offset)(P)=dlsym(handle,"il2cpp_field_get_offset");unsigned char*b=nraBase();
 if(!f||!offset||!b||(U)offset-(U)b!=0xc7e6e4||offset(f)!=0x1c||fault)return NO;
 field_get_value(list,f,out);return !fault&&*out>=0&&*out<2147483647;
}
/* Do not re-run deterministic eligibility to establish row existence. A real
 * pending original row can remain even if previous eligibility now changes. */
static NSArray*nqoOnce(NRAContext a,NQOLive *out,S*why){
 if(!out||!why||!nqoNativeScope(a))return nil;
 P list=nrqList();if(!list)return nil;
 int n=val(list,"get_Count"),v=0,v2=0,matches=0,ix=-1;
 if(fault||n<0||n>NQO_ROWS_MAX||!nqoVersion(list,&v))return nil;
 NSArray*rows=nrqSnapshot(list,a.pid,&matches,why);
 if(!rows||rows.count!=(U)n||matches<0||matches>1||fault)return nil;
 for(U i=0;i<rows.count;i++){
  NSArray*ll=rows[i],*r=ll[1];if(r.count>=2&&[r[0]intValue]==1&&[r[1]intValue]==a.pid){if(ix!=-1||r.count!=2)return nil;ix=(int)i;}
 }
 NQOListFacts facts={a.year,a.month,n,v,matches,ix};
 if(!nqoFactsOK(facts)||!nqoNativeScope(a)||nrqList()!=list||val(list,"get_Count")!=n||!nqoVersion(list,&v2)||v2!=v||fault)return nil;
 *out=(NQOLive){list,facts};return rows;
}
static BOOL nqoFactsSame(NQOListFacts a,NQOListFacts b){
 return a.year==b.year&&a.month==b.month&&a.count==b.count&&a.version==b.version&&a.matches==b.matches&&a.targetIndex==b.targetIndex;
}
static NSArray*nqoStable(NRAContext a,NQOLive*out,S*why){
 NQOLive x={0},y={0};NSArray*first=nqoOnce(a,&x,why),*last=first?nqoOnce(a,&y,why):nil;
 if(!first||!last||x.list!=y.list||!nqoFactsSame(x.facts,y.facts)||![first isEqual:last]||fault)return nil;*out=y;return last;
}
static __attribute__((used)) NQOResult nqoReadCurrent(int confirmedPID,S*why){
 if(!why)return NQO_INVALID;*why=@"NQO01 current identity/row unverified; read-only";int old=fault;fault=0;
 @try{NRAContext a={0};if(!nraCapture(confirmedPID,&a))return NQO_INVALID;
  NQOLive got={0};if(!nqoStable(a,&got,why))return NQO_INVALID;
  NQOResult q=nqoCurrentClass(got.facts);
  *why=q==NQO_PRESENT?@"NQO00 exact current original request present; not new, not approval":q==NQO_ABSENT?@"NQO02 exact current original request absent; not refusal":@"NQO01 invalid";
  return q;
 }@catch(id ex){*why=@"NQO03 read exception; unverified";return NQO_INVALID;}@finally{fault=old;}
}
/* This adapter does not own NM, never starts/cancels/consumes that receipt.
 * It holds only its own temporary managed references. */
static __attribute__((used)) void nqoCancel(void){
 int old=fault;fault=0;nqoActive=NO;nqoGeneration++;
 for(unsigned i=0;i<nqoPins;i++)if(nqoRowH[i]){gchandle_free(nqoRowH[i]);nqoRowH[i]=0;}
 nqoPins=0;if(nqoListH)gchandle_free(nqoListH);if(nqoActorH)gchandle_free(nqoActorH);nqoListH=nqoActorH=0;
 nqoOldRows=nil;nqoOldBranch=nil;nqoLease=(NQOLease){0};fault=old;
}
static BOOL nqoNMScope(void){S old=nmGate;BOOL r=nmScope();nmGate=old;return r&&!fault;}
static BOOL nqoExactOriginalArmed(void){
 if(!nmRunning||nmReceipt||!nmOwnSentinel||!nbeArmed||nmOwner.plan.phase!=NM_YES||!nqoNMScope())return NO;
 S old=nmGate;P page=nmPage(NM_YES),btn=page?nmButton(NM_YES,page):0;P ev=managed(nbeEventH),calls[2]={0};
 BOOL q=page&&btn&&btn==managed(nbeButtonH)&&ev&&invoke(btn,"get_onClick",0,0)==ev&&
 nbeCalls(ev,calls,2)==2&&calls[0]==managed(nbeOriginalH)&&nmNativeEvent(NM_YES,page,btn,calls[0])&&nbeOwn(calls[1])&&!fault;
 nmGate=old;
 P sentinel=managed(nbeSentinelH);return q&&sentinel&&existsUnity(sentinel)&&boolean(invoke(sentinel,"get_activeSelf",0,0))&&!fault;
}
/* Explicit host must call only after nmBegin() already succeeded, before any
 * user confirmation. No calls to nmBegin or native callback here. */
static __attribute__((used)) BOOL nqoArmActiveMonth(int confirmedPID,S*why){
 if(!why)return NO;*why=@"NQO10 no exact already armed original month observer";if(nqoActive||nqoActorH||nqoListH||nqoPins||nqoGeneration>(U)-3)return NO;
 int old=fault;fault=0;BOOL ok=NO;@try{
  if(!nqoExactOriginalArmed()||nmOwner.nonce==0||nmEpoch==(U)-1||nmOwner.run!=campaign||fault)return NO;
  NRAContext a={0};if(!nraCapture(confirmedPID,&a)||!nqoNativeScope(a)||a.root!=nmOwner.root||a.king!=nmOwner.king||a.run!=nmOwner.run||
   a.year!=nmOwner.plan.oldYear||a.month!=nmOwner.plan.oldMonth||!nqoSameBranch(privateGeneration,nmBranch)||!managed(nmRulerH)||fault)return NO;
  NQOLive got={0};NSArray*rows=nqoStable(a,&got,why);if(!rows)return NO;
  *why=@"NQO11 pin exact snapshot references";
  nqoActorH=gchandle_new(a.actor,0);if(!nqoActorH||fault)return NO;nqoListH=gchandle_new(got.list,0);if(!nqoListH||fault)return NO;
  for(U i=0;i<rows.count;i++){P p=(P)[rows[i][0]unsignedLongValue];if(!p||nqoPins>=NQO_ROWS_MAX)return NO;
   unsigned h=gchandle_new(p,0);if(!h)return NO;nqoRowH[nqoPins++]=h;if(fault||managed(h)!=p||fault)return NO;}
  NQOLive reread={0};NSArray*again=nqoStable(a,&reread,why);
  if(!again||![rows isEqual:again]||got.list!=reread.list||!nqoFactsSame(got.facts,reread.facts)||managed(nqoActorH)!=a.actor||
   managed(nqoListH)!=got.list||!nqoExactOriginalArmed()||!nqoSameBranch(privateGeneration,nmBranch)||fault)return NO;
  nqoLease=(NQOLease){a,got,nmOwner.nonce,nmEpoch,nmOwner.run,nmOwner.king,nmDeadline};
  nqoOldRows=rows;nqoOldBranch=[privateGeneration copy];nqoActive=YES;ok=YES;
  U gen=++nqoGeneration;[NSTimer scheduledTimerWithTimeInterval:365.0 repeats:NO block:^(NSTimer*t){if(trialUIBlocked())return;if(nqoActive&&nqoGeneration==gen)nqoCancel();}];
  *why=@"NQO12 original queue baseline captured; waiting for same NM receipt";return YES;
 }@catch(id ex){*why=@"NQO13 baseline exception";return NO;}@finally{if(!ok)nqoCancel();fault=old;}
}
/* Full typed check of the INTERNAL same NM receipt, never caller supplied.
 * Caller can call before the existing nmTakeReceipt(), without consuming it. */
static BOOL nqoReceiptMatches(NSArray*r){
 NRAContext a=nqoLease.actor;
 if(!r||r!=nmReceipt||r.count!=8||![r[0]isEqual:@"native_month_settled_observed"]||nmRunning||nmOwner.plan.phase!=NM_DONE||
  nmOwner.nonce!=nqoLease.nonce||nmEpoch!=nqoLease.epoch+1||nmOwner.run!=nqoLease.run||nmOwner.king!=nqoLease.king||nmOwner.root!=a.root||
  nmOwner.plan.oldYear!=a.year||nmOwner.plan.oldMonth!=a.month||!nqoSameBranch(nqoOldBranch,nmBranch)||!nqoSameBranch(nqoOldBranch,privateGeneration)||
  managed(nmRootH)!=a.root||managed(nmRulerH)!=nmOwner.ruler||person(a.king)!=nmOwner.ruler||fault)return NO;
 for(U i=1;i<8;i++)if(![r[i]isKindOfClass:[NSNumber class]])return NO;
 return [r[1]unsignedLongValue]==nqoLease.nonce&&[r[2]unsignedLongValue]==a.run&&[r[3]intValue]==a.king&&[r[4]intValue]==a.year&&
  [r[5]intValue]==a.month&&[r[6]intValue]==nmOwner.plan.year&&[r[7]intValue]==nmOwner.plan.month&&nqoNMScope();
}
static __attribute__((used)) NQOResult nqoFinishActiveMonth(S*why){
 if(!why)return NQO_INVALID;*why=@"NQO20 observer absent/unverified";if(!nqoActive)return NQO_INVALID;
 int old=fault;fault=0;BOOL terminal=YES;@try{
  if(!nqoSameBranch(nqoOldBranch,privateGeneration)||nmOwner.nonce!=nqoLease.nonce||
   campaign!=nqoLease.run||managed(nqoActorH)!=nqoLease.actor.actor||managed(nqoListH)!=nqoLease.before.list||fault){*why=@"NQO21 same original lease lost";return NQO_SCOPE_LOST;}
  NSArray*r=nmReceipt;
  if(!r){
   if(nmRunning&&nmEpoch==nqoLease.epoch&&[NSDate.date timeIntervalSinceReferenceDate]<=nqoLease.deadline){terminal=NO;*why=@"NQO22 waiting for original month receipt";return NQO_WAIT;}
   *why=@"NQO23 original month receipt canceled/consumed";return NQO_SCOPE_LOST;
  }
  if([NSDate.date timeIntervalSinceReferenceDate]>nmDeadline||!nqoReceiptMatches(r)){*why=@"NQO24 exact original month receipt mismatch/stale";return NQO_SCOPE_LOST;}
  P root=0;int st=stateNow(&root);
  if(fault){*why=@"NQO25 normal-game state unreadable";return NQO_SCOPE_LOST;}
  if(st!=3||visibleReport()||panel){terminal=NO;*why=@"NQO26 wait until original report is closed";return NQO_WAIT;}
  NRAContext a={0};NRAContext b=nqoLease.actor;
  if(root!=b.root||!nraCapture(b.pid,&a)||a.root!=b.root||a.actor!=b.actor||a.king!=b.king||a.run!=b.run||
   a.year!=[r[6]intValue]||a.month!=[r[7]intValue]||managed(nqoActorH)!=a.actor||fault){*why=@"NQO27 actual actor/context changed";return NQO_SCOPE_LOST;}
  NQOLive after={0};NSArray*rows=nqoStable(a,&after,why);
  if(!rows||!nqoReceiptMatches(r)||fault){*why=@"NQO28 original queue/readback unverified";return NQO_INVALID;}
  BOOL same=after.list==nqoLease.before.list&&managed(nqoListH)==after.list,prefix=same&&rows.count>=nqoOldRows.count;
  if(prefix){if(nqoPins!=nqoOldRows.count)prefix=NO;else for(U i=0;i<nqoOldRows.count;i++){
    P held=managed(nqoRowH[i]);if(!held||held!=(P)[nqoOldRows[i][0]unsignedLongValue]||![nqoOldRows[i]isEqual:rows[i]]||fault){prefix=NO;break;}
  }}
  if(fault)return NQO_INVALID;
  NQOResult q=nqoMonthClass(nqoLease.before.facts,after.facts,1,same,prefix);
  *why=q==NQO_NEW_OBSERVED?@"NQO30 unique new original request after exact observed month; native generator attribution not claimed":
   q==NQO_PRESENT?@"NQO31 original request present; new arrival not proved":q==NQO_ABSENT?@"NQO32 original request absent; not refusal":@"NQO33 invalid exact month relation";
  return q;
 }@catch(id ex){*why=@"NQO34 receipt exception; no claim";return NQO_INVALID;}@finally{if(terminal)nqoCancel();fault=old;}
}
/* Optional current-month historical evidence only; no callback correlation and
 * no approval/refusal receipt. The real approval rank is read, not predicted. */
typedef struct {P row;int label,status,index;} NQOH57;
static BOOL nqoFindHistory(P list,NRAContext a,int owner,BOOL globalHistory,NQOH57*out,int*count,int*version){
 if(!list||!out||!count||!version||!nqoVersion(list,version))return NO;
 *out=(NQOH57){0};*count=val(list,"get_Count");if(*count<0||*count>8192||fault)return NO;
 for(int i=0;i<*count;i++){
  P row=bdMailContent(list,i);unsigned n=row?array_length(row):0;if(!row||n<4||n>256||fault)return NO;
  int*v=ints(row,n);if(!v||fault)return NO;
  if(v[1]!=a.year||v[2]!=a.month||v[3]!=57)continue;if(n<5)return NO;if(v[4]!=1)continue;if(n<7)return NO;if(v[6]!=a.pid)continue;if((globalHistory&&v[0]!=a.king&&v[0]!=a.pid)||(!globalHistory&&v[0]!=owner))return NO;if(v[0]!=owner)continue;
  int status=nqoHistory57(v,n,owner,a.pid,a.year,a.month);if(!status||out->row)return NO;
  *out=(NQOH57){row,v[5],status,i};
 }
 int v=0;return val(list,"get_Count")==*count&&nqoVersion(list,&v)&&v==*version&&!fault;
}
static __attribute__((used)) BOOL nqoReadCurrentHistoryPair(int pid,int*status,int*actualRank,S*why){
 if(!status||!actualRank||!why)return NO;*status=0;*actualRank=0;*why=@"NQO40 historical pair unavailable";int old=fault;fault=0;
 @try{
  NRAContext a={0};if(!nraCapture(pid,&a)||!nqoNativeScope(a)||!npaFields(a))return NO;
  P ruler=person(a.king),p=a.actor,g=field("allhistory"),k=nrqField(ruler,"person","history",0x50,NO),n=nrqField(p,"person","history",0x50,NO);
  if(!ruler||!g||!k||!n||g==k||g==n||k==n||fault)return NO;
  NQOH57 kg={0},ng={0},kk={0},nn={0};int cn=0,cv=0,dn=0,dv=0,kn=0,kv=0,nnc=0,nv=0;
  if(!nqoFindHistory(g,a,a.king,YES,&kg,&cn,&cv)||!nqoFindHistory(g,a,a.pid,YES,&ng,&dn,&dv)||cn!=dn||cv!=dv||
   !nqoFindHistory(k,a,a.king,NO,&kk,&kn,&kv)||!nqoFindHistory(n,a,a.pid,NO,&nn,&nnc,&nv)||!kg.row||!ng.row||kg.row==ng.row||
   kg.row!=kk.row||ng.row!=nn.row||kg.status!=ng.status||kg.label!=ng.label||kg.status!=kk.status||ng.status!=nn.status||fault)return NO;
  int vv=0;if(!nqoNativeScope(a)||person(a.king)!=ruler||field("allhistory")!=g||nrqField(ruler,"person","history",0x50,NO)!=k||
   nrqField(p,"person","history",0x50,NO)!=n||!nqoVersion(g,&vv)||vv!=cv||val(g,"get_Count")!=cn||
   !nqoVersion(k,&vv)||vv!=kv||val(k,"get_Count")!=kn||!nqoVersion(n,&vv)||vv!=nv||val(n,"get_Count")!=nnc||fault)return NO;
  if(bdMailContent(g,kg.index)!=kg.row||bdMailContent(g,ng.index)!=ng.row||bdMailContent(k,kk.index)!=kk.row||bdMailContent(n,nn.index)!=nn.row||fault)return NO;int*kvv=ints(kg.row,12),*nvv=ints(ng.row,12);if(!kvv||!nvv||array_length(kg.row)!=12||array_length(ng.row)!=12||nqoHistory57(kvv,12,a.king,a.pid,a.year,a.month)!=kg.status||nqoHistory57(nvv,12,a.pid,a.pid,a.year,a.month)!=ng.status||kvv[5]!=kg.label||nvv[5]!=ng.label||fault)return NO;int rank=0;if(kg.status==2){rank=val(p,"get_pjob");P idx=0;if((rank!=6&&rank!=19)||val(p,"get_par")!=a.king||!npaMembership(a,rank,&idx)||!idx||fault)return NO;}
  else {P idx=0;if(val(p,"get_par")==a.king||boolean(invoke(p,"ishougong",0,0))||!npaMembership(a,0,&idx)||!idx||fault)return NO;}
  *status=kg.status;*actualRank=rank;*why=@"NQO41 same-month dual personal/global original history pair observed; rank is current only; CALLBACK_UNVERIFIED, not a native decision receipt";return YES;
 }@catch(id ex){*why=@"NQO42 history read exception";return NO;}@finally{fault=old;}
}


/* Manual-only extension to existing RQ diagnostic. No native action, no receipt
 * consumption, no role rebinding. Independent checks cannot turn eligibility or
 * history into present/new approval. */
static S nqoManualReadSummary(int pid){
 int old=fault;fault=0;
 @try{S rowReason=nil,histReason=nil;int status=0,rank=0;
  NQOResult row=nqoReadCurrent(pid,&rowReason);
  fault=0;BOOL hist=nqoReadCurrentHistoryPair(pid,&status,&rank,&histReason);
  S hs=hist?fmt(@"%@; status=%d current_rank=%d",histReason,status,rank):@"NQO history pair not verified; no claim of approval/refusal";
  return fmt(@"Current row: %@ (result=%d)\n%@",rowReason?:@"NQO invalid",row,hs);
 }@catch(id ex){return @"NQO diagnostic exception; no claim";}@finally{fault=old;}
}
