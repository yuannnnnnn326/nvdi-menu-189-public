/* Read-only native admission receipt; never invokes original button/game action,
 * mutates native state, or registers anything. Capture immediately before
 * user-authorized exact native callback (after restoration, if wrapped by
 * separate host). Read result immediately after callback; never equate void
 * dispatch/no change with rejection. */
#include "native_admission_history.h"
typedef struct {NRAContext actor;P button,event,history,tail,pjobIndex;int rank,count,version,oldPar,oldRank,oldJob;} NPAContext;
typedef enum {NPA_UNVERIFIED=0,NPA_ADMITTED=1,NPA_SCOPE_LOST=2} NPAResult;
static P npaExactMethod(P c,const char *name,int arity,U rva,const unsigned char *prefix){
 P m=c?class_get_method_from_name(c,name,arity):0;unsigned char*b=nraBase();
 if(!m||!b||*(P*)m!=b+rva||fault)return 0;
 for(int j=0;j<16;j++)if(b[rva+j]!=prefix[j])return 0;return m;
}
static BOOL npaFields(NRAContext a){
 P c=object_get_class(a.actor);
 const unsigned char readInt[]={NV189_VERIFY_016};
 const unsigned char isHou[]={NV189_VERIFY_017};
 return nraScope(a)&&nraMethod(c,"person","get_id",0)&&nraMethod(c,"person","get_live",0)&&nraMethod(c,"person","get_leave",0)&&
 nraMethod(c,"person","get_par",0)&&nraMethod(c,"person","get_pjob",0)&&nraMethod(c,"person","get_job",0)&&nraMethod(c,"person","get_pos",0)&&
 npaExactMethod(c,"get_jobl",0,0xf3c3b4,readInt)&&npaExactMethod(c,"get_waitm",0,0xf47544,readInt)&&npaExactMethod(c,"ishougong",0,0xf4f178,isHou)&&!fault;
}
static BOOL npaAlive(NRAContext a){return person(a.pid)==a.actor&&val(a.actor,"get_id")==a.pid&&boolean(invoke(a.actor,"get_live",0,0))&&!boolean(invoke(a.actor,"get_leave",0,0))&&!fault;}
static P npaExactButton(NRAContext a,int rank){
 const unsigned char act[]={NV189_VERIFY_018};
 // Both action methods verified full byte spans in shipped 3R. Only the actual
 // callback target and original active button count; no method is called here.
 const unsigned char cb[]={NV189_VERIFY_019};
 if((rank!=6&&rank!=19)||!npaExactMethod(game,rank==6?"act7":"act8",0,rank==6?0x108246c:0x1083804,act)||fault)return 0;
 int selected=0;if(!candidateInt(a.root,"tofaceid",&selected)||selected!=a.pid)return 0;
 P l=storyNativePage(a.root,"Canvas","infotoface"),q=l?childObj(v4nTr(l),"bts/mask/content"):0,tr=v4nTr(q);
 if(!l||!q||!tr||!bdMailActive(l)||!bdMailActive(q)||fault)return 0;
 int n=val(tr,"get_childCount"),matches=0;if(n<1||n>32||fault)return 0;P found=0;
 const char *cls="<>c__DisplayClass437_0",*method=rank==6?"<refreshtofacebt>b__8":"<refreshtofacebt>b__9";
 for(int i=0;i<n;i++){
  P child=invoke(tr,"GetChild",1,(P[]){&i}),obj=child?invoke(child,"get_gameObject",0,0):0;
  if(!obj||fault)return 0;P b=usable(obj);if(fault)return 0;if(!b)continue;
  P t=candidateListener(b,cls,method);if(fault)return 0;if(!t||!candidateClosure(t,a.root,cls))continue;
  if(!npaExactMethod(object_get_class(t),method,0,rank==6?0xd4b090:0xd4b0cc,cb))return 0;
  found=b;matches++;
 }
 return matches==1&&!fault?found:0;
}
static BOOL npaMembership(NRAContext a,int wantRank,P *dictOut){
 // Verify actual native rank order and every rank bucket; no fixed NPC IDs.
 const int exact[7]={1,2,3,4,5,19,6};P ranks=field("wifepjob");int *v=ints(ranks,7);P d=field("pjobp");
 if(!v||array_length(ranks)!=7||!d||fault)return NO;
 for(int i=0;i<7;i++)if(v[i]!=exact[i])return NO;
 int found=0;for(int i=0;i<7;i++){
  int r=exact[i];BOOL has=boolean(invoke(d,"ContainsKey",1,(P[]){&r}));if(fault)return NO;
  if(!has){if(wantRank==r)return NO;continue;}
  P b=invoke(d,"get_Item",1,(P[]){&r});if(!b||strcmp(class_get_name(object_get_class(b)),"List`1")||fault)return NO;
  int n=val(b,"get_Count"),hits=0;if(n<0||n>20000||fault)return NO;
  for(int j=0;j<n;j++){P entry=invoke(b,"get_Item",1,(P[]){&j});if(!entry||strcmp(class_get_name(object_get_class(entry)),"Int32")||fault)return NO;if(integer(entry)==a.pid)hits++;if(hits>1||fault)return NO;}
  if((wantRank==r&&hits!=1)||(wantRank!=r&&hits!=0)||val(b,"get_Count")!=n||invoke(d,"get_Item",1,(P[]){&r})!=b||fault)return NO;
  found+=hits;
 }
 if(field("pjobp")!=d||found!=(wantRank?1:0)||fault)return NO;if(dictOut)*dictOut=d;return YES;
}
static BOOL npaHistory(P *l,int *count,int *version){
 *l=field("allhistory");*count=*version=0;
 if(!*l||strcmp(class_get_name(object_get_class(*l)),"List`1")||fault)return NO;
 *count=val(*l,"get_Count");P f=class_get_field_from_name(object_get_class(*l),"_version");
 if(!f||*count<0||*count>50000||fault)return NO;field_get_value(*l,f,version);
 return !fault&&field("allhistory")==*l;
}
static __attribute__((used)) BOOL npaCapture(int pid,int rank,NPAContext*out,S *why){
 if(!out||!why)return NO;*out=(NPAContext){0};*why=@"NPA01 invalid context";
 NRAContext a={0};if(!nraCapture(pid,&a)||!npaFields(a)||!npaAlive(a)||pid==a.king)return NO;
 *why=@"NPA02 original active admission button not verified";P b=npaExactButton(a,rank),e=b?invoke(b,"get_onClick",0,0):0;if(!e||fault)return NO;
 int oldPar=val(a.actor,"get_par"),oldRank=val(a.actor,"get_pjob"),oldJob=val(a.actor,"get_job");
 *why=@"NPA03 already palace/unknown initial membership";if(oldPar==a.king||boolean(invoke(a.actor,"ishougong",0,0))||fault)return NO;
 P index=0;if(!npaMembership(a,0,&index))return NO;
 int hp=integer(invoke(field("ints"),"get_Item",1,(P[]){string_new("hp")}));if(hp<=1||fault){*why=@"NPA04 original hp<=1; cannot observe acceptance";return NO;}
 P l=0,tail=0;int n=0,v=0;*why=@"NPA05 malformed original report baseline";
 if(!npaHistory(&l,&n,&v))return NO;if(n){int ix=n-1;tail=invoke(l,"get_Item",1,(P[]){&ix});if(!ints(tail,4)||fault)return NO;}
 if(!npaFields(a)||!npaAlive(a)||npaExactButton(a,rank)!=b||invoke(b,"get_onClick",0,0)!=e||fault)return NO;
 *out=(NPAContext){a,b,e,l,tail,index,rank,n,v,oldPar,oldRank,oldJob};*why=@"NPA00 before exact actor/button/identity/history";return YES;
}
/* Caller additionally asserts exact original callback observed, not just UI
 * clicked or guessed. This function never invokes it. No successful result
 * on no change; no negative result claimed as refusal. */
