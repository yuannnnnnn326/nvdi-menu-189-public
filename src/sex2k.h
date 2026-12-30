// Single-person biological sex transaction, using original 1.89 person and face data.
// Never call dns.changechild (swaps two people/ancestry); never write raw genotype slots.
@interface NSString(ZZSexJSON)
-(NSData*)dataUsingEncoding:(U)encoding;
@end
@interface NSObject(ZZSexJSON)
+(id)JSONObjectWithData:(NSData*)data options:(U)options error:(P)error;
-(NSArray*)allValues;
@end
typedef struct {
 P root,actor,ni,nb,face,faces,saves;
 U run;int pid,sex,age,year,month,nameL,nameF;
 int ints0[53],face0[46];unsigned char bool0[64];U boolCount;
} ZZSexState;
static S sexSavedFace(P saves,int pid){
 if(!saves||!boolean(invoke(saves,"ContainsKey",1,(P[]){&pid}))||fault)return nil;
 return asText(invoke(saves,"get_Item",1,(P[]){&pid}));
}
static BOOL sexSaveMatches(P saves,int pid,S before){
 if(!saves||fault)return NO;
 BOOL has=boolean(invoke(saves,"ContainsKey",1,(P[]){&pid}));
 return !fault&&(before?has&&[before isEqual:sexSavedFace(saves,pid)]&&!fault:!has);
}
static BOOL sexJSONMatches(S text,const int *face){
 if(!text.length||text.length>8192||!face||fault)return NO;
 Class (*lookup)(const char*)=(Class (*)(const char*))dlsym((P)(long)-2,"objc_getClass");
 Class json=lookup?lookup("NSJSONSerialization"):(Class)0,dict=lookup?lookup("NSDictionary"):(Class)0;
 if(!json||!dict)return NO;
 id object=[json JSONObjectWithData:[text dataUsingEncoding:4] options:0 error:0];
 NSArray *a=nil;if([object isKindOfClass:[NSArray class]])a=object;
 else if([object isKindOfClass:dict]){NSArray *v=[object allValues];if(v.count==1&&[v[0]isKindOfClass:[NSArray class]])a=v[0];}
 if(a.count!=46)return NO;
 for(int j=0;j<46;j++)if(![a[j]isKindOfClass:[NSNumber class]]||![a[j]isEqual:@(face[j])])return NO;
 return YES;
}
// Current native marriage is get_par with dns.checklive0 (F63D00/F63D24).
// Past spouses and children are actual historical IDs, not a marriage eligibility gate.
static BOOL sexLiveSpouse(int pid){return pid>0&&boolean(call(dns,0,"checklive0",1,(P[]){&pid}));}
static BOOL sexPendingMarriage(P p){int flag=70;P flags=dataOf(p,"flags");if(!flags||fault){fault=4;return NO;}return val(p,"get_waitm")>0||boolean(invoke(flags,"Contains",1,(P[]){&flag}));}
static S sexRelationshipGate(P target,int pid){
 int spouse=val(target,"get_par");BOOL pending=sexPendingMarriage(target);
 if(fault)return @"ZZ-SEX-M01：当前婚姻状态读取失败。";
 if(pending)return @"ZZ-SEX-M02：有尚未结算的婚约或婚礼。请先由原版处理，避免破坏已排定的婚事。";
 if(spouse==pid)return @"ZZ-SEX-M01：当前配偶编号异常。";
 if(sexLiveSpouse(spouse))return @"当前已婚（含女帝后宫婚配），不能修改性别。";
 if(fault)return @"ZZ-SEX-M01：现配偶状态读取失败。";
 if(val(target,"get_pregnancyOtherParentId")>0||expecting(target))return @"ZZ-SEX-M03：当前存在孕育关系，请待原版结算后再改。";
 if(fault)return @"ZZ-SEX-M03：本人孕期无法核实。";
 // Enumerate the full original person dictionary, including non-reciprocal palace spouses and persons abroad.
 // No parent/child/previous-spouse, job or relation fields are written or removed.
 P pool=field("persons");if(!pool||!intClass||fault)return @"ZZ-SEX-M04：人物索引未就绪。";
 P cls=object_get_class(target),nf=class_get_field_from_name(cls,"ni");int count=val(pool,"get_Count"),zero=0,hits=0;
 if(!nf||count<1||count>50000||fault)return @"ZZ-SEX-M04：人物索引数量或类型不一致。";
 P keys=invoke(pool,"get_Keys",0,0),arr=array_new(intClass,count);if(!keys||!arr||fault)return @"ZZ-SEX-M04：人物索引快照失败。";
 invoke(keys,"CopyTo",2,(P[]){arr,&zero});int *key=ints(arr,count);
 if(!key||!arr||array_length(arr)!=(U)count||fault)return @"ZZ-SEX-M04：人物索引回读失败。";
 for(int i=0;i<count;i++){
 int id0=key[i];if(id0<=0)continue; // Native checklive0 excludes nonpositive identities.
 P q=invoke(pool,"get_Item",1,(P[]){&id0});if(!q||object_get_class(q)!=cls||fault)return @"ZZ-SEX-M04：人物对象索引不一致。";
 P raw=0;field_get_value(q,nf,&raw);int *n=ints(raw,53);
 if(!n||array_length(raw)!=53||n[3]!=id0||fault)return @"ZZ-SEX-M04：人物原生编号与索引不一致。";
 if(id0==pid){if(q!=target)return @"ZZ-SEX-M04：对象已变化。";hits++;continue;}
 if(n[28]!=pid&&n[52]!=pid)continue; // only current spouse / current pregnancy counterpart.
 BOOL live=boolean(invoke(q,"get_live",0,0));if(fault)return @"ZZ-SEX-M04：关联人物生存状态未就绪。";
 if(!live)continue; // Preserve dead persons' historical pointers.
 if(n[28]==pid){BOOL present=sexLiveSpouse(id0);if(fault)return @"ZZ-SEX-M01：反向婚姻状态无法核实。";
 if(present)return @"当前已婚或另一方仍登记为现配偶（含后宫），不能修改性别。";}
 if(n[52]==pid)return @"ZZ-SEX-M03：仍是其他在世人物的孕育对象，待原版结算后再改。";
 }
 if(hits!=1||field("persons")!=pool||val(pool,"get_Count")!=count||fault)return @"ZZ-SEX-M04：人物索引发生变化。";
 return nil;
}
static BOOL sexStateMemory(ZZSexState *s,int sex,int name,const int *face){
 if(!s||campaign!=s->run||person(s->pid)!=s->actor||field("root0")!=s->root||field("personsface")!=s->faces||field("saveface")!=s->saves||dataOf(s->actor,"ni")!=s->ni||dataOf(s->actor,"nb")!=s->nb||faceOf(s->pid)!=s->face||fault)return NO;
 int *n=ints(s->ni,53),*f=ints(s->face,46);if(!n||array_length(s->ni)!=53||!f||array_length(s->face)!=46||array_length(s->nb)!=s->boolCount||fault)return NO;
 unsigned char *flags=(unsigned char*)s->nb+32;
 for(int j=0;j<53;j++)if(n[j]!=(j==7?sex:j==2?name:s->ints0[j]))return NO;
 for(U j=0;j<s->boolCount;j++)if(flags[j]!=s->bool0[j])return NO;
 if(face)for(int j=0;j<46;j++)if(f[j]!=face[j])return NO;
 return val(s->actor,"get_sex")==sex&&val(s->actor,"get_namef")==name&&val(s->root,"get_year")==s->year&&val(s->root,"get_month")==s->month&&!fault;
}
static S sexSnapshot(int pid,ZZSexState *s,S __strong *oldSaved){
 P r=permit(),p=person(pid);if(!r||!p||pid<=0||pid==king()||!lockAlive(p)||fault)return @"只支持在世且未离开的普通 NPC，主控不改。";
 int sex=val(p,"get_sex"),age=val(p,"get_age");
 if(fault||(sex!=3&&sex!=4)||age<0)return @"原版性别或年龄未能核对。";
 // The original portrait coroutine actively sets sex=3 whenever job==9
 // (EDBEA0/EDBEA4/EDBEB4/EDBEBC); changing to female would be overwritten.
 // All other office, rank, temp office, former marriage and ancestry records stay untouched.
 int job=val(p,"get_job");if(fault)return @"ZZ-SEX-J01：当前职位读取失败。";
 if(job==9)return @"ZZ-SEX-J01：原版僧人职位固定为男性，不能修改性别。";
 S relation=sexRelationshipGate(p,pid);if(relation)return relation;
 if(boolean(invoke(p,"get_namels",0,0))||boolean(invoke(p,"get_namefs",0,0))||fault)return @"原版特殊自定义姓名暂不支持，请先改为普通原版字库姓名。";
 P ni=dataOf(p,"ni"),nb=dataOf(p,"nb"),face=faceOf(pid),faces=field("personsface"),saves=field("saveface");
 int *native=ints(ni,53),*f=ints(face,46);
 if(!native||array_length(ni)!=53||!f||array_length(face)!=46||f[0]!=pid||f[1]!=sex||native[3]!=pid||native[7]!=sex||!nb||strcmp(class_get_name(object_get_class(nb)),"Boolean[]")||array_length(nb)>64||array_length(nb)<1||!faces||!saves||fault)return @"原版性别、身份或46槽外貌不一致；请先打开原版详情并载入立绘。";
 BOOL queued=boolean(invoke(saves,"ContainsKey",1,(P[]){&pid}));
 S saved=queued?sexSavedFace(saves,pid):nil;
 if(fault||(queued&&(!saved.length||!sexJSONMatches(saved,f))))return @"原版现存外貌待写记录与在用数据未能完全核对。";
 // saveface is an original pending-write dictionary, not the persistent face store.
 // An absent key is legal and must stay absent on rollback.
 *oldSaved=saved;
 int year=val(r,"get_year"),month=val(r,"get_month"),nameL=val(p,"get_namel"),nameF=val(p,"get_namef");
 if(fault||native[1]!=nameL||native[2]!=nameF||nameL<0||nameF<0)return @"原版姓名字段未就绪。";
 *s=(ZZSexState){.root=r,.actor=p,.ni=ni,.nb=nb,.face=face,.faces=faces,.saves=saves,.run=campaign,.pid=pid,.sex=sex,.age=age,.year=year,.month=month,.nameL=nameL,.nameF=nameF,.boolCount=array_length(nb)};
 for(int j=0;j<53;j++)s->ints0[j]=native[j];for(int j=0;j<46;j++)s->face0[j]=f[j];
 for(U j=0;j<s->boolCount;j++)s->bool0[j]=*((unsigned char*)nb+32+j);
 return nil;
}
static BOOL sexSame(ZZSexState *a,ZZSexState *b){
 if(a->root!=b->root||a->actor!=b->actor||a->ni!=b->ni||a->nb!=b->nb||a->face!=b->face||a->faces!=b->faces||a->saves!=b->saves||a->run!=b->run||a->pid!=b->pid||a->sex!=b->sex||a->age!=b->age||a->year!=b->year||a->month!=b->month||a->nameL!=b->nameL||a->nameF!=b->nameF||a->boolCount!=b->boolCount)return NO;
 for(int j=0;j<53;j++)if(a->ints0[j]!=b->ints0[j])return NO;
 for(int j=0;j<46;j++)if(a->face0[j]!=b->face0[j])return NO;
 for(U j=0;j<a->boolCount;j++)if(a->bool0[j]!=b->bool0[j])return NO;
 return YES;
}
static const char *sexNameField(int sex){return sex==3?"namef3":"namef4";}
static BOOL sexNamePick(ZZSexState *s,int *newIndex,S __strong *old,S __strong *next){
 S surname=proposalNameAt("namel",s->nameL),given=proposalNameAt(sexNameField(s->sex),s->nameF);
 if(!surname.length||!given.length||[surname containsString:@"/"]||[given containsString:@"/"]||fault)return NO;
 S full=fmt(@"%@%@",surname,given);if(![rawName(s->pid)isEqual:full]||fault||!sexStateMemory(s,s->sex,s->nameF,s->face0))return NO;
 const char *field0=sexNameField(7-s->sex);P names=field(field0);
 if(!names||fault||strcmp(class_get_name(object_get_class(names)),"String[]")||array_object_header_size()!=32)return NO;
 unsigned count=array_length(names);if(!count||count>16384)return NO;
 int fallback=-1;S chosen=nil;
 // Keep the same literal given name if present in the other native sex library.
 for(unsigned j=0;j<count;j++){
 S v=asText(((P*)((char*)names+32))[j]);if(!v.length||[v containsString:@"/"]||fault)continue;
 if([v isEqual:given]){*newIndex=(int)j;chosen=v;break;}
 if(fallback<0||j==(unsigned)s->nameF){fallback=(int)j;chosen=v;}
 }
 if(!chosen||fault)return NO;
 if(![chosen isEqual:given])*newIndex=fallback;
 if(*newIndex<0)return NO;*old=full;*next=fmt(@"%@%@",surname,chosen);return YES;
}
static NSArray *sexNewRoots(NSArray *before,int pid,S name,S old){
 NSMutableArray *out=[NSMutableArray new];for(U i=0;i<before.count;i++){NSArray *r=before[i];if(![r isKindOfClass:[NSArray class]]||r.count!=3)return nil;if([r[0]intValue]!=pid)[out addObject:r];}
 [out addObject:@[@(pid),name,rootName(pid,old)]];return out;
}
static BOOL sexRestore(ZZSexState *s,int target,int name,const int *generated,BOOL faceTouched,S oldSaved){
 fault=0;
 // Native setter disassembly proves ni[7] and name setter ni[2] are the only writes.
 // Conditional rollback: never overwrite a replacement actor, array or unrelated changes.
 if(campaign!=s->run||field("root0")!=s->root||person(s->pid)!=s->actor||dataOf(s->actor,"ni")!=s->ni||faceOf(s->pid)!=s->face||field("saveface")!=s->saves||fault)return NO;
 int *n=ints(s->ni,53),*f=ints(s->face,46);if(!n||!f||fault)return NO;
 if((n[7]!=target&&n[7]!=s->sex)||(n[2]!=name&&n[2]!=s->nameF))return NO;
 for(int j=0;j<53;j++)if(j!=2&&j!=7&&n[j]!=s->ints0[j])return NO;
 if(faceTouched)for(int j=0;j<46;j++)if(f[j]!=s->face0[j]&&f[j]!=generated[j])return NO;
 BOOL queueChanged=!sexSaveMatches(s->saves,s->pid,oldSaved);
 if(fault)return NO;
 if(queueChanged&&(!faceTouched||!sexJSONMatches(sexSavedFace(s->saves,s->pid),generated)||fault))return NO;
 if(n[7]!=s->sex){int v=s->sex;invoke(s->actor,"set_sex",1,(P[]){&v});}
 if(!fault&&n[2]!=s->nameF){int v=s->nameF;invoke(s->actor,"set_namef",1,(P[]){&v});}
 if(!fault&&faceTouched)for(int j=0;j<46;j++)f[j]=s->face0[j];
 if(!fault&&queueChanged){
 int pid=s->pid;
 if(oldSaved){P raw=string_new(oldSaved.UTF8String);if(!raw)return NO;invoke(s->saves,"set_Item",2,(P[]){&pid,raw});}
 else if(!boolean(invoke(s->saves,"Remove",1,(P[]){&pid})))return NO;
 }
 return !fault&&sexStateMemory(s,s->sex,s->nameF,s->face0)&&sexSaveMatches(s->saves,s->pid,oldSaved);
}
static BOOL sexHasStoredLock(int pid,S key){
 NSArray *records=privateArray(setting(@"ZZPortraitLocks"));
 for(U i=0;i<records.count;i++){NSArray *row=records[i];if([row isKindOfClass:[NSArray class]]&&row.count>=4&&[row[0]intValue]==pid&&[row[2]isEqual:key])return YES;}
 return NO;
}
static BOOL sexLockWrite(int pid,S key,NSArray *prior,int target){
 if(!prior)return YES;
 int sex0=0;NSArray *nums=lockFaceValues(pid,&sex0);
 if(sex0!=target||!lockFaceRecordOK(sex0,nums)||fault||locks[@(pid)]!=prior)return NO;
 if(prior.count<6||!lockMode(prior))return NO;
 NSArray *next=lockedWithFace(prior,target,nums);
 saveLockRecord(pid,key,next);NSArray *saved=privateArray(setting(@"ZZPortraitLocks"));
 NSArray *exact=lockDiskRow(pid,next);
 int matches=0;for(U i=0;i<saved.count;i++)if([saved[i]isEqual:exact])matches++;
 if(fault||matches!=1)return NO;locks[@(pid)]=next;return YES;
}
static void sexApply(ZZSexState original,S key,S oldName,S newName,int nextName,NSArray *oldRoots,NSArray *oldLock,NSArray *oldLockRecords,S oldSaved){
 fault=0;ZZSexState current={0};S nowSaved=nil;S why=sexSnapshot(original.pid,&current,&nowSaved);int pid=original.pid;
 S old=nil,next=nil;int index=-1;
 if(why||!sexSame(&original,&current)||!sexSaveMatches(original.saves,pid,oldSaved)||((oldSaved||nowSaved)&&![oldSaved isEqual:nowSaved])||!sexNamePick(&current,&index,&old,&next)||index!=nextName||![old isEqual:oldName]||![next isEqual:newName]||![key isEqual:speechKey(pid)]||![(privateArray(setting(@"ZZNameRoots"))?:@[])isEqual:oldRoots]||![(privateArray(setting(@"ZZPortraitLocks"))?:@[])isEqual:oldLockRecords]||locks[@(pid)]!=oldLock||fault){report(@"ZZ-SEX-001",@"人物、姓名、年月或驻颜状态已变化，未修改。");return;}
 if(oldLock&&(!manualLock(pid,key,original.sex)||((original.age>=65||lockMode(oldLock)==2)&&!protectedAge(original.actor)))){report(@"ZZ-SEX-001",@"驻颜快照或高龄保护未能核实，未修改。");return;}
 if(!oldLock&&sexHasStoredLock(pid,key)){report(@"ZZ-SEX-001",@"尚未恢复的驻颜记录存在，未修改。");return;}
 int target=7-original.sex,nation=0,generated[46]={0};
 // Same exact generator used by dns.checkface: creatface(id, sex, nation=0).
 P fresh=call(dns,0,"creatface",3,(P[]){&pid,&target,&nation});int *values=ints(fresh,46);
 if(!values||array_length(fresh)!=46||fresh==original.face||values[0]!=pid||values[1]!=target||fault){report(@"ZZ-SEX-002",@"未能原生生成目标性别的外貌，未修改。");return;}
 for(int j=0;j<46;j++)generated[j]=values[j];
 // Raw HSV slots are independent of the atlas family. Keep only verified
 // skin/eye/hair color controls; all style indices stay the native generator's output.
 for(int j=6;j<14;j++){int k=slots[j],max=faceMax(j,target),v=original.face0[k];if(v>=0&&v<=max)generated[k]=v;}
 for(int j=0;j<14;j++){int z=generated[slots[j]],max=faceMax(j,target);if(max<0||z<0||z>max||fault){report(@"ZZ-SEX-002",@"目标性别五官范围未能核验，未修改。");return;}}
 if(!sexStateMemory(&original,original.sex,original.nameF,original.face0)||!sexSaveMatches(original.saves,pid,oldSaved)){report(@"ZZ-SEX-001",@"生成期间人物数据已变化，未修改。");return;}
 NSArray *newRoots=[oldName isEqual:newName]?oldRoots:sexNewRoots(oldRoots,pid,newName,oldName);
 if(!newRoots||fault){report(@"ZZ-SEX-001",@"原版姓名根记录异常，未修改。");return;}
 BOOL success=NO,faceTouched=NO,rootsTouched=NO,lockTouched=NO;
 @try{
 invoke(original.actor,"set_sex",1,(P[]){&target});
 if(!fault&&nextName!=original.nameF)invoke(original.actor,"set_namef",1,(P[]){&nextName});
 if(!fault&&sexStateMemory(&original,target,nextName,original.face0)){
 int *f=ints(original.face,46);if(f){faceTouched=YES;for(int j=0;j<46;j++)f[j]=generated[j];call(dns,0,"savenewface",1,(P[]){original.face});}
 }
 if(!fault&&faceTouched&&sexStateMemory(&original,target,nextName,generated)&&sexJSONMatches(sexSavedFace(original.saves,pid),generated)&&[rawName(pid)isEqual:newName]){
 if(![oldRoots isEqual:newRoots]){rootsTouched=YES;privateSet(setting(@"ZZNameRoots"),newRoots);}
 if(!fault&&[(privateArray(setting(@"ZZNameRoots"))?:@[])isEqual:newRoots]&&[key isEqual:speechKey(pid)]){
 if(oldLock){lockTouched=YES;success=sexLockWrite(pid,key,oldLock,target)&&(!oldLock||(original.age<65&&lockMode(oldLock)!=2)||protectedAge(original.actor));}
 else success=YES;
 success&=!fault&&sexStateMemory(&original,target,nextName,generated);
 }}
 }@catch(id ex){success=NO;}
 if(!success){
 BOOL restored=NO;@try{
 restored=sexRestore(&original,target,nextName,generated,faceTouched,oldSaved);
 if(rootsTouched){fault=0;privateSet(setting(@"ZZNameRoots"),oldRoots);restored&=!fault&&[(privateArray(setting(@"ZZNameRoots"))?:@[])isEqual:oldRoots];}
 if(lockTouched){fault=0;privateSet(setting(@"ZZPortraitLocks"),oldLockRecords);BOOL ok=!fault&&[(privateArray(setting(@"ZZPortraitLocks"))?:@[])isEqual:oldLockRecords];if(ok&&oldLock)locks[@(pid)]=oldLock;restored&=ok;}
 restored&=!fault&&[rawName(pid)isEqual:oldName]&&[key isEqual:speechKey(pid)];
 }@catch(id ex){restored=NO;}
 styleDirty=YES;report(@"ZZ-SEX-003",restored?@"性别或外貌回读未通过，已恢复原记录。":@"恢复未能完全核实，请勿保存当前进度，重新载入旧档。");return;
 }
 styleDirty=YES;refreshAliases(original.root);fault=0;staleLockedFace(original.root,pid);
 note(fmt(@"%@ 已改为%@。已核对原版性别及46槽外貌；角色编号、关系、年龄、生日和属性保留。",newName,target==3?@"男性":@"女性"),^{card(pid);});
}
static void sexEdit(int pid){
 fault=0;ZZSexState s={0};S oldSaved=nil;S why=sexSnapshot(pid,&s,&oldSaved);if(why){fault=0;note(why,^{card(pid);});return;}
 S key=speechKey(pid),before=nil,after=nil;int targetName=-1;
 if(!key||!sexNamePick(&s,&targetName,&before,&after)||fault){fault=0;note(@"目标性别的原版姓名库未能核实。",^{card(pid);});return;}
 NSArray *lock=locks[@(pid)];if((lock&&(!manualLock(pid,key,s.sex)||((s.age>=65||lockMode(lock)==2)&&!protectedAge(s.actor))))||(!lock&&sexHasStoredLock(pid,key))||fault){fault=0;note(@"当前驻颜的原始外貌或寿终保护尚未核实，请先解除驻颜。",^{card(pid);});return;}
 NSArray *roots=privateArray(setting(@"ZZNameRoots"))?:@[],*lockRecords=privateArray(setting(@"ZZPortraitLocks"))?:@[];
 S info=fmt(@"%@ #%d：%@ → %@\n原版对应性别体型及五官由游戏生成，保留合法肤/瞳/发色。旧性别专属衣饰与耳朵不会跨组混用；PNG图层不删除。%@\n姓名：%@ → %@（目标性别字库；如有变化可随后修改）。\n不改原版年龄、生日、亲属关系、官职、属性。",before,pid,s.sex==3?@"男性":@"女性",s.sex==3?@"女性":@"男性",lock?@"驻颜将同步到新五官快照。":@"",before,after);
 Box b=box(@"确认修改性别",info);
 item(b,@"取消",^{card(pid);});
 item(b,@"确认修改",^{sexApply(s,key,before,after,targetName,roots,lock,lockRecords,oldSaved);});finish();
}

