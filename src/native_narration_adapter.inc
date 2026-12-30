/* Native move-event visual template bridge. Isolated and unregistered.
 * No game event callbacks, gameplay state, persistence, hook or timer.
 * Caller owns a presentation lease; poll/close after local dismissal. */
typedef struct {P root,source,parent,sourceEvent;U campaign0;int year,month,king0,sourceCount;} NNContext;
typedef enum {NN_REJECT=0,NN_VISIBLE=1,NN_DISMISSED=2,NN_SCOPE_LOST=3} NNReceipt;
static NNContext nnOwner;
static unsigned nnHandle;
static P nnButtonEvent,nnDismissMethod,nnDismissTarget;
static S nnStage;
static const char *nnName="ZZNativeNarrationOwned";
static BOOL nnReject(S reason){nnStage=reason;return NO;}
static BOOL nnStable(NNContext a){
 P r=0;
 if(panel||!ready||!thread_current())return nnReject(@"NN03A menu/runtime/thread");
 if(!nraBaseIdentity())return nnReject(@"NN03B native method identity");
 int state=stateNow(&r);if(state!=3||r!=a.root||fault)return nnReject(fmt(@"NN03C native root/state=%d fault=%d",state,fault));
 if(campaign!=a.campaign0||king()!=a.king0||val(r,"get_year")!=a.year||val(r,"get_month")!=a.month||fault)return nnReject(@"NN03D campaign/date/king");
 if(!jmNarrationStable(r)||fault)return nnReject(@"NN03E original scene not stable");
 P tr=invoke(r,"get_transform",0,0),o=childObj(tr,"eventwithbt");
 if(!tr||tr!=a.parent||!o||o!=a.source||fault)return nnReject(@"NN03F original root/template identity");
 if(boolean(invoke(o,"get_activeSelf",0,0))||fault)return nnReject(@"NN03G original eventwithbt active/unreadable");
 const char*blocked[]={"Canvas1/enter","Canvas1/helps","Canvas/helps","Canvas/gov","Canvas/gov1","Canvas/apply","Canvas/applydetail","Canvas1/yesorno","Canvas1/enterwithbt","Canvas1/enterwithrect",0};
 for(int i=0;blocked[i];i++)if(find(blocked[i])||fault)return nnReject(fmt(@"NN03H blocked original page %d",i));
 P bt=component(o,"Button"),ev=bt?invoke(bt,"get_onClick",0,0):0;int count=ev?swCount(ev):-1;
 if(!ev||ev!=a.sourceEvent||count<0||count>64||count!=a.sourceCount||fault)return nnReject(fmt(@"NN03I original event count=%d expected=%d fault=%d",count,a.sourceCount,fault));
 return YES;
}
static BOOL nnLiteral(S s){return ndpLiteral(s);}
static P nnAnimatorClass(void){
 U n=0;P*a=domain_get_assemblies(domain_get(),&n);if(!a||n>1024||fault)return 0;
 for(U i=0;i<n;i++){P im=assembly_get_image(a[i]);const char*nm=im?image_get_name(im):0;if(nm&&!strcmp(nm,"UnityEngine.AnimationModule.dll"))return class_from_name(im,"UnityEngine","Animator");}
 return 0;
}
static P nnDismissClass(void){
 U n=0;P*a=domain_get_assemblies(domain_get(),&n);if(!a||n>1024||fault)return 0;
 for(U i=0;i<n;i++){P im=assembly_get_image(a[i]);const char*nm=im?image_get_name(im):0;if(nm&&!strcmp(nm,"Assembly-CSharp.dll"))return class_from_name(im,"","dishelp");}
 return 0;
}
static P nnMethod(P cls,const char*name,U rva,const unsigned char*bytes,int n){
 P m=cls?class_get_method_from_name(cls,name,0):0;unsigned char*b=nraBase();
 if(!m||!b||*(P*)m!=b+rva||fault)return 0;
 for(int i=0;i<n;i++)if(b[rva+i]!=bytes[i])return 0;return m;
}
static P nnPureDismiss(P obj){
 static const unsigned char ret[]={0xc0,0x03,0x5f,0xd6};
 static const unsigned char dis[]={NV189_VERIFY_041};
 P cls=nnDismissClass(),target=cls?typed(obj,cls):0;
 if(!target||!nnMethod(cls,"Start",0xed5760,ret,4)||!nnMethod(cls,"Update",0xed578c,ret,4))return 0;
 P m=nnMethod(cls,"dis",0xed5764,dis,16);
 if(!m||!swClasses())return 0;
 P d=object_new(swActionClass);
 if(!d||fault)return 0;call(swActionClass,d,".ctor",2,(P[]){target,&m});
 P mp=swDelegateGet(d,"method_ptr");
 if(fault||swDelegateGet(d,"method")!=m||swDelegateGet(d,"m_target")!=target||
  swDelegateGet(d,"method_code")!=target||mp!=(P)(nraBase()+0xed5764)||swDelegateGet(d,"invoke_impl")!=mp||fault)return 0;
 nnDismissMethod=m;nnDismissTarget=target;return d;
}
static BOOL nnEventReceipt(P obj){
 P b=component(obj,"Button"),ev=b?invoke(b,"get_onClick",0,0):0;
 P d=ev&&ev==nnButtonEvent&&swCount(ev)==1?swActualDelegate(swAt(ev,0)):0;
 P mp=d?swDelegateGet(d,"method_ptr"):0;unsigned char*base=nraBase();
 return base&&d&&swDelegateGet(d,"method")==nnDismissMethod&&swDelegateGet(d,"m_target")==nnDismissTarget&&
  mp==(P)(base+0xed5764)&&swDelegateGet(d,"invoke_impl")==mp&&!fault;
}
static BOOL nnBindLocal(P obj){
 P b=component(obj,"Button"),original=b?invoke(b,"get_onClick",0,0):0;
 if(!b||!original||!swEventFresh(b,NO)||fault)return NO;
 P ev=invoke(b,"get_onClick",0,0),d=nnPureDismiss(obj);if(!ev||ev==original||!d||swCount(ev)!=0||fault)return NO;
 invoke(ev,"AddListener",1,(P[]){d});if(fault)return NO;nnButtonEvent=ev;
 return nnEventReceipt(obj);
}
/* Actual native showmoveevent RID1303 calls showtextwithbt on Image/Text.
 * Native showtextwithbt RID1590 calls clearobj first, then Resources.Load
 * namebt0 (native clickable name) and text0 (plain TMP); clearobj deactivates,
 * names old, delayed-Destroys. The native inactive original shell may retain
 * these exact visuals. Never activate or invoke any inherited child event. */
