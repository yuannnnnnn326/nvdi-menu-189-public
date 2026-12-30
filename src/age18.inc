/* Rejuvenation is opt-in existing age lock: actual game age never written by this operation. */
static __attribute__((noinline,used)) BOOL age18Allowed(int pid,int emperor,int age,int job,BOOL live,BOOL left,int oldMode,int minimum){
 return pid>0&&emperor>0&&pid!=emperor&&age>18&&age>=minimum&&job!=1&&live&&!left&&(oldMode==0||oldMode==1);
}
@interface NSData(ZZYoungSnapshot)
+(instancetype)dataWithBytes:(const void*)bytes length:(U)length;
@end
static S age18DiskKey(int pid,S key){return fmt(@"%d|%@",pid,key);}
static NSMutableDictionary *age18DiskIndex(NSArray *disk){
 NSMutableDictionary *map=[NSMutableDictionary new];
 for(U j=0;j<disk.count;j++){NSArray *v=disk[j];if(![v isKindOfClass:[NSArray class]]||v.count<4||![v[2]isKindOfClass:[NSString class]])continue;S key=age18DiskKey([v[0]intValue],v[2]);map[key]=map[key]?@[]:v;}
 return map;
}
// Snapshot all raw person data and native face before user confirms. Do not lazily generate a missing face.
// [pid,age,key,ptr,lastMonth,sex,face14,prior active lock (or empty),ni snapshot,nb snapshot,face46 snapshot].
static NSArray *age18Snapshot(P r,int pid,int minimum,NSMutableDictionary *diskIndex){
 P p=person(pid);if(!r||!p||fault)return nil;int e=king(),age=val(p,"get_age"),job=val(p,"get_job"),mode=lockMode(locks[@(pid)]);
 BOOL live=boolean(invoke(p,"get_live",0,0)),left=boolean(invoke(p,"get_leave",0,0));
 if(fault||!age18Allowed(pid,e,age,job,live,left,mode,minimum)||(locks[@(pid)]&&!mode))return nil;
 P ni=dataOf(p,"ni"),nb=dataOf(p,"nb"),face=faceOf(pid);int *n=ints(ni,53),*f=ints(face,46);
 if(!n||array_length(ni)!=53||n[3]!=pid||n[4]!=age||n[17]!=job||!f||array_length(face)!=46||f[0]!=pid||f[1]!=n[7]||!nb||array_object_header_size()!=32||strcmp(class_get_name(object_get_class(nb)),"Boolean[]")||fault)return nil;
 U len=array_length(nb);if(!len||len>64)return nil;int now=val(r,"get_year")*12+val(r,"get_month"),sex=0;S key=speechKey(pid);
 NSArray *face14=lockFaceValues(pid,&sex),*prior=locks[@(pid)];if(!key.length||!face14||!lockFaceRecordOK(sex,face14)||wearCat(pid)!=sex||fault)return nil;
 NSArray *record=diskIndex[age18DiskKey(pid,key)];
 // An existing lock may be converted only when both active and stored state match exactly.
 if(prior){if(mode!=1||manualLock(pid,key,sex)!=prior||![record isEqual:lockDiskRow(pid,prior)]||fault)return nil;}
 else if(record)return nil;
 NSData *allNi=[NSData dataWithBytes:n length:53*sizeof(int)],*allNb=[NSData dataWithBytes:(unsigned char*)nb+32 length:len],*allFace=[NSData dataWithBytes:f length:46*sizeof(int)];
 if(!allNi||!allNb||!allFace)return nil;
 return @[@(pid),@(age),key,@((U)p),@(now),@(sex),face14,prior?:@[],allNi,allNb,allFace];
}
static BOOL age18After(NSArray *v){
 int pid=[v[0]intValue],age=[v[1]intValue];P p=person(pid);if(!p||(U)p!=[v[3]unsignedLongValue]||val(p,"get_age")!=age||![v[2]isEqual:speechKey(pid)]||fault)return NO;
 P ni=dataOf(p,"ni"),nb=dataOf(p,"nb"),face=faceOf(pid);int *n=ints(ni,53),*f=ints(face,46);NSData *savedNi=v[8],*savedNb=v[9],*savedFace=v[10];
 if(!n||array_length(ni)!=53||!f||array_length(face)!=46||!nb||array_object_header_size()!=32||strcmp(class_get_name(object_get_class(nb)),"Boolean[]")||array_length(nb)!=savedNb.length||savedNi.length!=53*sizeof(int)||savedFace.length!=46*sizeof(int)||fault)return NO;
 const unsigned char *a=savedNi.bytes,*b=savedNb.bytes,*c=savedFace.bytes;if(!a||!b||!c)return NO;
 for(U j=0;j<savedNi.length;j++)if(((const unsigned char*)n)[j]!=a[j])return NO;
 for(U j=0;j<savedNb.length;j++)if(((const unsigned char*)nb+32)[j]!=b[j])return NO;
 for(U j=0;j<savedFace.length;j++)if(((const unsigned char*)f)[j]!=c[j])return NO;
 return YES;
}
static BOOL age18Commit(P root,U run,int monarch,int now,int minimum,NSArray *batch,NSArray *oldDisk){
 if(!agingMode2Ready()){report(@"ZZ-AGE18-006",@"原生年轻状态保护未通过核验，未开启重返十八岁。");return NO;}
 if(permit()!=root||campaign!=run||king()!=monarch||val(root,"get_year")*12+val(root,"get_month")!=now||(lockRoot&&lockRoot!=root)||privateFault||fault){report(@"ZZ-AGE18-002",@"当前存档、年月或玩家已变化，未执行。");return NO;}
 S pref=setting(@"ZZPortraitLocks");NSArray *prior=privateArray(pref)?:@[];
 if(privateFault||fault||![prior isEqual:oldDisk]){report(@"ZZ-AGE18-002",@"驻颜记录发生变化，请重新预览。");return NO;}
 NSMutableDictionary *map=[NSMutableDictionary new],*diskIndex=age18DiskIndex(prior);NSMutableArray *out=[NSMutableArray new];
 for(U i=0;i<batch.count;i++){
 NSArray *v=batch[i];int pid=[v[0]intValue];NSArray *fresh=age18Snapshot(root,pid,minimum,diskIndex);
 if(map[v[0]]||![v isEqual:fresh]||fault){report(@"ZZ-AGE18-002",@"人物、年龄、原始外貌或驻颜记录已变化，未执行。");return NO;}
 map[v[0]]=v;
 [out addObject:lockDiskRow(pid,@[v[1],v[2],v[3],v[4],v[5],v[6],@2])];
 }
 for(U i=0;i<prior.count;i++){NSArray *v=prior[i];if(![v isKindOfClass:[NSArray class]]||v.count<4){[out addObject:v];continue;}
 NSArray *target=map[v[0]];if(!target||![target[2]isEqual:v[2]])[out addObject:v];}
 if(!locks)locks=[NSMutableDictionary new];lockRoot=root;
 // Publish only known exact native identities; rollback active map whenever any entry fails.
 for(U i=0;i<batch.count;i++){NSArray *v=batch[i];locks[v[0]]=@[v[1],v[2],v[3],v[4],v[5],v[6],@2];}
 BOOL valid=syncAging(root,YES),wrote=NO;
 for(U i=0;valid&&i<batch.count;i++){NSArray *v=batch[i];valid=protectedAge(person([v[0]intValue]))&&!fault&&age18After(v);}
 if(valid){@try{wrote=YES;privateSet(pref,out);valid=!fault&&!privateFault&&[out isEqual:privateArray(pref)];}@catch(id exc){valid=NO;}}
 for(U i=0;valid&&i<batch.count;i++)valid=age18After(batch[i]);
 if(!valid){fault=0;BOOL restored=YES;if(wrote){@try{privateSet(pref,prior);restored=!fault&&!privateFault&&[prior isEqual:privateArray(pref)];}@catch(id exc){restored=NO;}}
 for(U i=0;i<batch.count;i++){NSArray *v=batch[i];if([v[7]count])locks[v[0]]=v[7];else [locks removeObjectForKey:v[0]];}
 fault=0;checkAgingStatus(root,YES);report(@"ZZ-AGE18-003",restored?@"原生年轻保护或回读未通过，已恢复原驻颜记录。":@"保存回读异常，内存锁定已恢复，但磁盘状态未核实，请勿继续保存并重新读取旧档。");return NO;}
 styleDirty=YES;for(U i=0;i<batch.count;i++){fault=0;staleLockedFace(root,[batch[i][0]intValue]);}fault=0;return YES;
}
static void age18Panel(int pid){
 P r=permit();if(!r)return;
 if(!agingMode2Ready()){report(@"ZZ-AGE18-006",@"原生年轻状态保护未通过核验，未开启重返十八岁。");return;}
 if(lockMode(locks[@(pid)])==2){note(@"此人已重返十八岁；解除驻颜可关闭年轻状态。",^{card(pid);});return;}
 U run=campaign;int e=king(),now=val(r,"get_year")*12+val(r,"get_month");NSArray *disk=privateArray(setting(@"ZZPortraitLocks"))?:@[];
 NSArray *v=privateFault||fault?nil:age18Snapshot(r,pid,19,age18DiskIndex(disk));
 if(!v||fault){report(@"ZZ-AGE18-001",@"仅支持18岁以上、在世、未离开且非主控的NPC。原版年龄、立绘或现有驻颜未通过核对，未执行。");return;}
 Box b=box(@"重返十八岁",fmt(@"%@　实际 %d 岁不变。\n自动启用驻颜，视觉及已支持的成年高龄限制按18岁处理；保留原生日、官职、五官配色、关系和已有伤病。解除驻颜时同时取消年轻状态。%@",identity(pid),[v[1]intValue],[v[7]count]?@"\n现有普通驻颜将转换为年轻驻颜。":@""));
 item(b,@"取消",^{card(pid);});
 item(b,@"确认重返十八岁",^{if(age18Commit(r,run,e,now,19,@[v],disk))note(@"已重返十八岁。真实年龄和生日保持原值；驻颜已开启。",^{card(pid);});});finish();
}
static void age18Batch(void){
 if(!permit())return;if(!agingMode2Ready()){report(@"ZZ-AGE18-006",@"原生年轻状态保护未通过核验，未开启重返十八岁。");return;}ask(@"一键重返十八岁",@"输入年龄下限（19–99，含下限），默认37岁。跳过主控、未成年、已经重返十八岁和资料未就绪的人物。",@"37",YES,^(S text){
 int minimum=number(text,19,99);if(minimum<19){note(@"请输入19至99。",^{age18Batch();});return;}
 P r=permit();if(!r)return;U run=campaign;int e=king(),now=val(r,"get_year")*12+val(r,"get_month");NSArray *disk=privateArray(setting(@"ZZPortraitLocks"))?:@[],*all=ids();
 if(privateFault||!all||fault){report(@"ZZ-AGE18-005",@"在世名册或锁定记录无法核实。\n未执行。");return;}
 NSMutableArray *batch=[NSMutableArray new];NSMutableDictionary *diskIndex=age18DiskIndex(disk);int skip=0,existing=0;
 for(U i=0;i<all.count;i++){@autoreleasepool{int pid=[all[i]intValue];fault=0;if(pid==e)continue;P p=person(pid);if(!p||val(p,"get_age")<minimum||fault)continue;if(lockMode(locks[@(pid)])==2)continue;
 NSArray *v=age18Snapshot(r,pid,minimum,diskIndex);if(!v||fault){skip++;continue;}
 if([v[7]count])existing++;[batch addObject:v];}}
 fault=0;Box b=box(@"确认一键重返十八岁",fmt(@"%d岁及以上：将启用年轻驻颜 %lu 人（含转换已有普通驻颜 %d 人），%d 人资料未通过核实。\n所有真实年龄不变；可在个人捏脸页逐个解除驻颜。",minimum,batch.count,existing,skip));
 item(b,@"取消",^{home();});if(batch.count)item(b,fmt(@"确认 %lu 人重返十八岁",batch.count),^{if(age18Commit(r,run,e,now,minimum,batch,disk))note(fmt(@"%lu 人已重返十八岁，真实年龄均未修改。",batch.count),^{home();});});finish();
 });
}
