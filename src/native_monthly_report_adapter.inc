/* Isolated native monthly report view lease. No history/sidecar/game writes.
 * Native showalllogpage (10272e4) indexes allhistory in groups of 10; 
 * person.addhistory [0]=pid,[1]=year,[2]=month (f3de58/f3dea4/f3dee8).
 * Native root.gethistoty0 (1027aa4) creates infoevent0 with TMP text1.
 * report page sets dns.ongame=0; do not use ordinary stateNow gate here.
 * Requires exact final native page, nonempty homogeneous month, unfiltered.
 */
typedef struct {FullReportState s; P dialog,content,rows[10]; int page,n,year,month,gameYear,gameMonth,king0;} NRRContext;
static NRRContext nrrOwner;
static unsigned nrrHandles[10];
static S nrrNames[10],nrrTexts[10];
static int nrrCount;
static S nrrStage;
static P nrrMethod(const char *name,int argc,U rva,const unsigned char *prefix){
 P m=class_get_method_from_name(game,name,argc);unsigned char *b=nraBase();
 if(!m||!b||*(P*)m!=b+rva||fault)return 0;
 for(int i=0;i<16;i++)if(b[rva+i]!=prefix[i])return 0;return m;
}
static BOOL nrrEvidence(void){
 const unsigned char row[]={NV189_VERIFY_039};
 const unsigned char layout[]={NV189_VERIFY_040};
 return nraBaseIdentity()&&nrrMethod("gethistoty0",2,0x1027aa4,row)&&nrrMethod("refreshAllLogHeight",1,0x10271f0,layout)&&!fault;
}
static BOOL nrrUnfiltered(void){return !bar&&!currentWord.length&&!heldList&&!generatedCount&&!reportRendering&&!panel&&!artPick&&!studio&&!slotLabLocked()&&!UIApplication.sharedApplication.applicationState;}
static BOOL nrrPage(NRRContext a,int extra,BOOL requireCleanFilter){
 FullReportState s={0};if((requireCleanFilter&&!nrrUnfiltered())||!nrrEvidence()||!fullSnapshot(&s)||s.root!=a.s.root||s.list!=a.s.list||s.run!=a.s.run||s.count!=a.s.count||s.version!=a.s.version||
  campaign!=a.s.run||king()!=a.king0||val(s.root,"get_year")!=a.gameYear||val(s.root,"get_month")!=a.gameMonth||busy(s.root)||rootInt(s.root,"alllogpagenum")!=a.page||fault)return NO;
 P rt=invoke(s.root,"get_transform",0,0);P dialog=rt?childObj(rt,"alllog"):0,content=rt?childObj(rt,"alllog/rect/content"):0;
 if(dialog!=a.dialog||content!=a.content||!bdMailActive(dialog)||!bdMailActive(content)||fault)return NO;
 P tr=v4nTr(content);if(!tr||val(tr,"get_childCount")!=a.n+extra||fault)return NO;
 for(int j=0;j<a.n;j++){
  P child=invoke(tr,"GetChild",1,(P[]){&j}),obj=child?invoke(child,"get_gameObject",0,0):0;
  if(!obj||obj!=a.rows[j]||!existsUnity(obj)||!bdMailActive(obj)||fault)return NO;
  int ix=a.page*10+j;P record=invoke(s.list,"get_Item",1,(P[]){&ix});int *v=ints(record,4);
  if(!v||v[1]!=a.year||v[2]!=a.month||v[3]==9999||fault)return NO;
 }
 return !fault;
}
static BOOL nrrCapture(NRRContext*out){
 if(!out)return NO;*out=(NRRContext){0};nrrStage=@"NRR01 waiting for unfiltered last report page";
 FullReportState s={0};if(!nrrUnfiltered()||!nrrEvidence()||!fullSnapshot(&s)||!s.run||s.count<=0||busy(s.root)||fault)return NO;
 int page=rootInt(s.root,"alllogpagenum"),end=(s.count-1)/10,n=s.count-page*10;
 if(page!=end||page<0||n<1||n>10||fault)return NO;
 P rt=invoke(s.root,"get_transform",0,0),dialog=rt?childObj(rt,"alllog"):0,content=rt?childObj(rt,"alllog/rect/content"):0,tr=v4nTr(content);
 if(!dialog||!content||!tr||!bdMailActive(dialog)||!bdMailActive(content)||val(tr,"get_childCount")!=n||fault)return NO;
 NRRContext a={.s=s,.dialog=dialog,.content=content,.page=page,.n=n,.gameYear=val(s.root,"get_year"),.gameMonth=val(s.root,"get_month"),.king0=king()};
 if(a.gameYear<1||a.gameMonth<1||a.gameMonth>12||a.king0<1||fault)return NO;
 for(int j=0;j<n;j++){
  int ix=page*10+j;P rec=invoke(s.list,"get_Item",1,(P[]){&ix});int *v=ints(rec,4);
  if(!v||v[3]==9999||v[1]<1||v[2]<1||v[2]>12||fault){nrrStage=@"NRR02 native date missing/sentinel; no display";return NO;}
  if(j==0){a.year=v[1];a.month=v[2];}else if(v[1]!=a.year||v[2]!=a.month){nrrStage=@"NRR03 mixed native report months; no display";return NO;}
  P child=invoke(tr,"GetChild",1,(P[]){&j});a.rows[j]=child?invoke(child,"get_gameObject",0,0):0;if(!a.rows[j]||fault)return NO;
 }
 if(!nrrPage(a,0,YES))return NO;*out=a;nrrStage=@"NRR04 exact native report date/page";return YES;
}
static S nrrText(P obj){
 P tr=v4nTr(obj),body=tr?childObj(tr,"text1"):0,cls=tmpImage?class_from_name(tmpImage,"TMPro","TextMeshProUGUI"):0;
 P text=body&&cls?typed(body,cls):0;
 return text&&!fault?asText(invoke(text,"get_text",0,0)):nil;
}
static BOOL nrrOwned(int j){
 if(j<0||j>=nrrCount||!nrrHandles[j]||!nrrNames[j])return NO;
 P obj=managed(nrrHandles[j]);if(!obj||!existsUnity(obj)||fault)return NO;
 for(int i=0;i<nrrOwner.n;i++)if(obj==nrrOwner.rows[i])return NO;
  for(int i=0;i<nrrCount;i++)if(i!=j&&managed(nrrHandles[i])==obj)return NO;
 int index=nrrOwner.n+j;P parent=v4nTr(nrrOwner.content),child=parent?invoke(parent,"GetChild",1,(P[]){&index}):0;
 return child&&invoke(child,"get_gameObject",0,0)==obj&&bdMailActive(obj)&&reportDirectObject(obj,nrrOwner.content,nrrNames[j])&&[nrrText(obj)isEqual:nrrTexts[j]]&&!fault;
}
static BOOL nrrRemove(void){
 BOOL ok=YES;int before=nrrCount;fault=0;BOOL restore=before&&nrrPage(nrrOwner,before,YES);
 for(int j=0;j<before;j++){
  fault=0;P obj=managed(nrrHandles[j]);BOOL live=existsUnity(obj);if(fault){ok=NO;continue;}
  if(live){ // only a handle captured from this invocation's fresh, unparented row
   for(int i=0;i<nrrOwner.n;i++)if(obj==nrrOwner.rows[i]){obj=0;break;}
   if(!obj||!v4nActive(obj,NO)){ok=NO;continue;}
   P tr=v4nTr(obj);unsigned char no=0;if(!tr||fault){ok=NO;continue;}
   invoke(tr,"SetParent",2,(P[]){0,&no});if(fault||invoke(tr,"get_parent",0,0)||fault){ok=NO;continue;}
   call(unityObj,0,"Destroy",1,(P[]){obj});if(fault){ok=NO;continue;}
  }
  if(nrrHandles[j])gchandle_free(nrrHandles[j]);nrrHandles[j]=0;nrrNames[j]=nrrTexts[j]=nil;
 }
 if(ok){fault=0;if(restore&&nrrPage(nrrOwner,0,YES))invoke(nrrOwner.s.root,"refreshAllLogHeight",1,(P[]){v4nTr(nrrOwner.content)});if(fault)ok=NO;}
 if(ok){nrrCount=0;nrrOwner=(NRRContext){0};}
 return ok;
}
/* Generic view-only entry. Caller must supply separately authored, already-resolved
 * literal report rows for due year/month. No NPC names/IDs are generated here. */
