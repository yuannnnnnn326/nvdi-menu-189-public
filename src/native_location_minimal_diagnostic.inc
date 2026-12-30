/* Real original scene entry/return acceptance only. No menu scene, new business
 * actor, custom sprite, original slot write, or DLC registration. */
static BOOL nldArmed,nldBusy,nldEntered;
static U nldSerial;
static double nldDeadline;
static S nldResult,nldFailure;
static BOOL nldOriginalMap(void){P ar=field("movebg");int *map=ints(ar,8);const int x[]={20,21,24,24,24,24,22,23};if(!map||array_length(ar)!=8||fault)return NO;for(int i=0;i<8;i++)if(map[i]!=x[i])return NO;return !fault;}
static BOOL nldReadBookroom(NRAContext a){
 int pos=-1;if(!nraScope(a)||!candidateInt(a.root,"nowpos",&pos)||pos!=99||fault)return NO;
 P tr=v4nTr(a.root),move=tr?childObj(tr,"move"):0,bg=tr?childObj(tr,"bgimage"):0;
 P im=bg?component(bg,"Image"):0,sp=im?invoke(im,"get_sprite",0,0):0;
 return move&&!bdMailActive(move)&&sp&&[asText(invoke(sp,"get_name",0,0))isEqual:@"bg0"]&&!fault;
}
static BOOL nldNativeEmpty(void){
 if(!nlHostReceipt())return NO;
 nlHostReceiptReason=@"R07 real zero actors and no interaction page";
 if(nlHostActors.count||!nlNativeListExact(dataOf(nlHostOwner.root,"toface"),@[])||bdMailActive(find("Canvas/infotoface"))||fault)return NO;
 // Original dismain hides the native navigation/settlement controls. Actual post-read confirms that.
 P tr=v4nTr(nlHostOwner.root);const char*names[]={"sysbt","sysbt0","sysbt3","top/helpbt",0};
 for(int i=0;names[i];i++){nlHostReceiptReason=fmt(@"R08-%d original controls hidden",i);P x=childObj(tr,names[i]);if(!x||bdMailActive(x)||fault)return NO;}
 return !fault;
}