enum {NN_OLD_MAX=128};
typedef struct {
 P body;int count;P obj[NN_OLD_MAX],tr[NN_OLD_MAX],parent[NN_OLD_MAX],nested[NN_OLD_MAX],nestedParent[NN_OLD_MAX],event[NN_OLD_MAX];
 int eventCount[NN_OLD_MAX],children[NN_OLD_MAX];unsigned char kind[NN_OLD_MAX],active[NN_OLD_MAX],nestedActive[NN_OLD_MAX];
} NNOld;
static BOOL nnComponents(P obj,const P*expected,int count){
 static const unsigned char prefix[]={NV189_VERIFY_042};
 unsigned char*b=nraBase();P m=class_get_method_from_name(go,"GetComponents",1),cls=startTraceCore("UnityEngine","Component");
 if(!obj||!b||!m||*(P*)m!=b+0x28bfd94||!cls||count<1||count>16||fault)return NO;
 for(int i=0;i<16;i++)if(b[0x28bfd94+i]!=prefix[i])return NO;
 P t=type_get_object(class_get_type(cls)),ary=t?invoke(obj,"GetComponents",1,(P[]){t}):0;
 if(!ary||array_object_header_size()!=32||array_length(ary)!=(unsigned)count||fault)return NO;
 P*items=(P*)((char*)ary+32);unsigned bits=0;
 for(int i=0;i<count;i++){
  P actual=items[i]?object_get_class(items[i]):0;int ix=-1;
  for(int j=0;j<count;j++)if(expected[j]&&actual==expected[j]){ix=j;break;}
  if(ix<0||(bits&(1u<<ix))||fault)return NO;bits|=1u<<ix;
 }
 return bits==((1u<<count)-1)&&!fault;
}
static P nnCanvasRenderer(void){return v4cType("UnityEngine.UIModule.dll","UnityEngine","CanvasRenderer");}
static BOOL nnPureText(P obj){
 P tmp=tmpImage?class_from_name(tmpImage,"TMPro","TextMeshProUGUI"):0;
 P expected[]={rectClass,nnCanvasRenderer(),tmp};
 return obj&&val(v4nTr(obj),"get_childCount")==0&&nnComponents(obj,expected,3)&&!fault;
}
static BOOL nnPureLink(P obj){
 P img=uiImage?class_from_name(uiImage,"UnityEngine.UI","Image"):0,btn=uiImage?class_from_name(uiImage,"UnityEngine.UI","Button"):0;
 P expected[]={rectClass,nnCanvasRenderer(),img,btn},tr=v4nTr(obj),text=childObj(tr,"Text");
 return tr&&text&&val(tr,"get_childCount")==1&&nnComponents(obj,expected,4)&&nnPureText(text)&&!fault;
}
static BOOL nnScanBody(P body,NNOld*out){
 if(!body||!out)return nnReject(@"NN03J body absent");*out=(NNOld){0};out->body=body;
 P tr=v4nTr(body);int count=tr?val(tr,"get_childCount"):-1;
 if(count<0||count>NN_OLD_MAX||fault)return nnReject(fmt(@"NN03K body children=%d fault=%d",count,fault));
 out->count=count;if(!count)return YES; /* preserve already-passed empty path */
 for(int i=0;i<count;i++){
  P child=invoke(tr,"GetChild",1,(P[]){&i}),o=child?invoke(child,"get_gameObject",0,0):0;
  if(!o||invoke(child,"get_parent",0,0)!=tr||fault)return nnReject(fmt(@"NN03L child ownership %d",i));
  S name=asText(invoke(o,"get_name",0,0));BOOL active=boolean(invoke(o,"get_activeSelf",0,0));
  if(!name||fault)return nnReject(fmt(@"NN03M child name/state %d",i));
  BOOL old=[name isEqual:@"old"]&&!active;
  BOOL text=[name isEqual:@"text0"]||[name isEqual:@"text0(Clone)"];
  BOOL link=[name isEqual:@"namebt0"]||[name isEqual:@"namebt0(Clone)"];
  unsigned char kind=0;
  if((old||text)&&nnPureText(o))kind=1;
  else if(!fault&&(old||link)&&nnPureLink(o))kind=2;
  if(!kind||fault)return nnReject(fmt(@"NN03N child %d unsupported shape textName=%d linkName=%d oldInactive=%d fault=%d",i,text,link,old,fault));
  if(bdMailActive(o)||fault)return nnReject(fmt(@"NN03O inactive root child hierarchy active %d",i));
  out->obj[i]=o;out->tr[i]=child;out->parent[i]=tr;out->kind[i]=kind;out->active[i]=active;
  out->children[i]=val(child,"get_childCount");
  if(kind==2){
   P nested=childObj(child,"Text"),nt=v4nTr(nested),button=component(o,"Button"),event=button?invoke(button,"get_onClick",0,0):0;
   int count=event?swCount(event):-1;
   if(!nested||!nt||invoke(nt,"get_parent",0,0)!=child||!event||count<0||count>64||fault)return nnReject(fmt(@"NN03N link event/child %d unreadable",i));
   out->nested[i]=nested;out->nestedParent[i]=child;out->nestedActive[i]=boolean(invoke(nested,"get_activeSelf",0,0));
   out->event[i]=event;out->eventCount[i]=count;
   if(fault)return nnReject(fmt(@"NN03N link child %d state unreadable",i));
  }
 }
 return YES;
}
static BOOL nnSourceShape(NNContext a,NNOld*out){
 P tr=v4nTr(a.source),image=childObj(tr,"Image"),body=childObj(tr,"Image/Text"),bt=component(a.source,"Button");
 if(!image||!body||!bt||fault)return nnReject(@"NN03P root/image/body/button absent");
 int roots=val(tr,"get_childCount"),images=val(v4nTr(image),"get_childCount");
 if(roots!=1||images!=1||fault)return nnReject(fmt(@"NN03Q shell shape root=%d image=%d",roots,images));
 if(!nnScanBody(body,out))return NO;
 if(!out->count)return YES;
 // For populated path additionally verify all actual native shell components.
 P img=uiImage?class_from_name(uiImage,"UnityEngine.UI","Image"):0,btn=uiImage?class_from_name(uiImage,"UnityEngine.UI","Button"):0,
  cg=v4cType("UnityEngine.UIModule.dll","UnityEngine","CanvasGroup"),cr=nnCanvasRenderer();
 P shell[]={rectClass,cr,img,btn,nnDismissClass(),cg,nnAnimatorClass()},im[]={rectClass,cr,img},container[]={rectClass,cr};
 if(!nnComponents(a.source,shell,7)||!nnComponents(image,im,3)||!nnComponents(body,container,2)||fault)return nnReject(@"NN03R populated shell component whitelist");
 return YES;
}
static BOOL nnUnchanged(NNContext a,const NNOld*prior){
 NNOld cur={0};if(!prior||!nnStable(a)||!nnSourceShape(a,&cur)||cur.body!=prior->body||cur.count!=prior->count)return nnReject(@"NN03S original body changed");
 for(int i=0;i<cur.count;i++)if(cur.obj[i]!=prior->obj[i]||cur.tr[i]!=prior->tr[i]||cur.parent[i]!=prior->parent[i]||
    cur.kind[i]!=prior->kind[i]||cur.active[i]!=prior->active[i]||cur.children[i]!=prior->children[i]||
    cur.nested[i]!=prior->nested[i]||cur.nestedParent[i]!=prior->nestedParent[i]||cur.nestedActive[i]!=prior->nestedActive[i]||
    cur.event[i]!=prior->event[i]||cur.eventCount[i]!=prior->eventCount[i])return nnReject(fmt(@"NN03S original child changed %d",i));
 return !fault;
}
static BOOL nnClearOwned(NNContext a,P clone,P body,const NNOld*prior){
 if(!prior||!clone||clone==a.source||!body||body==prior->body||boolean(invoke(clone,"get_activeSelf",0,0))||fault)return nnReject(@"NN06A owned inactive clone/body identity");
 NNOld copied={0};if(!nnScanBody(body,&copied)||copied.count!=prior->count)return nnReject(@"NN06B clone child count/whitelist");
 if(!copied.count)return YES;
 P tr=v4nTr(body);if(!tr||fault)return nnReject(@"NN06C clone body Transform");
 // Establish that ALL child objects are owned clones before any child write.
 for(int i=0;i<copied.count;i++){
  if(copied.kind[i]!=prior->kind[i]||copied.active[i]!=prior->active[i]||copied.children[i]!=prior->children[i]||copied.nestedActive[i]!=prior->nestedActive[i])return nnReject(fmt(@"NN06D clone child mapping %d",i));
  for(int j=0;j<prior->count;j++)if(copied.obj[i]==prior->obj[j]||copied.tr[i]==prior->tr[j]||
   (copied.nested[i]&&(copied.nested[i]==prior->nested[j]||copied.nested[i]==prior->obj[j]))||
   (copied.event[i]&&copied.event[i]==prior->event[j]))return nnReject(@"NN06E original child or event alias");
 }
 if(!nnUnchanged(a,prior))return NO;
 for(int i=copied.count-1;i>=0;i--){
  P o=copied.obj[i],ct=v4nTr(o);unsigned char no=0;
  if(!ct||invoke(ct,"get_parent",0,0)!=tr||!v4nActive(o,NO)||fault)return nnReject(fmt(@"NN06F owned child deactivation %d",i));
  invoke(ct,"SetParent",2,(P[]){0,&no});if(fault||invoke(ct,"get_parent",0,0)||fault)return nnReject(fmt(@"NN06G owned child detach %d",i));
  call(unityObj,0,"Destroy",1,(P[]){o});if(fault)return nnReject(fmt(@"NN06H owned child destroy %d",i));
 }
 if(val(tr,"get_childCount")!=0||fault)return nnReject(@"NN06I clone body not empty");
 return nnUnchanged(a,prior);
}
static BOOL nnEvidence(void){
 static const unsigned char a[]={NV189_VERIFY_043};
 static const unsigned char b[]={NV189_VERIFY_044};
 static const unsigned char c[]={NV189_VERIFY_045};
 if(!ndpMethod("showtofacetalk",1,0x1071f30,a))return nnReject(@"NN03T native showtofacetalk evidence");
 if(!ndpMethod("showtextwithbt",3,0xfe8910,b))return nnReject(@"NN03U native showtextwithbt evidence");
 if(!ndpMethod("clearobj",1,0xfc9c50,c))return nnReject(@"NN03V native clearobj evidence");
 return YES;
}
static S nnBodyRead(P body){
 P tr=v4nTr(body),cls=tmpImage?class_from_name(tmpImage,"TMPro","TextMeshProUGUI"):0;
 int count=val(tr,"get_childCount");if(!cls||count<1||count>16||fault)return nil;S value=@"";
 for(int i=0;i<count;i++){
  P child=invoke(tr,"GetChild",1,(P[]){&i}),obj=child?invoke(child,"get_gameObject",0,0):0;
  if(!obj||fault)return nil;
  if(!boolean(invoke(obj,"get_activeSelf",0,0))){if(fault)return nil;continue;}
  P label=typed(obj,cls);if(!label||component(obj,"Button")||val(child,"get_childCount")!=0||fault)return nil;
  S t=asText(invoke(label,"get_text",0,0));if(!t||fault||value.length+t.length>8192)return nil;value=[value stringByAppendingString:t];
 }
 return value;
}
static BOOL nnOwned(P o){
 if(!o||o==nnOwner.source||fault)return NO;P tr=v4nTr(o);
 S name=asText(invoke(o,"get_name",0,0));
 P parent=tr?invoke(tr,"get_parent",0,0):0;
 return tr&&parent==nnOwner.parent&&[name isEqual:@"ZZNativeNarrationOwned"]&&childObj(parent,nnName)==o&&!fault;
}
static __attribute__((used)) BOOL nnClose(void){
 if(!nnHandle)return YES;
 int saved=fault;fault=0;BOOL ok=NO;
 @try{
  P o=managed(nnHandle);if(!o||o==nnOwner.source)return NO;
  BOOL present=existsUnity(o);if(fault)return NO;
  if(present){
   // The gc handle was allocated only from the freshly cloned object.
   // Never destroy source or another scene lookup; detach before Destroy.
   if(!v4nActive(o,NO))return NO;
   P tr=v4nTr(o);unsigned char no=0;if(!tr||fault)return NO;
   invoke(tr,"SetParent",2,(P[]){0,&no});if(fault||invoke(tr,"get_parent",0,0)||fault)return NO;
   call(unityObj,0,"Destroy",1,(P[]){o});if(fault)return NO;
  }
  gchandle_free(nnHandle);nnHandle=0;nnButtonEvent=nnDismissMethod=nnDismissTarget=0;nnOwner=(NNContext){0};ok=YES;return YES;
 }@finally{fault=saved;if(!ok)nnStage=@"NN10 FAIL owned clone cleanup unverified";}
}
/* Failure-only readbacks. Do not relax any ownership/scope or rendering gate. */
static S nnDescribeStory(P r){int saved=fault;fault=0;@try{
 if(!r)return @"NNS01 native root absent";if(!inGame())return @"NNS02 not native game";if(!campaign||val(r,"get_year")<1||king()<1||fault)return @"NNS03 native date/ruler unreadable";
 int skip=saveTraceFlag(r,"onskip"),save=saveTraceFlag(r,"onsave"),cfg=saveTraceFlag(r,"onConfigSave"),party=saveTraceFlag(r,"onparty");if(skip||save||cfg||party||fault)return fmt(@"NNS04 skip=%d save=%d config=%d party=%d fault=%d",skip,save,cfg,party,fault);
 if(!find("Canvas/sysbt")||fault)return @"NNS05 native main sysbt absent";
 const char*dual[]={"Canvas1/config","Canvas1/info","Canvas/infotoface",0};for(int i=0;dual[i];i++)if(find(dual[i])||fault)return fmt(@"NNS06 dual blocked page index=%d",i);
 if(logList()||fault)return @"NNS07 native report/list active";int tut=tutor();if(tut||fault)return fmt(@"NNS08 tutor=%d fault=%d",tut,fault);if(studio||artPick)return @"NNS09 other overlay";
 const char*no[]={"Canvas1/punish","Canvas1/startgame","Canvas1/chooseking","Canvas1/gameend","Canvas1/yesorno","Canvas1/yesornowithrect","Canvas1/yesornowithbt","Canvas1/enterwithrect","Canvas1/enterwithbt","Canvas1/enterwithchild","Canvas/eventwithbt","Canvas1/blackevent","Canvas1/map","Canvas1/movelist","Canvas/applydetail",0};for(int i=0;no[i];i++)if(find(no[i])||fault)return fmt(@"NNS10 story blocked native page index=%d",i);return @"NNS99 scope changed during readback";
 }@finally{fault=saved;}}
