#include "checks125.h"
// Settings stay in the menu. Candidate cards belong to the dated event.
static NSArray *o123season(int year){
 NSArray *v=privateArray(setting(@"ZZPageant124"));
 if(!v){
  NSArray *old=privateArray(setting(@"ZZPageant123"));
  if(storyArray(old,7,7))v=@[@0,old[1],old[2],old[3],old[4],@0,@[],@[]];
  else return @[@0,@(year),@3,@3,@6,@0,@[],@[]];
 }
 if(storyArray(v,7,7))v=@[v[0],v[1],v[2],v[3],v[4],v[5],v[6],@[]];
 if(!storyArray(v,8,8))return nil;
 NSMutableArray *normalized=[NSMutableArray arrayWithArray:v];
 // Historical defaults below six are migrated to the new minimum, never treated as a malformed setting.
 int legacyCount=0;if(!storyInt(normalized[4],1,100,&legacyCount))return nil;if(legacyCount<6){[normalized removeObjectAtIndex:4];[normalized insertObject:@6 atIndex:4];}
 v=[normalized copy];
 if(!storyInt(v[0],0,1,0)||!storyInt(v[1],1,2147483647,0)||
    !storyInt(v[2],1,9999,0)||!storyInt(v[3],1,12,0)||!storyInt(v[4],6,100,0)||
    !storyInt(v[5],0,2147483647,0)||!storyArray(v[6],0,100)||!storyArray(v[7],0,50))return nil;
 NSArray *generated=v[6],*existing=v[7];
 for(U i=0;i<generated.count;i++)if(!storyArray(generated[i],2,2)||!storyInt(generated[i][0],1,2147483647,0)||!storyString(generated[i][1],1,1024))return nil;
 for(U i=0;i<existing.count;i++)if(!storyArray(existing[i],2,2)||!storyInt(existing[i][0],1,2147483647,0)||!storyString(existing[i][1],1,1024))return nil;
 return v;
}
static void o123seasonPage(void);
static NSArray *o124required(void){return privateArray(setting(@"ZZSelectionParts124"))?:@[];}
static BOOL o124white(NSArray *x){return storyArray(x,4,4)&&storyInt(x[0],3,3,0)&&storyInt(x[1],0,5,0)&&storyInt(x[2],0,512,0)&&storyInt(x[3],1,1,0);}
#include "parts127.inc"
static void o124partPage(void){open127(3,3);}
static unsigned o124handle;static S o124shown;
static BOOL o124scope(StoryIdentity a,S br){return !panel&&storyCheck(a,br)&&!fault;}
static void o124close(void){if(o124handle&&o124handle==v4nDetail)v4nClose();o124handle=0;}
#include "admission146.inc"
static id o124template(int count){
 NSArray *rr=o123rules(),*sel=o124required();NSMutableArray *yes=[NSMutableArray new],*no=[NSMutableArray new];
 if(count<1||count>100||privateFault||fault)return nil;
 for(U i=0;i<sel.count;i++){
  NSArray *x=sel[i];if(!o124white(x)||[x[2]intValue]>faceMax([x[1]intValue],3)||fault||[rr containsObject:@[@3,x[1],x[2],@2]])return nil;
  int slot=[x[1]intValue],value=[x[2]intValue];Pool130 pool;
  if(!pool130(&pool,rr,3,slot,faceMax(slot,3))||!allowed130(&pool,value)||fault)return nil;
 }
 for(int j=0;j<6;j++){
  NSArray *forced=nil;BOOL hasWhite=NO;
  for(U k=0;k<sel.count;k++)if([sel[k][1]intValue]==j){if(forced)return nil;forced=sel[k];}
  for(U k=0;k<rr.count;k++){
   NSArray *x=rr[k];if(!o123match(x,3,j))continue;
   if(!storyInt(x[2],0,faceMax(j,3),0)||[x[2]intValue]>512||fault)return nil;
   if([x[3]intValue]==1)hasWhite=YES;
  }
  if(forced)[yes addObject:fmt(@"%@:%@",v7partNames()[j],forced[2])];
  for(U k=0;k<rr.count;k++){
   NSArray *x=rr[k];if(!o123match(x,3,j))continue;
   S token=fmt(@"%@:%@",v7partNames()[j],x[2]);
   if([x[3]intValue]==2)[no addObject:token];
   else if(!forced&&hasWhite&&[x[3]intValue]==1&&![no containsObject:token])[yes addObject:token];
  }
 }
 NSMutableDictionary *n=[NSMutableDictionary new];n[@"sex"]=@"male";n[@"age_min"]=@18;n[@"age_max"]=@25;n[@"count"]=@(count);n[@"allow_parts"]=yes;n[@"deny_parts"]=no;return n;
}
static void o124page(StoryIdentity a,S branch,NSArray *v,int page,int picked,S msg);
static void o124generate(StoryIdentity a,S br,NSArray *v){
 if(!o124scope(a,br)||val(a.actor,"get_age")<18||fault||v7busy||![v isEqual:o123season(a.year)]||[v[5]intValue]==a.year)return;
 if(!o124readyAt(o124journalPath())){report(@"SELECT-127",@"上次选秀未确认，未重复生成");return;}
 int total=[v[4]intValue];NSArray *existing=o124existingRows(a,total);
 if(!existing||fault||existing.count>(U)(total/2)){fault=0;report(@"SELECT-132",@"现存平民候选抽取未能核实，未生成新人");return;}
 int need=total-(int)existing.count;id n=o124template(need);NSMutableDictionary *def=[NSMutableDictionary new];def[@"global_disabled"]=@[];
 S why=n?v7preGenerate(a,def,n):@"必选部件已禁用或失效，请重选或清空。";
 if(why||fault){fault=0;report(@"SELECT-133",why?:@"本期候选生成条件未满足");return;}
 NSArray *tag0=@[@"selection124"],*season=@[fmt(@"%lu/%d/%d",a.run,a.year,a.month)];
 if(!v7journal(@"pending",a,tag0,season,existing,@"generate")){report(@"SELECT-129",@"生成记录未保存，未生成");return;}
 NSMutableArray *batch=[NSMutableArray new];v7busy=YES;BOOL ok=YES;
 @try{
  for(int j=0;j<need;j++){
   if(!o124scope(a,br)){ok=NO;break;}
   NSArray *row=v7spawnOne(a,tag0,season,batch,def,n,&why);
   if(!row||fault){ok=NO;break;}[batch addObject:row];
  }
  if(ok&&o124scope(a,br)){
   NSArray *next=@[v[0],v[1],v[2],v[3],v[4],@(a.year),[batch copy],[existing copy]];
   privateSet(setting(@"ZZPageant124"),next);
   ok=!fault&&[next isEqual:o123season(a.year)]&&(privateGeneration||[NSUserDefaults.standardUserDefaults synchronize])&&v7journal(@"complete",a,tag0,season,@[[batch copy],[existing copy]],@"generate");
  }else ok=NO;
 }@catch(id ex){ok=NO;}@finally{v7busy=NO;}
 if(!ok){fault=0;report(@"SELECT-124",fmt(@"生成未确认，已核对新人 %lu 人、现存候选 %lu 人。%@",batch.count,existing.count,why?:@"请保留记录"));return;}
 o124page(a,br,o123season(a.year),0,-1,nil);
}
static void o124page(StoryIdentity a,S branch,NSArray *v,int page,int picked,S msg){
 (void)msg;
 if(!o124scope(a,branch)||!v||val(a.actor,"get_age")<18||fault||![v isEqual:o123season(a.year)]||v4nDetail||v4nToken||v7busy){fault=0;report(@"SELECT-128",@"本期选秀条件或当前页面已变化，请返回主界面后再试。");return;}
 // First entry into the scheduled period creates the complete final candidate pool automatically.
 // No empty-existing-NPC prompt and no manual "generate" step.
 if([v[5]intValue]!=a.year){o124generate(a,branch,v);return;}

 NSArray *generated=v[6],*savedExisting=v[7];
 // A saved roster is immutable for the season, even if the next target size changes.
 NSMutableDictionary *unique141=[NSMutableDictionary new];
 for(U j=6;j<=7;j++){
  NSArray *group=v[j];
  for(U z=0;z<group.count;z++){
   id key=group[z][0];
   if(unique141[key]){report(@"SELECT-141",@"本期名单包含重复人物，未重新抽取或入宫。");return;}
   unique141[key]=@1;
  }
 }
 NSMutableArray *combined=[NSMutableArray arrayWithArray:generated];NSMutableDictionary *known=[NSMutableDictionary new];
 for(U k=0;k<generated.count;k++)known[generated[k][0]]=@1;
 // The selected subset is frozen for this year. An admitted/invalidated person disappears from the live card list,
 // but no replacement NPC is drawn into this same year's pool.
 for(U k=0;k<savedExisting.count;k++){
  NSArray *row=savedExisting[k];
  if(o124existingValid(a,row)&&!fault)[combined addObject:row];
  if(fault){fault=0;report(@"SELECT-131",@"现存候选读取异常，名单已保留。");return;}
 }
 (void)picked;
 NSMutableArray *batch=[NSMutableArray new];
 for(U z=0;z<combined.count;z++){
  NSArray *row=combined[z];
  if(v7rowValid(row,YES)&&!fault)[batch addObject:row];
  if(fault){fault=0;report(@"SELECT-131",@"人物读取异常，未重新抽取。");return;}
 }
 if(!batch.count){note(@"本期已无可选人物。",nil);return;}
 P parent=v4nTr(dataOf(a.root,"this1")),source=parent?childObj(parent,"keju"):0;
 if(!source||bdMailActive(source)||fault){fault=0;report(@"SELECT-140",@"请在科举结束后进入本期选秀。");return;}
 // This full-screen path does not use the shared dialog setup.
 // Initialize the event classes before the first swCount, including on a fresh launch.
 if(!v4nEnsure()||fault){S why=v4uiReason?:@"按钮事件未就绪";fault=0;report(@"SELECT-126",fmt(@"选秀 1A · %@。名单已保留。",why));return;}
 P o=v4nClone(source,parent,"ZZPageant140");
 if(!o||!(o124handle=v4nDetail=gchandle_new(o,0))){if(o)call(unityObj,0,"Destroy",1,(P[]){o});fault=0;report(@"SELECT-140",@"选秀页面未创建，名单已保留。");return;}
 v4nSetOwner(a,branch,o124scope);v4nDialogButtons=[NSMutableArray new];v4nFaces=[NSMutableArray new];v4nToken=[UIView new];
 BOOL ok=NO;int stage=101;
 @try{
  P t=v4nTr(o),content=childObj(t,"mask/content");if(!content||fault)return;
  stage=102;P mask=childObj(t,"mask");if(!mask||fault)return;
  stage=103;P back=childObj(t,"bts/enterbt");if(!back||fault)return;
  stage=104;P layout=component(content,"VerticalLayoutGroup");if(!layout||fault)return;
  stage=105;P scroll=component(mask,"ScrollRect");if(!scroll||fault)return;
  stage=106;P bg=component(o,"Button");if(!bg||fault)return;
  unsigned char off=0,on=1;
  stage=107;invoke(bg,"set_enabled",1,(P[]){&off});if(fault)return;
  stage=108;invoke(layout,"set_enabled",1,(P[]){&off});if(fault)return;
  stage=109;invoke(scroll,"set_vertical",1,(P[]){&on});if(fault)return;
  stage=110;invoke(scroll,"set_horizontal",1,(P[]){&off});if(fault)return;
  stage=111;if(!v4nText(o,"title/Text",@"选秀"))return;
  stage=112;if(!v4nText(back,"Text",@"返回"))return;
  stage=113;if(!v4nBind(back,v4nDialogButtons,^{o124close();}))return;
  stage=114;if(!v4nActive(back,YES))return;
  stage=2;
  P ct=v4nTr(content);int orig=val(ct,"get_childCount");
  if(fault||orig<0||orig>200)return;
  for(int z=0;z<orig;z++){P q=invoke(ct,"GetChild",1,(P[]){&z});if(!q||!v4nActive(invoke(q,"get_gameObject",0,0),NO))return;}
  float height=32+((batch.count+4)/5)*421;XY size={0,height},zero={0,0};
  invoke(ct,"set_sizeDelta",1,(P[]){&size});invoke(ct,"set_anchoredPosition",1,(P[]){&zero});
  P src=v4nResource("kejuface"),fc=rootedFaceCamera(a.root,"facecamera0");if(!src||!fc||fault)return;
  for(U z=0;z<batch.count;z++){
   stage=3;NSArray *row=batch[z];BOOL existingPick=!known[row[0]];int pid=[row[0]intValue];
   P card=v4nClone(src,ct,"ZZPageantCard"),tr=v4nTr(card);
   if(!card||!v4nRect(card,(XY){-556.f+230.f*(z%5),height*.5f-16.f-421.f*(z/5)},(XY){192,408},1))return;
   const char *hide[]={"heart","lo","text4","text5","text3a","text2",0};
   for(int k=0;hide[k];k++)if(!v4nHide(card,hide[k]))return;
   P name=childObj(tr,"namebt"),bt=childObj(tr,"bt0"),second=v4nClone(bt,tr,"ZZGuiJun"),im=childObj(tr,"Image");
   if(!second||!v4nText(name,"Text",nameOf(pid))||!v4nText(card,"text1",fmt(@"%d岁",val(person(pid),"get_age"))))return;
   P nb=component(name,"Button");if(!nb||fault)return;invoke(nb,"set_enabled",1,(P[]){&off});
   stage=4;
   for(int i=0;i<2;i++){
    int rank=i?19:6;P action=i?second:bt,button=component(action,"Button");
    if(!button||fault)return;invoke(button,"set_interactable",1,(P[]){&on});
    if(!v4nRect(action,(XY){-91,i?-151:-98},(XY){182,48},1)||!v4nText(action,"Text",i?@"纳为贵君":@"纳为侍衣")||!v4nActive(action,YES))return;
    if(!v4nBind(action,v4nDialogButtons,^{
     float *pos=unbox(invoke(scroll,"get_verticalNormalizedPosition",0,0),"Single");
     int offset=pos&&*pos>=0&&*pos<=1?(int)((1-*pos)*10000):0;
     if(fault){fault=0;return;}
    if(v7busy||!o124scope(a,branch)||val(a.actor,"get_age")<18||fault||![v isEqual:o123season(a.year)]||!v7rowValid(row,YES)||(existingPick&&!o124existingValid(a,row))||!v7journalReady()||!readyAdmission146(a,v)||!canChoose146(a,row,rank)||fault){report(@"SELECT-128",@"当前身份或上次处理结果未确认，未执行");return;}
    NSArray *pack=@[@"selection124"],*when=@[fmt(@"%d/%d",a.year,a.month)];
    if(!v7journal(@"pending",a,pack,when,@[row],@"admit")){report(@"SELECT-130",@"入宫记录未保存，未执行");return;}
    S why=nil;BOOL ok=NO;v7busy=YES;
    @try{ok=choose146(a,row,rank,&why)&&!fault&&v7journal(@"complete",a,pack,when,@[row],@"admit");}@catch(id ex){ok=NO;}@finally{v7busy=NO;}
    if(!ok){fault=0;report(@"SELECT-125",why?:@"入宫未确认，已停止重复执行");return;}
    o124close();o124page(a,branch,v,offset,-1,rank==6?@"已核实侍衣身份":@"已核实贵君身份");
    }))return;
   }
   stage=5;
   P img=component(im,"Image");if(!img||!v4nActive(card,YES))return;
   unsigned fh=gchandle_new(fc,0),ih=gchandle_new(img,0);if(!fh||!ih){if(fh)gchandle_free(fh);if(ih)gchandle_free(ih);return;}
   [v4nFaces addObject:@[@((U)fh),@((U)ih),@(pid)]];
  }
  stage=6;
  if(!v4nActive(o,YES))return;invoke(t,"SetAsLastSibling",0,0);
  float top=1-page/10000.f;invoke(scroll,"set_verticalNormalizedPosition",1,(P[]){&top});
  for(U z=0;z<v4nFaces.count;z++){NSArray *q=v4nFaces[z];P img=managed([q[1]unsignedLongValue]);int pid=[q[2]intValue];if(!img||fault)return;invoke(fc,"addface",2,(P[]){&pid,img});if(fault)return;}
  ok=!fault;
 }@finally{if(!ok){int err=fault;fault=0;o124close();fault=0;report(@"SELECT-126",fmt(@"选秀页面未就绪，阶段 %d，状态 %d。名单已保留。",stage,err));}}
}
static BOOL o124tick(void){
 if(o124handle){
  if(o124handle!=v4nDetail||panel||!v4nSame()){o124close();return NO;}
  return YES;
 }
 static double next;double now=[NSDate.date timeIntervalSinceReferenceDate];if(now<next)return NO;next=now+.6;
 if(!ready||!campaign||panel||v4nDetail||v4nToken||v7busy||privateFault||fault||!thread_current()||!privateArray(setting(@"ZZPageant124")).count)return NO;
 StoryIdentity a=storyIdentity();if(!a.root||fault)return NO;
 NSArray *v=o123season(a.year);
 if(!v||val(a.actor,"get_age")<18||fault||!o123due([v[0]intValue],[v[1]intValue],[v[2]intValue],[v[3]intValue],a.year,a.month,[v[5]intValue]))return NO;
 S k=fmt(@"%lu/%@/%d/%d",campaign,privateGeneration?:@"",a.year,a.month);
 if([k isEqual:o124shown]||find("Canvas1/keju")||fault)return NO;
 // Consume only the automatic display attempt. A manual retry still uses the season journal.
 o124shown=k;
 o124page(a,privateGeneration,v,0,-1,nil);

 return o124handle!=0;
}
static void o123seasonPage(void){
 P r=permit();if(!r)return;
 int yr=val(r,"get_year"),mo=val(r,"get_month");NSArray *v=o123season(yr);S branch=privateGeneration;U run=campaign;
 if(!v||fault||privateFault||yr<1||mo<1||mo>12){report(@"SELECT-124",@"日期或选秀设置异常，已保留原记录");return;}
 BOOL on=[v[0]intValue];int period=[v[2]intValue],month=[v[3]intValue],done=[v[5]intValue];
 void(^commit)(NSArray*)=^(NSArray *next){
  if(permit()!=r||run!=campaign||!storySameBranch(branch,privateGeneration)||yr!=val(r,"get_year")||mo!=val(r,"get_month")||![v isEqual:o123season(yr)]||fault||privateFault){report(@"SELECT-125",@"年月或资料已变，未写入");return;}
  privateSet(setting(@"ZZPageant124"),next);
  if(fault||![next isEqual:o123season(yr)]){report(@"SELECT-126",@"名单保存未确认");return;}
  o123seasonPage();
 };
 Box b=box(@"选秀设置",fmt(@"自 %@ 年起，每 %@ 年的 %@ 月举行选秀；本期最终候选总人数 %@ 人（最低6人）。现存合格平民按规则随机参与，不足部分由新人补齐。",v[1],v[2],v[3],v[4]));
 item(b,on?@"选秀 · 已开启":@"选秀 · 已关闭",^{commit(@[@(on?0:1),v[1],v[2],v[3],v[4],v[5],v[6],v[7]]);});
 NSArray *titles=@[@"",@"起始年份",@"间隔年数",@"月份",@"本期候选总人数"];
 for(int j=1;j<=4;j++)item(b,fmt(@"%@ · %@",titles[j],v[j]),^{
  int limit=j==3?12:j==4?100:9999,minimum=j==4?6:1;
  ask(titles[j],fmt(@"输入 %d–%d。候选总人数包含现存NPC和随机新人。",minimum,limit),fmt(@"%@",v[j]),YES,^(S text){
   int n=number(text,minimum,limit);if(n<minimum){o123seasonPage();return;}
   NSMutableArray *next=[NSMutableArray arrayWithArray:v];[next removeObjectAtIndex:j];[next insertObject:@(n) atIndex:j];commit(next);
  });
 });
 item(b,@"必选部件 · 各部位有白名单时仅限白名单",^{o124partPage();});
 if(on&&mo==month&&(done==yr||o123due(on,[v[1]intValue],period,month,yr,mo,done)))item(b,@"进入本期选秀页面",^{
  if(permit()!=r||campaign!=run||!storySameBranch(branch,privateGeneration)){report(@"SELECT-128",@"当前进度已变化，请重新打开选秀设置。");return;}fold();
  StoryIdentity a=storyIdentity();
  if(!a.root||a.year!=yr||a.month!=mo||fault||v4nDetail||v4nToken||v7busy||find("Canvas1/keju")||fault){fault=0;report(@"SELECT-128",@"请结束当前流程，回到主界面后再进入本期选秀。");return;}
  o124page(a,branch,v,0,-1,nil);
 });
 item(b,@"返回奏折",^{home();});finish();
}