typedef struct {unsigned row,sentinel; P event,target,method; char rowName[64],sentName[64];} NLRow;
static NLRow nldRows[8];
static VLOC nldScope;
static int nldCount;
static BOOL nldCleanupPending;
static BOOL nldRegImport(id d,P root){
 if(nlHostState||nldArmed||nldCleanupPending||!slotPrivateDictionary(d)||!storyKeys(d,@[@"format",@"locations"])||![d[@"format"]isEqual:@"NV189_NATIVE_LOCATION_PRIVATE_TRIAL1"]||!storyArray(d[@"locations"],1,8)||!nlHistoryValidRoot(root))return NO;
 NSArray *legacy=privateArray(setting(@"ZZNativePlaceHistory1"))?:@[];
 if(!nlHistoryRowsValid(legacy)||fault)return NO;
 NSMutableArray *draft=[NSMutableArray new]; P af=field("af");
 if(!af||!class_get_method_from_name(object_get_class(af),"ContainsKey",1)||fault)return NO;
 for(U j=0;j<[d[@"locations"] count];j++){
  id x=d[@"locations"][j];int tpl=-1;
  if(!slotPrivateDictionary(x)||!storyKeys(x,@[@"project_id",@"location_key",@"title",@"template_id"])||!nlRegKey(x[@"project_id"])||!nlRegKey(x[@"location_key"])||!storyString(x[@"title"],1,40)||!nlHistoryText(x[@"title"],40)||!storyInt(x[@"template_id"],0,7,&tpl))return NO;
  for(U k=0;k<draft.count;k++){NSArray *a=draft[k];if([a[1]isEqual:x[@"project_id"]]&&[a[2]isEqual:x[@"location_key"]])return NO;}
  for(U k=0;k<legacy.count;k++){NSArray *a=legacy[k];if([a[1]isEqual:x[@"project_id"]]&&[a[2]isEqual:x[@"location_key"]])return NO;}
  int n=8;
  for(;n<=97;n++){
   BOOL used=NO;
   for(U k=0;k<legacy.count;k++)if([legacy[k][0]intValue]==n)used=YES;
   for(U k=0;k<draft.count;k++)if([draft[k][0]intValue]==n)used=YES;
   if(used)continue;
   P key=string_new([fmt(@"pal%d",n) UTF8String]);if(!key||fault)return NO;
   if(!boolean(invoke(af,"ContainsKey",1,(P[]){key}))&&!fault)break;
   if(fault)return NO;
  }
  if(n>97)return NO;
  [draft addObject:@[@(n),x[@"project_id"],x[@"location_key"],x[@"title"],@(tpl)]];
 }
 // Publish all-or-none only after exact native key absence. No save or history write.
 if(nlRegReady()&&![draft isEqual:nlRegRows])return NO;
 nlRegRows=[draft copy];nlRegRoot=root;nlRegRun=campaign;nlRegBranch=privateGeneration;return nlRegReady();
}
static void nldVLReset(void){vlScope=(VLOC){0};vlEvent=vlTarget=vlMethod=0;vlTitle=nil;}
static BOOL nldRowExact(int i){
 NLRow *x=&nldRows[i];P r=managed(x->row),sent=managed(x->sentinel);if(!existsUnity(r)||!existsUnity(sent)||!bdMailActive(r)||childObj(nldScope.transform,x->rowName)!=r||invoke(v4nTr(r),"get_parent",0,0)!=nldScope.transform||fault)return NO;
 vlScope=nldScope;vlEvent=x->event;vlTarget=x->target;vlMethod=x->method;vlTitle=nlRegRows[i][3];
 BOOL ok=vlReceipt(r,sent)&&vlLabelMatches(r)&&boolean(invoke(component(r,"Button"),"get_interactable",0,0))&&!fault;nldVLReset();return ok;
}
static BOOL nldRowsExact(void){
 if(!nlRegReady()||nldCount!=(int)nlRegRows.count||!vlNativeRows(&nldScope,NO,9+nldCount)||!vlPrefab(&nldScope,NO))return NO;
 for(int i=0;i<nldCount;i++)if(!nldRowExact(i))return NO;return !fault;
}
static BOOL nldRowsClose(void){
 BOOL old=vlNativeRows(&nldScope,NO,9+nldCount);fault=0;BOOL ok=YES;
 for(int i=0;i<8;i++){NLRow *r=&nldRows[i];if(!vlDrop(&r->row,nldScope.source))ok=NO;fault=0;if(!vlDrop(&r->sentinel,0))ok=NO;fault=0;}
 if(!ok){nldCleanupPending=YES;return NO;}
 nldCount=0;for(int i=0;i<8;i++)nldRows[i]=(NLRow){0};nldCleanupPending=NO;
 if(old&&(!vlNativeRows(&nldScope,NO,9)||!vlLayout(&nldScope)||!vlNativeRows(&nldScope,NO,9))){nldCleanupPending=YES;return NO;}
 nldScope=(VLOC){0};nldVLReset();return YES;
}
static void nldName(char *out,const char *stem,int n){int i=0;for(;stem[i]&&i<60;i++)out[i]=stem[i];if(n>=10)out[i++]=(char)(48+n/10);out[i++]=(char)(48+n%10);out[i]=0;}
static BOOL nldRowsPresent(VLOC original){
 if(!nlRegReady()||nldCount||nldCleanupPending||vlRow||vlSentinel)return NO;
 nldScope=original;
 for(U j=0;j<nlRegRows.count;j++){
  NLRow *x=&nldRows[j];
  nldName(x->rowName,"ZZNativeTrialRow",[nlRegRows[j][0]intValue]);
  nldName(x->sentName,"ZZNativeTrialReceipt",[nlRegRows[j][0]intValue]);
  if(childObj(original.transform,x->rowName)||find(x->sentName)||fault)goto fail;
  P row=v4nClone(original.source,original.transform,x->rowName);if(!row||fault)goto fail;x->row=gchandle_new(row,0);if(!x->row){call(unityObj,0,"Destroy",1,(P[]){row});goto fail;}
  nldCount=(int)j+1;
  P sent=object_new(go);if(!sent||fault)goto fail;call(go,sent,".ctor",1,(P[]){string_new(x->sentName)});
  if(!existsUnity(sent)||fault)goto fail;x->sentinel=gchandle_new(sent,0);if(!x->sentinel){call(unityObj,0,"Destroy",1,(P[]){sent});goto fail;}
  if(!v4nActive(sent,YES)||invoke(v4nTr(sent),"get_parent",0,0)||val(v4nTr(sent),"get_childCount")||fault)goto fail;
  P anim=typed(row,nnAnimatorClass()),bt=component(row,"Button");unsigned char no=0,yes=1;if(!anim||!bt)goto fail;
  invoke(anim,"set_enabled",1,(P[]){&no});if(fault||boolean(invoke(anim,"get_enabled",0,0)))goto fail;
  vlScope=original;BOOL bound=vlBind(row,sent);x->event=vlEvent;x->target=vlTarget;x->method=vlMethod;nldVLReset();
  if(!bound||!v4nText(row,"Text",nlRegRows[j][3]))goto fail;
  invoke(bt,"set_interactable",1,(P[]){&yes});invoke(v4nTr(row),"SetAsLastSibling",0,0);
  if(!v4nActive(row,YES)||!nldRowExact((int)j)||!boolean(invoke(sent,"get_activeSelf",0,0))||fault)goto fail;
 }
 if(!nldRowsExact()||!vlLayout(&nldScope)||!nldRowsExact())goto fail;return YES;
fail: fault=0;nldRowsClose();return NO;
}

