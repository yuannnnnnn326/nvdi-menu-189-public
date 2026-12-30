 Box info=box(blood?@"血脉修改":@"状态修改",@"点词条新增或移除。仅改人物的特质标记，家谱、官职和事件进度另行结算。");
 U run=campaign;S branch=privateGeneration;
 if(!world||q!=person(pid)||fault){report(@"TAG-126",@"人物已变化，请重新打开名册");return;}
 for(int k=blood?0:13;k<(blood?1:22);k++){
  if(k==0)disabled(info,@"血脉");
  if(k==1)disabled(info,@"普通特质 · 可在上一页调整");
  if(k==13)disabled(info,@"伤病与身份状态");
  BOOL current=has(q,k);S title=tag(k);
  if(fault){report(@"TAG-126",@"无法确认当前状态");return;}
  if(!edit126(k)||paused||!title.length){disabled(info,fmt(@"%@　%@",current?@"已有":@"未持有",title));continue;}
  S action=fmt(@"%@ · %@",current?@"移除":@"新增",title);
  item(info,action,^{
   Box confirm=box(fmt(@"%@ · %@",nm,action),@"仅修改此词条。血脉不改亲属关系，身份不授官，相关状态可能在月结时重新计算。建议先保存测试档。");
   item(confirm,@"确认修改",^{
    if(permit()!=world||campaign!=run||!(privateGeneration==branch||[branch isEqual:privateGeneration])||
       person(pid)!=q||![nameOf(pid)isEqual:nm]||has(q,k)!=current||fault){
     report(@"TAG-126",@"存档、人物或原状态已改变，未修改");return;
    }
    int t=k;invoke(q,current?"removetag":"addtag",1,(P[]){&t});
    if(fault||person(pid)!=q||has(q,k)==current||fault){report(@"TAG-127",@"未确认词条变化，请重新查看人物，未自动重试");return;}
    modify127(pid,blood);
   });
   closeBox(confirm,@"取消");
  });
 }
