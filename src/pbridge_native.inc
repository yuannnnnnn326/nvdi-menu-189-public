
/* Standalone candidate connecting the portable C VM to actual nraRead.
 * Caller owns explicit synchronous current-save context and bindings. No
 * registration, no native action, no UI, no persistence and no automatic game calls.
 */
#include "pbridge_core.h"
typedef struct {PB64 context;int count,rulerRole;NRAContext roles[PB_MAX_ROLES];NSArray*keys;} PBNativeHost;
static const char*pbNativeKeyNames[]={"attribute:age","attribute:sex","attribute:personality","attribute:job","attribute:pjob","attribute:position","attribute:partner","attribute:love","attribute:loyalty","attribute:politics","attribute:military","attribute:alive","attribute:leave","attribute:harem"};
static int pbNativeKind(S key){for(U i=0;i<sizeof(pbNativeKeyNames)/sizeof(pbNativeKeyNames[0]);i++)if([key isEqual:fmt(@"%s",pbNativeKeyNames[i])])return i==13||i<=8?PB_INT:i<=10?PB_FLOAT:PB_BOOL;return 0;}
static int pbNativeRead(void*raw,const PBReceipt*q,PBReceipt*r){
 PBNativeHost*h=raw;if(!h||!q||!r||q->context!=h->context||!q->nonce||!pbIndex(q->role,h->count)||!pbIndex(q->key,(int)h->keys.count)||q->pid!=h->roles[q->role].pid)return 0;
 S key=h->keys[q->key];if(pbNativeKind(key)!=q->kind)return 0;
 if([key isEqual:@"attribute:harem"]){NRAContext a=h->roles[q->role];int count=-1;S why=nil;if(q->role!=h->rulerRole||q->pid!=a.king||q->pid!=king()||!nraScope(a)||!nraHarem(a,&count,&why)||count<0||count>5000||!nraScope(a)||fault)return 0;*r=*q;r->value=count;return 1;}
 NSArray*v=nraRead(h->roles[q->role],key);if(!storyArray(v,3,3)||![v[0]isEqual:key]||![v[1]isEqual:q->kind==PB_INT?@"int":q->kind==PB_FLOAT?@"float":@"bool"]||![v[2]isKindOfClass:[NSNumber class]])return 0;
 double result=0;if(q->kind==PB_FLOAT)result=[v[2]doubleValue];else{int n=0;if(!storyInt(v[2],q->kind==PB_BOOL?0:-2147483647-1,q->kind==PB_BOOL?1:2147483647,&n))return 0;result=n;}
 if(!pbValue(q->kind,result))return 0;*r=*q;r->value=result;return 1;
}
static __attribute__((used)) BOOL pbNativeStart(PBState*s,const PBPlan*p,PBNativeHost*h,PB64 session,NSArray*keys,const int*confirmedIDs,int n){
 if(!s||!p||!h||!session||n<0||n>PB_MAX_ROLES||n!=p->roles||!storyArray(keys,p->keys,p->keys)||!pbPlanValid(p)||!confirmedIDs)return NO;
 for(U i=0;i<keys.count;i++)if(!storyString(keys[i],1,32)||!pbNativeKind(keys[i]))return NO;
 for(int i=0;i<n;i++)if(confirmedIDs[i]<1||!nraCapture(confirmedIDs[i],&h->roles[i]))return NO;
 h->context=session;h->count=n;h->rulerRole=-1;h->keys=[keys copy];return pbStart(s,p,session,confirmedIDs,n);
}
static __attribute__((used)) BOOL pbNativeStep(PBState*s,PBNativeHost*h,PBStage*out){
 if(!s||!h||s->context!=h->context)return NO;return pbStep(s,pbNativeRead,h,out);
}
static __attribute__((used)) BOOL pbNativeChoose(PBState*s,int index){return pbChoose(s,index);}
