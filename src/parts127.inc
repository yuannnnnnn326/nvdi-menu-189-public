#include "logic127.h"
static void open127(int sex,int mode){
 if(!permit()||studio)return;
 NSArray *list=ids();
 for(U j=0;j<list.count&&!fault;j++){
  int pid=[list[j]intValue];P p=person(pid);
  if(!p||val(p,"get_sex")!=sex||wearCat(pid)!=sex||fault)continue;
  P face=faceOf(pid);int *f=face?ints(face,19):0;
  if(!f||f[1]!=sex||fault)continue;
  sex127=sex;mode127=mode;appearance(pid,nil,nil);
  if(studio!=pid)mode127=0;
  return;
 }
 note(@"没有可用的成人模特。",^{if(mode==3)o123seasonPage();else o123list(sex);});
}
static BOOL preview127(int pid,int slot,int value){
 if(slot<0||slot>=6||!studio||studio!=pid)return NO;
 int old=draftFace[slots[slot]];Point pos=rows.contentOffset;
 draftFace[slots[slot]]=value;painted=NO;
 parts127(pid);
 if(rows)rows.contentOffset=pos;
 if(painted&&!fault)return YES;
 draftFace[slots[slot]]=old;painted=NO;fault=0;
 parts127(pid);
 if(rows)rows.contentOffset=pos;
 note(@"预览未就绪，已恢复此前选择。",^{parts127(pid);});
 return NO;
}
static void parts127(int pid){
 int mode=mode127,sex=sex127;BOOL pick=mode==3;
 NSArray *all=o123rules(),*saved=pick?o124required():all;
 S key=setting(pick?@"ZZSelectionParts124":@"ZZLooks123"),who=studioKey,branch=privateGeneration;
 U run=campaign;P root=field("root0");
 if(!root||privateFault||fault||!mode||!who||draftFace[1]!=sex){leaveStudio();report(@"LOOK-127",@"模特或名单未就绪");return;}
 Box b=box(pick?@"选秀必选部件":@"外貌黑白名单",pick?@"每部位有白名单只选白名单，否则排除黑名单。点编号预览，勾选指定。":@"点编号预览，点方框立即保存名单。模特本人不变。");
 if(!b)return;
 BOOL(^valid)(void)=^BOOL(void){
  return permit()==root&&run==campaign&&storySameBranch(branch,privateGeneration)&&mode127==mode&&studio==pid&&
  [who isEqual:speechKey(pid)]&&[all isEqual:o123rules()]&&(!pick||[saved isEqual:o124required()])&&!fault&&!privateFault;
 };
 Action redraw=^{Point pos=rows.contentOffset;parts127(pid);if(rows)rows.contentOffset=pos;};
 item(b,@"完成并返回",^{leaveStudio();if(pick)o123seasonPage();else o123list(sex);});
 if(!pick)pairRow(mode==1?@"☑ 白名单":@"☐ 白名单",^{mode127=1;redraw();},mode==2?@"☑ 黑名单":@"☐ 黑名单",^{mode127=2;redraw();});
 else item(b,@"清空必选部件",^{if(!valid())return;privateSet(key,@[]);redraw();});
 for(int i=0;i<6;i++){
  int value=draftFace[slots[i]],max=faceMax(i,sex);
  if(fault||max<0||max>4096){fault=0;disabled(b,o123parts()[i]);continue;}
  if(pick){
   for(U t=0;t<saved.count;t++){
    NSArray *prior=saved[t];if(!o124white(prior)||[prior[1]intValue]!=i)continue;
    Pool130 pool;int value0=[prior[2]intValue];
    if(pool130(&pool,all,sex,i,max)&&allowed130(&pool,value0))continue;
    if(fault||privateFault)return;
    item(b,fmt(@"%@ %d 已不符合名单 · 取消此必选",o123parts()[i],value0),^{
     if(!valid())return;
     NSMutableArray *next=[NSMutableArray arrayWithArray:saved];[next removeObjectAtIndex:t];
     privateSet(key,next);
     if(privateFault||fault||![next isEqual:o124required()]){report(@"LOOK-127",@"未确认取消，请重新查看名单");return;}
     redraw();
    });
   }
  }
  item(b,fmt(@"%@  ·  %d      %@",o123parts()[i],value,expanded==i?@"收起":@"展开"),^{expanded=expanded==i?-1:i;firstChoice=0;redraw();});
  if(expanded!=i)continue;
  int start=firstChoice>max?0:firstChoice;
  double cell=(span-8)/3;
  for(int k=start;k<=max&&k<start+30;k++){
   double x=((k-start)%3)*(cell+4);
   NSArray *token=@[@(sex),@(i),@(k),@(pick?1:mode)];
   BOOL selected=[saved containsObject:token],black=[all containsObject:@[@(sex),@(i),@(k),@2]];
   BOOL hasWhite=NO,white=NO;
   if(pick)for(U z=0;z<all.count;z++){
    NSArray *rule=all[z];if(!o123match(rule,sex,i)||[rule[3]intValue]!=1)continue;
    hasWhite=YES;if([rule[2]intValue]==k)white=YES;
   }
   BOOL off=lock127(mode,black,hasWhite,white,k);
   UIButton *a=button(rows,fmt(k==value?@"•%d":@"%d",k),(Rect){x,y,cell*.58,42},@selector(selectRow:));
   UIButton *d=button(rows,selected?@"☑":@"☐",(Rect){x+cell*.58,y,cell*.42,42},@selector(selectRow:));
   if(k==value){a.layer.borderColor=ink(0xffd27b,1).CGColor;a.layer.borderWidth=2;}
   if(selected){d.layer.borderColor=ink(0xffd27b,1).CGColor;d.layer.borderWidth=2;d.backgroundColor=ink(0x5b4525,1);}
   if(off){a.enabled=d.enabled=NO;a.backgroundColor=d.backgroundColor=ink(0x555555,1);}
   else{
    push(a,^{if(!valid())return;preview127(pid,i,k);});
    push(d,^{
     if(!valid())return;
     NSMutableArray *next=[NSMutableArray new];
     for(U j=0;j<saved.count;j++){
      NSArray *r=saved[j];BOOL same=o123match(r,sex,i);
      if(keep127(mode,same,same&&[r[2]intValue]==k))[next addObject:r];
     }
     if(!selected)[next addObject:token];
     if(next.count>512||(!pick&&o123pick(next,sex,i,0,1)<0)||fault){note(@"名单已满或没有可用部件。",^{parts127(pid);});return;}
     privateSet(key,next);
     if(privateFault||fault||![next isEqual:(pick?o124required():o123rules())]){report(@"LOOK-127",@"名单未确认保存");return;}
     preview127(pid,i,k);
    });
   }
   if((k-start)%3==2||k==max)y+=47;
  }
  if(start>0)item(b,@"上一组",^{firstChoice=start-30;redraw();});
  if(start+30<=max)item(b,@"下一组",^{firstChoice=start+30;redraw();});
 }
 finish();
 if(!painted){drawStudio();fault=0;}
}
