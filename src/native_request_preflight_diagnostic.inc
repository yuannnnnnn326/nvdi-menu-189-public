/* Manual, local current-save numeric ID confirmation; no background execution.
 * Diagnostic only, no native request submission, RNG or state changes.
 * Clipboard receipt contains result and generic reason only. */
static BOOL nrqDiagnosticBusy;
static S nqoManualReadSummary(int pid);
static S nrqDiagnosticRun(int pid){
 int saved=fault;fault=0;NRAContext a={0};
 @try{
  if(panel||!nraCapture(pid,&a)||!nraScope(a))return @"RQ01 INVALID current stable game / numeric actor unavailable; native row UNKNOWN; read-only";
  S reason=nil;NRQResult r=nrqPreflight(a,&reason);
  S eligibility=nil;
  if(r==NRQ_INVALID)eligibility=fmt(@"RQ INVALID | %@ | native row UNKNOWN | read-only",reason?:@"RQ99");
  else if(r==NRQ_EXISTING_EXACT)eligibility=fmt(@"RQ EXISTING_EXACT | %@ | one exact native row VERIFIED | read-only",reason?:@"RQ99");
  else if(r==NRQ_ELIGIBLE_NO_ROW)eligibility=fmt(@"RQ ELIGIBLE_NO_ROW | %@ | exact native row ABSENT | read-only",reason?:@"RQ99");
  else eligibility=fmt(@"RQ REJECTED | %@ | exact native row ABSENT | read-only",reason?:@"RQ99");
  return fmt(@"%@\n%@",eligibility,nqoManualReadSummary(pid));
 }@catch(id ex){return @"RQ98 INVALID diagnostic exception; native row UNKNOWN; read-only";}
 @finally{fault=saved;}
}
static void nrqManualDiagnostic(void){
 if(nrqDiagnosticBusy)return;
 ask(@"原生入宫请求资格检查（只读）",@"填写当前存档中一名现有人物编号。确认后关闭奏折，只读取原生来信条件及是否已有对应请求，不发送来信、不执行随机判定。",@"",YES,^(S input0){
  int pid=number(input0,1,2147483647);
  if(pid<1){note(@"人物编号无效，未执行。",^{diagnose();});return;}
  if(nrqDiagnosticBusy)return;nrqDiagnosticBusy=YES;S result=nil;
  @try{fold();result=panel?@"RQ01 INVALID menu did not close; native row UNKNOWN; read-only":nrqDiagnosticRun(pid);}
  @finally{nrqDiagnosticBusy=NO;}
  Box b=box(@"原生入宫请求资格检查（只读）",result?:@"RQ99 INVALID empty result; native row UNKNOWN; read-only");
  item(b,@"复制资格检查结果",^{UIPasteboard.generalPasteboard.string=result?:@"RQ99 INVALID";note(@"已复制。",^{diagnose();});});
  item(b,@"返回诊断",^{diagnose();});closeBox(b,@"关闭");
 });
}
