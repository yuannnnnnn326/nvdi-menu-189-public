/* Explicit one-shot, read-only diagnostic for native acquaintance selection.
 * No event hooks, background polling, save changes, name/ID logging or reuse. */
static BOOL nakDiagBusy;
static S nakDiagnosticRun(unsigned mask){
 int saved=fault;fault=0;NRAContext anchor={0};NAKSelectResult r={0};
 @try{
  if(!mask||(mask&~63u)||((mask&1u)&&mask!=1u))return @"NAK01 FAIL invalid mask";
  if(panel||!ready||!thread_current())return @"NAK02 FAIL menu/native game unavailable";
  int currentKing=king();if(currentKing<=0||fault||!nraCapture(currentKing,&anchor)||!storyStable(anchor.root)||fault)
   return @"NAK03 FAIL current ordinary world unavailable";
  int raw=-1,effective=-1;S locationReason=nil;
  if(!nraLocate(anchor,&raw,&effective,&locationReason)||fault)return fmt(@"NAK04 FAIL ordinary original page required; %@",locationReason?:@"L99");
  P list=field("liveperson");int roster=list?val(list,"get_Count"):-1;
  if(!list||fault||roster<1)return @"NAK05 FAIL native live roster";
  // This is a synchronous private diagnostic, not the production cap.
  if(roster>1000)return fmt(@"NAK06 BLOCKED diagnostic roster_count=%d cap=1000; no partial or repeated scan",roster);
  double start=[NSDate.date timeIntervalSinceReferenceDate];S why=nil;
  // Caller-local seed, never calls the game's RNG. No repeat selection.
  const unsigned long long seed=0xa6a3bd9e027f13d9ULL;
  NAKSelectStatus status=nakSelectUnknown(anchor,mask,seed,&r,&why);
  double ms=([NSDate.date timeIntervalSinceReferenceDate]-start)*1000.0;
  if(status==NAKS_EMPTY&&nraScope(anchor)&&!fault)
   return fmt(@"NAK00 EMPTY mask=%u roster_count=%d eligible_count=0 time_ms=%.0f; original predicate, read-only",mask,roster,ms);
  if(status!=NAKS_SELECTED||!r.selected.valid||!r.recognition.eligible)
   return fmt(@"NAK07 FAIL mask=%u roster_count=%d time_ms=%.0f; %@ fault=%d",mask,roster,ms,why?:@"KS99",fault);
  // A second boolean read for the exact selected NPC is not another random scan.
  NAKnowResult actual={0};
  if(!nakRevalidateUnknown(r)||!nakRead(r.selected,&actual)||!actual.eligible||
  actual.npcKnowsRuler||actual.rulerKnowsNPC||r.categoryMask!=mask||!nraScope(anchor)||fault)
   return fmt(@"NAK08 FAIL selected eligibility readback; mask=%u eligible_count=%d",mask,r.selected.poolCount);
  return fmt(@"NAK00 PASS mask=%u roster_count=%d eligible_count=%d npc_knows_ruler=%d ruler_knows_npc=%d time_ms=%.0f; exact original checkknow; read-only",mask,roster,r.selected.poolCount,(int)actual.npcKnowsRuler,(int)actual.rulerKnowsNPC,ms);
 }@catch(id ex){return @"NAK09 EXCEPTION stopped; no retry";}
 @finally{r=(NAKSelectResult){0};anchor=(NRAContext){0};fault=saved;}
}
static void nakDiagExecute(unsigned mask){
 if(nakDiagBusy)return;nakDiagBusy=YES;S result=nil;
 @try{fold();result=panel?@"NAK02 FAIL menu did not close":nakDiagnosticRun(mask);}
 @catch(id ex){result=@"NAK09 EXCEPTION stopped; no retry";}
 @finally{nakDiagBusy=NO;}
 Box b=box(@"原版不认识随机诊断",result?:@"NAK10 FAIL empty result");
 item(b,@"复制本次匿名结果",^{UIPasteboard.generalPasteboard.string=result?:@"";note(@"已复制。",^{diagnose();});});
 item(b,@"返回诊断",^{diagnose();});closeBox(b,@"关闭");
}
static void nakDiagChoose(unsigned mask){
 if(nakDiagBusy)return;
 Box b=box(@"原版不认识随机诊断",@"请在普通游戏场景执行。选择人物范围（可多选），只执行一次。仅输出候选数量及原版判断，不显示人物姓名或编号。");
 item(b,mask==1u?@"✓ 全部现有人物":@"全部现有人物",^{nakDiagChoose(1u);});
 static const char *labels[]={"后宫","文官","武官","平民","宗室"};
 for(int c=1;c<=5;c++){
  unsigned bit=1u<<c;BOOL set=(mask&bit)!=0;S label=fmt(@"%s %s",set?"✓":"□",labels[c-1]);
  item(b,label,^{unsigned m=(mask==1u?0:mask)^bit;nakDiagChoose(m);});
 }
 if(mask)item(b,@"执行一次（只读）",^{nakDiagExecute(mask);});
 else disabled(b,@"至少选择一个范围");
 item(b,@"返回诊断",^{diagnose();});closeBox(b,@"关闭");
}
static __attribute__((used)) void nakManualDiagnostic(void){nakDiagChoose(1u<<NRAS_PLAIN_COMMONER);}
