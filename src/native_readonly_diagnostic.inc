
/* Private manually selected read-only diagnostic. No background hooks, no
 * native setters, no saves, no state registration. Graph execution is local. */
#include "native_readonly_diagnostic_graphs.h"
static PJParse nraDiagScratch;static PJGraph nraDiagGraph;static PBState nraDiagState;static PBNativeHost nraDiagHost;
static BOOL nraDiagBusy;
static BOOL nraDiagCompare(NRAContext a,S key,S method,int kind,int argc,NSMutableArray*lines){
 NSArray*v=nraRead(a,key);if(!storyArray(v,3,3)||!nraScope(a)){[lines addObject:fmt(@"Q FAIL %@ scope/read",key)];return NO;}
 P p=person(a.pid);if(p!=a.actor||fault)return NO;int k=a.king;P args[]={&k};P raw=invoke(p,method.UTF8String,argc,argc?args:0);
 if(!raw||fault){[lines addObject:fmt(@"Q FAIL %@ existing getter",key)];return NO;}
 P q=unbox(raw,kind==1?"Single":kind==2?"Boolean":"Int32");if(!q||fault)return NO;
 double original=kind==1?*(float*)q:kind==2?*(unsigned char*)q:*(int*)q;
 BOOL ok=[v[2]doubleValue]==original&&nraScope(a)&&!fault;
 [lines addObject:fmt(@"Q %@ %@ native=%.8g menu=%.8g",ok?@"PASS":@"FAIL",key,[v[2]doubleValue],original)];return ok;
}
static BOOL nraDiagGraphRun(NRAContext a,const unsigned char*data,U length,int graph,int choice,NSMutableArray*lines){
 if(!nraScope(a))return NO;__attribute__((objc_precise_lifetime)) NSData*b=[NSData dataWithBytes:data length:length];
 int pid=a.pid;PB64 session=(PB64)graph*16+(PB64)choice+1;
 if(!pbNativeStartJSON(&nraDiagState,&nraDiagHost,&nraDiagScratch,&nraDiagGraph,b,session,&pid,1)){[lines addObject:fmt(@"G%d parse/start FAIL",graph)];return NO;}
 P p0=person(a.pid);if(!p0||p0!=a.actor||fault){nraDiagHost.keys=nil;nraDiagState=(PBState){.blocked=1};nraDiagGraph.plan=(PBPlan){0};return NO;}int k=a.king;int age=val(p0,"get_age");float politics=attr(p0,0);int loyalty=integer(invoke(p0,"getloyalty",1,(P[]){&k}));
 if(!p0||fault||!nraScope(a)){nraDiagHost.keys=nil;nraDiagState=(PBState){.blocked=1};nraDiagGraph.plan=(PBPlan){0};return NO;}
 BOOL ok=YES;int stages=0,checked=0;@try{
  while(!nraDiagState.done&&stages<64){
   if(!nraScope(a)){ok=NO;break;}PBStage out;if(!pbNativeStep(&nraDiagState,&nraDiagHost,&out)){ok=NO;break;}stages++;
   if(!pbIndex(out.node,nraDiagGraph.plan.count)){ok=NO;break;}
   PJSlice n=nraDiagGraph.ids[out.node];if(n.len<1||n.len>64){ok=NO;break;}
   char id0[65];for(int i=0;i<n.len;i++)id0[i]=(char)nraDiagGraph.source[n.at+i];id0[n.len]=0;
   [lines addObject:fmt(@"G%d %s op=%d branch=%d",graph,id0,out.op,out.branch)];
   // Private fixture oracle; production VM remains completely data-driven.
   int expected=-1;if(graph==1&&!strcmp(id0,"age"))expected=age>=20;else if(graph==1&&!strcmp(id0,"statecheck"))expected=choice==0;
   else if(graph==2&&!strcmp(id0,"politics"))expected=politics>75.5;else if(graph==2&&!strcmp(id0,"loyalty"))expected=loyalty>=0;
   if(out.op==PB_TEST_NATIVE||out.op==PB_TEST_STATE){if(expected<0||out.branch!=expected){[lines addObject:fmt(@"G%d fixture independent branch FAIL",graph)];ok=NO;break;}checked++;}
   if(out.op==PB_CHOICE){[lines addObject:fmt(@"G%d diagnostic choice=%d (local only)",graph,choice)];if(!pbNativeChoose(&nraDiagState,choice)){ok=NO;break;}}
  }
  ok=ok&&checked==2&&nraDiagState.done&&nraScope(a)&&!fault;
  [lines addObject:fmt(@"G%d %@ stages=%d",graph,ok?@"PASS":@"FAIL",stages)];return ok;
 }@finally{nraDiagHost.keys=nil;nraDiagState=(PBState){.blocked=1};nraDiagGraph.plan=(PBPlan){0};}
}
/* Opt-in diagnostic: private local numeric NPCs only. No game mutations.
 * Repeated same seed is tested only in the same unchanged native context. */