static BOOL nldDiagnosticActive(void){return nldArmed||nlHostState!=0||nldCleanupPending||nldCount>0;}
static S nldDiagnosticResult(void){return nldFailure&&nldResult&&![nldResult isEqual:nldFailure]?fmt(@"%@\nRetained: %@",nldResult,nldFailure):nldResult;}
static void nldTrace(S s){if([nldResult isEqual:s])return;nldResult=s;generalTraceNote(@"NL.real",s);}
static void nldTick(U serial){
 if(serial!=nldSerial||nldBusy)return;
 int saved=fault;fault=0;BOOL next=NO;nldBusy=YES;
 @try{
  if(nldArmed){
   if([NSDate.date timeIntervalSinceReferenceDate]>=nldDeadline){nldArmed=NO;nldTrace(nldRowsClose()?@"NL02 armed row expired; unchanged original":@"NL03 owned row cleanup failed");return;}
   if(panel||UIApplication.sharedApplication.applicationState){next=YES;return;}
   if(!nldRowsExact()||!nldReadBookroom(nldScope.nra)||fault){
    nldArmed=NO;nldTrace(nldRowsClose()?@"NL04 original row or scope changed; no route":@"NL03 owned row cleanup failed");return;
   }
   int selected=-1;for(int i=0;i<nldCount;i++)if(!boolean(invoke(managed(nldRows[i].sentinel),"get_activeSelf",0,0))){if(selected>=0){nldArmed=NO;nldRowsClose();nldTrace(@"NL05 multiple receipts; no transition");return;}selected=i;}
   if(fault){nldArmed=NO;nldRowsClose();nldTrace(@"NL05 receipt fault");return;}
   if(selected<0){next=YES;return;}
   NSArray *def=nlRegRows[selected];VLOC v=nldScope;P source=component(v.original[1],"Button");
   StoryIdentity a={v.nra.root,v.nra.actor,v.page,v.nra.run,v.nra.king,v.nra.year,v.nra.month};
   nldArmed=NO;
   BOOL sourceOK=source&&!fault;fault=0;BOOL cleanRows=nldRowsClose();if(!sourceOK||!cleanRows){nldTrace(@"NL05 original source or row cleanup failed");return;}
   if(!nraScope(v.nra)||!nldReadBookroom(v.nra)||!bdMailActive(v.page)||!vlNativeRows(&v,NO,9)||!vlPrefab(&v,NO)||fault){nldTrace(@"NL06 original move scope lost before entry");return;}
   if(!nlNativeHostEnter(a,privateGeneration,source,[def[0]intValue],[def[4]intValue],def[1],def[2],def[3],@[])){
    nldFailure=fmt(@"NL07 %@; %@; fault=%d",nlHostReason?:@"unclassified host failure",nlHostState?@"only original return, do not save":@"original transition rejected",fault);nldTrace(nldFailure);next=nlHostState!=0;return;
   }
   if(!nldNativeEmpty()){nldFailure=fmt(@"NL08 entry receipt incomplete; %@; return using original movement; no save",nlHostReceiptReason?:@"post-entry native gate");nldTrace(nldFailure);next=YES;return;}
   nldEntered=YES;nldTrace(fmt(@"NL10 PASS native nowpos=%d, Canvas/move, exact TMP title and native bg; zero actors; original return required; no walk/save claim",nlHostID));next=YES;return;
  }
  if(nlHostState){
   if(panel||UIApplication.sharedApplication.applicationState){next=YES;return;}
   P root=field("root0");int raw=-1;
   if(root!=nlHostOwner.root||!candidateInt(root,"nowpos",&raw)||fault){fault=0;if(nlNativeHostPoll())nldTrace(@"NL12 world changed; released only owned state; no complete receipt");else{nldTrace(@"NL13 scope lost; no forced native call");next=YES;}return;}
   if(raw==nlHostID){
    // No action on an unexpected native save/skip/month change. Invalidate the
    // acceptance, retain state and keep normal original navigation available.
    if(busy(root)||!nlHostWorld(nlHostOwner,nlHostBranch)||fault){nldEntered=NO;nldTrace(@"NL15 unexpected original save/skip/world change; incomplete acceptance; no replay");}
    next=YES;return;
   }
   BOOL originalReturn=raw==99&&nlHostBookroom();
   BOOL clean=nlNativeHostPoll();
   if(!clean){nldTrace(@"NL13 original exit or owned-map restoration unverified");next=YES;return;}
   if(originalReturn&&nldEntered&&nldOriginalMap()&&!fault){nldTrace(@"NL00 PASS actual original entry then bookroom return, original map restored; no new actors, walk, save or DLC persistence claimed");}
   else nldTrace(@"NL12 other original destination; released owned map, no full bookroom receipt");
   nldEntered=NO;
  }
 }@catch(id ex){nldTrace(@"NL14 exception; no replay");if(nldArmed||nldCount||nldCleanupPending){nldArmed=NO;fault=0;nldRowsClose();}next=nlHostState!=0;}
 @finally{fault=saved;nldBusy=NO;if(next&&serial==nldSerial&&(nldArmed||nlHostState))later(.30,^{nldTick(serial);});}
}
static void nldManualDiagnostic(void){
 int saved=fault;fault=0;BOOL show=YES;
 @try{
  if(nldCleanupPending||(!nldArmed&&nldCount)){nldTrace(nldRowsClose()?@"NL02 owned cleanup complete":@"NL03 owned cleanup still unverified");return;}
  if(nlHostState){nldTrace(@"NL11 use original Move -> bookroom; do not save or restart inside this private test");return;}
  if(nldArmed){fold();nldArmed=NO;++nldSerial;nldTrace(nldRowsClose()?@"NL02 cancelled; original unchanged":@"NL03 owned cleanup failed");return;}
  if(ulDiagnosticActive()||vsObservationActive()||pmObservationActive()||nmObservationActive()||pbgNarrationOwns()||npaObservationRank()||vlRow||vlSentinel||artPick||bdMailQueue||feastQueue||slotLabArm||slotLabLoading||privateFault||dualBlocked||slotLabLocked()||!nlHistoryVerifiedBase()){
   nldTrace(@"NL01 incompatible native image or another diagnostic active");return;
  }
  fold();nldFailure=nil;NRAContext a={0};VLOC original={0};
  if(!nraCapture(king(),&a)||!nldReadBookroom(a)||!nldOriginalMap()){nldTrace(@"NL01 start from actual bookroom and open original Move list");return;}
  original.nra=a;original.raw=99;
  if(!vlNativeRows(&original,YES,9)||!vlPrefab(&original,YES)||fault){nldTrace(vlStage?:@"NL01 exact original nine rows not ready");return;}
  // Explicit clipboard import; no automatic content loading or native mutation.
  S clip=UIPasteboard.generalPasteboard.string;
  id doc=clip?v4json([clip dataUsingEncoding:4]):nil;
  if(!nldRegImport(doc,a.root)){nldTrace(@"NL21 invalid private trial manifest/collision; no route");return;}
  StoryIdentity identity={a.root,a.actor,original.page,a.run,a.king,a.year,a.month};
  for(U i=0;i<nlRegRows.count;i++){
   NSArray *d=nlRegRows[i];NLNativeObjects scratch={0};NLHostPrepared proof={0};P btn=component(original.original[1],"Button");
   BOOL prepared=NO;S why=nil;int preFault=0;
   @try{prepared=btn&&!fault&&nlHostPrepare(identity,privateGeneration,btn,[d[0]intValue],[d[4]intValue],d[1],d[2],d[3],@[],&scratch,&proof);why=nlHostReason;preFault=fault;}
   @finally{fault=0;nlNativeHistoryClear();nlNativeObjectsFree(&scratch);}
   if(!prepared){nldFailure=fmt(@"NL07 preflight row=%d %@; fault=%d; no new row or native action",[d[0]intValue],why?:@"C01 original source",preFault);nldTrace(nldFailure);return;}
  }
  if(!vlNativeRows(&original,NO,9)||!vlPrefab(&original,NO)||!nldOriginalMap()||fault||!nldRowsPresent(original)){nldTrace(@"NL01 original rows changed after dry preflight");return;}
  nldEntered=NO;nldFailure=nil;nldArmed=YES;nldDeadline=[NSDate.date timeIntervalSinceReferenceDate]+45;
  U serial=++nldSerial;nldTrace(@"NL01 READY tap actual new row once; native scene, no menu overlay, no save");show=NO;later(.30,^{nldTick(serial);});
 }@catch(id ex){(void)ex;nldArmed=NO;fault=0;if(nldCount||nldCleanupPending)nldRowsClose();nldTrace(@"NL14 exception; no replay");}
 @finally{
  fault=saved;
  if(show){S s=nldDiagnosticResult()?:@"NL01 no result";Box b=box(@"原生新增地点验收",s);item(b,@"复制原生地点回执",^{UIPasteboard.generalPasteboard.string=s;});closeBox(b,@"关闭");}
 }
}
