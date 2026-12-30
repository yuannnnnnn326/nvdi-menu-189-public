/* Independent private-state generation primitives. Not yet wired into native load coordinator. */
static BOOL slotPrivateDictionary(id x){id (*get)(const char*)=dlsym((P)(long)-2,"objc_getClass");id cls=get?get("NSDictionary"):nil;return cls&&[x isKindOfClass:cls];}
static S slotPrivateBranchDir(S gen){return fmt(@"%@/branch-%lu-%@",slotLabRoot(),campaign,gen);}
static S slotPrivatePointer(void){return fmt(@"%@/branch-%lu-active.plist",slotLabRoot(),campaign);}
static BOOL slotPrivateGenValid(S gen){
 if(![gen isKindOfClass:[NSString class]]||!gen.length||gen.length>24)return NO;
 for(U i=0;i<gen.length;i++){ch c=[gen characterAtIndex:i];if(c<'0'||c>'9')return NO;}
 return YES;
}
static BOOL slotPrivateKeyValid(S k){
 S prefix=fmt(@"ZZRun%lu/",campaign);if(!campaign||![k isKindOfClass:[NSString class]]||![k hasPrefix:prefix])return NO;
 S n=[k substringFromIndex:prefix.length];
 if([n hasPrefix:@"ZZSeen/"])return n.length>7&&n.length<=512;
 return [@[@"ZZPower1M",@"ZZDLCEnabled122",@"ZZLooks123",@"ZZNewLooks129",@"ZZSculpt124",@"ZZSelectionParts124",@"ZZPageant123",@"ZZPageant124",@"ZZPrevent",@"ZZNativeEars",@"ZZUniform",@"ZZNameRoots",@"ZZPersonNames",@"ZZWatchGroups",@"ZZPortraitLocks",@"ZZLines189",@"ZZSpeech1F",@"ZZBirthArt",@"ZZWaitingFaces",@"ZZStoryDLC1",@"ZZStoryDLC2",@"ZZDLCReceipt122",@"ZZNativePlaceHistory1",@"ZDx",@"ZDy"]containsObject:n];
}
static BOOL slotPrivateFileValid(S k){
 if(![k isKindOfClass:[NSString class]]||!slotLabLeaf(k))return NO;
 NSArray *p=@[fmt(@"ZZRun%lu-Art-",campaign),fmt(@"ZZNativeWear-%lu-",campaign),fmt(@"ZZRun%lu-Palace-",campaign),fmt(@"ZouFacePlan-%lu-",campaign)];
 for(U i=0;i<p.count;i++)if([k hasPrefix:p[i]]){
  S end=i==0&&[k hasSuffix:@".plist.waiting"]?@".plist.waiting":@".plist";
  if(![k hasSuffix:end]||k.length<=[p[i]length]+end.length)return NO;
  S d=[[k substringFromIndex:[p[i]length]]substringToIndex:k.length-[p[i]length]-end.length];
  return slotPrivateGenValid(d);
 }
 return NO;
}
static BOOL slotPrivateRecordValid(NSMutableDictionary *prefs,NSMutableDictionary *arts){
 if(!slotPrivateDictionary(prefs)||!slotPrivateDictionary(arts)||prefs.allKeys.count>16384||arts.allKeys.count>4096)return NO;
 NSArray *keys=prefs.allKeys;for(U i=0;i<keys.count;i++){
  S n=keys[i];if(!slotPrivateKeyValid(n)||!prefs[n])return NO;
 }
 keys=arts.allKeys;U total=0;
 for(U i=0;i<keys.count;i++){
  S n=keys[i];if(!slotPrivateFileValid(n))return NO;
  NSData *d=arts[n];if(![d isKindOfClass:[NSData class]])return NO;U size=d.length;if(!size||size>33554432UL||total>33554432UL-size)return NO;total+=size;
 }
 return YES;
}
static __attribute__((unused)) BOOL slotPrivateStage(S gen,NSMutableDictionary *prefs,NSMutableDictionary *arts){
 if(!slotLabEnabled()||!slotPrivateGenValid(gen)||!slotPrivateRecordValid(prefs,arts)||!slotLabDirectory())return NO;
 S dir=slotPrivateBranchDir(gen);if([NSFileManager.defaultManager fileExistsAtPath:dir]||![NSFileManager.defaultManager createDirectoryAtPath:dir withIntermediateDirectories:NO attributes:nil error:0])return NO;
 if(!prodTrialSync(slotLabRoot()))return NO;
 NSArray *keys=arts.allKeys;for(U i=0;i<keys.count;i++){
  S n=keys[i],p=fmt(@"%@/%@",dir,n);NSData *d=arts[n];
  if(![d writeToFile:p atomically:YES]||!prodTrialSync(p)||![d isEqual:[NSData dataWithContentsOfFile:p]])return NO;
 }
 S p=fmt(@"%@/private-prefs.plist",dir);NSArray *record=@[@"ZZPrivate1",@(campaign),gen,prefs];
 if(![record writeToFile:p atomically:YES]||![record isEqual:slotLabReadArray(p)]||!prodTrialSync(p)||!prodTrialSync(dir))return NO;
 NSArray *files=[NSFileManager.defaultManager contentsOfDirectoryAtPath:dir error:0];
 if(files.count!=keys.count+1||![files containsObject:@"private-prefs.plist"])return NO;
 for(U i=0;i<keys.count;i++)if(![files containsObject:keys[i]])return NO;
 return YES;
}
/* Pointer switch must be the LAST commit after native load and native disk save are verified. */
static __attribute__((unused)) BOOL slotPrivateCommit(S gen){
 if(!slotLabEnabled()||!slotPrivateGenValid(gen))return NO;
 S path=slotPrivatePointer(),dir=slotPrivateBranchDir(gen);
 NSArray *a=slotLabReadArray(fmt(@"%@/private-prefs.plist",dir));
 if(a.count!=4||![a[0]isEqual:@"ZZPrivate1"]||[a[1]unsignedLongValue]!=campaign||![a[2]isEqual:gen]||!a[3])return NO;
 return prodTrialRecord(path,@[@"ZZPrivatePointer1",@(campaign),gen]);
}