static BOOL nrasManualCheck(NRAContext a,NSMutableArray*lines){
 if(!nraScope(a)){[lines addObject:@"NPC BLOCKED scope"];return NO;}
 P live=field("liveperson");int n=live?val(live,"get_Count"):-1;
 if(fault||n<1){[lines addObject:@"NPC FAIL native pool"];return NO;}
 NRASResult exact={0};S why=nil;
 BOOL ok=nrasSelect(a,NRAS_ALL,a.pid,0,&exact,&why)&&exact.pid==a.pid&&exact.context.actor==a.actor&&nrasRevalidate(exact);
 [lines addObject:fmt(@"NPC EXACT %@ id=%d %@",ok?@"PASS":@"FAIL",ok?exact.pid:0,why?:@"S99")];
 const unsigned long long seed=0xc7417932ab71ULL;
 if(n>5000){[lines addObject:@"NPC RANDOM BLOCKED pool over 5000"];return NO;}
 if(n>512){
  NRASResult hit={0};S reason=nil;
  BOOL valid=nrasSelect(a,NRAS_ALL,0,seed,&hit,&reason)&&nrasRevalidate(hit)&&nraScope(a)&&!fault;
  [lines addObject:fmt(@"NPC LARGE ALL %@ count=%d %@; category repeats SKIPPED",valid?@"PASS":@"FAIL",hit.poolCount,reason?:@"-")];
  return valid&&ok;
 }
 for(int c=NRAS_ALL;c<=NRAS_ZONGSHI;c++){
  if(!nraScope(a)){[lines addObject:fmt(@"NPC CAT%d BLOCKED scope",c)];ok=NO;break;}
  NRASResult a1={0},a2={0};S w1=nil,w2=nil;
  BOOL one=nrasSelect(a,c,0,seed,&a1,&w1),two=nrasSelect(a,c,0,seed,&a2,&w2);
  BOOL empty=!one&&!two&&[w1 isEqual:@"S05 EMPTY"]&&[w2 isEqual:@"S05 EMPTY"]&&nraScope(a);
  if(empty){[lines addObject:fmt(@"NPC CAT%d EMPTY count=0",c)];continue;}
  BOOL pass=one&&two&&a1.pid==a2.pid&&a1.poolCount==a2.poolCount&&a1.context.actor==a2.context.actor&&a1.liveList==a2.liveList&&a1.persons==a2.persons&&nrasRevalidate(a1)&&nrasRevalidate(a2)&&nraScope(a)&&!fault;
  [lines addObject:fmt(@"NPC CAT%d %@ count=%d id=%d repeat=%d %@ / %@",c,pass?@"PASS":@"FAIL",a1.poolCount,pass?a1.pid:0,pass,w1?:@"S99",w2?:@"S99")];ok=ok&&pass;
 }
 return ok;
}
static S nraDiagnosticRun(int pid){
 int saved=fault;fault=0;NSMutableArray*lines=[NSMutableArray new];BOOL ok=NO;NRAContext a={0};
 @try{
  if(panel||!nraCapture(pid,&a)){[lines addObject:@"NRA01 FAIL current original stable game/confirmed numeric actor unavailable"];return [lines componentsJoinedByString:@"\n"];}
  [lines addObject:fmt(@"NRA00 PASS confirmed current NPC #%d, year=%d month=%d",pid,a.year,a.month)];
  struct {const char*key,*method;int kind,argc;} static const queries[]={
   {"attribute:age","get_age",0,0},{"attribute:sex","get_sex",0,0},{"attribute:personality","get_cha",0,0},{"attribute:job","get_job",0,0},{"attribute:pjob","get_pjob",0,0},{"attribute:position","get_pos",0,0},{"attribute:partner","get_par",0,0},{"attribute:love","getlove",0,1},{"attribute:loyalty","getloyalty",0,1},{"attribute:politics","get_skill0",1,0},{"attribute:military","get_skill1",1,0},{"attribute:alive","get_live",2,0},{"attribute:leave","get_leave",2,0}
  };
  for(U i=0;i<sizeof(queries)/sizeof(queries[0]);i++)if(!nraDiagCompare(a,fmt(@"%s",queries[i].key),fmt(@"%s",queries[i].method),queries[i].kind,queries[i].argc,lines))return [lines componentsJoinedByString:@"\n"];
  NSArray*date=nraRead(a,@"attribute:date");if(!storyArray(date,4,4)||[date[2]intValue]!=a.year||[date[3]intValue]!=a.month){[lines addObject:@"DATE FAIL"];return [lines componentsJoinedByString:@"\n"];}[lines addObject:@"DATE PASS"];
  int raw=-1,pos=-1;S why=nil;BOOL locOK=nraLocate(a,&raw,&pos,&why);fault=0;
  if(locOK&&nraScope(a)){
   NSArray*loc=nraRead(a,fmt(@"pal:%d",pos)),*negative=nraRead(a,fmt(@"pal:%d",pos==0?1:0));
   locOK=storyArray(loc,4,4)&&storyArray(negative,4,4)&&[loc[2]intValue]==pos&&[negative[2]intValue]==pos&&[loc[3]intValue]==1&&[negative[3]intValue]==0&&nraScope(a)&&!fault;
   if(!locOK)why=@"L19 query positive/negative";
  }else locOK=NO;
  [lines addObject:fmt(@"LOC %@ raw=%d effective=%d %@",locOK?@"PASS":@"FAIL",raw,pos,why?:@"L99")];
  fault=0;BOOL g1=NO,g2=NO;
  if(nraScope(a))g1=nraDiagGraphRun(a,nraDiagnosticGraph1,sizeof(nraDiagnosticGraph1),1,0,lines);else [lines addObject:@"G1 BLOCKED scope"];
  fault=0;if(nraScope(a))g2=nraDiagGraphRun(a,nraDiagnosticGraph2,sizeof(nraDiagnosticGraph2),2,0,lines);else [lines addObject:@"G2 BLOCKED scope"];
  fault=0;BOOL npcOK=nrasManualCheck(a,lines);
  fault=0;int harem=-1;S hw=nil;BOOL haremOK=nraHarem(a,&harem,&hw);[lines addObject:fmt(@"HAREM %@ count=%d %@",haremOK?@"PASS":@"FAIL",harem,hw?:@"H99")];
  ok=locOK&&g1&&g2&&nraScope(a)&&!fault;
  [lines addObject:fmt(@"NRA FINAL %@ LOC=%d G1=%d G2=%d; NPC=%d independent; read-only",ok?@"PASS":@"PARTIAL/FAIL",locOK,g1,g2,npcOK)];
  return [lines componentsJoinedByString:@"\n"];
 }@catch(id ex){[lines addObject:@"NRA EXCEPTION aborted"];return [lines componentsJoinedByString:@"\n"];}@finally{fault=saved;}
}
static void nraManualDiagnostic(void){
 if(nraDiagBusy)return;ask(@"地点读取 + 随机人物池诊断",@"先关闭人物资料和移动列表，回到普通游戏画面。输入一名在世人物编号。一次检查人物属性、日期、地点读取及随机现有人物池；超过512人时只做一次全局抽取，跳过分类重复测试。全程只读，不修改人物或存档。",@"",YES,^(S input0){
  int pid=number(input0,1,2147483647);if(pid<1){note(@"人物编号无效，不执行。",^{diagnose();});return;}
  if(nraDiagBusy)return;nraDiagBusy=YES;S result=nil;
  @try{fold();if(panel)result=@"NRA02 FAIL menu did not close";else result=nraDiagnosticRun(pid);}
  @finally{nraDiagBusy=NO;}
  Box b=box(@"地点读取 + 随机人物池诊断",result?:@"NRA03 FAIL empty result");item(b,@"复制地点与人物池诊断",^{UIPasteboard.generalPasteboard.string=result?:@"";note(@"已复制。",^{diagnose();});});item(b,@"返回诊断",^{diagnose();});closeBox(b,@"关闭");
 });
}
