/* Native allhistory search. Main-thread batches, immutable read view, no UI/game record writes. */
typedef struct {P root,list;U run;int count,version;U ticket;int next,skipped;} FullReportState;
static FullReportState fullReport;
static NSMutableArray *fullMatches;
static S fullWord;
static BOOL fullReportReady,reportRendering,reportComplete;
static U reportSerial;
static int inlineShown,inlineTotal,inlineUnknown,renderNext,renderLayoutAt;
static double renderLayoutTime;
static S inlineError;
static P pendingContent,pendingRows[10];
static int pendingPage=-1,pendingCount;
static P reportHistoryClass;
static void resetFullReport(void){
 reportSerial++;fullReport=(FullReportState){0};fullMatches=nil;fullWord=nil;fullReportReady=reportRendering=reportComplete=NO;inlineShown=inlineTotal=inlineUnknown=renderNext=renderLayoutAt=0;renderLayoutTime=0;inlineError=nil;pendingContent=0;pendingPage=-1;pendingCount=0;
}
static BOOL fullSnapshot(FullReportState *out){
 if(!ready||!thread_current()||!visibleReport())return NO;
 fault=0;P r=field("root0"),l=field("allhistory");
 if(!r||!l||fault||object_get_class(r)!=game||strcmp(class_get_name(object_get_class(l)),"List`1")){fault=0;return NO;}
 int n=val(l,"get_Count"),v=0;
 P f=class_get_field_from_name(object_get_class(l),"_version");
 if(!f||fault||n<0||n>50000){fault=0;return NO;}
 field_get_value(l,f,&v);
 if(fault||field("root0")!=r||field("allhistory")!=l||fault){fault=0;return NO;}
 *out=(FullReportState){.root=r,.list=l,.run=campaign,.count=n,.version=v};return YES;
}
static BOOL fullReportSame(void){
 FullReportState s;
 return fullSnapshot(&s)&&s.root==fullReport.root&&s.list==fullReport.list&&s.run==fullReport.run&&s.count==fullReport.count&&s.version==fullReport.version;
}
static P fullFormatter(void){
 if(reportHistoryClass)return reportHistoryClass;
 U n=0;P *a=domain_get_assemblies(domain_get(),&n);
 if(!a||n>1024)return 0;
 for(U i=0;i<n;i++){
 P im=assembly_get_image(a[i]);const char *key=im?image_get_name(im):0;
 if(key&&!strcmp(key,"Assembly-CSharp.dll"))return reportHistoryClass=class_from_name(im,"","history");
 }
 return 0;
}
static S normalizedLog(S text){
 if(!text||text.length>8192)return @"";
 ch buf[8192];U n=0;
 for(U k=0;k<text.length;k++){ch c=[text characterAtIndex:k];
 if(c==0x20||c==0x3000||c==0xa0||c==9||c==10||c==13||c==0x200b||c==0xfeff)continue;
 buf[n++]=c;
 }
 return [NSString stringWithCharacters:buf length:n];
}
#include "report_category_codes.h"
static int reportCategory(S word){
 if([word isEqual:@"分类·婚姻"])return 1;
 if([word isEqual:@"分类·生育"])return 2;
 if([word isEqual:@"分类·疾病"])return 4;
 if([word isEqual:@"分类·死亡"])return 8;
 if([word isEqual:@"分类·任免"])return 16;
 return 0;
}
static BOOL reportCategoryHit(P row,S text,S key){
 int category=reportCategory(key),*v=ints(row,4),eventID=v?v[3]:-1;
 if(category&&eventID>=0&&eventID<915&&(reportEventMasks[eventID]&category))return YES;
 if(!text.length)return NO;
 // Native templates for mixed/unmapped variants must still support the category
 // through their actual formatted event phrase, rather than an abstract category name.
 if(category==8&&eventID==68)return NO;
 return logHit(text,key);
}
static S nativeReportText(P row){
 if(!row||fault||!ints(row,4)||array_length(row)>256)return nil;
 P cls=fullFormatter();if(!cls)return nil;
 P a=call(cls,0,"re",1,(P[]){row});
 if(!a||fault||strcmp(class_get_name(object_get_class(a)),"String[]")||array_object_header_size()!=32)return nil;
 unsigned n=array_length(a);if(n<1||n>512)return nil;
 NSMutableArray *parts=[NSMutableArray new];U total=0;P *v=(P*)((char*)a+32);
 for(unsigned i=0;i<n;i++){
 S t=asText(v[i]);if(!t||fault)return nil;
 if(n>1&&[t hasPrefix:@"name"]){
 int pid=number([t substringFromIndex:4],0,2147483647);if(pid<0)return nil;
 P dict=field("persons");
 BOOL has=boolean(invoke(dict,"ContainsKey",1,(P[]){&pid}));if(fault)return nil;
 if(!has)continue; // Native showtextwithbt omits missing person tokens.
 P p=invoke(dict,"get_Item",1,(P[]){&pid});if(fault)return nil;
 if(!p)continue;
 t=nameOf(pid);if(fault||!t)return nil;
 BOOL star=boolean(invoke(p,"get_onstar",0,0));if(fault)return nil;
 if(star)t=[t stringByAppendingString:@"★"];
 }else{
 // Native literal line-break token is "n"; it is blank in rendered Text.
 if(n>1&&[t isEqual:@"n"]){[parts addObject:@" "];total++;continue;}
 if(t.length>6000)return nil;t=plainLog(t);
 if(n>1){ch chars[6000];U used=0;for(U k=0;k<t.length;k++){ch c=[t characterAtIndex:k];if(c!='n')chars[used++]=c;}t=[NSString stringWithCharacters:chars length:used];}
 }
 total+=t.length;if(total>8192)return nil;
 [parts addObject:t];
 }
 S text=[parts componentsJoinedByString:@""];return text.length?text:nil;
}
static unsigned reportNav[2];
static int generatedCount;
static NSMutableArray *generatedNames,*generatedHandles;
static U (*reportMemAvailable)(void);
static BOOL reportMemResolved;
static U reportMemPerRow;
static unsigned generatedHandle(int index){return (U)index<generatedHandles.count?(unsigned)[generatedHandles[index] unsignedLongValue]:0;}
static U reportMemory(void){
 if(!reportMemResolved){
 reportMemResolved=YES;P lib=dlopen("/usr/lib/libSystem.B.dylib",0x10|1);
 if(lib)reportMemAvailable=dlsym(lib,"os_proc_available_memory");
 if(!reportMemAvailable)reportMemAvailable=dlsym((P)-2,"os_proc_available_memory");
 }
 return reportMemAvailable?reportMemAvailable():0;
}
static BOOL reportMemoryBudget(void){
 U head=reportMemory();
 if(!reportMemAvailable)return fullMatches.count<=10; // No growth past native page without a measurable budget.
 int remain=(int)fullMatches.count-renderNext;if(remain<1)return YES;if(remain>6)remain=6;
 // Keep headroom for the running game and use actual per-row allocation deltas
 // observed at batch boundaries. No arbitrary total result count cap.
 U cost=reportMemPerRow?reportMemPerRow:524288;
 if(cost>0x7fffffffUL)return NO;
 return head>67108864UL+(U)remain*cost*2;
}
static S reportNavNames[2];
static BOOL reportNavWasActive[2];
static BOOL inlineReportAuto(P root){
 unsigned char value=1;
 P f=root?class_get_field_from_name(object_get_class(root),"onskip"):0;
 if(!f)return YES;field_get_value(root,f,&value);return value!=0;
}
static BOOL eventCodeMatch(int category,int code){
 return category&&code>=0&&code<915&&(reportEventMasks[code]&category)!=0;
}
static int eventOrdinal(P row){int *a=ints(row,4);return a?a[3]:-1;}
static BOOL reportDirectObject(P obj,P content,S name){
 if(!obj||!content||!name||fault||!existsUnity(obj))return NO;
 P tr=invoke(obj,"get_transform",0,0),up=tr?invoke(tr,"get_parent",0,0):0;
 return up&&invoke(up,"get_gameObject",0,0)==content&&[asText(invoke(obj,"get_name",0,0)) isEqual:name]&&!fault;
}
static BOOL removeOwnedReportObject(P obj,P content,S name){
 if(!reportDirectObject(obj,content,name))return NO;
 unsigned char no=0;invoke(obj,"SetActive",1,(P[]){&no});
 if(fault||boolean(invoke(obj,"get_activeSelf",0,0))||fault)return NO;
 call(unityObj,0,"Destroy",1,(P[]){obj});return !fault;
}
// Only the result clones produced by this extension are destroyed. The initial
// native rows and page controls retain their original objects and callbacks.
static BOOL restoreGeneratedReportRows(BOOL own){
 BOOL changed=NO,failed=NO;P content=managed(heldList);
 for(int j=0;j<generatedCount;j++){
 fault=0;P obj=managed(generatedHandle(j));S name=(U)j<generatedNames.count?generatedNames[j]:nil;
 if(own&&reportDirectObject(obj,content,name)){if(removeOwnedReportObject(obj,content,name))changed=YES;else failed=YES;}
 unsigned h=generatedHandle(j);if(h)gchandle_free(h);
 }
 generatedCount=0;generatedNames=nil;generatedHandles=nil;
 P rt=own?invoke(heldReportRoot,"get_transform",0,0):0;P dialog=rt?childObj(rt,"alllog"):0,dt=dialog?invoke(dialog,"get_transform",0,0):0;
 const char *paths[2]={"prebt","nextbt"};
 for(int j=0;j<2;j++){
 fault=0;P obj=managed(reportNav[j]);
 if(own&&dt&&reportNavWasActive[j]&&obj&&childObj(dt,paths[j])==obj&&existsUnity(obj)&&
  [asText(invoke(obj,"get_name",0,0)) isEqual:reportNavNames[j]]&&!fault){
 unsigned char yes=1;invoke(obj,"SetActive",1,(P[]){&yes});if(fault)failed=YES;
 }
 if(reportNav[j])gchandle_free(reportNav[j]);reportNav[j]=0;reportNavNames[j]=nil;reportNavWasActive[j]=NO;
 }
 fault=0;
 if(failed&&own&&!slotLabLocked()&&visibleReport()&&field("root0")==heldReportRoot&&
 rootInt(heldReportRoot,"alllogpagenum")==filteredPage&&!inlineReportAuto(heldReportRoot)&&!fault){
 // Only when an actually owned result/control failed visual cleanup: original
 // same-page rendering restores the native row/control objects, never consumes.
 invoke(heldReportRoot,"showalllogpage",0,0);changed=YES;fault=0;
 }
 return changed;
}
static void inlineStatus(void){
 S stat=inlineError;
 if(!stat&&currentWord.length){
 if(!fullReportReady)stat=fmt(@"正在检索 %d/%d 条",fullReport.next,fullReport.count);
 else if(reportRendering)stat=fmt(@"正在展示 %d/%lu 条",renderNext,fullMatches.count);
 else if(reportComplete)stat=fmt(@"匹配 %d 条 · 原版列表",inlineShown);
 else stat=fmt(@"命中 %lu 条 · 核对原版界面",fullMatches.count);
 if(fullReportReady&&(fullReport.skipped||inlineUnknown))stat=fmt(@"%@ · %d条未能核实",stat,fullReport.skipped+inlineUnknown);
 }
 if(inlineStat)inlineStat.text=stat?:@"输入关键词或选择分类";
 if(filterBadge)[filterBadge setTitle:bar?@"收起":currentWord.length?(reportComplete?fmt(@"筛 %d",inlineShown):@"筛选中"):@"筛选" forState:0];
}
static BOOL originalReportOwner(void){
 if(!heldOwnerSame()||!fullReportSame()||inlineReportAuto(fullReport.root))return NO;
 P content=managed(heldList);
 for(int j=0;j<heldRowsCount;j++){
 fault=0;P obj=managed(heldRows[j]);
 if(!reportDirectObject(obj,content,heldRowNames[j])||boolean(invoke(obj,"get_activeSelf",0,0))||fault){fault=0;return NO;}
 }
 // A same-page native rebuild renames/destroys every old row. Checking each
 // original object and the last result is sufficient to detect that rebuild.
 if(generatedCount){
 fault=0;
 if(!reportDirectObject(managed(generatedHandle(generatedCount-1)),content,generatedNames[generatedCount-1])||fault){fault=0;return NO;}
 }
 P dialog=visibleReport(),dt=dialog?invoke(dialog,"get_transform",0,0):0;
 const char *paths[2]={"prebt","nextbt"};
 for(int j=0;j<2;j++){
 fault=0;P obj=managed(reportNav[j]);
 if(!obj||!dt||childObj(dt,paths[j])!=obj||![asText(invoke(obj,"get_name",0,0)) isEqual:reportNavNames[j]]||
 boolean(invoke(obj,"get_activeSelf",0,0))||fault){fault=0;return NO;}
 }
 return YES;
}
static void abandonFullReport(S reason,BOOL rebuild){
 P root=fullReport.root;int page=filteredPage;
 BOOL can=rebuild&&heldOwnerSame()&&fullReportSame()&&!inlineReportAuto(root);
 restoreRows();
 // Recovery only after a failed UI materialization, with the original page
 // index unchanged. This regenerates native UI only; never closes/consumes.
 if(can&&fullReportSame()&&rootInt(root,"alllogpagenum")==page){
 fault=0;invoke(root,"showalllogpage",0,0);fault=0;
 }
 resetFullReport();currentWord=nil;inlineError=reason;inlineStatus();
}
static BOOL holdOriginalReportPage(void){
 if(!currentWord.length||!fullReportSame()||inlineReportAuto(fullReport.root))return NO;
 P content=logList();if(!content)return NO;
 fault=0;int page=rootInt(fullReport.root,"alllogpagenum");
 P tr=invoke(content,"get_transform",0,0);int count=val(tr,"get_childCount");
 if(page<0||page>4999||count<1||count>10||fault){fault=0;return NO;}
 P objects[10]={0};NSMutableArray *names=[NSMutableArray new];
 for(int j=0;j<count;j++){
 int i=j;P row=invoke(tr,"GetChild",1,(P[]){&i}),obj=row?invoke(row,"get_gameObject",0,0):0;
 S name=obj?asText(invoke(obj,"get_name",0,0)):nil;
 if(!name||[name isEqual:@"old"]||!obj||!boolean(invoke(obj,"get_activeInHierarchy",0,0))||fault){fault=0;return NO;}
 objects[j]=obj;[names addObject:name];
 }
 BOOL stable=pendingContent==content&&pendingPage==page&&pendingCount==count;
 for(int j=0;j<count;j++)if(pendingRows[j]!=objects[j])stable=NO;
 pendingContent=content;pendingPage=page;pendingCount=count;
 for(int j=0;j<count;j++)pendingRows[j]=objects[j];
 if(!stable)return NO;
 P dialog=visibleReport(),dt=dialog?invoke(dialog,"get_transform",0,0):0;
 P actualRoot=invoke(fullReport.root,"get_transform",0,0);
 if(!dt||!actualRoot||childObj(actualRoot,"alllog")!=dialog||childObj(dt,"rect/content")!=content||fault){fault=0;return NO;}
 P nav[2]={childObj(dt,"prebt"),childObj(dt,"nextbt")};
 S namesNav[2]={nil,nil};BOOL activeNav[2]={NO,NO};
 for(int j=0;j<2;j++){
 if(!nav[j]||!existsUnity(nav[j])||fault){fault=0;return NO;}
 namesNav[j]=asText(invoke(nav[j],"get_name",0,0));activeNav[j]=boolean(invoke(nav[j],"get_activeSelf",0,0));
 if(!namesNav[j]||fault){fault=0;return NO;}
 }
 if(!fullReportSame()||logList()!=content||rootInt(fullReport.root,"alllogpagenum")!=page||val(tr,"get_childCount")!=count||fault){fault=0;return NO;}
 for(int j=0;j<count;j++){
 int i=j;P child=invoke(tr,"GetChild",1,(P[]){&i});
 if(!child||invoke(child,"get_gameObject",0,0)!=objects[j]||!reportDirectObject(objects[j],content,names[j])||fault){fault=0;return NO;}
 }
 copyLog(content,YES);fault=0;if(!fullReportSame()||!currentWord.length)return NO;
 heldList=gchandle_new(content,0);if(!heldList)return NO;
 heldRowsCount=count;heldReportRoot=fullReport.root;heldReportRun=fullReport.run;heldRowNames=[names copy];filteredPage=page;filteredSize=count;
 P raw=unbox(invoke(tr,"get_sizeDelta",0,0),"Vector2");heldReportSizeValid=raw&&!fault;if(heldReportSizeValid)heldReportSize=*(XY*)raw;
 P above=invoke(tr,"get_parent",0,0),scroll=component(invoke(above,"get_gameObject",0,0),"ScrollRect");
 heldReportScroll=scroll&&!fault?real(invoke(scroll,"get_verticalNormalizedPosition",0,0)):1;if(!(heldReportScroll>=0&&heldReportScroll<=1))heldReportScroll=1;fault=0;
 for(int j=0;j<count;j++){heldRows[j]=gchandle_new(objects[j],0);if(!heldRows[j]){restoreRows();return NO;}}
 for(int j=0;j<2;j++){reportNav[j]=gchandle_new(nav[j],0);reportNavNames[j]=namesNav[j];reportNavWasActive[j]=activeNav[j];if(!reportNav[j]){restoreRows();return NO;}}
 // All objects held before any SetActive. Original rows are not removed.
 for(int j=0;j<count;j++){
 unsigned h=gchandle_new(objects[j],0);if(!h){restoreRows();return NO;}hiddenRow[nHidden++]=h;
 unsigned char no=0;invoke(objects[j],"SetActive",1,(P[]){&no});
 if(fault||boolean(invoke(objects[j],"get_activeSelf",0,0))||fault){restoreRows();return NO;}
 }
 for(int j=0;j<2;j++){if(!activeNav[j])continue;unsigned char no=0;invoke(nav[j],"SetActive",1,(P[]){&no});if(fault){restoreRows();return NO;}}
 generatedNames=[NSMutableArray new];generatedHandles=[NSMutableArray new];return YES;
}
static BOOL refreshReportResult(BOOL top){
 P content=managed(heldList);if(!content||!originalReportOwner())return NO;
 fault=0;P tr=invoke(content,"get_transform",0,0);invoke(fullReport.root,"refreshAllLogHeight",1,(P[]){tr});
 if(fault)return NO;
 if(top){P above=invoke(tr,"get_parent",0,0),scroll=component(invoke(above,"get_gameObject",0,0),"ScrollRect");
 if(scroll&&!fault){float y=1;invoke(scroll,"StopMovement",0,0);invoke(scroll,"set_verticalNormalizedPosition",1,(P[]){&y});}fault=0;}
 return YES;
}
static BOOL renderOneReport(int ordinal){
 if(!fullReportSame()||!heldOwnerSame())return NO;
 fault=0;P source=field("allhistory"),record=invoke(source,"get_Item",1,(P[]){&ordinal});
 int code=fault?-1:eventOrdinal(record);
 if(!record||code<0||fault||array_length(record)>256){fault=0;inlineUnknown++;return YES;}
 P content=managed(heldList),tr=invoke(content,"get_transform",0,0);int before=val(tr,"get_childCount");
 if(fault||before<heldRowsCount+generatedCount||before>heldRowsCount+(int)fullMatches.count+32){fault=0;return NO;}
 // Native ABI: void root.addallhistory(Int32[] record), exactly the call
 // at showalllogpage @1027688. It calls history.re and creates native rows.
 invoke(fullReport.root,"addallhistory",1,(P[]){record});
 if(fault)return NO;
 int after=val(tr,"get_childCount");
 if(fault)return NO;
 if(after==before){inlineUnknown++;return YES;}
 if(after!=before+1)return NO;
 int idx=before;P child=invoke(tr,"GetChild",1,(P[]){&idx}),obj=child?invoke(child,"get_gameObject",0,0):0;
 S name=obj?asText(invoke(obj,"get_name",0,0)):nil;
 if(!name||[name isEqual:@"old"]||!reportDirectObject(obj,content,name)||fault)return NO;
 for(int j=0;j<heldRowsCount;j++)if(obj==managed(heldRows[j]))return NO;
 if(generatedCount&&obj==managed(generatedHandle(generatedCount-1)))return NO;
 unsigned h=gchandle_new(obj,0);
 if(!h){removeOwnedReportObject(obj,content,name);return NO;}
 int slot=generatedCount++;[generatedHandles addObject:@((U)h)];[generatedNames addObject:name];
 // Native formatter text is only a search candidate. Verify what the game
 // actually placed in the generated row before keeping a free-text result.
 if(!boolean(invoke(obj,"get_activeInHierarchy",0,0))||fault)return NO;
 NSMutableArray *parts=[NSMutableArray new];int budget=1500;
 readLog(child,0,&budget,parts);
 if(fault||budget<=0)return NO;
 S text=normalizedLog([parts componentsJoinedByString:@""]);
 int category=reportCategory(fullWord);BOOL hit=category?
 (eventCodeMatch(category,code)||(category==8&&code==68?NO:logHit(text,fullWord))):
 (text.length&&[text containsString:fullWord]);
 if(!hit){
 if(!removeOwnedReportObject(obj,content,name))return NO;
 gchandle_free(h);generatedCount--;[generatedHandles removeObjectAtIndex:(U)slot];[generatedNames removeObjectAtIndex:(U)slot];inlineUnknown++;
 return YES;
 }
 inlineShown++;return YES;
}
static void materializeFullReport(U ticket){
 @try{
 if(reportSerial!=ticket||fullReport.ticket!=ticket||!reportRendering||!currentWord.length)return;
 if(!originalReportOwner()){abandonFullReport(@"原版密报已变化 · 已恢复原页",NO);return;}
 if(!reportMemoryBudget()){abandonFullReport(@"安全内存余量不足 · 已恢复原页，请缩小关键词",NO);return;}
 U memoryBefore=reportMemory();
 double start=[NSDate.date timeIntervalSinceReferenceDate];int batch=0;
 while((U)renderNext<fullMatches.count&&batch<6){
 int ordinal=[fullMatches[renderNext]intValue];
 if(!renderOneReport(ordinal)){abandonFullReport(@"原版列表生成未完成 · 已恢复原页",YES);return;}
 renderNext++;batch++;
 if([NSDate.date timeIntervalSinceReferenceDate]-start>.007)break;
 }
 U memoryAfter=reportMemory();
 if(memoryBefore&&memoryAfter&&memoryBefore>memoryAfter&&batch){
 U observed=(memoryBefore-memoryAfter)/(U)batch;
 if(observed>reportMemPerRow)reportMemPerRow=observed;
 }
 if(reportMemAvailable&&memoryAfter<67108864UL){abandonFullReport(@"安全内存余量不足 · 已恢复原页，请缩小关键词",NO);return;}
 double now=[NSDate.date timeIntervalSinceReferenceDate];
 if(!renderLayoutTime||renderNext-renderLayoutAt>=24||now-renderLayoutTime>.3||(U)renderNext==fullMatches.count){
 if(!refreshReportResult(!renderLayoutTime)){abandonFullReport(@"原版列表刷新未完成 · 已恢复原页",YES);return;}
 renderLayoutAt=renderNext;renderLayoutTime=now;
 }
 if((U)renderNext==fullMatches.count){reportRendering=NO;reportComplete=YES;inlineStatus();return;}
 inlineStatus();later(.025,^{materializeFullReport(ticket);});
 }@catch(id e){abandonFullReport(@"原版列表生成未完成 · 重试",YES);}
}
static void beginNativeResults(void){
 if(!fullReportReady||reportComplete||reportRendering||!currentWord.length)return;
 reportMemPerRow=524288;
 if(!reportMemoryBudget()){inlineError=fmt(@"命中 %lu 条 · 无法核实安全内存余量，请缩小关键词",fullMatches.count);inlineStatus();return;}
 if(!holdOriginalReportPage()){inlineError=@"正在核对原版密报";inlineStatus();return;}
 inlineError=nil;reportRendering=YES;U ticket=reportSerial;renderNext=inlineShown=inlineUnknown=0;
 later(.025,^{materializeFullReport(ticket);});inlineStatus();
}
static void watchFullReport(void){
 if(!currentWord.length)return;
 if(!fullMatches||!fullReportSame()){abandonFullReport(@"原版密报已更新 · 重新筛选",NO);return;}
 if(inlineReportAuto(fullReport.root)){abandonFullReport(@"原版自动播放中 · 暂停后筛选",NO);return;}
 if((reportRendering||reportComplete)&&!originalReportOwner()){abandonFullReport(@"原版密报已变化 · 重新筛选",NO);return;}
 if(fullReportReady&&!reportRendering&&!reportComplete)beginNativeResults();
 inlineStatus();
}
static void scanFullReport(U ticket){
 @try{
 if(!fullMatches||fullReport.ticket!=ticket||reportSerial!=ticket||!currentWord.length)return;
 if(!fullReportSame()){abandonFullReport(@"原版密报已更新 · 重新筛选",NO);return;}
 double start=[NSDate.date timeIntervalSinceReferenceDate];int batch=0;
 while(fullReport.next<fullReport.count&&batch<24){
 int i=fullReport.next++;fault=0;P row=invoke(field("allhistory"),"get_Item",1,(P[]){&i});
 S text=fault?nil:nativeReportText(row);
 if(!text||fault){fullReport.skipped++;fault=0;}
 if(reportCategory(fullWord)){if(reportCategoryHit(row,text,fullWord))[fullMatches addObject:@(i)];}
 else if(text&&[normalizedLog(text) containsString:fullWord])[fullMatches addObject:@(i)];
 batch++;if(batch&&[NSDate.date timeIntervalSinceReferenceDate]-start>.007)break;
 }
 if(!fullReportSame()){abandonFullReport(@"原版密报已更新 · 重新筛选",NO);return;}
 if(fullReport.next==fullReport.count){fullReportReady=YES;beginNativeResults();inlineStatus();return;}
 inlineStatus();later(.025,^{scanFullReport(ticket);});
 }@catch(id e){abandonFullReport(@"全报检索未完成 · 重试",NO);}
}
static void inlineSelect(S key,BOOL global){
 (void)global;restoreRows();resetFullReport();currentWord=nil;[bar endEditing:YES];
 S query=normalizedLog(key);if(!query.length){inlineStatus();return;}
 FullReportState snap;if(!fullSnapshot(&snap)){inlineError=@"原版密报尚未就绪 · 重试";inlineStatus();return;}
 if(inlineReportAuto(snap.root)){inlineError=@"原版自动播放中 · 暂停后筛选";inlineStatus();return;}
 if(logOwner!=snap.root){clearLogs();logOwner=snap.root;}
 logWasOpen=YES;currentWord=query;fullWord=query;fullReport=snap;fullMatches=[NSMutableArray new];
 fullReport.ticket=reportSerial;U ticket=reportSerial;
 inlineStatus();later(.025,^{scanFullReport(ticket);});
}
static void beginFullReport(S key){inlineSelect(key,YES);}
