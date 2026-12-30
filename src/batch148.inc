// Original buttons only. Exam in one synchronous batch, impeachment paced separately. Never retain a managed object for dereference.
#include "batch129.h"
static struct {U run,root,page,list; int year,month,k,n,pos,done,exam,hp;double next,until;} b129;
static NSArray *q129;
static S branch129,audit129Reason;
static P examPage129(P r){
 P canvas=dataOf(r,"this1"),tr=canvas?invoke(canvas,"get_transform",0,0):0;
 P page=tr?childObj(tr,"keju"):0;
 return bdMailActive(page)&&!fault?page:0;
}
static P impeach129(void){
 P g=field("apply");
 if(!g||fault||array_object_header_size()!=32||strcmp(class_get_name(object_get_class(g)),"List`1[]")||array_length(g)<5||array_length(g)>10)return 0;
 return ((P*)((char*)g+32))[0];
}
static P list129(P r,int exam){
 P l=exam?dataOf(r,"keju"):impeach129();
 return l&&!fault&&!strcmp(class_get_name(object_get_class(l)),"List`1")?l:0;
}
static BOOL clear129(void){
 const char *paths[]={"Canvas1/yesorno","Canvas1/yesornowithbt","Canvas1/yesornowithrect","Canvas1/info","Canvas1/config","Canvas1/enterwithbt","Canvas1/punish","Canvas/infotoface",0};
 for(int i=0;paths[i];i++)if(find(paths[i])||fault)return NO;
 return !bdMailQueue&&!feastQueue&&!privateFault&&!slotLabLocked()&&!UIApplication.sharedApplication.applicationState;
}
#include "exam133.h"
#include "exam134.h"
static ExamIndex134 roster134;
static BOOL fullPage136;
static P content134(P page){
 P tr=invoke(page,"get_transform",0,0);
 P content=tr?childObj(tr,"mask/content"):0;
 return bdMailActive(content)&&!fault?invoke(content,"get_transform",0,0):0;
}
// Validate the original hidden row before activation and again before dispatch.
// Restore in the same frame: face16 and face17 share the same layout position.
static int card138(P r,P page,P l,int pid,int press){
 P content=content134(page),group=content?childObj(content,"c2"):0;
 if(!bdMailActive(group)||fault)return 13;
 P face=childObj(invoke(group,"get_transform",0,0),"face16");
 if(!face||fault||boolean(invoke(face,"get_activeSelf",0,0))||fault)return 14;
 P obj=childObj(invoke(face,"get_transform",0,0),"bt0"),bt=0;
 if(!obj||fault||!boolean(invoke(obj,"get_activeSelf",0,0))||fault||!exact138(r,obj,pid,&bt))return 15;
 int rc=16;unsigned char yes=1,no=0;
 @try{
  invoke(face,"SetActive",1,(P[]){&yes});
  int id0=0;P fresh=0;
  if(!fault&&bdMailActive(obj)&&!identify134(r,obj,&id0,&fresh)&&id0==pid&&fresh==bt&&!fault&&
     !busy(r)&&clear129()&&field("root0")==r&&examPage129(r)==page&&list129(r,1)==l&&
     val(l,"get_Count")==30&&rel(l,"get_Item",16)==pid&&!fault){
   rc=0;
   if(press){
    P who=person(pid);int job=who?val(who,"get_job"):-1;
    if(!who||fault||job==199)rc=17;
    else{
     rc=18;invoke(bt,"Press",0,0);
     if(!fault&&person(pid)==who&&examPage129(r)==page&&existsUnity(bt)&&!fault&&
        receipt129(1,job,val(who,"get_job"),1,!boolean(invoke(bt,"IsInteractable",0,0)),0)&&!fault)rc=0;
    }
   }
  }
 }@catch(id ex){if(!rc)rc=16;}
 @finally{
  fault=0;
  if(existsUnity(face)&&!fault)invoke(face,"SetActive",1,(P[]){&no});else rc=19;
  if(fault||boolean(invoke(face,"get_activeSelf",0,0))||fault)rc=19;
 }
 generalTraceNote(@"exam138.card",fmt(@"press=%d result=%d",press,rc));return rc;
}
static void fail134(int code,int row,int pid){
 S why=code==5?(candidateReason?:@"监听未核实"):code==9?@"同一人物重复或人数超限":code==12?@"页面复核时名单变化":code==10?(blocked136(&roster134,pid)?@"此人除为翰林按钮已禁用":fmt(@"未核实此人除为翰林按钮，整页核对 %d，隐藏分支 %d，未执行",fullPage136,roster134.inactive)):code==7?@"人物对象与按钮不符":code==8?@"除为翰林按钮不符":code==6?@"所属页面不符":@"卡片结构未核实";
 if(code>=13)why=code==13?@"科举分组不可用":code==14?@"卡片显示状态变化":code==15?@"除为翰林操作与本人不符":code==19?@"卡片未恢复":@"原版除为翰林操作不可用";
 S detail=fmt(@"K02-%02d · 名单序号 %d · 人物ID %d · 按钮 %d / 可用 %d / 灰色 %d · %@",code,row,pid,roster134.buttons,roster134.count,roster134.disabled,why);
 generalTraceNote(@"exam134.check",detail);fault=0;note(detail,nil);
}
// Read only the active subtree of the detail action. Never select a sibling by text.
static void auditText148(P obj,int depth,int *budget,S *out){
 if(!obj||fault||!*budget||depth>4){*budget=-1;return;}
 if(*budget<0||!bdMailActive(obj)||fault)return;
 --*budget;
 if(depth&&component(obj,"Button"))return;
 P t=component(obj,"Text");
 if(!t&&tmpImage&&!fault)t=typed(obj,class_from_name(tmpImage,"TMPro","TextMeshProUGUI"));
 if(t&&!fault){
  S part=asText(invoke(t,"get_text",0,0));
  if(part.length>128){*budget=-1;return;}
  if(part.length)*out=[*out stringByAppendingString:part];
 }
 P tr=invoke(obj,"get_transform",0,0);int n=val(tr,"get_childCount");
 if(fault||n<0||n>*budget){*budget=-1;return;}
 for(int j=0;j<n&&!fault&&*budget>=0;j++){
  int k=j;P child=invoke(tr,"GetChild",1,(P[]){&k});
  auditText148(invoke(child,"get_gameObject",0,0),depth+1,budget,out);
 }
}
static P investigate129(P r,int i,P row){
 audit129Reason=@"A05-D01 detail";
 P d=childObj(invoke(r,"get_transform",0,0),"applydetail");
 if(!bdMailActive(d)||fault)return 0;
 audit129Reason=@"A05-D02 detail button";
 P obj=childObj(invoke(d,"get_transform",0,0),"bt2"),bt=usable(obj);
 if(!bt||fault)return 0;
 audit129Reason=@"A05-D03 disabled";
 if(!boolean(invoke(bt,"get_enabled",0,0))||fault)return 0;
 audit129Reason=@"A05-D04 label";
 S label=@"";int budget=32;
 auditText148(obj,0,&budget,&label);
 if(fault||budget<0||!auditLabel148(label.UTF8String)){
  audit129Reason=fmt(@"A05-D04 彻查文字未核实（长度 %lu，节点 %d，状态 %d）",label.length,32-budget,fault);return 0;
 }
 audit129Reason=@"A05-D05 listener";
 const char *cls="<>c__DisplayClass172_0";P t=candidateListener(bt,cls,"<showapplyd>b__10");
 if(!t||fault)return 0;
 audit129Reason=@"A05-D06 closure";
 if(!candidateClosure(t,r,cls)||fault)return 0;
 audit129Reason=@"A05-D07 arguments";
 int n=-1,j=-1;
 if(!candidateInt(t,"n",&n)||n||!candidateInt(t,"j",&j)||j!=i||dataOf(t,"content")!=row||fault)return 0;
 audit129Reason=@"A05-D00 listener verified";
 return bt;
}
static void end129(S msg){
 int done=b129.done,total=(int)q129.count;
 q129=nil;branch129=nil;fault=0;
 if(!panel&&!UIApplication.sharedApplication.applicationState)note(fmt(@"%@ · 已核实 %d/%d\n%@",b129.exam?@"除为翰林":@"弹劾彻查",done,total,msg),nil);
}
static void begin129(int exam){
 P r=0;if(q129)return;
 int reason=batchReady133(&r,exam);
 if(exam)generalTraceNote(@"exam133.begin",fmt(@"gate=%d",reason));
 if(reason){note(exam?fmt(@"K10-%d 科举现场暂未通过核对，未任命。",reason):@"当前流程忙，请先结束其他操作。",nil);return;}
 P page=exam?examPage129(r):bdMailPage(r),l=page?list129(r,exam):0;
 int n=l?val(l,"get_Count"):0;
 if(!valid129(0,n,exam)||fault){note(exam?@"请停在新科进士页。":@"请先进入批奏，关闭详情并展开弹劾。",nil);return;}
 if(exam){
  fullPage136=NO;roster134=(ExamIndex134){0};candidateReason=nil;
  int steps[12]={0};P tr=content134(page);
  roster134.error=walk134(&roster134,r,tr,steps,0);
  if(roster134.error||fault){fail134(roster134.error?:1,0,0);return;}
  generalTraceNote(@"exam134.scan",fmt(@"rows=%d buttons=%d verified=%d disabled=%d",n,roster134.buttons,roster134.count,roster134.disabled));
 }
 NSMutableArray *a=[NSMutableArray new];NSMutableDictionary *seen=[NSMutableDictionary new];
 for(int i=0;i<n;i++){
  if(exam){
   int pid=rel(l,"get_Item",i);P p=person(pid);
   if(!p||pid==king()||seen[@(pid)]||fault){note(@"K01 候选身份异常，未操作。",nil);return;}
   seen[@(pid)]=@1;int job=val(p,"get_job");
   if(!fault&&job==199)continue;
   if(!fault&&!path134(&roster134,pid)&&!fullPage136&&!blocked136(&roster134,pid)){
    // Rebuild from a single root and verify all prior rows before queueing anything.
    int steps[12]={0};ExamIndex134 all={0};
    P top=invoke(page,"get_transform",0,0);
    int e=walk134(&all,r,top,steps,0);
    if(e||fault){fail134(e?:1,i+1,pid);return;}
    for(int j=0;j<roster134.count;j++)if(!path134(&all,roster134.row[j].pid)){fail134(12,i+1,pid);return;}
    roster134=all;fullPage136=YES;
    generalTraceNote(@"exam136.page",fmt(@"rows=%d verified=%d inactiveBranches=%d",n,all.count,all.inactive));
   }
   if(fault||!path134(&roster134,pid)){
    if(fault||!missing138(&roster134,n,i,pid)){fail134(10,i+1,pid);return;}
    int rc=card138(r,page,l,pid,0);if(rc||fault){fail134(rc?:16,i+1,pid);return;}
   }
   [a addObject:@[@(i),@((U)p),@(pid),@(job)]];
  }else{
   P row=bdMailContent(l,i);
   if(!row||fault||array_length(row)>256){note(@"A01 弹劾条目异常，未操作。",nil);return;}
   if(!array_length(row))continue;
   int *v=ints(row,1);if(!v||fault){note(@"A02 弹劾读取失败。",nil);return;}
   NSMutableArray *copy=[NSMutableArray new];for(U j=0;j<array_length(row);j++)[copy addObject:@(v[j])];
   [a addObject:@[@(i),@((U)row),copy]];
  }
 }
 if(!a.count){note(@"没有待处理项。",nil);return;}
 b129=(__typeof__(b129)){.run=campaign,.root=(U)r,.page=(U)page,.list=(U)l,.year=val(r,"get_year"),.month=val(r,"get_month"),.k=king(),.n=n,.exam=exam,.hp=val(r,"get_hp"),.until=[NSDate.date timeIntervalSinceReferenceDate]+120};
 if(fault||(!exam&&b129.hp<=0)){note(@"状态异常或精力不足，未操作。",nil);return;}
 branch129=privateGeneration;q129=a;bdMailDetach();feastDetach();fold();
}
static BOOL match129(P row,NSArray *snap){
 if(!row||fault||array_length(row)!=snap.count)return NO;
 int *v=ints(row,1);if(!v||fault)return NO;
 for(U j=0;j<snap.count;j++)if(v[j]!=[snap[j]intValue])return NO;
 return YES;
}
static void stepOne140(void){
 double now=[NSDate.date timeIntervalSinceReferenceDate];
 if(panel||now>b129.until){end129(@"已中止。");return;}
 if(now<b129.next)return;
 P r=0;int exam=b129.exam;
 int reason=batchReady133(&r,exam);
 if(exam)generalTraceNote(@"exam133.step",fmt(@"gate=%d index=%d done=%d",reason,b129.pos,b129.done));
 if(reason||(U)r!=b129.root||campaign!=b129.run||!storySameBranch(branch129,privateGeneration)||king()!=b129.k||val(r,"get_year")!=b129.year||val(r,"get_month")!=b129.month||!clear129()||fault){end129(exam&&reason?fmt(@"K11-%d 科举现场变化，停止。",reason):@"B01 当前局或界面变化，停止。");return;}
 P page=exam?examPage129(r):bdMailPage(r),l=list129(r,exam);
 if((U)page!=b129.page||(U)l!=b129.list||val(l,"get_Count")!=b129.n||fault){end129(@"B02 列表已变化，停止。");return;}
 NSArray *x=q129[b129.pos];int i=[x[0]intValue];U saved=[x[1]unsignedLongValue];
 if(!valid129(i,b129.n,exam)){end129(@"B03 索引变化。");return;}
 if(exam){
  int pid=[x[2]intValue],job=[x[3]intValue];P p=person(pid);
  if((U)p!=saved||rel(l,"get_Item",i)!=pid||val(p,"get_job")!=job||fault){end129(@"K03 候选已变化。");return;}
  if(missing138(&roster134,b129.n,i,pid)){
   int rc=card138(r,page,l,pid,1);
   if(rc||fault){end129(fmt(@"K13-%d 除为翰林结果未确认，未重试。",rc));return;}
  }else{
  P bt=resolve134(r,fullPage136?invoke(page,"get_transform",0,0):content134(page),path134(&roster134,pid),pid);
  if(!bt||fault||busy(r)||!clear129()||field("root0")!=r||examPage129(r)!=page||list129(r,1)!=l||fault){end129(@"K04 按钮已变化。");return;}
  invoke(bt,"Press",0,0);
  P fresh=fault?0:person(pid);
  generalTraceNote(@"exam134.press",fmt(@"slot=%d active=%d fault=%d",i+1,fresh==p,fault));
  if(fault||fresh!=p||examPage129(r)!=page||!existsUnity(bt)||fault||!receipt129(1,job,val(fresh,"get_job"),1,!boolean(invoke(bt,"IsInteractable",0,0)),0)||fault){end129(@"K05 任命结果待核对，未重试。");return;}
  }
 }else{
  int g=0,hp=val(r,"get_hp");P row=bdMailContent(l,i);
  if(hp<=0||hp!=b129.hp||fault){end129(@"A03 精力不足或已变化。");return;}
  if(bdMailDB()&&!fault){b129.next=now+.25;return;}
  P obj=childObj(invoke(page,"get_transform",0,0),fmt(@"content/bg0/bt%d",i).UTF8String);
  if(fault||(U)row!=saved||!match129(row,x[2])||!usable(obj)||fault){end129(@"A04 请展开弹劾并检查条目。");return;}
  invoke(r,"showapplyd",2,(P[]){&g,&i});
  P bt=fault?0:investigate129(r,i,row);
  if(!bt||fault){end129(fmt(@"%@，未点击。",audit129Reason?:@"A05-D00 listener unavailable"));return;}
  S a05=@"A05-D00 ready";
  if(!clear129()||fault)a05=@"A05-D08 operation state";
  else if(field("root0")!=r||fault)a05=@"A05-D09 game root";
  else if(!bdMailActive(page)||fault)a05=@"A05-D10 apply page";
  else if(!bdMailActive(childObj(invoke(r,"get_transform",0,0),"applydetail"))||fault)a05=@"A05-D11 detail closed";
  else if(!bdMailApplyOwner(r,page)||fault)a05=@"A05-D12 apply owner";
  else if(impeach129()!=l||fault)a05=@"A05-D13 native list";
  else if(bdMailContent(l,i)!=row||!match129(row,x[2])||fault)a05=@"A05-D14 row changed";
  else if(val(r,"get_hp")!=hp||fault)a05=@"A05-D15 energy changed";
  if(![a05 isEqual:@"A05-D00 ready"]){end129(fmt(@"%@，未点击。",a05));return;}
  invoke(bt,"Press",0,0);
  P after=!fault&&impeach129()==l?bdMailContent(l,i):0;
  if(!after||fault||!receipt129(0,hp,val(r,"get_hp"),val(l,"get_Count")==b129.n,0,array_length(after)==0)||fault){end129(@"A06 条目或精力回读异常，未重试。");return;}
  b129.hp--;
 }
 b129.done++;b129.pos++;b129.next=exam?0:now+.4;
 if(b129.pos==(int)q129.count)end129(exam?@"请核对置灰情况，再手动点原版确定。":@"每条已核对清空和精力减一。");
}

static void step129(void){
 if(!q129)return;
 if(!b129.exam){stepOne140();return;}
 // All exam receipts must be synchronous. Do not replay an uncertain result.
 int limit=(int)q129.count;
 if(limit<1||limit>30){end129(@"科举人数变化，已停止。");return;}
 @try{
  for(int k=0;k<limit&&q129;k++){
   int prev=b129.pos;
   stepOne140();
   if(q129&&b129.pos!=prev+1){end129(@"科举进度未确认，已停止。");return;}
  }
  if(q129)end129(@"科举名单未完成，已停止。");
 }@catch(id ex){if(q129)end129(@"科举操作异常，未重试。");}
}