static S nnDescribeOwned(P o){int saved=fault;fault=0;@try{
 if(!o||o==nnOwner.source)return @"NNO01 clone absent or equals source";P tr=v4nTr(o);if(!tr||fault)return @"NNO02 owned transform unreadable";
 S name=asText(invoke(o,"get_name",0,0));if(![name isEqual:@"ZZNativeNarrationOwned"]||fault)return @"NNO03 owned object name mismatch";
 P parent=invoke(tr,"get_parent",0,0);if(parent!=nnOwner.parent||fault)return @"NNO04 owned parent mismatch";
 if(childObj(parent,nnName)!=o||fault)return @"NNO05 unique owned path mismatch/unreadable";return @"NNO99 owned scope changed during readback";
 }@finally{fault=saved;}}
static S nnDescribeEvent(P obj){int saved=fault;fault=0;@try{
 P b=component(obj,"Button");if(!b||fault)return @"NNE01 owned Button missing";P ev=invoke(b,"get_onClick",0,0);if(!ev||fault)return @"NNE02 onClick absent";if(ev!=nnButtonEvent)return @"NNE03 onClick identity changed";
 int count=swCount(ev);if(count!=1||fault)return fmt(@"NNE04 owned event count=%d fault=%d",count,fault);P d=swActualDelegate(swAt(ev,0));if(!d||fault)return @"NNE05 owned delegate missing";
 unsigned char*base=nraBase();if(!base||fault)return @"NNE06 native base missing";if(swDelegateGet(d,"method")!=nnDismissMethod||fault)return @"NNE07 method identity mismatch";if(swDelegateGet(d,"m_target")!=nnDismissTarget||fault)return @"NNE08 target identity mismatch";
 P mp=swDelegateGet(d,"method_ptr");if(mp!=(P)(base+0xed5764)||fault)return @"NNE09 method_ptr mismatch";if(swDelegateGet(d,"invoke_impl")!=mp||fault)return @"NNE10 invoke_impl mismatch";return @"NNE99 event changed during readback";
 }@finally{fault=saved;}}
