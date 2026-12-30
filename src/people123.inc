#include "ordinary123.h"
static NSArray *o123illness(P q){
 NSMutableArray *a=[NSMutableArray new];
 for(int k=13;k<=20;k++)if(o123ill(k)&&has(q,k))[a addObject:@(k)];
 return fault?nil:a;
}
static void o123cure(int pid){
 P r=permit();if(!r)return;P q=person(pid);S key=speechKey(pid);
 if(!q||!key||!alive(pid)||fault)return;
 NSArray *a=o123illness(q);if(!a.count){note(fault?@"无法核对异常状态":@"未发现可移除的伤病词条",^{card(pid);});return;}
 NSMutableArray *names=[NSMutableArray new];
 for(U j=0;j<a.count;j++)[names addObject:tag([a[j]intValue])];
 Box b=box(@"消除伤病状态",fmt(@"%@ · 仅移除选中的词条，其他事件记录不变。",identity(pid)));
 for(U j=0;j<=a.count;j++){
  NSArray *targets=j==a.count?a:@[a[j]];
  if(j==a.count&&j==1)break;
  item(b,j==a.count?@"移除以上全部":fmt(@"移除 · %@",names[j]),^{
   Box c=box(@"确认消除",fmt(@"%@ · %@",identity(pid),j==a.count?[names componentsJoinedByString:@"、"]:names[j]));
   item(c,@"确认移除",^{
    if(permit()!=r||person(pid)!=q||!alive(pid)||![key isEqual:speechKey(pid)]||![a isEqual:o123illness(q)]||fault){report(@"CARE-123",@"人物或状态已变，未执行");return;}
    NSMutableArray *left=[NSMutableArray arrayWithArray:a];
    for(U i=0;i<targets.count;i++){
     int t=[targets[i]intValue];invoke(q,"removetag",1,(P[]){&t});[left removeObject:targets[i]];
     if(fault||![left isEqual:o123illness(q)]||fault){
      fault=0;
      if(person(pid)==q&&[key isEqual:speechKey(pid)]&&!fault)for(U u=0;u<=i&&!fault;u++){
       int x=[targets[u]intValue];if(!has(q,x)&&!fault)invoke(q,"addtag",1,(P[]){&x});
      }
      report(@"CARE-124",!fault&&[a isEqual:o123illness(q)]?@"移除失败，伤病词条已恢复":@"恢复未确认，请核对词条");return;
     }
    }
    card(pid);
   });item(c,@"取消",^{o123cure(pid);});finish();
  });
 }
 item(b,@"返回人物",^{card(pid);});finish();
}
static NSArray *o123keys(void){return @[@"skill0",@"skill1",@"pre",@"blacknum",@"cha"];}
static S o123text(P p){
 double a=attr(p,0),b=attr(p,1),c=attr(p,2);int black=val(p,"get_blacknum"),cha=val(p,"get_cha");
 return fault?nil:fmt(@"{\"skill0\":%.9g,\"skill1\":%.9g,\"pre\":%.9g,\"blacknum\":%d,\"cha\":%d}",a,b,c,black,cha);
}
static id o123parse(S text){
 if(!text.length||text.length>2048)return nil;
 id row=v4json([text dataUsingEncoding:4]);NSArray *keys=o123keys();
 if(!storyKeys(row,keys))return nil;
 for(int i=0;i<5;i++){
  id n=row[keys[i]];if(![n isKindOfClass:[NSNumber class]])return nil;
  double x=[n doubleValue];if(!o123valid(i,x)||(x==(int)x&&!storyInt(n,(int)x,(int)x,0)))return nil;
 }
 return row;
}
static void o123put(P p,int i,double n){
 if(i<3){float x=n;invoke(p,i==0?"set_skill0":i==1?"set_skill1":"set_pre",1,(P[]){&x});}
 else{int k=n;invoke(p,i==3?"set_blacknum":"set_cha",1,(P[]){&k});}
}
static void o123json(int pid);
static void o123change(int pid,P root,P q,S key,S before,S after){
 NSArray *keys=o123keys();id a=o123parse(before),b=o123parse(after);
 if(!a||!b){note(@"请保留五个键。前三项为 0–100，黑化为 0–100 整数，性格为 0–3 整数。",^{o123json(pid);});return;}
 NSMutableArray *changes=[NSMutableArray new];
 for(int i=0;i<5;i++)if((float)[a[keys[i]]doubleValue]!=(float)[b[keys[i]]doubleValue])[changes addObject:fmt(@"%@  %@ → %@",keys[i],a[keys[i]],b[keys[i]])];
 if(!changes.count){o123json(pid);return;}
 Box c=box(@"确认修改 · 保存后无法撤销",[changes componentsJoinedByString:@"\n"]);
 item(c,@"确认",^{
  if(permit()!=root||q!=person(pid)||![key isEqual:fmt(@"%lu/%@/%@",campaign,privateGeneration?:@"",speechKey(pid))]||![before isEqual:o123text(q)]||fault){report(@"DATA-123",@"人物、存档或原值变化，未写入");return;}
  int i=0;S finalText=nil;
  for(;i<5;i++){
   float x=[b[keys[i]]doubleValue];if((float)[a[keys[i]]doubleValue]==x)continue;
   o123put(q,i,x);if(fault)break;
   id got=o123parse(o123text(q));if(!got||(float)[got[keys[i]]doubleValue]!=x)break;
  }
  if(i==5){
   finalText=o123text(q);id result=o123parse(finalText);
   for(int k=0;k<5;k++)if(!result||fault||(float)[result[keys[k]]doubleValue]!=(float)[b[keys[k]]doubleValue]){i=4;break;}
  }
  if(i<5){
   fault=0;if(person(pid)==q&&!fault)for(int j=i;j>=0&&!fault;j--)if(![a[keys[j]]isEqual:b[keys[j]]])o123put(q,j,[a[keys[j]]doubleValue]);
   report(@"DATA-125",!fault&&[before isEqual:o123text(q)]?@"写入失败，已恢复原值":@"恢复未核实，请检查人物数据");return;
  }
  o123json(pid);
 });
 item(c,@"取消",^{o123json(pid);});finish();
}
static void o123json(int pid){
 P r=permit();if(!r)return;P q=person(pid);S who=speechKey(pid);
 if(!who||!q||fault)return;
 S key=fmt(@"%lu/%@/%@",campaign,privateGeneration?:@"",who);
S text=o123text(q);
 if(!o123parse(text)||fault){report(@"DATA-126",@"当前属性超出可编辑范围，未启用批改");return;}
 Box b=box(@"人物属性 JSON",fmt(@"%@ · 政略、军事、声望、黑化、性格\n%@",nameOf(pid),text));
 item(b,@"编辑这五项",^{ask(@"人物属性 JSON",@"保留键名，可粘贴修改后的对象。",text,NO,^(S next){o123change(pid,r,q,key,text,next);});});
 item(b,@"复制当前五项",^{UIPasteboard.generalPasteboard.string=text;o123json(pid);});
 item(b,@"返回人物",^{card(pid);});finish();
}
