/* Private explicit virtual-location click diagnostic. No game writes, save,
 * synthetic nowpos, original event edits, automatic observation or callbacks.
 * Source prefab stays untouched; new row receives only native dishelp target
 * on a separately owned, non-UI sentinel. It does NOT enter a physical scene. */
typedef struct {
 NRAContext nra; P page,content,transform,source,sourceEvent;
 P original[9],event[9],target[9]; unsigned char interact[9];
 int raw;
} VLOC;
static VLOC vlScope;
static unsigned vlRow,vlSentinel;
static P vlEvent,vlTarget,vlMethod;
static S vlStage,vlTitle;
static BOOL vlStarted,vlBusy;
static const char*vlRowName="ZZPrivateVirtualLocationRow";
static const char*vlSentinelName="ZZPrivateVirtualLocationReceipt";
static const unsigned char vlMoveHead[]={NV189_VERIFY_054};
static const unsigned char vlLayoutHead[]={NV189_VERIFY_055};
static BOOL vlPrefix(P method,U off,const unsigned char*head,int len){
 unsigned char*b=nraBase();if(!method||!b||*(P*)method!=b+off||fault)return NO;
 for(int i=0;i<len;i++)if(b[off+i]!=head[i])return NO;return YES;
}
static BOOL vlNativeRows(VLOC*a,BOOL capture,int children){
 if(!a||!nraScope(a->nra)||privateFault||slotLabLocked()||partyActive(a->nra.root)||fault)return NO;
 const char*blocked[]={"Canvas1/config","Canvas1/info","Canvas/infotoface","Canvas/gov","Canvas/gov1","Canvas/apply","Canvas/applydetail","Canvas1/yesorno","Canvas1/startgame","Canvas1/blackevent","Canvas1/enterwithbt","Canvas1/enterwithrect","Canvas/eventwithbt",0};
 for(int i=0;blocked[i];i++)if(bdMailActive(find(blocked[i]))||fault)return NO;
 P pg=storyNativePage(a->nra.root,"Canvas1","movelist"),ct=pg?childObj(v4nTr(pg),"content"):0,tr=v4nTr(ct);
 int raw=-1;if(!candidateInt(a->nra.root,"nowpos",&raw)||raw!=a->raw||!pg||!ct||!tr||!bdMailActive(pg)||!bdMailActive(ct)||fault)return NO;
 if(capture){a->page=pg;a->content=ct;a->transform=tr;}
 else if(pg!=a->page||ct!=a->content||tr!=a->transform)return NO;
 if(val(tr,"get_childCount")!=children||fault)return NO;
 const int ids[]={99,0,1,2,3,4,5,6,7};int enabled=0;
 for(int i=0;i<9;i++){
  P o=childObj(tr,fmt(@"bt%d",ids[i]).UTF8String),bt=o?component(o,"Button"):0;
  P ev=bt?invoke(bt,"get_onClick",0,0):0;
  P target=candidateListener(bt,"<>c__DisplayClass193_0","<showmove>b__1");int actual=-1;
  P m=target?class_get_method_from_name(object_get_class(target),"<showmove>b__1",0):0;
  if(!ev||!target||!vlPrefix(m,0xd40fe8,vlMoveHead,sizeof(vlMoveHead))||
   !candidateClosure(target,a->nra.root,"<>c__DisplayClass193_0")||
   !candidateInt(target,"n",&actual)||actual!=ids[i]||!bdMailActive(o)||fault){
   vlStage=fmt(@"VL03 native row %d target/id rejected: %@",ids[i],candidateReason?:@"");return NO;
  }
  BOOL on=boolean(invoke(bt,"get_interactable",0,0));if(fault)return NO;
  if(on!=(raw!=ids[i]))return NO;enabled+=on;
  if(capture){a->original[i]=o;a->event[i]=ev;a->target[i]=target;a->interact[i]=on;}
  else if(a->original[i]!=o||a->event[i]!=ev||a->target[i]!=target||a->interact[i]!=on)return NO;
 }
 return enabled>=8&&!fault;
}
static BOOL vlLayout(VLOC*a){
 P m=class_get_method_from_name(game,"refreshLayoutHeight",1);
 if(!vlPrefix(m,0xfce8ec,vlLayoutHead,sizeof(vlLayoutHead))||!nraScope(a->nra)||fault)return NO;
 P tr=a->transform;invoke(a->nra.root,"refreshLayoutHeight",1,(P[]){tr});return !fault;
}
static BOOL vlPrefab(VLOC*a,BOOL capture){
 P o=v4nResource("movebt"),t=v4nTr(o),text=childObj(t,"Text"),bt=component(o,"Button");
 P cls=tmpImage?class_from_name(tmpImage,"TMPro","TextMeshProUGUI"):0;
 P ev=bt?invoke(bt,"get_onClick",0,0):0;
 if(!o||!t||!text||!cls||!typed(text,cls)||!ev||!component(o,"Image")||!typed(o,nnAnimatorClass())||
  val(t,"get_childCount")!=1||val(v4nTr(text),"get_childCount")!=0||!swClasses()||swCount(ev)!=0||fault)return NO;
 if(capture){a->source=o;a->sourceEvent=ev;}
 else if(a->source!=o||a->sourceEvent!=ev)return NO;
 return YES;
}
static BOOL vlOwnedRow(P row){
 return row&&row!=vlScope.source&&childObj(vlScope.transform,vlRowName)==row&&
  invoke(v4nTr(row),"get_parent",0,0)==vlScope.transform&&bdMailActive(row)&&!fault;
}
static BOOL vlLabelMatches(P row){
 P cls=tmpImage?class_from_name(tmpImage,"TMPro","TextMeshProUGUI"):0;
 P t=childObj(v4nTr(row),"Text"),label=cls&&t?typed(t,cls):0;
 S text=label?asText(invoke(label,"get_text",0,0)):nil;
 return text&&[text isEqual:vlTitle]&&!fault;
}
static BOOL vlReceipt(P row,P sentinel){
 P bt=component(row,"Button"),ev=bt?invoke(bt,"get_onClick",0,0):0;
 P d=ev&&ev==vlEvent&&swCount(ev)==1?swActualDelegate(swAt(ev,0)):0;
 P mp=d?swDelegateGet(d,"method_ptr"):0;unsigned char*b=nraBase();
 P target=typed(sentinel,nnDismissClass());
 return b&&d&&target&&target==vlTarget&&swDelegateGet(d,"method")==vlMethod&&
  swDelegateGet(d,"m_target")==target&&swDelegateGet(d,"method_code")==target&&
  mp==(P)(b+0xed5764)&&swDelegateGet(d,"invoke_impl")==mp&&!fault;
}
static BOOL vlBind(P row,P sentinel){
 static const unsigned char ret[]={0xc0,0x03,0x5f,0xd6};
 static const unsigned char dis[]={NV189_VERIFY_056};
 static const unsigned char ctor[]={0x01,0x00,0x80,0xd2,0x61,0xbd,0x67,0x14};
 P cls=nnDismissClass(),bt=component(row,"Button"),prior=bt?invoke(bt,"get_onClick",0,0):0;
 if(!cls||!prior||prior==vlScope.sourceEvent||!nnMethod(cls,"Start",0xed5760,ret,4)||!nnMethod(cls,"Update",0xed578c,ret,4)||!nnMethod(cls,".ctor",0xed5790,ctor,sizeof(ctor))||!swClasses())return NO;
 P m=nnMethod(cls,"dis",0xed5764,dis,sizeof(dis)),target=m?addUI(sentinel,cls):0;
 if(!target||!m||fault||!swEventFresh(bt,NO))return NO;
 P ev=invoke(bt,"get_onClick",0,0),d=object_new(swActionClass);
 if(!ev||ev==prior||ev==vlScope.sourceEvent||!d||swCount(ev)!=0||fault)return NO;
 call(swActionClass,d,".ctor",2,(P[]){target,&m});if(fault)return NO;
 vlEvent=ev;vlTarget=target;vlMethod=m;
 invoke(ev,"AddListener",1,(P[]){d});if(fault)return NO;
 return vlReceipt(row,sentinel);
}
static BOOL vlDrop(unsigned*h,P forbidden){
 if(!*h)return YES;P obj=managed(*h);if(!obj||obj==forbidden||fault)return NO;
 if(existsUnity(obj)){
  if(!v4nActive(obj,NO))return NO;
  P t=v4nTr(obj);unsigned char no=0;
  invoke(t,"SetParent",2,(P[]){0,&no});if(fault||invoke(t,"get_parent",0,0)||fault)return NO;
  call(unityObj,0,"Destroy",1,(P[]){obj});if(fault)return NO;
 }
 if(fault)return NO;gchandle_free(*h);*h=0;return YES;
}
static BOOL vlClose(void){
 int hold=fault;fault=0;BOOL reflow=NO,ok=NO;
 @try{
  reflow=vlRow&&vlNativeRows(&vlScope,NO,10);
  fault=0;BOOL a=vlDrop(&vlRow,vlScope.source);
  fault=0;BOOL b=vlDrop(&vlSentinel,0);
  fault=0;if(!a||!b)return NO;
  if(reflow&&(!vlNativeRows(&vlScope,NO,9)||!vlLayout(&vlScope)||!vlNativeRows(&vlScope,NO,9)))return NO;
  vlScope=(VLOC){0};vlEvent=vlMethod=vlTarget=0;ok=YES;return YES;
 }@finally{fault=hold;if(!ok)vlStage=@"VL10 FAIL cleanup or original layout unverified";}
}
static BOOL vlPresent(S title){
 int saved=fault;fault=0;BOOL ok=NO;
 @try{
  vlStage=@"VL01 FAIL prior lease or invalid literal";
  if(vlRow||vlSentinel||!nnLiteral(title))return NO;
  VLOC a={0};vlStage=@"VL02 FAIL stable move list";
  if(!nraCapture(king(),&a.nra)||!candidateInt(a.nra.root,"nowpos",&a.raw)||!vlNativeRows(&a,YES,9))return NO;
  vlStage=@"VL04 FAIL prefab shape / name collision";
  if(!vlPrefab(&a,YES)||childObj(a.transform,vlRowName)||find(vlSentinelName)||fault)return NO;
  vlScope=a;vlTitle=title;vlStage=@"VL05 FAIL owned row or sentinel creation";
  P row=v4nClone(a.source,a.transform,vlRowName);if(!row||fault)return NO;
  vlRow=gchandle_new(row,0);if(!vlRow){call(unityObj,0,"Destroy",1,(P[]){row});return NO;}
  P sentinel=object_new(go);if(!sentinel||fault)return NO;
  call(go,sentinel,".ctor",1,(P[]){string_new(vlSentinelName)});
  if(fault||!existsUnity(sentinel))return NO;
  vlSentinel=gchandle_new(sentinel,0);if(!vlSentinel){call(unityObj,0,"Destroy",1,(P[]){sentinel});return NO;}
  if(!v4nActive(sentinel,YES)||invoke(v4nTr(sentinel),"get_parent",0,0)||val(v4nTr(sentinel),"get_childCount")!=0||fault)return NO;
  vlStage=@"VL06 FAIL fresh exact native action";
  P anim=typed(row,nnAnimatorClass()),bt=component(row,"Button");unsigned char no=0,yes=1;
  if(!anim||!bt)return NO;invoke(anim,"set_enabled",1,(P[]){&no});
  if(fault||boolean(invoke(anim,"get_enabled",0,0))||!vlBind(row,sentinel)||!v4nText(row,"Text",title))return NO;
  invoke(bt,"set_interactable",1,(P[]){&yes});invoke(v4nTr(row),"SetAsLastSibling",0,0);
  vlStage=@"VL07 FAIL row activation/layout or original identity";
  if(fault||!v4nActive(row,YES)||!vlNativeRows(&vlScope,NO,10)||!vlLayout(&vlScope)||
   !vlNativeRows(&vlScope,NO,10)||!vlPrefab(&vlScope,NO)||!vlOwnedRow(row)||!vlReceipt(row,sentinel)||!vlLabelMatches(row)||
   !boolean(invoke(bt,"get_interactable",0,0))||!boolean(invoke(sentinel,"get_activeSelf",0,0))||fault)return NO;
  vlStage=@"VL08 READY: tap the new virtual-location row once";ok=YES;return YES;
 }@finally{if(!ok)vlClose();fault=saved;}
}
static void vlManualDiagnostic(void){
 if(vlBusy)return;vlBusy=YES;int saved=fault;fault=0;BOOL showResult=YES;
 @try{
  fold();
  if(!vlStarted&&!vlRow&&!vlSentinel){
   vlStarted=YES;
   if(vlPresent(@"试演地点")){showResult=NO;return;}
  }else if(vlRow&&vlSentinel){
   P row=managed(vlRow),sentinel=managed(vlSentinel);
   BOOL scope=existsUnity(row)&&existsUnity(sentinel)&&vlNativeRows(&vlScope,NO,10)&&vlPrefab(&vlScope,NO)&&vlOwnedRow(row)&&vlReceipt(row,sentinel)&&vlLabelMatches(row)&&!fault;
   BOOL fired=scope&&!boolean(invoke(sentinel,"get_activeSelf",0,0))&&!fault;
   BOOL clean=vlClose();
   vlStage=clean?(fired?@"VL00 PASS native click receipt, original rows and native nowpos unchanged, owned objects removed; no actual scene entered":scope?@"VL11 FAIL row not dispatched; owned objects removed":@"VL12 FAIL original context changed; owned objects removed"):@"VL10 FAIL cleanup unverified";
  }
 }@catch(id ex){vlStage=@"VL13 EXCEPTION; no replay";if(!vlClose())vlStage=@"VL10 FAIL cleanup unverified";}
 @finally{
  vlBusy=NO;fault=saved;
  if(showResult){S result=vlStage?:@"VL14 FAIL no result";Box b=box(@"独立地点按钮验收",result);item(b,@"复制验收结果",^{UIPasteboard.generalPasteboard.string=result;});closeBox(b,@"关闭");}
 }
}