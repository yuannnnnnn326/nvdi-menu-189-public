static NSArray *o123parts(void){return @[@"脸型",@"眉形",@"眼形",@"嘴形",@"前发",@"后发"];}
static NSArray *o123rules(void){return privateArray(setting(@"ZZLooks123"))?:@[];}
static BOOL o123match(NSArray *x,int sex,int slot){
 return storyArray(x,4,4)&&storyInt(x[0],sex,sex,0)&&storyInt(x[1],slot,slot,0);
}
static int o123pick(NSArray *rules0,int sex,int slot,int current,U seed){
 int max=faceMax(slot,sex);if(fault||max<0||max>4096||current<0||current>max)return -1;
 BOOL w=NO;unsigned char mode[4097]={0};
 for(U i=0;i<rules0.count;i++){
  NSArray *x=rules0[i];if(!o123match(x,sex,slot))continue;
  int k,t;if(!storyInt(x[2],0,max,&k)||!storyInt(x[3],1,2,&t)||mode[k])return -1;
  mode[k]=(unsigned char)t;if(t==1)w=YES;
 }
 if(o123accept(mode[current]==1,mode[current]==2,w))return current;
 int n=0,out=-1;
 for(int k=0;k<=max;k++)if(o123accept(mode[k]==1,mode[k]==2,w)){
  seed=seed*1664525u+1013904223u;
  if((seed>>12)%++n==0)out=k;
 }
 return out;
}
static NSArray *o123plan(NSArray *rules0,NSArray *old,int sex,U seed){
 if(!old||!lockFaceRecordOK(sex,old))return nil;
 NSMutableArray *v=[NSMutableArray new];
 for(int i=0;i<14;i++){
  int k=[old[i]intValue];
  if(i<6)k=o123pick(rules0,sex,i,k,seed+i*197);
  if(k<0||fault)return nil;[v addObject:@(k)];
 }
 return v;
}
static BOOL o124personal(int pid,S key);
static BOOL o124ageReady(int pid,S key,int sex){
 if(!o124adult(sex)||wearCat(pid)!=sex||fault)return NO;
 NSArray *v=locks[@(pid)];
 if(!v){
  NSArray *disk=privateArray(setting(@"ZZPortraitLocks"));
  for(U j=0;j<disk.count;j++)if(storyArray(disk[j],4,7)&&[disk[j][0]intValue]==pid&&[disk[j][2]isEqual:key])return NO;
  return !privateFault&&!fault;
 }
 if(lockMode(v)==2&&!protectedAge(person(pid)))return NO;
 return manualLock(pid,key,sex)==v&&!fault;
}
static void o123preview(int pid){
 if(studio!=pid||!permit()||pid==king()||!o124adult(wearCat(pid))||![studioKey isEqual:speechKey(pid)]||fault)return;
 if(!o124ageReady(pid,studioKey,draftFace[1])){report(@"LOOK-126",@"立绘年龄层或驻颜状态尚未核实，未套用");return;}
 if(o124personal(pid,studioKey)){note(@"此人已有个人捏脸保护，未套用名单。",^{appearance(pid,nil,nil);});return;}
 NSArray *rr=o123rules();int vals[6];U seed=(U)([NSDate.date timeIntervalSinceReferenceDate]*1000);
 for(int i=0;i<6;i++){
  vals[i]=o123pick(rr,draftFace[1],i,draftFace[slots[i]],seed+i*197);
  if(vals[i]<0||fault){report(@"LOOK-123",@"名单无有效候选，未改草稿");return;}
 }
 for(int i=0;i<6;i++)draftFace[slots[i]]=vals[i];
 painted=NO;
 appearance(pid,nil,nil);
}
static void o123list(int sex);
static void open127(int sex,int mode);
static BOOL o124personal(int pid,S key){
 if(!key||fault||privateFault||rawHeld137(pid))return YES;
 if([privateArray(setting(@"ZZSculpt124")) containsObject:@(pid)]||layersOf(key).count||wearSaved(key).count)return YES;
 NSArray *ears=earRecords();
 for(U i=0;i<ears.count;i++)if(storyArray(ears[i],3,3)&&[ears[i][0]isEqual:key]&&[ears[i][2]length])return YES;
 return fault||privateFault;
}
static BOOL o124writePlan(int pid,int sex,S key,NSArray *old,NSArray *target){
 if(!alive(pid)||pid==king()||![key isEqual:speechKey(pid)]||old.count!=14||target.count!=14||fault)return NO;
 int cat=wearCat(pid);if(cat!=sex||!o124adult(cat)||fault)return NO;
 int s=0;if(![old isEqual:lockFaceValues(pid,&s)]||s!=sex||fault)return NO;
 for(int j=6;j<14;j++)if(![old[j]isEqual:target[j]])return NO;
 NSArray *locked=locks[@(pid)];
 if(!o124ageReady(pid,key,sex)||!o124eligible(cat,pid==king(),o124personal(pid,key),locked!=nil,!locked||manualLock(pid,key,sex)==locked)||fault)return NO;
 BOOL changed=NO;
 if(fault||!restoreLockedFace(pid,sex,target,&changed)||fault)return NO;
 if(locked&&changed&&!commitLook124(pid,key,locked,target)){
  fault=0;if([target isEqual:lockFaceValues(pid,&s)]&&s==sex&&!fault)restoreLockedFace(pid,sex,old,&changed);
  return NO;
 }
 BOOL ok=[target isEqual:lockFaceValues(pid,&s)]&&s==sex&&!fault;
 if(ok&&changed){styleDirty=YES;staleLockedFace(field("root0"),pid);}
 return ok&&!fault;
}
static S o124revived(int pid){
 if(!alive(pid)||!o124adult(wearCat(pid))||fault)return nil;
 NSArray *rr=o123rules();if(!rr.count||fault||privateFault)return nil;
 S key=speechKey(pid);if(o124personal(pid,key))return @"已有个人外貌，未套用名单。";
 int sex=0;NSArray *old=lockFaceValues(pid,&sex);
 NSArray *v=o123plan(rr,old,sex,(U)([NSDate.date timeIntervalSinceReferenceDate]*1000)+pid);
 if(!v||fault)return @"外貌未就绪，可稍后从名单重新套用。";
 if([old isEqual:v])return nil;
 return o124writePlan(pid,sex,key,old,v)?@"已按当前名单更新外貌。":@"外貌套用未确认，请核对人物。";
}
static int o123deadCat(P p){
 if(!p||fault)return 0;int sex=val(p,"get_sex"),age=val(p,"get_age");
 if(fault||(sex!=3&&sex!=4)||age<16||has(p,23)||fault)return 0;return sex;
}
static S o123personKey(int pid,P p,BOOL dead){
 if(!dead)return speechKey(pid);
 int ownerID=king();if(!p||ownerID<=0||fault)return nil;
 originalNames=YES;S who=nil,realm=nil;
 @try{who=rootName(pid,nameOf(pid));realm=rootName(ownerID,nameOf(ownerID));}
 @finally{originalNames=NO;}
 int m=val(p,"get_birthm"),d=val(p,"get_birthd");
 return fault?nil:fmt(@"%d/%@/%d/%@/%d/%d",ownerID,realm,pid,who,m,d);
}
static BOOL o123deadHasLock(int pid){
 if(locks[@(pid)])return YES;
 NSArray *disk=privateArray(setting(@"ZZPortraitLocks"))?:@[];if(fault||privateFault)return YES;
 for(U j=0;j<disk.count;j++)if(storyArray(disk[j],4,7)&&[disk[j][0]intValue]==pid)return YES;
 return fault||privateFault;
}
static BOOL o123writeDeadPlan(int pid,S key,P expected,NSArray *old,NSArray *target){
 P q=deceased(pid);if(!q||q!=expected||pid==king()||![key isEqual:o123personKey(pid,q,YES)]||o123deadCat(q)==0||fault)return NO;
 if(o123deadHasLock(pid)||o124personal(pid,key)||fault)return NO;
 int sex=0;NSArray *actual=lockFaceValues(pid,&sex);
 if(!actual||sex!=o123deadCat(q)||![actual isEqual:old]||!lockFaceRecordOK(sex,target)||fault)return NO;
 for(int j=6;j<14;j++)if(![old[j]isEqual:target[j]])return NO;
 BOOL changed=NO;if(!restoreLockedFace(pid,sex,target,&changed)||fault)return NO;
 int afterSex=0;NSArray *after=lockFaceValues(pid,&afterSex);
 BOOL ok=deceased(pid)==q&&[key isEqual:o123personKey(pid,q,YES)]&&afterSex==sex&&[after isEqual:target]&&!fault;
 if(!ok){fault=0;BOOL rolled=NO;restoreLockedFace(pid,sex,old,&rolled);fault=0;return NO;}
 if(changed){styleDirty=YES;staleLockedFace(field("root0"),pid);}
 return !fault;
}
static void o123apply(int sex,S query,int page){
 P r=permit();if(!r)return;NSArray *rules0=o123rules(),*live=ids(),*allKeys=revLabKeys(field("persons"),5000);S branch=privateGeneration;U run=campaign;
 if(!live||!allKeys||fault||privateFault){report(@"LOOK-127",@"在世或已故人物索引未能完整读取，未执行");return;}
 NSMutableArray *people=[NSMutableArray arrayWithArray:live];NSMutableDictionary *seen=[NSMutableDictionary new];
 for(U j=0;j<live.count;j++)seen[live[j]]=@1;
 for(U j=0;j<allKeys.count;j++){
  int pid=[allKeys[j]intValue];if(pid<=0||pid==king()||seen[@(pid)])continue;
  P dead=deceased(pid);if(fault){report(@"LOOK-127",@"已故人物索引读取异常，未执行");return;}
  if(dead){[people addObject:@(pid)];seen[@(pid)]=@1;}
 }
 NSMutableArray *batch=[NSMutableArray new];int skip=0;U seed=(U)([NSDate.date timeIntervalSinceReferenceDate]*1000);
 for(U j=0;j<people.count;j++){
  int pid=[people[j]intValue];P q=person(pid);BOOL dead=NO;
  if(!q&&!fault){q=deceased(pid);dead=q!=0;}
  if(!q||fault){report(@"LOOK-127",fmt(@"人物 #%d 的身份或立绘对象无法核实，未执行",pid));return;}
  int cat=dead?o123deadCat(q):wearCat(pid);if(fault){report(@"LOOK-127",fmt(@"人物 #%d 的成人分类读取失败，未执行",pid));return;}if(cat!=sex)continue;
  S key=o123personKey(pid,q,dead);if(!key||fault){skip++;fault=0;continue;}
  if(dead?o123deadHasLock(pid):!o124ageReady(pid,key,sex)){skip++;fault=0;continue;}
  if(o124personal(pid,key)||fault){skip++;fault=0;continue;}
  int actualSex=0;NSArray *old=lockFaceValues(pid,&actualSex);NSArray *v=old&&actualSex==sex?o123plan(rules0,old,sex,seed+pid):nil;
  if(!v||fault){skip++;fault=0;continue;}
  if([old isEqual:v])continue;
  [batch addObject:@[@(pid),key,old,v,@(dead),@((U)q)]];
 }
 if(fault||privateFault){report(@"LOOK-127",@"人物核对中断，未应用任何人物");return;}
 NSMutableArray *visible=[NSMutableArray new];
 for(U j=0;j<batch.count;j++){
  NSArray *x=batch[j];int pid=[x[0]intValue];S nm=nameOf(pid);S idText=fmt(@"%d",pid),hashText=fmt(@"#%d",pid);
  if(query.length&&![nm localizedCaseInsensitiveContainsString:query]&&![idText containsString:query]&&![hashText containsString:query])continue;
  [visible addObject:x];
 }
 int pageSize=6;int pages=(int)((visible.count+pageSize-1)/pageSize);if(page<0||page>=pages)page=0;
 Box c=box(@"核对成人立绘",fmt(@"%@ · 待应用 %lu 人，跳过 %d 人。应用至全部会处理所有待应用人物，不受搜索筛选影响。已故人物仅处理仍有可核实成人立绘、无个人定制及驻颜锁的人物。",sex==3?@"男性":@"女性",batch.count,skip));
 if(!c)return;
 input=[UITextField new];input.frame=(Rect){0,y,span-78,42};input.backgroundColor=ink(0xffeed3,1);input.textColor=ink(0x4f1b11,1);input.textAlignment=1;input.clearButtonMode=1;input.font=[UIFont systemFontOfSize:16 weight:0];input.text=query?:@"";input.placeholder=@"搜索姓名或人物编号";line(input,0xd5a060,5);[rows addSubview:input];
 rowButton(@"搜索",span-72,72,^{S q=input.text?:@"";[panel endEditing:YES];o123apply(sex,q,0);});y+=48;
 pairRow(@"应用至全部",^{
  if(!batch.count||permit()!=r||campaign!=run||!storySameBranch(branch,privateGeneration)||![rules0 isEqual:o123rules()]||privateFault||fault)return;
  U done=0;for(;done<batch.count;done++){
   NSArray *x=batch[done];int pid=[x[0]intValue];BOOL dead=[x[4]boolValue];P expected=(P)[x[5]unsignedLongValue];
   if(permit()!=r||field("root0")!=r||campaign!=run||!storySameBranch(branch,privateGeneration)||![rules0 isEqual:o123rules()]||privateFault||fault)break;
   BOOL ok=dead?o123writeDeadPlan(pid,x[1],expected,x[2],x[3]):o124writePlan(pid,sex,x[1],x[2],x[3]);
   if(!ok)break;
  }
  styleDirty=YES;fault=0;
  note(fmt(@"回读确认 %lu / %lu 人。%@",done,batch.count,done<batch.count?@"中途身份、立绘或写入状态变化，已停止；已完成部分保留。":@""),^{o123list(sex);});
 },@"返回",^{o123list(sex);});
 if(!visible.count)disabled(c,query.length?@"没有匹配的待应用人物。":@"没有需要应用的成人立绘。");
 for(U j=(U)page*pageSize;j<visible.count&&j<(U)(page+1)*pageSize;j++){
  NSArray *x=visible[j];int pid=[x[0]intValue];S nm=nameOf(pid);S label=fmt(@"排除此人并保护 · %@ #%d%@",nm,pid,[x[4]boolValue]?@" · 已故":@"");
  item(c,label,^{
   if(permit()!=r||campaign!=run||!storySameBranch(branch,privateGeneration)||fault)return;
   BOOL dead=[x[4]boolValue];P fresh=dead?deceased(pid):person(pid);
   if(!fresh||fault||(U)fresh!=[x[5]unsignedLongValue]||![x[1]isEqual:o123personKey(pid,fresh,dead)]||fault){note(@"人物已变化，请重新核对。",^{o123list(sex);});return;}
   if(o124mark(pid,YES))o123apply(sex,query,0);
  });
 }
 if(page)item(c,@"上一页",^{o123apply(sex,query,page-1);});
 if((page+1)*pageSize<visible.count)item(c,@"下一页",^{o123apply(sex,query,page+1);});
 if(query.length)item(c,@"清除搜索",^{o123apply(sex,@"",0);});
 finish();
}
static S freshStatus129(void);
static void o123list(int sex){
 if(!permit())return;
 Box b=box(@"外貌黑白名单",fmt(@"%@ · 保存名单即全局生效。现有及新成人会复查，幼年保留童颜。定制及排除者受保护。",sex==3?@"男性":@"女性"));
 item(b,sex==3?@"切换至女性":@"切换至男性",^{o123list(7-sex);});
 item(b,@"展开部件 · 模特预览",^{open127(sex,1);});
 disabled(b,freshStatus129());
 item(b,@"核对并应用成人立绘",^{o123apply(sex,@"",0);});
 item(b,@"返回奏折",^{home();});finish();
}
