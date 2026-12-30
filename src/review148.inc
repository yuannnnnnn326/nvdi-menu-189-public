// An unresolved read from an older build may have been followed by another month.
// Never attach the prior private settings to this live world. Restore the full target
// only on explicit confirmation after re-reading the immutable transaction evidence.
static NSArray *ticket147;
static BOOL reviewing147;
static NSArray *marker147(void){
 if(!trialHoldLatched||!slotLabEnabled()||prodTrialWriteFault||revLabFailed()||privateFault||slotLabArm||![trialHoldReason hasPrefix:@"REV-REC-02"])return nil;
 NSArray *token=boundedTrialMarker(prodTrialPendingPath());
 if(!prodTrialTokenValid(token)||![token[1]isEqual:@"slot-read"]||(prodTrialToken&&![token isEqual:prodTrialToken]))return nil;
 if([NSFileManager.defaultManager fileExistsAtPath:prodTrialResolvedPath()]){
  NSArray *last=boundedTrialMarker(prodTrialResolvedPath());
  if(!prodTrialTokenValid(last)||[last isEqual:token])return nil;
 }
 return token;
}
static S restorePending147(NSArray *confirmation){
 int saved=fault;BOOL started=NO,entered=NO;S reason=trialHoldReason;NSArray *owner=prodTrialToken;
 @try{
  NSArray *t=marker147();if(!t)return reason?:@"没有可核验的读档事务。";
  U run=(U)[NSUserDefaults.standardUserDefaults doubleForKey:@"ZZRun1N"];
  if(!run||(campaign&&campaign!=run))return @"M02 开局信息不一致，副本已保留。";
  if(!campaign){campaign=run;privateSelect();}
  if(privateFault||!bindAPI()||!thread_current())return @"M03 请先进入游戏主界面。";
  S path=fmt(@"%@/%@",slotLabRoot(),t[3]);NSArray *a=slotLabReadArray(path);
  if(a.count!=10||![a[0]isEqual:@"ZZRestoreRollback2"]||![a[6][4]isEqual:@(campaign)]||![a[7][4]isEqual:@(campaign)]||
     ![a[3]isEqual:a[6][8]]||!slotLabKnownRecord(a[6],YES)||!slotLabKnownRecord(a[7],YES)||
     ![a[8]isKindOfClass:[NSString class]]||!slotPrivateGenValid(a[9])||![t isEqual:marker147()])return @"M04 目标或回退归档未通过核验。";
  prodTrialToken=t;entered=YES;trialHoldLatched=NO;fault=0;
  if(trialFenceMode()!=ZZ_FENCE_OWNED)return @"M05 读档事务变化。";
  P r=field("root0");if(!dualStable(r)||fault)return @"M06 请先回到原版主界面，结束当前流程并关闭人物、设置和密报。";
  if(confirmation&&!before148&&!dualVerifyBranch(a[9],a[7]))return @"M07 目标设置或附件不完整。";
  S dir=saveTracePath();if(!dir.length||fault)return @"M09 存档路径不可用。";
  U n=0,n2=0;NSArray *names=slotLabNames(dir);if(!names)return @"M10 当前文件清单不可用。";
  NSMutableDictionary *files=slotLabReadFiles(dir,names,&n),*manifest=slotLabManifest(files);
  if(!manifest||![names isEqual:slotLabNames(dir)]||![files isEqual:slotLabReadFiles(dir,names,&n2)]||n!=n2)return @"M11 当前文件尚未稳定。";
  int yr=val(r,"get_year"),mo=val(r,"get_month"),k=king();
  NSArray *live=[ids() sortedArrayUsingSelector:@selector(compare:)];
  long long gold=amount(invoke(r,"get_money",0,0));
  if(fault||!live||yr<1||mo<1||mo>12||k<1||gold<0||!dualStable(r)||fault)return @"M13 当前状态无法核实。";
  NSArray *stamp=@[t,a,manifest,@(yr),@(mo),@(k),fmt(@"%lld",gold),live,privateGeneration?:@""];
  if(!confirmation){
   ticket147=stamp;
   return fmt(@"%@\n当前 %d 年 %d 月。请选择完整进度，所选日期之后的进度会被替换。原槽和副本保留。",reason,yr,mo);
  }
  if(![confirmation isEqual:stamp]||![t isEqual:boundedTrialMarker(prodTrialPendingPath())]||trialFenceMode()!=ZZ_FENCE_OWNED)return @"M15 记录变化，请重新核对。";
  S keep=fmt(@"%@/pre-resume-%lu.plist",slotLabRoot(),(U)([NSDate.date timeIntervalSinceReferenceDate]*1000000.0));
  if([NSFileManager.defaultManager fileExistsAtPath:keep]||!prodTrialRecord(keep,@[@"ZZBeforeResume147",t,files,manifest]))return @"M16 当前磁盘副本保留失败，未开始读取。";
  if(r!=field("root0")||!dualStable(r)||fault||![a isEqual:slotLabReadArray(path)]||trialFenceMode()!=ZZ_FENCE_OWNED)return @"M17 状态已变化，未开始读取。";
  dssBoundaryAbort();dualBefore=a[6];dualCapture=nil;slotLabRollbackPath=path;
  dualTarget=a[chooseBefore148(confirmation!=nil,before148)];
  dualOtherLines=a[before148?7:6][9][setting(@"ZZLines189")];dualPhase=2;trialHoldReason=nil;
  dualLoadTarget(YES);
  if(dualBlocked||!slotLabLoading||slotLabObserved||fault)return slotLabStatus?:@"M18 重新读取未通过。";
  importStep148=0;failure148=nil;started=YES;paused=YES;fold();return nil;
 }@catch(id e){return @"M19 恢复异常，已保留原有记录。";}
 @finally{
  if(entered&&!started){prodTrialToken=owner;trialHoldLatched=YES;trialHoldReason=reason;paused=YES;}
  fault=saved;
 }
}
static void applyMenu145(BOOL confirm){
 if(reviewing147||UIApplication.sharedApplication.applicationState)return;
 reviewing147=YES;
 @try{
  NSArray *old=ticket147;ticket147=nil;applyButton145=beforeButton148=nil;
  if(confirm&&!old)return;
  S result=restorePending147(confirm?old:nil);
  if(!trialHoldLatched)return;
  Box b=box(@"恢复中断的读档",result);if(!b)return;
  if(ticket147){
   NSArray *a=ticket147[1];
   applyButton145=button(rows,fmt(@"重新读入目标档 · %@年%@月",a[7][1],a[7][2]),(Rect){0,y,span,44},@selector(apply145:));y+=50;
   beforeButton148=button(rows,fmt(@"恢复读档前进度 · %@年%@月",a[6][1],a[6][2]),(Rect){0,y,span,44},@selector(apply145:));y+=50;
  }
  finish();
 }@catch(id e){fold();}@finally{reviewing147=NO;}
}