static __attribute__((used)) BOOL nrrPresent(NRRContext a,int y,int m,NSArray*texts){
 if(nrrCount||a.year!=y||a.month!=m||texts.count<1||texts.count>10||!nrrPage(a,0,YES))return NO;
 for(U k=0;k<texts.count;k++)if(!ndpLiteral(texts[k])){nrrStage=@"NRR05 invalid literal row";return NO;}
 nrrOwner=a;P parent=v4nTr(a.content);
 for(U k=0;k<texts.count;k++){S line=texts[k];
  if(!nrrPage(a,nrrCount,YES))goto bad;
  int mode=0;P obj=invoke(a.s.root,"gethistoty0",2,(P[]){string_new(line.UTF8String),&mode});
  if(!obj||fault||!existsUnity(obj))goto bad;
  P tr=v4nTr(obj);if(!tr||invoke(tr,"get_parent",0,0)||fault)goto bad;
  for(int i=0;i<a.n;i++)if(obj==a.rows[i])goto bad;
  // Fresh unparented object: allocate ownership BEFORE any further mutation.
  int j=nrrCount;unsigned h=gchandle_new(obj,0);if(!h){call(unityObj,0,"Destroy",1,(P[]){obj});goto bad;}
  nrrHandles[j]=h;nrrNames[j]=fmt(@"ZZNativeReportOwned_%d",j);nrrTexts[j]=[line copy];nrrCount++;
  if(![nrrText(obj)isEqual:line]||fault)goto bad;
  unsigned char no=0;CandidateVec scale={1,1,1},pos={0,0,0};
  invoke(obj,"set_name",1,(P[]){string_new(nrrNames[j].UTF8String)});
  invoke(tr,"SetParent",2,(P[]){parent,&no});invoke(tr,"set_localScale",1,(P[]){&scale});invoke(tr,"set_localPosition",1,(P[]){&pos});
  if(fault||!nrrOwned(j))goto bad;
 }
 if(!nrrPage(a,nrrCount,YES))goto bad;
 invoke(a.s.root,"refreshAllLogHeight",1,(P[]){parent});
 if(fault||!nrrPage(a,nrrCount,YES))goto bad;
 for(int j=0;j<nrrCount;j++)if(!nrrOwned(j))goto bad;
 nrrStage=fmt(@"NRR00 PASS %d/%d native month; %d distinct TMP rows; read-only native history",y,m,nrrCount);return YES;
 bad: fault=0;BOOL clean=nrrRemove();nrrStage=clean?@"NRR06 render rejected; owned objects removed":@"NRR07 FAIL cleanup unverified; no replay";return NO;
}
/* A report page cannot open the ordinary diagnosis menu; arm from ordinary game.
 * One-shot private test only, 75 seconds. It never navigates, advances time or
 * opens/closes the original report. User opens native report and last page.
 * It polls until exact date/page readiness then leases two non-story sample rows.
 */
