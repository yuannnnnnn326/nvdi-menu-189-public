
// Original funeral: af apply2110, person.dead F5B090..F5B104.
// dns.apply[2] receives exactly [11, proposerId, deceasedId].
// Native showapplyd callback D402A4..D40308 replaces consumed row with empty Int32[].
// Do not call acceptapply2 (starts a real ceremony), alter other groups or touch history.
static P revFuneralList(void){
 P a=field("apply");if(!a||fault||!intClass||array_object_header_size()!=32||strcmp(class_get_name(object_get_class(a)),"List`1[]"))return 0;
 unsigned n=array_length(a);if(n<5||n>10)return 0;
 P *v=(P*)((char*)a+32);P l=v[2];if(!l||strcmp(class_get_name(object_get_class(l)),"List`1"))return 0;
 for(unsigned i=0;i<n;i++)if(i!=2&&v[i]==l)return 0;
 return !fault&&field("apply")==a?l:0;
}
static NSArray *revFuneralRows(P list){
 if(!list||revFuneralList()!=list||fault)return nil;
 int n=val(list,"get_Count");if(n<0||n>20000||fault)return nil;
 NSMutableArray *a=[NSMutableArray new];NSMutableDictionary *seen=[NSMutableDictionary new];
 for(int i=0;i<n;i++){
  P obj=bdMailContent(list,i);if(!obj||fault)return nil;
  unsigned k=array_length(obj);if(k>64)return nil;
  int *v=k?ints(obj,k):0;if(k&&!v)return nil;
  NSMutableArray *r=[NSMutableArray new];for(unsigned j=0;j<k;j++)[r addObject:@(v[j])];
  if(k&&v[0]==11){
   if(k!=3||v[1]<=0||v[2]<=0||v[1]==v[2]||seen[@((U)obj)])return nil;
   seen[@((U)obj)]=@YES;
  }
  [a addObject:@[@((U)obj),r]];
 }
 return revFuneralList()==list&&val(list,"get_Count")==n&&!fault?a:nil;
}
static NSArray *revFuneralSelect(NSArray *rows,int pid){
 if(!rows||pid<=0)return nil;NSMutableArray *indexes=[NSMutableArray new];
 for(U i=0;i<rows.count;i++){NSArray *v=rows[i][1];if(v.count==3&&[v[0]intValue]==11&&[v[2]intValue]==pid)[indexes addObject:@(i)];}
 return indexes;
}
static void revFuneralRelease(NSArray *pins){
 for(U i=0;i<pins.count;i++){unsigned h=[pins[i]unsignedLongValue];if(h)gchandle_free(h);}
}
static NSArray *revFuneralPrepare(P list,NSArray *before,NSArray *selected,NSMutableArray *pins){
 if(!list||!before||!selected||![revFuneralRows(list)isEqual:before]||fault||
    (selected.count&&!class_get_method_from_name(object_get_class(list),"set_Item",2)))return nil;
 NSMutableArray *want=[NSMutableArray arrayWithArray:before];
 for(U i=0;i<selected.count;i++){
  int idx=[selected[i]intValue];P old=bdMailContent(list,idx);
  if(!old||[@((U)old)isEqual:before[(U)idx][0]]==NO||fault)return nil;
  unsigned oh=gchandle_new(old,0);if(!oh)return nil;[pins addObject:@((U)oh)];
  P empty=array_new(intClass,0);unsigned eh=empty?gchandle_new(empty,0):0;if(!eh)return nil;[pins addObject:@((U)eh)];
  if(fault||array_length(empty)||gchandle_get_target(oh)!=old||gchandle_get_target(eh)!=empty)return nil;
  [want removeObjectAtIndex:(U)idx];[want insertObject:@[@((U)empty),@[]] atIndex:(U)idx];
 }
 return [revFuneralRows(list)isEqual:before]&&!fault?want:nil;
}
static BOOL revFuneralApply(P list,NSArray *before,NSArray *want,NSArray *selected,NSArray *pins){
 if(![revFuneralRows(list)isEqual:before]||fault)return NO;
 NSMutableArray *next=[NSMutableArray arrayWithArray:before];
 for(U i=0;i<selected.count;i++){
  int idx=[selected[i]intValue];P old=gchandle_get_target([pins[2*i]unsignedLongValue]),empty=gchandle_get_target([pins[2*i+1]unsignedLongValue]);
  if(!old||!empty||bdMailContent(list,idx)!=old||array_length(empty)||fault)return NO;
  invoke(list,"set_Item",2,(P[]){&idx,empty});if(fault)return NO;
  [next removeObjectAtIndex:(U)idx];[next insertObject:want[(U)idx] atIndex:(U)idx];
  if(![revFuneralRows(list)isEqual:next]||fault)return NO;
 }
 return [revFuneralRows(list)isEqual:want]&&!fault;
}
static BOOL revFuneralUndo(P list,NSArray *before,NSArray *want,NSArray *selected,NSArray *pins){
 fault=0;NSArray *rows=revFuneralRows(list);if(!rows||rows.count!=before.count||fault)return NO;
 if([rows isEqual:before])return YES;
 for(U j=0;j<rows.count;j++)if(![rows[j]isEqual:before[j]]&&(![selected containsObject:@(j)]||![rows[j]isEqual:want[j]]))return NO;
 NSMutableArray *next=[NSMutableArray arrayWithArray:rows];
 for(U i=0;i<selected.count;i++){
  int idx=[selected[i]intValue];if([next[(U)idx]isEqual:before[(U)idx]])continue;
  P old=gchandle_get_target([pins[2*i]unsignedLongValue]),empty=gchandle_get_target([pins[2*i+1]unsignedLongValue]);
  if(!old||!empty||bdMailContent(list,idx)!=empty||fault)return NO;
  invoke(list,"set_Item",2,(P[]){&idx,old});if(fault)return NO;
  [next removeObjectAtIndex:(U)idx];[next insertObject:before[(U)idx] atIndex:(U)idx];if(![revFuneralRows(list)isEqual:next]||fault)return NO;
 }
 return [revFuneralRows(list)isEqual:before]&&!fault;
}
static BOOL revFuneralLiveScope(P root,P p,int pid,U owner,S generation,int e,int y,int m){
 return root&&p&&pid>0&&pid!=e&&campaign==owner&&[(privateGeneration?:@"")isEqual:generation]&&
 field("root0")==root&&king()==e&&val(root,"get_year")==y&&val(root,"get_month")==m&&
 person(pid)==p&&alive(pid)&&val(p,"get_deadyear")==-1&&!busy(root)&&revFuneralPageClear(root,pid)&&!fault;
}
static S revFuneralFixLive(P root,P p,int pid,U owner,S generation,int e,int y,int m){
 fault=0;if(!prodTrialStartAllowed()||revLabPoisoned||!permit()||!revFuneralLiveScope(root,p,pid,owner,generation,e,y,m))return @"REV-F01：在世人物或原存档状态已变化，未修改。";
 P l=revFuneralList();NSArray *before=revFuneralRows(l),*selected=revFuneralSelect(before,pid);NSMutableArray *pins=[NSMutableArray new];
 if(!selected||fault)return @"REV-F02：原生待办列表未核实，未修改。";
 if(!selected.count)return @"没有该在世人物遗留的待办葬礼，未修改。";
 NSArray *want=nil;BOOL begun=NO;
 @try{
   want=revFuneralPrepare(l,before,selected,pins);
  if(!want||fault||!revFuneralLiveScope(root,p,pid,owner,generation,e,y,m)||!prodTrialBegin(@"revival",@""))return @"REV-F03：无法核验操作准备，未修改。";
  begun=YES;BOOL ok=revFuneralApply(l,before,want,selected,pins)&&revFuneralLiveScope(root,p,pid,owner,generation,e,y,m)&&!fault;
  if(ok&&prodTrialResolve())return fmt(@"已取消该人物 %lu 条无效原版待办葬礼；其他待办和历史不变。未自动保存。",selected.count);
  fault=0;if(!ok&&revFuneralLiveScope(root,p,pid,owner,generation,e,y,m)&&revFuneralUndo(l,before,want,selected,pins)&&prodTrialResolve())return @"REV-F04：核验失败，已回退原待办。";
  revLabPoisoned=YES;return @"REV-F05：未能确认回退，请勿保存或继续操作。";
 }@catch(id ex){fault=0;if(!begun)return @"REV-F03：事务准备出现异常，未修改。";if(revFuneralLiveScope(root,p,pid,owner,generation,e,y,m)&&revFuneralUndo(l,before,want,selected,pins)&&prodTrialResolve())return @"REV-F04：清理异常，已核实回退。";revLabPoisoned=YES;return @"REV-F05：操作异常，请勿保存或继续。";}@finally{revFuneralRelease(pins);}
}
