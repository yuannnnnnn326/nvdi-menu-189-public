/* Native selection candidates. Preserve legacy journal keys for pending operations. */
// Legacy ZZDLC-NATIVE7 journal key is retained for existing on-device records.
@interface NSUserDefaults(ZZDLCV7Durable)
-(BOOL)synchronize;
@end
static S v7journalDir(void){return fmt(@"%@/Library/Preferences",NSHomeDirectory());}
static S v7journalPath(void){return fmt(@"%@/ZZDLCNativeV7Journal.plist",v7journalDir());}
static S o124journalPath(void){return fmt(@"%@/ZZSelection124-%lu.plist",v7journalDir(),campaign);}
static BOOL o124readyAt(S path){if(![NSFileManager.defaultManager fileExistsAtPath:path])return YES;NSArray *r=slotLabReadArray(path);return storyArray(r,7,7)&&[r[0]isEqual:@"ZZDLC-NATIVE7"]&&[r[1]isEqual:@"complete"];}
static BOOL v7journalReady(void){return o124readyAt(v7journalPath());}
static BOOL v7journal(S state,StoryIdentity a,NSArray *p,NSArray *l,NSArray *rows,S action){
 S path=p.count==1&&[p[0]isEqual:@"selection124"]?o124journalPath():v7journalPath();NSArray *a0=@[@"ZZDLC-NATIVE7",state,@(a.run),p[0],l[0],rows,action];
 return [a0 writeToFile:path atomically:YES]&&prodTrialSync(path)&&prodTrialSync(v7journalDir())&&[a0 isEqual:slotLabReadArray(path)];
}
static BOOL v7busy;
static unsigned v7rand(unsigned n){unsigned (*r)(unsigned)=dlsym((P)(long)-2,"arc4random_uniform");if(!r||!n){fault=6;return 0;} unsigned v=r(n);if(v>=n)fault=6;return v;}
static BOOL v7matchesToken(NSArray *a,int which,int value,BOOL *some){
 BOOL match=NO;for(U i=0;i<a.count;i++){int v=0,k=v7part(a[i],&v);if(k==which){*some=YES;if(v==value)match=YES;}}
 return match;
}
static NSArray *v7domain(id d,id n,int sex,int which){
 int max=faceMax(which,sex);if(max<0||max>512||fault)return nil;NSMutableArray *out=[NSMutableArray new];
 Pool130 pool;if(!pool130(&pool,o123rules(),sex,which,max))return nil;
 for(int i=0;i<=max;i++){if(!allowed130(&pool,i))continue;BOOL allowSome=NO,unused=NO;BOOL allow=v7matchesToken(n[@"allow_parts"],which,i,&allowSome),deny=v7matchesToken(n[@"deny_parts"],which,i,&unused)|v7matchesToken(d[@"global_disabled"],which,i,&unused);if((!allowSome||allow)&&!deny)[out addObject:@(i)];}
 return out.count?out:nil;
}
static BOOL v7domainsOK(id d,id n){
 for(int sex=3;sex<=4;sex++){if(([n[@"sex"]isEqual:@"male"]&&sex!=3)||([n[@"sex"]isEqual:@"female"]&&sex!=4))continue;
 for(int j=0;j<6;j++)if(!v7domain(d,n,sex,j)||fault)return NO;}return YES;
}
static NSArray *v7keys(const char *f){P d=field(f);NSArray *k=d?revLabKeys(d,65536):nil;return !fault&&k?[k sortedArrayUsingSelector:@selector(compare:)]:nil;}
static BOOL v7addition(NSArray *old,NSArray *now,int pid){
 if(!old||!now||now.count!=old.count+1||[old containsObject:@(pid)]||![now containsObject:@(pid)])return NO;
 NSMutableDictionary *prior=[NSMutableDictionary new],*seen=[NSMutableDictionary new];for(U i=0;i<old.count;i++)prior[old[i]]=@1;
 for(U i=0;i<now.count;i++){id x=now[i];if(seen[x]||(![x isEqual:@(pid)]&&!prior[x]))return NO;seen[x]=@1;}return YES;
}
// Native lists are ordered and may already repeat IDs. Check only an exact
// append, preserving every previous occurrence. Dictionaries still use v7addition.
static BOOL v7Append142(NSArray *old,NSArray *now,int pid){
 if(!old||!now||pid<=0||now.count!=old.count+1)return NO;
 for(U i=0;i<old.count;i++){
  int prior=[old[i]intValue];
  if(prior<=0||prior==pid||[now[i]intValue]!=prior)return NO;
 }
 return [now[old.count]intValue]==pid;
}
static P v7pos0(void){int zero=0;P d=field("posperson");if(!d||fault||!boolean(invoke(d,"ContainsKey",1,(P[]){&zero})))return 0;P b=invoke(d,"get_Item",1,(P[]){&zero});return b&&!fault&&!strcmp(class_get_name(object_get_class(b)),"List`1")?b:0;}
static S snapshot140Reason;
static NSArray *v7nativeSnapshot(StoryIdentity a){
 snapshot140Reason=@"01 当前世界或主控";
 if(!a.root||field("root0")!=a.root||person(a.king)!=a.actor||fault)return nil;
 snapshot140Reason=@"02 在世名单对象";P live=field("liveperson");int hits=0;
 if(!live||fault||strcmp(class_get_name(object_get_class(live)),"List`1"))return nil;
 snapshot140Reason=@"03 地点零号名单对象";P pos=v7pos0();if(!pos||fault)return nil;
 snapshot140Reason=@"04 在世名单读取";NSArray *ls=revLabList(live,-1,&hits);if(!ls||fault)return nil;
 snapshot140Reason=@"05 地点零号名单读取";NSArray *ps=revLabList(pos,-1,&hits);if(!ps||fault)return nil;
 // revLabList checks every ID is positive. Keep raw lists for receipts and
 // use liveSet below only for membership, as in the existing candidate draw.
 if(live==pos){snapshot140Reason=@"13 在世与地点名单引用相同";return nil;}
 snapshot140Reason=@"08 人物字典";NSArray *all=v7keys("persons");if(!all||fault)return nil;
 snapshot140Reason=@"09 外貌字典";NSArray *f=v7keys("personsface");if(!f||fault)return nil;
 snapshot140Reason=@"10 保存外貌字典";NSArray *sf=v7keys("saveface");if(!sf||fault)return nil;
 NSMutableDictionary *liveSet=[NSMutableDictionary new],*allSet=[NSMutableDictionary new];
 for(U i=0;i<ls.count;i++)liveSet[ls[i]]=@1;
 for(U i=0;i<all.count;i++)allSet[all[i]]=@1;
 snapshot140Reason=@"11 地点人物不在在世名单";
 for(U i=0;i<ps.count;i++)if(!liveSet[ps[i]])return nil;
 snapshot140Reason=@"12 在世人物不在人物字典";
 for(U i=0;i<ls.count;i++)if(!allSet[ls[i]])return nil;
 snapshot140Reason=nil;
 return @[all,f,sf,ls,ps];
}
static S v7preGenerate(StoryIdentity a,id d,id n){
 if(!v7journalReady())return @"GEN-P04-A 先前原生操作日志仍未完成；为防重复生成拒绝。";
 if(!v7domainsOK(d,n))return @"GEN-P04-B 原生六部件白黑名单交集为空或读取失败。";
 if(!class_get_method_from_name(dns,"creatperson",3)||!class_get_method_from_name(dns,"savenewface",1))return @"GEN-P04-C 原生生成或保存方法不匹配。";
 P maxf=class_get_field_from_name(dns,"peoplemax");if(!maxf)return @"GEN-P04-D 原生人口上限字段不存在。";int max=0;field_static_get_value(maxf,&max);
 NSArray *ss=v7nativeSnapshot(a);if(!ss||fault)return fmt(@"GEN-P04-E%@ 检查未通过，状态 %d。未创建人物。",snapshot140Reason?:@"00",fault);
 U requested=(U)[n[@"count"]intValue];
 if(requested>5000-[ss[3]count]||requested>5000-[ss[4]count]||requested>65536-[ss[0]count]||requested>65536-[ss[1]count]||requested>65536-[ss[2]count])return @"GEN-P04-G 新增后超出名单核验容量，未创建人物。";
 if(max<=0||[ss[3]count]+[n[@"count"]intValue]+2>=(U)max)return fmt(@"GEN-P04-F 人口上限=%d 当前=%lu 新增=%d，不满足容量保留。",max,[ss[3]count],[n[@"count"]intValue]);
 return nil;
}
static NSArray *v7spawnOne(StoryIdentity a,NSArray *pack,NSArray *lock,NSArray *completed,id d,id n,S __strong *why){
 NSArray *before=v7nativeSnapshot(a);if(!before){*why=@"GEN-P01 原生索引读失败";return nil;}
 int sex=[n[@"sex"]isEqual:@"male"]?3:[n[@"sex"]isEqual:@"female"]?4:3+(int)v7rand(2),lo=[n[@"age_min"]intValue],age=lo+(int)v7rand((unsigned)([n[@"age_max"]intValue]-lo+1)),type=0;
 NSMutableArray *domains=[NSMutableArray new];int chosen[6];for(int j=0;j<6;j++){NSArray *dm=v7domain(d,n,sex,j);if(!dm||fault){*why=@"GEN-P02 外貌限制可选集为空";return nil;}[domains addObject:dm];chosen[j]=[dm[v7rand((unsigned)dm.count)]intValue];}
 if(fault){*why=@"GEN-P03 随机源失败";return nil;}
 int pid=integer(call(dns,0,"creatperson",3,(P[]){&sex,&type,&age}));int cf=fault;fault=0;*why=fmt(@"GEN-C01 原生生成已经调用，ID=%d，fault=%d",pid,cf);
 if(pid>0){NSMutableArray *attempt=[NSMutableArray arrayWithArray:completed];[attempt addObject:@[@(pid),@"unverified"]];if(!v7journal(@"pending",a,pack,lock,attempt,@"generate")){*why=fmt(@"GEN-C16 新ID=%d，日志失败",pid);return nil;}} if(cf||pid<=0||[before[0]containsObject:@(pid)]||[before[3]containsObject:@(pid)]||[before[4]containsObject:@(pid)])return nil;
 NSArray *after=v7nativeSnapshot(a);
 if(!after||!v7addition(before[0],after[0],pid)||!v7addition(before[1],after[1],pid)||!v7addition(before[2],after[2],pid)||![before[3]isEqual:after[3]]||![before[4]isEqual:after[4]]){*why=fmt(@"GEN-C02 原生新ID=%d，不符合原生新建索引差值",pid);return nil;}
 P p=person(pid),np=0,loc=0;if(!p||fault||val(p,"get_age")!=age||val(p,"get_sex")!=sex||val(p,"get_job")!=0||val(p,"get_jobl")!=0||val(p,"get_pjob")>0||val(p,"get_pos")!=0||val(p,"get_par")>0||boolean(invoke(p,"get_leave",0,0))||!revLabIndex("jobp",pid,NO,&np)||!revLabIndex("pjobp",pid,NO,&np)||!revLabIndex("posperson",pid,YES,&loc)||fault){*why=fmt(@"GEN-C03 新ID=%d 字段/已有职位或地点索引不符合普通人物",pid);return nil;}
 P f=faceOf(pid);int *raw=ints(f,46);if(!raw||array_length(f)!=46||raw[1]!=sex||raw[0]!=pid||fault){*why=fmt(@"GEN-C04 新ID=%d 原生外貌结构不一致",pid);return nil;}
 // Preserve native random appearance when allowed; pick a native permissible index only when necessary.
 for(int j=0;j<6;j++)if(![domains[(U)j]containsObject:@(raw[slots[j]])])raw[slots[j]]=chosen[j];
 call(dns,0,"savenewface",1,(P[]){f});P saved=field("saveface"),entry=saved?invoke(saved,"get_Item",1,(P[]){&pid}):0;S encoded=asText(entry);id readBack=encoded?v4json([encoded dataUsingEncoding:4]):nil;if(fault||!slotPrivateDictionary(readBack)||!storyKeys(readBack,@[@"re"])||!storyArray(readBack[@"re"],46,46)||faceOf(pid)!=f){*why=fmt(@"GEN-C05 新ID=%d 外貌原生保存失败",pid);return nil;}
 for(int j=0;j<46;j++)if(!storyInt(readBack[@"re"][(U)j],-2147483647,2147483647,0)||[readBack[@"re"][(U)j]intValue]!=raw[j]){*why=fmt(@"GEN-C06 新ID=%d 序列化外貌字段%d读回失败",pid,j);return nil;}for(int j=0;j<6;j++)if(![domains[(U)j]containsObject:@(raw[slots[j]])]){*why=fmt(@"GEN-C06 新ID=%d 外貌范围读回失败",pid);return nil;}
 P lives=field("liveperson");if(!loc||loc!=v7pos0()||!lives||lives==loc||fault||boolean(invoke(loc,"Contains",1,(P[]){&pid}))||boolean(invoke(lives,"Contains",1,(P[]){&pid}))||fault){*why=fmt(@"GEN-C07 新ID=%d 索引对象变化",pid);return nil;}
 // Same two List<int>.Add operations as original cliveperson; never invoke full rebuild.
 invoke(lives,"Add",1,(P[]){&pid});if(!fault)invoke(loc,"Add",1,(P[]){&pid});
 if(fault){*why=fmt(@"GEN-C08 新ID=%d 原生列表追加失败",pid);return nil;}
 NSArray *done=v7nativeSnapshot(a);if(!done||![after[0]isEqual:done[0]]||![after[1]isEqual:done[1]]||![after[2]isEqual:done[2]]||!v7Append142(before[3],done[3],pid)||!v7Append142(before[4],done[4],pid)){*why=fmt(@"GEN-C09 新ID=%d 原生列表读回失败",pid);return nil;}
 S key=speechKey(pid);if(!key||fault){*why=fmt(@"GEN-C10 新ID=%d 身份记录失败",pid);return nil;}return @[@(pid),key];
}
static BOOL v7rowValid(NSArray *row,BOOL marriage){
 int pid=[row[0]intValue];P p=person(pid);if(!p||fault||![row[1]isEqual:speechKey(pid)]||boolean(invoke(p,"get_leave",0,0))||fault)return NO;
 if(!marriage)return YES;
 P flags=dataOf(p,"flags");if(!flags||fault||has(p,18)||val(p,"get_pregnancyOtherParentId")>0||fault)return NO;for(int f=10;f<=20;f++)if(boolean(invoke(flags,"Contains",1,(P[]){&f}))||fault)return NO;return val(p,"get_age")>=18&&val(p,"get_par")<=0&&val(p,"get_pjob")<=0&&val(p,"get_job")==0&&val(p,"get_pos")==0&&val(p,"get_waitm")==0&&!fault;
}

