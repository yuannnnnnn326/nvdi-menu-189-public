// IDs and value-only presets survive ticks. Never retain a game object.
static Pool130 pools130[2][6];
static NSArray *rules130,*todo129;
static NSMutableDictionary *plans130;
static U cursor130;
static S freshBranch129;
static U freshRoot129,freshDict129,freshRun129;
static int freshKing129,stamp129,count129,applied129;
static BOOL stopFresh129,invalid130;
static double nextFresh129,refresh130;
static void resetFresh129(void){
 rules130=nil;todo129=nil;plans130=nil;freshBranch129=nil;freshRoot129=freshDict129=freshRun129=0;
 stamp129=count129=applied129=0;stopFresh129=invalid130=NO;nextFresh129=refresh130=0;cursor130=0;
}
static int date129(P r){
 int y0=val(r,"get_year"),m=val(r,"get_month");
 return !fault&&y0>0&&y0<=100000&&m>=1&&m<=12?y0*12+m:0;
}
static BOOL sameFresh129(P r,P d){
 return rules130&&freshRun129==campaign&&freshRoot129==(U)r&&freshDict129==(U)d&&freshKing129==king()&&storySameBranch(freshBranch129,privateGeneration)&&!fault;
}

static void freshTick129(P r){
 double now=[NSDate.date timeIntervalSinceReferenceDate];if(now<nextFresh129)return;
 nextFresh129=now+.4;
 if(!campaign||privateFault||panel||studio||artPick||q129||feastQueue||bdMailQueue||v7busy||v4nDetail||nativeMenuDialogActive()||slotLabLocked()||slotLabLoading||slotLabArm||fault)return;
 if(!storyStable(r)||find("Canvas1/keju")||find("Canvas/apply")||find("Canvas/gov")||find("Canvas/gov1")||find("Canvas1/info")||fault)return;
 NSArray *rr=o123rules();if(privateFault||fault)return;
 if(!rr.count){if(rules130)resetFresh129();nextFresh129=now+1;return;}
 P d=field("persons");int date=date129(r),k=king(),n=d?val(d,"get_Count"):0;
 if(!date||k<1||n<1||n>50000||fault)return;
 if(!sameFresh129(r,d)||![rules130 isEqual:rr]||date<stamp129){
  if(fault)return;
  resetFresh129();nextFresh129=now+1;
  for(int a=3;a<=4;a++)for(int j=0;j<6;j++)
   if(!pool130(&pools130[a-3][j],rr,a,j,faceMax(j,a))){invalid130=YES;return;}
  plans130=[NSMutableDictionary new];rules130=rr;freshBranch129=privateGeneration;
  freshRun129=campaign;freshRoot129=(U)r;freshDict129=(U)d;freshKing129=k;
 }
 if(stopFresh129||fault)return;
 // Finish the current pass even if another month starts during it.
 if(cursor130>=todo129.count){
  if(date==stamp129&&n==count129&&now<refresh130)return;
  NSArray *keys=revLabKeys(d,50000);
  if(keys.count!=(U)n||fault||![keys containsObject:@(k)]||field("persons")!=d||fault)return;
  todo129=keys;cursor130=0;stamp129=date;count129=n;refresh130=now+60;
  if(plans130.allKeys.count>(U)n)plans130=[NSMutableDictionary new];
 }
 NSArray *waiting=pendingBirths();if(fault||privateFault)return;
 nextFresh129=now+.04;
 for(int step=0;step<12&&cursor130<todo129.count&&!fault&&!privateFault;step++){
  NSNumber *id0=todo129[cursor130++];int pid=id0.intValue;
  if(pid<1||pid==k)continue;
  P p=person(pid);if(!p||fault||!lockAlive(p)||fault)continue;
  int cat=wearCat(pid),sex=val(p,"get_sex");if(fault||!o124adult(sex))continue;
  BOOL pending=NO;
  for(U j=0;j<waiting.count;j++){if(!storyArray(waiting[j],3,3))return;if([waiting[j][0]intValue]==pid){pending=YES;break;}}
  int stage=stage130(cat,1,0,pending,0);
  Pool130 *pool=pools130[sex-3];
  if(stage==1){
   NSMutableArray *plan=[NSMutableArray new];[plan addObject:@(sex)];
   for(int j=0;j<6;j++)[plan addObject:@(preset130(pool+j,pid,sex,j))];
   plans130[id0]=plan;continue;
  }
  if(stage!=2||cat!=sex)continue;
  NSArray *plan=plans130[id0];[plans130 removeObjectForKey:id0];
  int actual=0;NSArray *old=lockFaceValues(pid,&actual);if(old.count!=14||actual!=sex||fault)continue;
  NSMutableArray *target=[NSMutableArray new];
  for(int j=0;j<14;j++){
   int x=[old[j]intValue];
   if(j<6){
    int pre=plan.count==7&&[plan[0]intValue]==sex?[plan[j+1]intValue]:preset130(pool+j,pid,sex,j);
    x=choose130(pool+j,x,pre);if(x<0)return;
   }
   [target addObject:@(x)];
  }
  if([old isEqual:target])continue;
  S key=speechKey(pid);
  if(!key.length||fault||o124personal(pid,key)||!o124ageReady(pid,key,cat)||fault||privateFault)continue;
  if(!sameFresh129(r,field("persons"))||r!=field("root0")||person(pid)!=p||date129(r)!=date||!storyStable(r)||![rr isEqual:o123rules()]||privateFault||fault)return;
  stopFresh129=YES;
  if(o124writePlan(pid,cat,key,old,target)&&!fault&&!privateFault){applied129++;stopFresh129=NO;}
  return;
 }
}
static S freshStatus129(void){
 if(!o123rules().count)return @"名单为空，保留原有外貌。";
 if(invalid130)return @"名单无可用组合或读取失败，请检查部件。";
 if(stopFresh129)return @"写入未确认，已暂停。请核对人物和名单。";
 if(!rules130||![rules130 isEqual:o123rules()]||freshRun129!=campaign||!storySameBranch(freshBranch129,privateGeneration))return @"回到主界面后按名单检查。";
 return fmt(@"本轮更新 %d 人，幼年预选 %lu 人，待检查 %lu 人。",applied129,plans130.allKeys.count,todo129.count-cursor130);
}
