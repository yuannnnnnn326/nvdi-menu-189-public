
// apply300: exact group3 Int32[2]{0,personID}, native shownext1 F97984..F979D4.
// showapplyd(3,index) bt1 listener b__6 D40658. Core acceptance DEC6A0
// sets flags["feast"+person.job] (original acceptance); no HP deduction.
// Do NOT Press the generic listener: final clearapply3 can refuse other requests.
// Execute its verified target-only original acceptance and native row removal instead.
static UIButton *feastBadge;
static P feastRoot,feastList;
static U feastRun;
static int feastKing,feastYear,feastMonth,feastDone,feastPos;
static S feastKey,feastBranch;
static double feastNext;
static P feastUncertainList,feastUncertainContent;
static U feastUncertainRun;
static S feastUncertainBranch;
static int feastUncertainIx;
static BOOL feastRetryBlocked(P list){
 if(!feastUncertainContent)return NO;
 if(campaign==feastUncertainRun&&(privateGeneration==feastUncertainBranch||[privateGeneration isEqual:feastUncertainBranch])&&list==feastUncertainList&&bdMailContent(list,feastUncertainIx)==feastUncertainContent&&!fault)return YES;
 if(fault)return YES;
 feastUncertainContent=feastUncertainList=0;feastUncertainBranch=nil;return NO;
}
static void feastDetach(void){[feastBadge removeFromSuperview];feastBadge=nil;}
static P feastGroup(void){
 P apply=field("apply");if(!apply||fault||array_object_header_size()!=32||strcmp(class_get_name(object_get_class(apply)),"List`1[]")||array_length(apply)<5||array_length(apply)>10)return 0;
 P list=((P*)((char*)apply+32))[3];if(!list||fault||strcmp(class_get_name(object_get_class(list)),"List`1"))return 0;
 int n=val(list,"get_Count");return !fault&&n>=0&&n<=20000?list:0;
}
static BOOL feastContent(P a,int *pid){
 if(!a||array_length(a)!=2)return NO;
 int *x=ints(a,2);if(!x||x[0]!=0||x[1]<=0)return NO;
 *pid=x[1];return YES;
}
static P feastRow(P page,int ix){P tr=invoke(page,"get_transform",0,0);return tr?childObj(tr,fmt(@"content/bg3/bt%d",ix).UTF8String):0;}
static NSArray *feastCollect(P page,P list){
 int n=val(list,"get_Count"),k=king();mailCollectReason[0]=@"C01 list/count/king";if(fault||n<0||n>20000||k<=0)return nil;
 NSMutableArray *q=[NSMutableArray new];int shape=0,wrong=0,missing=0,rows=0,keys=0;
 for(int i=0;i<n;i++){
  P a=bdMailContent(list,i);if(!a||fault){mailCollectReason[0]=fmt(@"C02 invalid item index=%d count=%d",i,n);return nil;}
  int pid=0;if(!feastContent(a,&pid)||pid==k){wrong++;continue;}shape++;
  P p=person(pid);if(!p||fault){missing++;fault=0;continue;}
  P row=feastRow(page,i);if(!row||fault){rows++;fault=0;continue;}
  S key=speechKey(pid);int job=val(p,"get_job");if(!key||fault||job<0){keys++;fault=0;continue;}
  [q addObject:@[@(i),@(pid),@(job),key,@((U)a)]];
 }
 mailCollectReason[0]=fmt(@"C00 total=%d exact=%d excluded=%d personMissing=%d rowMissing=%d keyJobMissing=%d eligible=%lu",n,shape,wrong,missing,rows,keys,q.count);
 return !fault&&feastGroup()==list&&val(list,"get_Count")==n?q:nil;
}
static P feastConfirmButton(P r,int ix,P content){return mailConfirmButton(r,ix,content,3);}
static NSArray *feastSnapshot(P list){
 int n=val(list,"get_Count");if(fault||n<0||n>20000)return nil;
 NSMutableArray *out=[NSMutableArray new];
 for(int i=0;i<n;i++){@autoreleasepool{
  P a=bdMailContent(list,i);if(!a||fault)return nil;
  unsigned count=array_length(a);if(count>64)return nil;
  int *v=count?ints(a,count):0;if(count&&!v)return nil;
  NSMutableArray *values=[NSMutableArray new];for(unsigned k=0;k<count;k++)[values addObject:@(v[k])];
  [out addObject:@[@((U)a),values]];
 }}
 return !fault&&feastGroup()==list&&val(list,"get_Count")==n?out:nil;
}
static BOOL feastSameExcept(P list,NSArray *prior,int target,P empty){
 NSArray *now=feastSnapshot(list);if(!now||now.count!=prior.count||fault)return NO;
 for(U i=0;i<now.count;i++){
  if((int)i==target&&empty){NSArray *row=now[i];if([row[0]unsignedLongValue]!=(U)empty||[(NSArray*)row[1] count]!=0)return NO;}
  else if(![now[i]isEqual:prior[i]])return NO;
 }
 return YES;
}
static void feastStop(S why,BOOL alert){
 int done=feastDone,total=(int)feastQueue.count;
 feastQueue=nil;feastKey=feastBranch=nil;feastRoot=feastList=0;feastDone=feastPos=0;feastDetach();fault=0;
 if(alert)note(fmt(@"宫宴请求：已确认同意 %d 条，剩余 %d 条。%@",done,total-done,why?:@""),nil);
}
static BOOL feastWorld(P r){
 return r&&r==feastRoot&&campaign==feastRun&&(privateGeneration==feastBranch||[privateGeneration isEqual:feastBranch])&&king()==feastKing&&val(r,"get_year")==feastYear&&val(r,"get_month")==feastMonth&&[feastKey isEqual:speechKey(feastKing)]&&feastGroup()==feastList&&!fault;
}
static void feastStep(void){
 if(!feastQueue)return;
 if(UIApplication.sharedApplication.applicationState||panel||artPick||bdMailQueue){feastStop(nil,NO);return;}
 double now=[NSDate.date timeIntervalSinceReferenceDate];if(now<feastNext)return;
 fault=0;P r=field("root0"),page=bdMailPage(r);
 if(!page||!feastWorld(r)||bdMailDB()){feastStop(@"已离开当前来信页面或本局状态变化，停止。",YES);return;}
 if(feastPos>=(int)feastQueue.count){feastStop(@"批量同意完成。",YES);return;}
 NSArray *q=feastQueue[feastPos];int ix=[q[0]intValue],pid=[q[1]intValue],job=[q[2]intValue],check=0;
 P content=bdMailContent(feastList,ix),p=person(pid),row=feastRow(page,ix);
 if(!p||!row||fault||content!=(P)[q[4]unsignedLongValue]||!feastContent(content,&check)||check!=pid||job!=val(p,"get_job")||![q[3]isEqual:speechKey(pid)]||fault){
  fault=0;feastPos++;feastNext=now+.18;return;
 }
 NSArray *prior=feastSnapshot(feastList);
 int hp=val(r,"get_hp");P bg=childObj(invoke(page,"get_transform",0,0),"content/bg3"),rect=bg?invoke(bg,"get_transform",0,0):0;
 P empty=intClass?array_new(intClass,0):0;unsigned keep=empty?gchandle_new(empty,0):0;
 if(!prior||!rect||strcmp(class_get_name(object_get_class(rect)),"RectTransform")||!empty||!keep||array_length(empty)!=0||fault){
  if(keep)gchandle_free(keep);feastStop(@"目标行、原版列表或空记录无法核实，未执行。",YES);return;
 }
 int group=3;invoke(r,"showapplyd",2,(P[]){&group,&ix});
 P bt=feastConfirmButton(r,ix,content);S flagKey=fmt(@"feast%d",job);
 if(!bt||fault){mailTraceStage(3,@"R03 callback",mailConfirmReason);gchandle_free(keep);feastStop(fmt(@"%@ 原版同意未执行，详情请手动关闭。",mailConfirmReason?:@"L99"),YES);return;}
 if(!feastWorld(r)||!feastSameExcept(feastList,prior,-1,0)||bdMailContent(feastList,ix)!=content||person(pid)!=p||val(p,"get_job")!=job||![q[3]isEqual:speechKey(pid)]||val(r,"get_hp")!=hp||bdMailDB()||fault){
  mailTraceStage(3,@"R04 context",@"原记录/官职/精力/人物/互动状态");
  gchandle_free(keep);feastStop(@"R04 原版请求或人物状态变化，未同意；详情请手动关闭。",YES);return;
 }
 feastUncertainContent=content;feastUncertainList=feastList;feastUncertainIx=ix;feastUncertainRun=campaign;feastUncertainBranch=privateGeneration;
 call(dns,0,"acceptapply3",1,(P[]){content});
 if(fault||!feastWorld(r)||!flag(field("flags"),flagKey.UTF8String)||val(r,"get_hp")!=hp||!feastSameExcept(feastList,prior,-1,0)||fault){
  gchandle_free(keep);feastStop(@"原生同意结果未确认，可能已产生效果，请核对，不自动重试。",YES);return;
 }
 empty=managed(keep);
 if(!empty||array_length(empty)||fault){gchandle_free(keep);feastStop(@"原生已同意，但空记录已失效，未自动重试。",YES);return;}
 invoke(feastList,"set_Item",2,(P[]){&ix,empty});
 BOOL recorded=!fault&&bdMailContent(feastList,ix)==empty&&feastSameExcept(feastList,prior,ix,empty)&&!fault;
 gchandle_free(keep);
 if(!recorded){feastStop(@"原生已同意，但单条记录未确认；请勿重复操作。",YES);return;}
 feastUncertainContent=feastUncertainList=0;feastUncertainBranch=nil;
 feastDone++;feastPos++;
 invoke(r,"disapplyd",0,0);
 if(!fault&&feastRow(page,ix)==row&&existsUnity(row)&&!fault){
  unsigned char hide=0;invoke(row,"SetActive",1,(P[]){&hide});if(!fault)call(unityObj,0,"Destroy",1,(P[]){row});
  if(!fault)invoke(r,"refreshLayoutHeight",1,(P[]){rect});
 }else if(!fault)fault=6;
 if(fault||!feastWorld(r)||val(r,"get_hp")!=hp||!feastSameExcept(feastList,prior,ix,empty)||fault){feastStop(@"已同意的记录已保存到原版列表；页面刷新或其他请求复核未确认，请返回重进。",YES);return;}
 feastNext=now+.35;
}
static void feastWatch(void){
 if(nativeMenuDialogActive()){feastDetach();return;}
 if(feastQueue){feastDetach();feastStep();return;}
 if(bdMailQueue||panel||studio||artPick||!ready||!thread_current()||UIApplication.sharedApplication.applicationState){mailTraceStage(3,@"W02 UI/runtime guard",nil);feastDetach();return;}
 fault=0;P r=field("root0"),page=bdMailVisiblePage(r);UIWindow *w=window();Rect frame;
 if(!page||!w){mailTraceStage(3,@"W03 page/window",mailPageReason);fault=0;feastDetach();return;}
 if(!requestMailFrame(page,w,&frame,3)||fault){mailTraceStage(3,@"W05 frame",mailFrameReason);fault=0;feastDetach();return;}
 if(feastBadge.superview!=w){feastDetach();feastBadge=button(w,@"一键同意宫宴",frame,@selector(acceptAnnualFeast:));feastBadge.titleLabel.font=[UIFont systemFontOfSize:13 weight:.24];}
 feastBadge.frame=frame;[w bringSubviewToFront:feastBadge];
 mailTraceStage(3,@"W00 visible",mailFrameReason);fault=0;
}
static void feastStart(id sender){
 if(nativeMenuDialogActive()||sender!=feastBadge||feastQueue||bdMailQueue)return;
 fault=0;P r=field("root0"),page=bdMailPage(r),list=feastGroup();UIWindow *w=window();Rect frame;
 if(!page||!list||!w||feastRetryBlocked(list)||!requestMailFrame(page,w,&frame,3)||fault){mailTraceStage(3,@"R01 page/group/frame",fmt(@"%@ %@",mailPageReason,mailFrameReason));fault=0;note(@"当前请求列表或游戏状态未就绪，未同意。",nil);return;}
 NSArray *q=feastCollect(page,list);int k=king(),yr=val(r,"get_year"),mo=val(r,"get_month");S key=speechKey(k);
 if(!q.count||fault||!key||!campaign){mailTraceStage(3,@"W06 collection",mailCollectReason[0]);BOOL bad=fault||!q||!key||!campaign;fault=0;note(bad?@"宫宴请求列表无法确认，未同意。":@"当前没有待同意的年末宫宴请求。",nil);return;}
 feastRun=campaign;feastBranch=privateGeneration;feastRoot=r;feastList=list;feastKing=k;feastYear=yr;feastMonth=mo;feastKey=key;
 feastDone=feastPos=0;feastQueue=q;feastNext=0;feastDetach();bdMailDetach();feastStep();
}
