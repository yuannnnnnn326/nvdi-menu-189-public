
#ifndef PBRIDGE_CORE_H
#define PBRIDGE_CORE_H
/* Portable bounded graph VM only; no game instance, UI, hooks, IO or save. */
enum {PB_FINISH,PB_NARRATE,PB_DIALOGUE,PB_CHOICE,PB_SET,PB_TEST_STATE,PB_TEST_NATIVE};
enum {PB_INT=1,PB_FLOAT,PB_BOOL};
enum {PB_EQ,PB_NE,PB_GT,PB_GE,PB_LT,PB_LE};
enum {PB_END=-1,PB_MAX_NODES=2048,PB_MAX_ROLES=128,PB_MAX_VARS=128};
typedef unsigned long long PB64;
typedef struct {int op,next,yes,no,role,key,cmp,kind,var,nchoices,choices[8];double expected;} PBNode;
typedef struct {const PBNode*nodes;int count,entry,roles,keys,vars;} PBPlan;
typedef struct {PB64 context,nonce;int role,pid,key,kind;double value;} PBReceipt;
typedef int (*PBRead)(void*,const PBReceipt*,PBReceipt*);
typedef struct {PB64 context,nonce;const PBPlan*plan;int pos,steps,done,waiting,blocked;int pid[PB_MAX_ROLES],defined[PB_MAX_VARS];double vars[PB_MAX_VARS];} PBState;
typedef struct {int node,op,branch;} PBStage; /* branch -1 absent, 0 false, 1 true */
static int pbIndex(int v,int n){return v>=0&&v<n;}
static int pbValue(int kind,double v){
 if(!(v>=-2147483648.0&&v<=2147483647.0))return 0;
 if(kind==PB_BOOL)return v==0||v==1;
 if(kind==PB_INT)return v==(double)(int)v;
 return kind==PB_FLOAT&&v>=-1000000.0&&v<=1000000.0;
}
static int pbCompare(int cmp,double a,double b){switch(cmp){case PB_EQ:return a==b;case PB_NE:return a!=b;case PB_GT:return a>b;case PB_GE:return a>=b;case PB_LT:return a<b;case PB_LE:return a<=b;default:return -1;}}
static int pbPlanValid(const PBPlan*p){
 if(!p||!p->nodes||p->count<1||p->count>PB_MAX_NODES||!pbIndex(p->entry,p->count)||p->roles<0||p->roles>PB_MAX_ROLES||p->vars<0||p->vars>PB_MAX_VARS||p->keys<0||p->keys>64)return 0;
 for(int i=0;i<p->count;i++){const PBNode*n=&p->nodes[i];if(n->op<PB_FINISH||n->op>PB_TEST_NATIVE)return 0;
  if(n->op==PB_FINISH)continue;
  if(n->op==PB_CHOICE){if(n->nchoices<1||n->nchoices>8)return 0;for(int j=0;j<n->nchoices;j++)if(!pbIndex(n->choices[j],p->count))return 0;continue;}
  if(n->op==PB_TEST_NATIVE||n->op==PB_TEST_STATE){
   if(!pbIndex(n->yes,p->count)||!pbIndex(n->no,p->count)||n->cmp<PB_EQ||n->cmp>PB_LE)return 0;
   if(n->op==PB_TEST_NATIVE){if(!pbIndex(n->role,p->roles)||!pbIndex(n->key,p->keys)||!pbValue(n->kind,n->expected)||(n->kind==PB_BOOL&&n->cmp!=PB_EQ&&n->cmp!=PB_NE))return 0;}
   else if(!pbIndex(n->var,p->vars)||!pbValue(PB_INT,n->expected))return 0;continue;
  }
  if(!pbIndex(n->next,p->count))return 0;
  if(n->op==PB_SET&&(!pbIndex(n->var,p->vars)||!pbValue(PB_INT,n->expected)))return 0;
  if(n->op==PB_DIALOGUE&&!pbIndex(n->role,p->roles))return 0;
 }return 1;
}
static int pbStart(PBState*s,const PBPlan*p,PB64 context,const int*ids,int count){
 if(!s||!pbPlanValid(p)||!context||count!=p->roles||(count&&!ids))return 0;
 *s=(PBState){0};s->context=context;s->plan=p;s->pos=p->entry;s->waiting=-1;
 for(int i=0;i<count;i++){if(ids[i]<0){s->blocked=1;return 0;}s->pid[i]=ids[i];}return 1;
}
static int pbFail(PBState*s){if(s)s->blocked=1;return 0;}
static int pbStep(PBState*s,PBRead read,void*host,PBStage*out){
 if(!s||!out||s->blocked||s->done||!s->plan||!pbIndex(s->pos,s->plan->count)||!read)return pbFail(s);
 const PBNode*n=&s->plan->nodes[s->pos];*out=(PBStage){s->pos,n->op,-1};
 if(s->waiting>=0)return n->op==PB_CHOICE&&s->waiting==s->pos;
 if(++s->steps>PB_MAX_NODES)return pbFail(s);
 if(n->op==PB_FINISH){s->done=1;return 1;}
 if(n->op==PB_CHOICE){s->waiting=s->pos;return 1;}
 if(n->op==PB_SET){s->defined[n->var]=1;s->vars[n->var]=n->expected;}
 if(n->op==PB_TEST_NATIVE||n->op==PB_TEST_STATE){
  double value=0;
  if(n->op==PB_TEST_STATE){if(!s->defined[n->var])return pbFail(s);value=s->vars[n->var];}
  else{if(!s->pid[n->role]||++s->nonce==0)return pbFail(s);PBReceipt q={s->context,s->nonce,n->role,s->pid[n->role],n->key,n->kind,0},r={0};
   if(!read(host,&q,&r)||r.context!=q.context||r.nonce!=q.nonce||r.role!=q.role||r.pid!=q.pid||r.key!=q.key||r.kind!=q.kind||!pbValue(r.kind,r.value))return pbFail(s);value=r.value;}
  int branch=pbCompare(n->cmp,value,n->expected);if(branch<0)return pbFail(s);out->branch=branch;s->pos=branch?n->yes:n->no;return 1;
 }
 s->pos=n->next;return 1;
}
static int pbChoose(PBState*s,int choice){if(!s||s->blocked||s->done||!s->plan||s->waiting!=s->pos||!pbIndex(s->pos,s->plan->count))return pbFail(s);const PBNode*n=&s->plan->nodes[s->pos];if(n->op!=PB_CHOICE||!pbIndex(choice,n->nchoices))return pbFail(s);s->waiting=-1;s->pos=n->choices[choice];return 1;}
#endif
