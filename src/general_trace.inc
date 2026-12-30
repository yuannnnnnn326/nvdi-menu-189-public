/* One opt-in, bounded, read-only trace session. No game state or content logging. */
static NSMutableArray *generalTraceRows;static NSMutableDictionary *generalTraceLast;static S generalTraceSaved;
static U generalTraceSessionID;
static double generalTraceStart,generalTraceNext,generalTraceUntil,generalTraceHeartbeat;
static U generalTraceDropped;static BOOL generalTraceWasSave;
static void (*generalTraceLogger)(S,...);
static void generalTraceNote(S stage,S detail){
 if(!generalTraceArmed||!stage||!detail)return;@try{
 double now=[NSDate.date timeIntervalSinceReferenceDate];if([generalTraceLast[stage]isEqual:detail])return;generalTraceLast[stage]=detail;
 S line=fmt(@"t=%.2f %@ | %@",now-generalTraceStart,stage,detail);if(generalTraceRows.count>=160){[generalTraceRows removeObjectAtIndex:1];generalTraceDropped++;}[generalTraceRows addObject:line];
 if(generalTraceLogger)generalTraceLogger(@"ZZ-GENERAL-3E %@",line);
 }@catch(id e){}
}
static S generalNode(S name){
 if(!name.length||name.length>56)return @"-";char buf[57];for(U i=0;i<name.length;i++){ch c=[name characterAtIndex:i];if(c>='0'&&c<='9')buf[i]='#';else if((c>='a'&&c<='z')||(c>='A'&&c<='Z')||c=='_'||c=='-'||c=='('||c==')')buf[i]=(char)c;else return @"<nontechnical>";}buf[name.length]=0;return fmt(@"%s",buf);
}
static void generalTraceMenu(S title,long tag){
 if(!generalTraceArmed)return;S kind=@"other";NSArray *keys=@[@"复活",@"存档",@"读档",@"人物名册",@"捏脸",@"外貌",@"驻颜",@"服饰",@"官职",@"政务",@"提案",@"宫宴",@"回信",@"生辰",@"菜单扩展",@"诊断",@"黑化",@"重返十八岁",@"性别",@"关注",@"姓名",@"精力",@"查抄",@"密报",@"批奏"];for(U i=0;i<keys.count;i++)if([title containsString:keys[i]]){kind=keys[i];break;}
 generalTraceNote(@"menu",fmt(@"%@ action=%ld",kind,tag));
}
static void generalTraceCodes(S result){
 if(!generalTraceArmed||!result)return;NSMutableArray *codes=[NSMutableArray new];NSArray *rows0=[result componentsSeparatedByString:@"\n"];for(U i=0;i<rows0.count;i++){S s=rows0[i];if(![s hasPrefix:@"REV-"]&&![s hasPrefix:@"GEN-"]&&![s hasPrefix:@"SEL-"])continue;char b[33];U j=0;for(;j<s.length&&j<32;j++){ch c=[s characterAtIndex:j];if(!((c>='A'&&c<='Z')||(c>='0'&&c<='9')||c=='-'))break;b[j]=(char)c;}b[j]=0;if(j)[codes addObject:fmt(@"%s",b)];}if(codes.count)generalTraceNote(@"result.codes",[codes componentsJoinedByString:@","]);
}
static void generalTraceStop(void){
 if(!generalTraceArmed)return;generalTraceNote(@"session",@"stop");generalTraceArmed=NO;crownTraceArmed=NO;mailTraceArmed=NO;wearTraceArmed=NO;if(generalTraceWasSave)saveTraceArmed=NO;
}
#include "audit126.inc"
static void generalTraceTick(void){
 if(!generalTraceArmed)return;double now=[NSDate.date timeIntervalSinceReferenceDate];if(now>=generalTraceUntil||now<generalTraceStart){generalTraceStop();return;}if(now<generalTraceNext)return;generalTraceNext=now+.45;
 int prior=fault;fault=0;@try{
 if(!ready||!thread_current()){generalTraceNote(@"runtime",fmt(@"ready=%d",ready));return;}
 P r=field("root0");int y=r?val(r,"get_year"):-1,m=r?val(r,"get_month"):-1,err=fault;fault=0;NSMutableArray *native=[NSMutableArray new];
 const char *local[]={"sysbt","sysbt0","sysbt3","gov","gov/rect/content","gov/detail","gov1","apply","applydetail","move","infotoface","alllog","eventwithbt",0};for(int i=0;local[i];i++){P o=storyNativePage(r,"Canvas",local[i]);if(bdMailActive(o))[native addObject:fmt(@"%s",local[i])];fault=0;}
 const char *other[]={"Canvas1/config","Canvas1/info","Canvas1/keju","Canvas1/setjob","Canvas1/punish","Canvas1/rename","Canvas1/chooselist1","Canvas1/yesorno","Canvas1/yesornowithbt","Canvas1/enterwithbt","Canvas1/startgame","Canvas1/gameend","Canvas1/waitclick","Canvas5/alllog",0};for(int i=0;other[i];i++){if(find(other[i]))[native addObject:fmt(@"%s",other[i])];fault=0;}
 BOOL ap126=[native containsObject:@"apply"]||[native containsObject:@"applydetail"];
 if(ap126)generalTraceNext=now+.12;
 audit126(r,y,m,ap126,[native containsObject:@"applydetail"]);fault=0;
 // Limit sampling to the two relevant screens. No names or player text.
 if(r&&([native containsObject:@"apply"]||[native containsObject:@"applydetail"]||[native containsObject:@"Canvas1/keju"])){
  int hp=val(r,"get_hp");
  generalTraceNote(@"ordinary.flow",fmt(@"exam=%d apply=%d detail=%d confirm=%d hp=%d valid=%d",[native containsObject:@"Canvas1/keju"],[native containsObject:@"apply"],[native containsObject:@"applydetail"],[native containsObject:@"Canvas1/yesorno"]||[native containsObject:@"Canvas1/yesornowithbt"],hp,!fault));fault=0;
 }
 S snap=fmt(@"date=%d/%d root=%d game=%d skip=%d save=%d cfgSave=%d party=%d menu=%d privateFault=%d slot=%d fault=%d views=[%@]",y,m,r!=0,inGame(),saveTraceFlag(r,"onskip"),saveTraceFlag(r,"onsave"),saveTraceFlag(r,"onConfigSave"),saveTraceFlag(r,"onparty"),panel!=nil,privateFault,slotLabLocked(),err,[native componentsJoinedByString:@","]);
 generalTraceNote(@"state",snap);if(now>=generalTraceHeartbeat){generalTraceHeartbeat=now+12;generalTraceNote(@"heartbeat",fmt(@"%d/%d t=%.0f",y,m,now-generalTraceStart));}
 fault=0;P c=uiImage?class_from_name(uiImage,"UnityEngine.EventSystems","EventSystem"):0,es=c?call(c,0,"get_current",0,0):0,selected=es?invoke(es,"get_currentSelectedGameObject",0,0):0;
 if(selected&&!fault){S nm=asText(invoke(selected,"get_name",0,0));P tr=invoke(selected,"get_transform",0,0),parent=tr?invoke(tr,"get_parent",0,0):0,po=parent?invoke(parent,"get_gameObject",0,0):0;S parentName=po?asText(invoke(po,"get_name",0,0)):@"-";if(!fault)generalTraceNote(@"native.selected",fmt(@"%@/%@",generalNode(parentName),generalNode(nm)));}else if(!fault)generalTraceNote(@"native.selected",@"none");
 }@catch(id e){generalTraceNote(@"runtime",@"snapshot exception");}@finally{fault=prior;}
}
static void generalTraceBegin(void){
 if(generalTraceArmed)generalTraceStop();if(++generalTraceSessionID==0)++generalTraceSessionID;generalTraceSaved=nil;generalTraceRows=[NSMutableArray new];generalTraceLast=[NSMutableDictionary new];generalTraceDropped=0;generalTraceStart=[NSDate.date timeIntervalSinceReferenceDate];generalTraceUntil=generalTraceStart+600;generalTraceHeartbeat=generalTraceNext=0;generalTraceLogger=(void(*)(S,...))dlsym((P)-2,"NSLog");generalTraceArmed=YES;generalTraceNote(@"session",@"begin; state/selection/error/branch sampling only");
 crownTraceBegin();crownTraceLogger=0;mailTraceBegin();wearTraceArmed=YES;wearTraceText=nil;
 int old=fault;fault=0;S dir=(ready&&thread_current()&&inGame())?saveTracePath():nil;fault=old;saveTraceArmed=NO;saveTraceRows=[NSMutableArray new];saveTraceLast=nil;saveTraceDropped=0;generalTraceWasSave=dir.length>0;
 if(generalTraceWasSave){saveTraceDir=dir;saveTraceStart=generalTraceStart;saveTraceNext=generalTraceStart;saveTraceArmed=YES;saveTraceObserve();}generalTraceTick();
}
static void generalTail(NSMutableArray *out,S title,NSArray *a,U cap){[out addObject:title];U j=a.count>cap?a.count-cap:0;for(;j<a.count;j++)[out addObject:a[j]];}
static S generalTraceCopy(void){
 if(!generalTraceRows.count)return @"尚未开始通用采样";if(generalTraceSaved&&!generalTraceArmed)return generalTraceSaved;generalTraceTick();generalTraceStop();
 NSMutableArray *out=[NSMutableArray new];[out addObject:fmt(@"ZZ-GENERAL-TRACE-MENU build154 report=%@ dropped=%lu\n仅技术状态/错误码/页面及选择对象采样；非视频、不含姓名或存档内容。",NSDate.date,generalTraceDropped)];generalTail(out,@"=== 通用页面及分支 ===",generalTraceRows,160);
 generalTail(out,@"=== 来信/宫宴 ===",mailTraceLines,36);generalTail(out,@"=== 存读档元数据 ===",saveTraceRows,18);generalTail(out,@"=== 主控头像状态 ===",crownTraceStates,20);
 if(!__atomic_exchange_n(&crownTraceLock,1,__ATOMIC_ACQUIRE)){[out addObject:@"=== 主控头像最近分支 ==="];int first=crownTraceCount>48?crownTraceCount-48:0;for(int j=first;j<crownTraceCount;j++){CrownTraceEvent e=crownTraceEvents[(crownTraceWrite+1024-crownTraceCount+j)%1024];[out addObject:fmt(@"t=%.2f %s a=%llx b=%llx arg=%d fault=%d",e.t-generalTraceStart,e.tag,(unsigned long long)e.a,(unsigned long long)e.b,e.v,e.err)];}__atomic_store_n(&crownTraceLock,0,__ATOMIC_RELEASE);}
 if(wearTraceText.length){[out addObject:@"=== 最近服饰技术采样 ==="];[out addObject:wearTraceText];}generalTraceSaved=[out componentsJoinedByString:@"\n"];return generalTraceSaved;
}