static __attribute__((used)) NPAResult npaAfter(NPAContext a,BOOL exactNativeObserved,int nativeFault,S *why){
 if(!why)return NPA_UNVERIFIED;*why=@"NPA11 callback unverified";
 if(!exactNativeObserved||nativeFault||!a.actor.root||!a.history||!a.pjobIndex)return NPA_UNVERIFIED;
 if(!npaFields(a.actor)||!npaAlive(a.actor)){*why=@"NPA12 identity/time scope changed";return NPA_SCOPE_LOST;}
 P p=a.actor.actor;int rank=a.rank;*why=@"NPA13 no verified transition to requested rank (not classified refusal)";
 if(a.oldPar==a.actor.king||val(p,"get_par")!=a.actor.king||val(p,"get_pjob")!=rank||val(p,"get_job")!=0||val(p,"get_jobl")!=0||val(p,"get_waitm")!=0||val(p,"get_pos")!=0||!boolean(invoke(p,"ishougong",0,0))||fault)return NPA_UNVERIFIED;
 P index=0;*why=@"NPA14 original palace index membership not unique";if(!npaMembership(a.actor,rank,&index)||index!=a.pjobIndex)return NPA_UNVERIFIED;
 P l=0;int n=0,v=0;*why=@"NPA15 original history append missing/ambiguous";
 if(!npaHistory(&l,&n,&v)||l!=a.history||n<=a.count||n-a.count>64||(unsigned)v-(unsigned)a.version!=(unsigned)(n-a.count))return NPA_UNVERIFIED;
 if(a.count){int ix=a.count-1;if(invoke(l,"get_Item",1,(P[]){&ix})!=a.tail||fault)return NPA_UNVERIFIED;}
 int hits=0,code=0;for(int i=a.count;i<n;i++){
  P row=invoke(l,"get_Item",1,(P[]){&i});int *vv=ints(row,4);if(!vv||array_length(row)>256||fault)return NPA_UNVERIFIED;
  if(npaAdmissionRecord(vv,array_length(row),a.actor.pid,a.actor.year,a.actor.month,rank,a.actor.king)){
   hits++;code=vv[3];if(hits>1)return NPA_UNVERIFIED;
  }
 }
 if(hits!=1||fault)return NPA_UNVERIFIED;
 P l2=0;int n2=0,v2=0;
 if(!npaHistory(&l2,&n2,&v2)||l2!=l||n2!=n||v2!=v||!npaFields(a.actor)||!npaAlive(a.actor)||val(p,"get_par")!=a.actor.king||val(p,"get_pjob")!=rank||fault)return NPA_UNVERIFIED;
 *why=fmt(@"NPA20 actual admission: rank=%d native event=%d unique original index",rank,code);return NPA_ADMITTED;
}