static __attribute__((used)) NNReceipt nnPoll(void){
 if(!nnHandle){nnStage=@"NNP01 missing owned handle";return NN_REJECT;}
 int saved=fault;fault=0;NNReceipt receipt=NN_SCOPE_LOST;
 @try{
  P o=managed(nnHandle);if(!o||fault){nnStage=@"NNP02 managed clone unavailable";return receipt;}if(!existsUnity(o)||fault){nnStage=@"NNP03 owned clone destroyed/unreadable";return receipt;}
  // A readback only, prior to original gates, identifies whether actual deactivation happened.
  int active0=boolean(invoke(o,"get_activeSelf",0,0))?1:0;if(fault){nnStage=@"NNP04 activeSelf unreadable";return receipt;}
  if(!nnStable(nnOwner)||fault){S detail=nnStage;if([detail containsString:@"NN03E"])detail=fmt(@"%@; %@",detail,nnDescribeStory(nnOwner.root));nnStage=fmt(@"NNP05 activeSelf=%d; %@",active0,detail?:@"native scope unreadable");return receipt;}
  if(!nnOwned(o)||fault){nnStage=fmt(@"NNP06 activeSelf=%d; %@",active0,nnDescribeOwned(o));return receipt;}
  if(!nnEventReceipt(o)||fault){nnStage=fmt(@"NNP07 activeSelf=%d; %@",active0,nnDescribeEvent(o));return receipt;}
  BOOL active=boolean(invoke(o,"get_activeSelf",0,0));if(fault||active!=(BOOL)active0){nnStage=@"NNP08 activeSelf changed/unreadable";return receipt;}
  if(!active){nnStage=@"NNP09 exact owned inactive dismissal";receipt=NN_DISMISSED;return receipt;}
  if(!bdMailActive(o)||fault){nnStage=@"NNP10 activeSelf true but activeInHierarchy false/unreadable";return receipt;}
  nnStage=@"NNP11 owned still visible";receipt=NN_VISIBLE;return receipt;
 }@finally{fault=saved;}
}
static __attribute__((used)) NNReceipt nnPresent(S text){
 nnStage=@"NN01 FAIL existing lease or invalid literal";if(nnHandle||!nnLiteral(text))return NN_REJECT;
 int saved=fault;fault=0;BOOL ok=NO;
 @try{
  nnStage=@"NN02 FAIL stable original page";P root=0;if(stateNow(&root)!=3||!root||fault||!swClasses())return NN_REJECT;
  P parent=v4nTr(root),source=childObj(parent,"eventwithbt");
  P sourceButton=component(source,"Button"),sourceEvent=sourceButton?invoke(sourceButton,"get_onClick",0,0):0;
  if(!sourceEvent||fault)return NN_REJECT;
  NNContext a={root,source,parent,sourceEvent,campaign,val(root,"get_year"),val(root,"get_month"),king(),swCount(sourceEvent)};
  NNOld old={0};nnStage=@"NN03 FAIL original native template";
  if(!nnStable(a)||!nnSourceShape(a,&old))return NN_REJECT;
  if(childObj(parent,nnName)||fault){nnStage=@"NN03W owned name collision/unreadable";return NN_REJECT;}
  if(!nnEvidence())return NN_REJECT;
  nnStage=@"NN04 FAIL owned clone creation";P o=v4nClone(source,parent,nnName);if(!o||fault)return NN_REJECT;
  nnHandle=gchandle_new(o,0);if(!nnHandle){call(unityObj,0,"Destroy",1,(P[]){o});return NN_REJECT;}nnOwner=a;
  nnStage=@"NN05 FAIL unique owned path or fresh native dismiss action";
  if(!nnOwned(o)||!nnStable(a)||!nnBindLocal(o)||nnButtonEvent==a.sourceEvent||!nnStable(a))return NN_REJECT;
  P child=childObj(v4nTr(o),"Image/Text"),img=childObj(v4nTr(o),"Image");if(!child||!img||fault)return NN_REJECT;
  // The cloned Animator is not invoked. Final native CanvasGroup geometry,
  // image sprite/colors and TMP layout retained without animation events.
  nnStage=@"NN06 FAIL cloned Animator disable";P animator=typed(o,nnAnimatorClass());unsigned char no=0;
  if(!animator)return NN_REJECT;invoke(animator,"set_enabled",1,(P[]){&no});
  if(fault||boolean(invoke(animator,"get_enabled",0,0))||fault)return NN_REJECT;
  if(old.count&&!nnClearOwned(a,o,child,&old))return NN_REJECT;
  nnStage=@"NN07 FAIL cloned native text render/readback";P line=string_new(text.UTF8String);if(!line||array_object_header_size()!=32)return NN_REJECT;
  P ary=array_new(object_get_class(line),1);if(!ary)return NN_REJECT;gc_wbarrier_set_field(ary,(P*)((char*)ary+32),line);
  invoke(root,"showtextwithbt",3,(P[]){child,ary,&no});
  S actual=nnBodyRead(child);if(!actual||![actual isEqual:text]||fault)return NN_REJECT;
  if(old.count&&!nnUnchanged(a,&old))return NN_REJECT;
  nnStage=@"NN08 FAIL native text layout";P ct=v4nTr(child),it=v4nTr(img);
  XY cs=swVec2(ct,"get_sizeDelta"),is=swVec2(it,"get_sizeDelta");
  if(fault||!(cs.y>=1&&cs.y<=800)||!(is.x>=1&&is.x<=1500))return NN_REJECT;
  XY size={is.x,cs.y+76};invoke(it,"set_sizeDelta",1,(P[]){&size});
  if(fault||!swXY(swVec2(it,"get_sizeDelta"),size)||!nnStable(a)||!nnEventReceipt(o))return NN_REJECT;
  nnStage=@"NN09 FAIL native clone visibility/readback";invoke(v4nTr(o),"SetAsLastSibling",0,0);
  if(fault||!v4nActive(o,YES)||!bdMailActive(o)||!bdMailActive(child)||!nnEventReceipt(o)||![nnBodyRead(child)isEqual:text]||!nnStable(a))return NN_REJECT;
  if(!nnOwned(o)||!nnStable(a)||fault)return NN_REJECT;nnStage=fmt(@"NN00 PASS native template, old visuals=%d, fresh local dismiss, exact text",old.count);ok=YES;return NN_VISIBLE;
 }@finally{if(!ok)nnClose();fault=saved;}
}