static BOOL nrrDiagArmed,nrrDiagAttempted;
static double nrrDiagUntil;
static U nrrDiagCampaign;
static P nrrDiagRoot;
static S nrrDiagResult;
static void nrrDiagTick(void){
 if(!nrrDiagArmed)return;
 int saved=fault;fault=0;
 @try{
  BOOL expired=[NSDate.date timeIntervalSinceReferenceDate]>nrrDiagUntil;
  BOOL rootSame=campaign==nrrDiagCampaign&&field("root0")==nrrDiagRoot&&!fault;
  if(nrrCount){
   BOOL present=nrrPage(nrrOwner,nrrCount,YES);if(present){for(int j=0;j<nrrCount;j++)if(!nrrOwned(j)){present=NO;break;}}
   if(!rootSame||!present||expired){fault=0;BOOL clean=nrrRemove();nrrDiagResult=clean?fmt(@"%@; owned objects released",nrrStage):@"NRR07 FAIL owned cleanup unverified; no replay";nrrDiagArmed=NO;return;}
  }else if(expired||!rootSame){nrrDiagResult=nrrStage?:@"NRR08 timeout; no native report displayed";nrrDiagArmed=NO;return;}
  else if(!nrrDiagAttempted){
   NRRContext a={0};if(nrrCapture(&a)){nrrDiagAttempted=YES;nrrDiagUntil=[NSDate.date timeIntervalSinceReferenceDate]+30;
    // Explicit private fixture: public callers instead supply authored rows.
    if(!nrrPresent(a,a.year,a.month,@[@"剧情试演·女帝：近日宫中无事。",@"剧情试演·人物：心中有所挂念。"])){nrrDiagResult=nrrStage;nrrDiagArmed=NO;return;}
    nrrDiagResult=nrrStage;
   }
  }
 }@catch(id error){fault=0;if(nrrCount)nrrRemove();nrrDiagResult=@"NRR09 EXCEPTION; no replay";nrrDiagArmed=NO;}
 @finally{fault=saved;if(nrrDiagArmed)later(.25,^{nrrDiagTick();});}
}
static __attribute__((used)) void nrrManualDiagnostic(void){
 if(nrrDiagArmed){nrrDiagUntil=0;return;}
 if(nrrDiagResult){S result=nrrDiagResult;Box b=box(@"原生月末密报验收",result);item(b,@"复制验收结果",^{UIPasteboard.generalPasteboard.string=result;});closeBox(b,@"关闭");return;}
 P r=0;if(stateNow(&r)!=3||!r||!campaign||fault){nrrDiagResult=@"NRR10 start from ordinary game";return;}
 nrrDiagRoot=r;nrrDiagCampaign=campaign;nrrDiagAttempted=NO;nrrStage=@"NRR01 waiting for unfiltered last report page";nrrDiagUntil=[NSDate.date timeIntervalSinceReferenceDate]+75;nrrDiagArmed=YES;fold();later(.25,^{nrrDiagTick();});
}