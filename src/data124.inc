#include "checks125.h"
static NSArray *o124fields(void){
 return @[@"ni",@"nb",@"didsave",@"_f",@"_t",@"_l1k",@"_l1v",@"_l2k",@"_l2v",@"_r1k",@"_r1v",@"_r2k",@"_r2v",@"_w",@"_s",@"c0",@"c1",@"c2",@"c3"];
}
#include "person131.inc"
#include "rawface137.inc"
static void o124data(int pid);
// Native person.master is the canonical per-person master ID. This editor writes
// only that native property; it deliberately does not create a private relation store.
static void o124master(int pid){
 P r=permit();if(!r)return;P q=person(pid);S key=speechKey(pid);
 P cls=q?object_get_class(q):0;
 if(!q||!key||!cls||!class_get_method_from_name(cls,"get_master",0)||!class_get_method_from_name(cls,"set_master",1)||fault){report(@"JSON-M01",@"当前游戏版本未提供可核实的原生 master 读写入口，未修改。");return;}
 int old=val(q,"get_master");if(fault||old<0){fault=0;report(@"JSON-M02",@"原师尊编号读取失败，未修改。");return;}
 Box b=box(@"师尊关系 · 原生 master",fmt(@"%@ (#%d)\n当前师尊编号：%d\n输入 0 表示无师尊；输入现存人物编号可更换师尊。修改只写入当前人物的原生 master 属性，不建立独立存档。",nameOf(pid),pid,old));
 item(b,@"修改师尊编号",^{ask(@"师尊编号",@"输入 0 或一位现存人物编号；不能选择本人。",fmt(@"%d",old),YES,^(S text){
  int next=number(text,0,2147483647);P target=next>0?person(next):0;
  if(![text isEqual:fmt(@"%d",next)]||next<0||(next>0&&(!target||next==pid||!alive(next)||val(target,"get_id")!=next||boolean(invoke(target,"get_leave",0,0))||fault))){fault=0;note(@"编号无效、人物不存在、已离开或不能把自己设为师尊。",^{o124master(pid);});return;}
  if(permit()!=r||person(pid)!=q||![key isEqual:speechKey(pid)]||fault||val(q,"get_master")!=old||fault){report(@"JSON-M03",@"人物、存档或原关系已变化，未写入。");return;}
  // Reject a cycle in the master chain before touching the native property.
  NSMutableArray *seen=[NSMutableArray new];int cur=next;BOOL chainOK=YES;
  for(int depth=0;cur>0&&depth<128;depth++){
   if(cur==pid||[seen containsObject:@(cur)]){chainOK=NO;break;}
   [seen addObject:@(cur)];P ancestor=person(cur);if(!ancestor||fault||!class_get_method_from_name(object_get_class(ancestor),"get_master",0)){chainOK=NO;break;}
   cur=val(ancestor,"get_master");if(fault){chainOK=NO;break;}
   if(depth==127&&cur>0)chainOK=NO;
  }
  if(!chainOK||fault){fault=0;report(@"JSON-M04",@"师尊链存在循环、断链或无法核实的上级，未修改。");return;}
  if(permit()!=r||person(pid)!=q||val(q,"get_master")!=old||fault){report(@"JSON-M03",@"关系变化，未写入");return;}
  invoke(q,"set_master",1,(P[]){&next});int cf=fault;fault=0;
  int after=val(q,"get_master");BOOL ok=!cf&&!fault&&after==next&&permit()==r&&person(pid)==q&&[key isEqual:speechKey(pid)];
  if(!ok){fault=0;if(permit()!=r||person(pid)!=q||![key isEqual:speechKey(pid)]||fault){report(@"JSON-M06",@"人物上下文变化，未核实写入，请重新读档");return;}int restore=old;invoke(q,"set_master",1,(P[]){&restore});int restored=!fault&&val(q,"get_master")==old&&!fault;fault=0;report(@"JSON-M05",restored?@"新师尊写入未通过，原师尊已恢复。":@"写入及恢复均未核实，请勿保存并重新读取存档。");return;}
  note(fmt(@"原生 master 已回读为 %d。没有写入独立存档；请使用游戏原生保存。",next),^{o124data(pid);});
 });});
 item(b,@"返回人物数据",^{o124data(pid);});finish();
}
static void o124data(int pid){
 P r=permit();if(!r)return;P q=person(pid);S key=speechKey(pid);U run=campaign;S branch=privateGeneration;
 if(!q||!key||fault)return;
 Box b=box(fmt(@"人物 #%d 原始数据",pid),@"编号保留。修改只应用于当前游戏，随游戏自动或手动存档保存。");
 item(b,@"人物属性 · 修改五项",^{o123json(pid);});
 pairRow(@"人物 JSON",^{open131(pid,r,q,branch,run,key);},@"外貌 JSON",^{openFace137((Owner131){r,q,run,pid},branch,key);});
 item(b,@"师尊关系 · 原生 master",^{o124master(pid);});
 if(pid!=king()){
  BOOL on=[privateArray(setting(@"ZZSculpt124")) containsObject:@(pid)];
  item(b,on?@"取消个人捏脸保护标记":@"保护此人免受全局名单影响",^{
   if(permit()==r&&campaign==run&&storySameBranch(branch,privateGeneration)&&[key isEqual:speechKey(pid)]&&!fault&&o124mark(pid,!on))o124data(pid);
  });
 }
 item(b,@"返回人物",^{card(pid);});finish();
}
