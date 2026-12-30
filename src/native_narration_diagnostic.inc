/* Explicit private one-shot. First row shows original owned narration;
 * return to same row after touching the native narration to close it. */
static BOOL nnDiagStarted,nnDiagBusy;
static S nnDiagResult;
static void nnManualDiagnostic(void){
 if(nnDiagBusy)return;
 if(pbgNarrationOwns()){note(@"当前JSON图持有原生旁白，请返回图预览确认或取消。",^{pbgPage();});return;}
 nnDiagBusy=YES;int saved=fault;fault=0;BOOL showResult=YES;
 @try{
  if(!nnDiagStarted&&!nnHandle){
   nnDiagStarted=YES;fold();
   NNReceipt r=nnPresent(@"庭院寂静，微风轻拂。");
   nnDiagResult=nnStage?:@"NN12 FAIL no receipt";
   if(r==NN_VISIBLE){showResult=NO;return;}
  }else if(nnHandle){
   // Must only observe a verified native dismissal before freeing the lease.
   fold();NNReceipt r=nnPoll();
   BOOL clean=nnClose();
   nnDiagResult=clean?(r==NN_DISMISSED?@"NN00 PASS native text; native local dismiss; owned clone cleanup":r==NN_VISIBLE?@"NN13 FAIL narration not dismissed; owned clone removed":@"NN14 FAIL native scope changed; owned clone removed"):@"NN10 FAIL owned clone cleanup unverified";
  }
 }@catch(id ex){nnDiagResult=@"NN15 EXCEPTION stopped; no replay";if(nnHandle&&!nnClose())nnDiagResult=@"NN10 FAIL owned clone cleanup unverified";}
 @finally{
  nnDiagBusy=NO;fault=saved;
  if(showResult){S result=nnDiagResult?:@"NN12 FAIL no receipt";Box b=box(@"原生旁白验收",result);item(b,@"复制验收结果",^{UIPasteboard.generalPasteboard.string=result;});closeBox(b,@"关闭");}
 }
}
