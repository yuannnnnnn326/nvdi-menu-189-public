#pragma once
// Store child indices, never a cross-frame Unity object reference.
typedef struct {int pid,depth,ix[12];} ExamPath134;
typedef struct {ExamPath134 row[30];int count,nodes,buttons,disabled,error,inactive,off[30];} ExamIndex134;
// 11 means this GameObject is not one of the native exam appointment buttons.
#define EXAM134_NOT_CANDIDATE 11
static int binding138(P root,P obj,int *pid,P *button){
 P bt=component(obj,"Button");
 if(fault)return 3;
 if(!bt)return EXAM134_NOT_CANDIDATE;
 const char *cls="<>c__DisplayClass277_0";
 P target=candidateListener(bt,cls,"<showkejuface>b__1");
 if(fault)return 5;
 // Other UI buttons (including the global confirm button) are not exam cards.
 if(!target)return EXAM134_NOT_CANDIDATE;
 if(!candidateClosure(target,root,cls)||fault)return 6;
 if(!candidateInt(target,"id",pid)||*pid<=0||fault)return 7;
 P bound=dataOf(target,"p0");
 if(!bound||fault||person(*pid)!=bound||fault)return 7;
 if(dataOf(target,"a1")!=bt||fault)return 8;
 *button=bt;return 0;
}
static int identify134(P root,P obj,int *pid,P *button){
 P bt=0;int rc=binding138(root,obj,pid,&bt);if(rc)return rc;
 if(!boolean(invoke(bt,"get_enabled",0,0))||!boolean(invoke(bt,"IsInteractable",0,0))||fault)return 4;
 *button=bt;return 0;
}
static int index134(ExamIndex134 *idx,int pid,const int *path,int depth){
 if(pid<=0||depth<1||depth>12||idx->count>=30)return 0;
 for(int j=0;j<idx->count;j++)if(idx->row[j].pid==pid)return 0;
 ExamPath134 *r=&idx->row[idx->count++];r->pid=pid;r->depth=depth;
 for(int j=0;j<depth;j++)r->ix[j]=path[j];
 return 1;
}
static const ExamPath134 *path134(const ExamIndex134 *idx,int pid){
 if(idx->error)return 0;
 for(int j=0;j<idx->count;j++)if(idx->row[j].pid==pid)return &idx->row[j];
 return 0;
}
static int walk134(ExamIndex134 *idx,P root,P tr,int *steps,int depth){
 if(!tr||fault||depth>12||++idx->nodes>2400)return 1;
 P obj=invoke(tr,"get_gameObject",0,0);
 if(!obj||fault)return 2;
 if(!bdMailActive(obj)){idx->inactive++;return fault?2:0;}
 if(depth){
  int id0=0;P button=0;
  int err=identify134(root,obj,&id0,&button);
  if(err==4&&!fault){if(idx->disabled>=30)return 9;idx->buttons++;idx->off[idx->disabled++]=id0;}
  else if(err==0){idx->buttons++;if(!index134(idx,id0,steps,depth))return 9;}
  else if(err!=EXAM134_NOT_CANDIDATE||fault)return err?err:3;
 }
 int n=val(tr,"get_childCount");
 if(fault||n<0||n>256||(depth==12&&n))return 1;
 for(int j=0;j<n;j++){
  steps[depth]=j;
  P node=invoke(tr,"GetChild",1,(P[]){&j});
  int e=walk134(idx,root,node,steps,depth+1);
  if(e)return e;
 }
 return 0;
}
static P resolve134(P root,P tr,const ExamPath134 *row,int pid){
 if(!tr||!row||row->pid!=pid||row->depth<1||row->depth>12)return 0;
 for(int j=0;j<row->depth;j++){
  int ix=row->ix[j];
  if(ix<0||ix>=val(tr,"get_childCount")||fault)return 0;
  tr=invoke(tr,"GetChild",1,(P[]){&ix});if(!tr||fault)return 0;
 }
 P obj=invoke(tr,"get_gameObject",0,0),bt=0;int id0=0;
 if(!obj||fault||!bdMailActive(obj)||identify134(root,obj,&id0,&bt)||fault||id0!=pid)return 0;
 return bt;
}

static int blocked136(const ExamIndex134 *idx,int pid){
 for(int i=0;i<idx->disabled;i++)if(idx->off[i]==pid)return 1;
 return 0;
}

// level0 has one serialized inactive card. No generic fallback for hidden controls.
static int missing138(const ExamIndex134 *idx,int n,int i,int pid){
 return n==30&&i==16&&pid>0&&!idx->error&&idx->buttons==29&&idx->count+idx->disabled==29&&!blocked136(idx,pid)&&!path134(idx,pid);
}
static int exact138(P root,P obj,int pid,P *btn){
 int actual=0;P target=0;
 if(!root||!obj||fault||binding138(root,obj,&actual,&target)||fault||actual!=pid||!target)return 0;
 *btn=target;return 1;
}
