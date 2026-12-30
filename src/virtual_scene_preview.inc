/* Data-driven local visual location preview, private explicit diagnostic.
 * 3S original movement entry VL00 real-device PASS (owner, 2026-12-24):
 * native click receipt, original rows and nowpos unchanged, owned objects
 * removed; no actual scene entered. The 3S movement entry is not edited.
 * Detached owned Unity presentation only; no native location, gameplay,
 * original UI/selection/event changes, save writes, or hooks. An explicit
 * bounded lease timer observes ONLY owned click receipts and closes blockers.
 * Reject unless actual EventSystem raycast top hits are owned.
 * This is a visual local scene, not native movement or a gameplay encounter. */
typedef struct{
 NRAContext native; int raw,effective; P originalBg,originalImage,originalSprite;
 P source,sourceEvent,sourceText; P canvas0,eventSystem; int width,height;
 BOOL fromMove; VLOC move;
} VSC;
typedef struct {P event,method,target;} VSAction;
static VSC vsOwner;
static VSAction vsWalkAction,vsCloseAction;
static unsigned vsRootH,vsWalkH,vsReturnH,vsTitleH,vsSentinelH;
static P vsSprite0,vsCanvas,vsRaycaster,vsTitleEvent;
static int vsBgID;
static float vsScale;
static S vsTitle,vsKey,vsReason;
static BOOL vsStarted,vsBusy,vsLinkedReceipt,vsEntryOwned;
static S vsEntryKey,vsEntryTitle;
static int vsEntryTemplate;
static U vsLeaseSerial;
static int vsLeaseMode,vsLeaseBudget; /* 1 explicit click-entry, 2 explicit visual scene */
static double vsLeaseDeadline;
static void vsLeaseTick(U serial);
static void vsLeaseArm(int mode,double seconds){
 if(!mode||seconds<1||seconds>60)return;
 U serial=++vsLeaseSerial;vsLeaseMode=mode;
 vsLeaseDeadline=[NSDate.date timeIntervalSinceReferenceDate]+seconds;
 vsLeaseBudget=(int)(seconds/(mode==1?.30:.80))+1;
 later(mode==1?.30:.80,^{vsLeaseTick(serial);});
}
static const char*vsName="ZZLocalVirtualSceneOwned";
static const char*vsSentinelName="ZZLocalVirtualWalkReceipt";
static P vsCanvasClass(void){return bdMailCanvasClass();}
static P vsRayClass(void){return uiImage?class_from_name(uiImage,"UnityEngine.UI","GraphicRaycaster"):0;}
static P vsESClass(void){return uiImage?class_from_name(uiImage,"UnityEngine.EventSystems","EventSystem"):0;}
static BOOL vsEnum(P obj,const char*get,const char*type,int want){
 P v=unbox(invoke(obj,get,0,0),type);return v&&*(int*)v==want&&!fault;
}
static BOOL vsOriginal(VSC*a,BOOL capture){
 if(!a||!nraScope(a->native)||privateFault||slotLabLocked()||partyActive(a->native.root)||fault)return NO;
 int raw=-1,eff=-1;
 if(a->fromMove){
  // Local preview is above the still-open original native list; no native
  // dismissal or scene movement. Only exact nine original rows may remain.
  if(a->native.root!=a->move.nra.root||a->native.run!=a->move.nra.run||
    !vlNativeRows(&a->move,NO,9)||!candidateInt(a->native.root,"nowpos",&raw)||raw!=a->move.raw||fault)return NO;
 }else{
  S why=nil;if(!storyStable(a->native.root)||!nraLocate(a->native,&raw,&eff,&why)||fault){vsReason=fmt(@"VS02 location: %@",why?:@"unknown");return NO;}
 }
 const char*blocked[]={"Canvas1/helps","Canvas/helps","Canvas1/enter","Canvas/gov","Canvas/gov1","Canvas/apply","Canvas/infotoface","Canvas1/info",0};
 for(int i=0;blocked[i];i++)if(bdMailActive(find(blocked[i]))||fault)return NO;
 P bg=childObj(v4nTr(a->native.root),"bgimage"),img=component(bg,"Image"),spr=img?invoke(img,"get_sprite",0,0):0;
 P canvas=typed(find("Canvas"),vsCanvasClass()),esc=vsESClass(),es=esc?call(esc,0,"get_current",0,0):0;
 int w=integer(call(screen,0,"get_width",0,0)),h=integer(call(screen,0,"get_height",0,0));
 if(!bg||!img||!spr||!canvas||!es||!bdMailActive(bg)||!vsEnum(canvas,"get_renderMode","RenderMode",1)||
  w<480||h<270||w<h||w>4096||h>4096||fault)return NO;
 if(capture){
  P selected=invoke(es,"get_currentSelectedGameObject",0,0);if(fault||(selected&&existsUnity(selected)&&bdMailActive(selected))||fault)return NO;
  a->raw=raw;a->effective=eff;a->originalBg=bg;a->originalImage=img;a->originalSprite=spr;a->canvas0=canvas;a->eventSystem=es;a->width=w;a->height=h;
 }else if(a->raw!=raw||a->effective!=eff||a->originalBg!=bg||a->originalImage!=img||a->originalSprite!=spr||
   a->canvas0!=canvas||a->eventSystem!=es||a->width!=w||a->height!=h)return NO;
 return YES;
}
/* Every active original Canvas is from the 7 exact level0 roots.  Our
 * standalone ScreenSpaceOverlay Canvas is the only non-camera canvas.
 * Reject other renderers rather than assuming sorting order suffices. */
static BOOL vsCanvases(P owned){
 P c=vsCanvasClass(),type=c?type_get_object(class_get_type(c)):0;unsigned char no=0;
 P list=type?call(unityObj,0,"FindObjectsOfType",2,(P[]){type,&no}):0;
 if(!list||array_object_header_size()!=32||fault)return NO;
 U n=array_length(list);if(n<1||n>8)return NO;P*items=(P*)((char*)list+32);BOOL seen=NO,rootSeen=NO;
 const char*names[]={"Canvas","Canvas1","Canvas2","Canvas3","Canvas4","Canvas5","Canvas7"};
 const int orders[]={0,1,2,3,4,2,3};
 for(U i=0;i<n;i++){
  P q=items[i],obj=q?invoke(q,"get_gameObject",0,0):0;
  if(!obj||!bdMailActive(obj)||fault)return NO;
  if(q==owned){
   if(seen||!vsEnum(q,"get_renderMode","RenderMode",0)||val(q,"get_sortingOrder")!=3000||
    val(q,"get_sortingLayerID")!=0||val(q,"get_targetDisplay")!=0||!boolean(invoke(q,"get_isRootCanvas",0,0))||invoke(v4nTr(obj),"get_parent",0,0)||fault)return NO;
   seen=YES;continue;
  }
  S name=asText(invoke(obj,"get_name",0,0));int k=-1;
  for(int j=0;j<7;j++)if(name&&[name isEqual:fmt(@"%s",names[j])]){k=j;break;}
  if(k<0||find(names[k])!=obj||!vsEnum(q,"get_renderMode","RenderMode",1)||val(q,"get_sortingOrder")!=orders[k]||
   val(q,"get_sortingLayerID")!=0||!boolean(invoke(q,"get_isRootCanvas",0,0))||fault)return NO;
  if(k==0){if(q!=vsOwner.canvas0)return NO;rootSeen=YES;}
 }
 return rootSeen&&seen==(owned!=0)&&!fault;
}
static BOOL vsRaycasterSet(P owned){
 P base=uiImage?class_from_name(uiImage,"UnityEngine.EventSystems","BaseRaycaster"):0;
 P g=vsRayClass(),type=base?type_get_object(class_get_type(base)):0;unsigned char no=0;
 P ary=type?call(unityObj,0,"FindObjectsOfType",2,(P[]){type,&no}):0;
 if(!g||!ary||array_object_header_size()!=32||fault)return NO;
 U n=array_length(ary);if(n<1||n>8)return NO;P*items=(P*)((char*)ary+32);BOOL seen=NO;
 for(U i=0;i<n;i++){
  P r=items[i],o=r?invoke(r,"get_gameObject",0,0):0;
  if(!r||object_get_class(r)!=g||!o||!bdMailActive(o)||fault)return NO;
  if(r==owned){if(seen||invoke(r,"get_canvas",0,0)!=vsCanvas||fault)return NO;seen=YES;continue;}
  P c=typed(o,vsCanvasClass());if(!c||!vsEnum(c,"get_renderMode","RenderMode",1)||!boolean(invoke(c,"get_isRootCanvas",0,0))||fault)return NO;
 }
 return seen==(owned!=0)&&!fault;
}
static BOOL vsPrefab(VSC*a,BOOL capture){
 P src=v4nResource("movebt"),tr=v4nTr(src),text=childObj(tr,"Text"),btn=component(src,"Button"),
   ev=btn?invoke(btn,"get_onClick",0,0):0;
 P tmp=tmpImage?class_from_name(tmpImage,"TMPro","TextMeshProUGUI"):0;
 if(!src||!tr||!text||!tmp||!typed(text,tmp)||!ev||!swClasses()||swCount(ev)!=0||!component(src,"Image")||!typed(src,nnAnimatorClass())||
  val(tr,"get_childCount")!=1||val(v4nTr(text),"get_childCount")!=0||fault)return NO;
 if(capture){a->source=src;a->sourceEvent=ev;a->sourceText=text;}
 else if(src!=a->source||ev!=a->sourceEvent||text!=a->sourceText)return NO;
 return YES;
}
static P vsLoadSprite(int templatePos,int*bgOut){
 if(!bgOut||templatePos<0||templatePos>7)return 0;
 P ar=field("movebg");const int want[]={20,21,24,24,24,24,22,23};int*map=ints(ar,8);
 if(!map||array_length(ar)!=8||fault)return 0;
 for(int i=0;i<8;i++)if(map[i]!=want[i])return 0;
 int bg=map[templatePos];P res=startTraceCore("UnityEngine","Resources"),ty=spriteClass?type_get_object(class_get_type(spriteClass)):0;
 P spr=res&&ty?call(res,0,"Load",2,(P[]){string_new(fmt(@"bg/bg%d",bg).UTF8String),ty}):0;
 S name=spr?asText(invoke(spr,"get_name",0,0)):nil;
 if(!spr||object_get_class(spr)!=spriteClass||!name||![name isEqual:fmt(@"bg%d",bg)]||fault)return 0;*bgOut=bg;return spr;
}
static BOOL vsSetRect(P o,XY a,XY b){
 P t=v4nTr(o);XY zero={0,0},pivot={.5,.5};CandidateVec scale={1,1,1};float quat[4]={0,0,0,1};
 if(!t||fault)return NO;
 invoke(t,"set_anchorMin",1,(P[]){&a});invoke(t,"set_anchorMax",1,(P[]){&b});
 invoke(t,"set_pivot",1,(P[]){&pivot});invoke(t,"set_sizeDelta",1,(P[]){&zero});
 invoke(t,"set_anchoredPosition",1,(P[]){&zero});invoke(t,"set_localScale",1,(P[]){&scale});
 invoke(t,"set_localRotation",1,(P[]){quat});
 return !fault&&swXY(swVec2(t,"get_anchorMin"),a)&&swXY(swVec2(t,"get_anchorMax"),b)&&
  swXY(swVec2(t,"get_sizeDelta"),zero)&&swXY(swVec2(t,"get_anchoredPosition"),zero)&&!fault;
}
/* 3T actual VS05D fault: native Image.set_alphaHitTestMinimumThreshold @2975A68
 * checks m_Sprite texture readability/Crunch unconditionally, even for 0,
 * and throws InvalidOperationException if unreadable. Actual 3T bg23
 * Texture2D23 is unreadable in BOTH package variants. Read back existing
 * exact zero instead; IsRaycastLocationValid @297B9DC branches threshold<=0
 * directly to true at 297BA78. Never call the failing setter, never change
 * texture readability or source Image. Full real RaycastAll still required. */
static BOOL vsZeroHitThreshold(P im,S code){
 static const unsigned char getter[]={0x00,0x00,0x41,0xbd,0xc0,0x03,0x5f,0xd6};
 P cls=uiImage?class_from_name(uiImage,"UnityEngine.UI","Image"):0;
 P method=cls?class_get_method_from_name(cls,"get_alphaHitTestMinimumThreshold",0):0;
 if(!im||!cls||object_get_class(im)!=cls||!vlPrefix(method,0x2975bdc,getter,sizeof(getter))||fault){
  vsReason=fmt(@"%@ image/threshold getter evidence fault=%d",code,fault);return NO;
 }
 float threshold=real(invoke(im,"get_alphaHitTestMinimumThreshold",0,0));
 if(fault||threshold!=0){vsReason=fmt(@"%@ alpha threshold=%.8g fault=%d (must already equal zero)",code,threshold,fault);return NO;}
 return YES;
}
static BOOL vsSetImage(P owned,P im,P spr){
 int simple=0;float col[4]={1,1,1,1};
 P cls=uiImage?class_from_name(uiImage,"UnityEngine.UI","Image"):0;
 vsReason=@"VS05D1 exact owned Image/Sprite identity";
 if(!owned||owned==vsOwner.originalBg||!im||im==vsOwner.originalImage||!cls||object_get_class(im)!=cls||
    invoke(im,"get_gameObject",0,0)!=owned||!spr||object_get_class(spr)!=spriteClass||!existsUnity(spr)||fault)return NO;
 S name=asText(invoke(spr,"get_name",0,0));if(!name||![name isEqual:fmt(@"bg%d",vsBgID)]||fault)return NO;
 if(!vsZeroHitThreshold(im,@"VS05D2"))return NO;
 vsReason=@"VS05D3 owned overrideSprite clear";
 invoke(im,"set_overrideSprite",1,(P[]){0});if(fault){vsReason=fmt(@"VS05D3 override clear fault=%d",fault);return NO;}
 vsReason=@"VS05D4 owned Sprite set/base readback";
 invoke(im,"set_sprite",1,(P[]){spr});if(fault||invoke(im,"get_sprite",0,0)!=spr||fault){
  vsReason=fmt(@"VS05D4 exact base Sprite mismatch/fault=%d",fault);return NO;
 }
 vsReason=@"VS05D5 owned active/public override Sprite readback";
 if(invoke(im,"get_activeSprite",0,0)!=spr||fault||invoke(im,"get_overrideSprite",0,0)!=spr||fault){
  vsReason=fmt(@"VS05D5 exact active Sprite mismatch/fault=%d",fault);return NO;
 }
 vsReason=@"VS05D6 owned Image type Simple";
 invoke(im,"set_type",1,(P[]){&simple});
 if(fault||!vsEnum(im,"get_type","Type",0)||fault){vsReason=fmt(@"VS05D6 Simple enum/readback fault=%d",fault);return NO;}
 vsReason=@"VS05D7 owned opaque Image color";
 invoke(im,"set_color",1,(P[]){col});
 P raw=fault?0:unbox(invoke(im,"get_color",0,0),"Color");
 if(!raw||fault){vsReason=fmt(@"VS05D7 Color readback fault=%d",fault);return NO;}
 float*v=(float*)raw;for(int i=0;i<4;i++)if(v[i]!=1){vsReason=fmt(@"VS05D7 Color component %d mismatch",i);return NO;}
 vsReason=@"VS05D8 owned preserveAspect false";
 if(!v4cBoolSet(im,"set_preserveAspect","get_preserveAspect",NO)||fault){vsReason=fmt(@"VS05D8 preserveAspect fault=%d",fault);return NO;}
 vsReason=@"VS05D9 owned raycastTarget true";
 if(!v4cBoolSet(im,"set_raycastTarget","get_raycastTarget",YES)||fault){vsReason=fmt(@"VS05D9 raycastTarget fault=%d",fault);return NO;}
 if(!vsZeroHitThreshold(im,@"VS05D10"))return NO;
 vsReason=@"VS05D11 final exact Sprite/owned image identity";
 return invoke(im,"get_sprite",0,0)==spr&&invoke(im,"get_activeSprite",0,0)==spr&&invoke(im,"get_gameObject",0,0)==owned&&!fault;
}
static BOOL vsLabel(P o,S text){
 P t=childObj(v4nTr(o),"Text"),c=tmpImage?class_from_name(tmpImage,"TMPro","TextMeshProUGUI"):0,label=typed(t,c);
 if(!label||!swText(t,text)||!v4cBoolSet(label,"set_raycastTarget","get_raycastTarget",NO)||fault)return NO;
 S got=asText(invoke(label,"get_text",0,0));return got&&[got isEqual:text]&&!fault;
}
static BOOL vsCheckLabel(P o,S text){
 P t=childObj(v4nTr(o),"Text"),c=tmpImage?class_from_name(tmpImage,"TMPro","TextMeshProUGUI"):0,label=typed(t,c);
 S got=label?asText(invoke(label,"get_text",0,0)):nil;
 return got&&[got isEqual:text]&&!boolean(invoke(label,"get_raycastTarget",0,0))&&!fault;
}
static BOOL vsExactAction(P button,P host,VSAction a){
 P bt=component(button,"Button"),ev=bt?invoke(bt,"get_onClick",0,0):0,cls=nnDismissClass();
 P dg=ev&&a.event==ev&&swCount(ev)==1?swActualDelegate(swAt(ev,0)):0;
 P target=host&&cls?typed(host,cls):0,mp=dg?swDelegateGet(dg,"method_ptr"):0;unsigned char*b=nraBase();
 return b&&dg&&target&&target==a.target&&a.method&&invoke(target,"get_gameObject",0,0)==host&&
  swDelegateGet(dg,"method")==a.method&&swDelegateGet(dg,"m_target")==target&&swDelegateGet(dg,"method_code")==target&&
  mp==(P)(b+0xed5764)&&swDelegateGet(dg,"invoke_impl")==mp&&!fault;
}
static BOOL vsBind(P button,P host,VSAction*a){
 static const unsigned char ret[]={0xc0,0x03,0x5f,0xd6};
 static const unsigned char dis[]={NV189_VERIFY_057};
 static const unsigned char ctor[]={0x01,0x00,0x80,0xd2,0x61,0xbd,0x67,0x14};
 P cls=nnDismissClass(),bt=component(button,"Button"),prior=bt?invoke(bt,"get_onClick",0,0):0;
 if(!a||!cls||!prior||prior==vsOwner.sourceEvent||!nnMethod(cls,"Start",0xed5760,ret,4)||
  !nnMethod(cls,"Update",0xed578c,ret,4)||!nnMethod(cls,".ctor",0xed5790,ctor,sizeof(ctor))||!swClasses())return NO;
 P m=nnMethod(cls,"dis",0xed5764,dis,sizeof(dis)),t=m?addUI(host,cls):0;
 if(!t||!m||fault||!swEventFresh(bt,NO))return NO;
 P ev=invoke(bt,"get_onClick",0,0),d=object_new(swActionClass);
 if(!ev||ev==prior||ev==vsOwner.sourceEvent||!d||swCount(ev)!=0||fault)return NO;
 call(swActionClass,d,".ctor",2,(P[]){t,&m});if(fault)return NO;
 *a=(VSAction){ev,m,t};invoke(ev,"AddListener",1,(P[]){d});
 return !fault&&vsExactAction(button,host,*a);
}
static BOOL vsMakeButton(P root,unsigned*h,const char*name,S label,XY lo,XY hi,P host,VSAction*a){
 vsReason=fmt(@"VS07A %s clone/ownership",name);
 if(!h||*h||!root||fault)return NO;
 P row=v4nClone(vsOwner.source,v4nTr(root),name);if(!row||fault)return NO;
 *h=gchandle_new(row,0);if(!*h){call(unityObj,0,"Destroy",1,(P[]){row});return NO;}
 vsReason=fmt(@"VS07B %s native shape/geometry/label",name);
 P anim=typed(row,nnAnimatorClass()),btn=component(row,"Button"),img=component(row,"Image");
 if(!anim||!btn||!img||!v4cBoolSet(anim,"set_enabled","get_enabled",NO)||!vsSetRect(row,lo,hi)||!vsLabel(row,label))return NO;
 vsReason=fmt(@"VS07C %s exact fresh action/raycast",name);
 if(a){
  if(!vsZeroHitThreshold(img,fmt(@"VS07C1 %s",name)))return NO;
  if(!host||!vsBind(row,host,a)||!v4cBoolSet(btn,"set_interactable","get_interactable",YES)||
   !v4cBoolSet(img,"set_raycastTarget","get_raycastTarget",YES))return NO;
 }else{
  if(!swEventFresh(btn,NO)||!v4cBoolSet(btn,"set_interactable","get_interactable",NO)||
    !v4cBoolSet(img,"set_raycastTarget","get_raycastTarget",NO))return NO;
  vsTitleEvent=invoke(btn,"get_onClick",0,0);if(!vsTitleEvent||vsTitleEvent==vsOwner.sourceEvent||swCount(vsTitleEvent)!=0||fault)return NO;
 }
 vsReason=fmt(@"VS07D %s visibility",name);
 invoke(v4nTr(row),"SetAsLastSibling",0,0);
 return !fault&&v4nActive(row,YES);
}
/* Real EventSystem top-hit inspection, no ExecuteEvents / click emulation.
 * PointerEventData and List<RaycastResult> are private scratch managed objs;
 * the list is obtained from the exact RaycastAll second parameter type.
 * m_GameObject is metadata-verified boxed field (offset 16) in this build. */
static BOOL vsRaycastGrid(P root,P walk,P back){
 vsReason=@"VS10A EventSystem/PointerEventData method fingerprint";
 P esc=vsESClass(),pdc=uiImage?class_from_name(uiImage,"UnityEngine.EventSystems","PointerEventData"):0,
  rrc=uiImage?class_from_name(uiImage,"UnityEngine.EventSystems","RaycastResult"):0;
 static const unsigned char rayHead[]={NV189_VERIFY_058};
 static const unsigned char pedHead[]={NV189_VERIFY_059};
 P es=esc?call(esc,0,"get_current",0,0):0,rm=esc?class_get_method_from_name(esc,"RaycastAll",2):0;
 P pcm=pdc?class_get_method_from_name(pdc,".ctor",1):0;
 if(!vlPrefix(rm,0x2b2d694,rayHead,sizeof(rayHead))||!vlPrefix(pcm,0x2b2b9fc,pedHead,sizeof(pedHead)))return NO;
 vsReason=@"VS10B raycast metadata/field offsets";
 P(*param)(P,unsigned)=dlsym(handle,"il2cpp_method_get_param");P(*fromType)(P)=dlsym(handle,"il2cpp_class_from_type");
 U(*offset)(P)=dlsym(handle,"il2cpp_field_get_offset");P fi=rrc?class_get_field_from_name(rrc,"m_GameObject"):0,mf=rrc?class_get_field_from_name(rrc,"module"):0;
 if(!es||es!=vsOwner.eventSystem||!rm||!pdc||!rrc||!param||!fromType||!offset||!fi||!mf||offset(fi)!=16||offset(mf)!=24||fault)return NO;
 vsReason=@"VS10C exact inflated List<RaycastResult> parameter";
 P listType=param(rm,1),lc=listType?fromType(listType):0;
 if(!lc||strcmp(class_get_name(lc),"List`1")||fault)return NO;
 vsReason=@"VS10D scratch managed raycast objects";
 P ped=object_new(pdc),list=object_new(lc);
 if(!ped||!list||fault)return NO;
 unsigned ph=gchandle_new(ped,0),lh=gchandle_new(list,0);BOOL ok=NO;
 @try{
  if(!ph||!lh)return NO;
  vsReason=@"VS10E scratch native constructor";
  call(pdc,ped,".ctor",1,(P[]){es});call(lc,list,".ctor",0,0);if(fault)return NO;
  // 25 screen positions covering edges+interior, plus exact two button centers.
  const float factors[]={.005,.25,.5,.75,.995};
  for(int k=0;k<27;k++){
   XY pos={vsOwner.width*(k<25?factors[k%5]:k==25?.82f:.18f),vsOwner.height*(k<25?factors[k/5]:.135f)};
   invoke(ped,"set_position",1,(P[]){&pos});invoke(es,"RaycastAll",2,(P[]){ped,list});int n=val(list,"get_Count");
   if(fault||n<1||n>512){vsReason=fmt(@"VS10 raycast %d count=%d fault=%d xy=%.1f,%.1f screen=%dx%d",k,n,fault,pos.x,pos.y,vsOwner.width,vsOwner.height);return NO;}
   int ix=0;P hit=invoke(list,"get_Item",1,(P[]){&ix}),obj=0,module=0;
   if(!hit||object_get_class(hit)!=rrc||fault){vsReason=fmt(@"VS10F boxed hit type at %d",k);return NO;}
   field_get_value(hit,fi,&obj);field_get_value(hit,mf,&module);if(fault||!obj||module!=vsRaycaster){vsReason=fmt(@"VS10G owned raycaster top-hit at %d",k);return NO;}
   if(k==25?obj!=walk:k==26?obj!=back:(obj!=root&&obj!=walk&&obj!=back)){
    vsReason=fmt(@"VS10 top hit not owned at %d xy=%.1f,%.1f",k,pos.x,pos.y);return NO;
   }
  }
  ok=YES;return YES;
 }@finally{if(ph)gchandle_free(ph);if(lh)gchandle_free(lh);if(!ok&&fault)vsReason=fmt(@"%@ fault=%d",vsReason?:@"VS10 raycast binding",fault);}
}
static BOOL vsDrop(unsigned*h,P forbidden){
 if(!*h)return YES;P o=managed(*h);if(!o||o==forbidden||fault)return NO;
 if(existsUnity(o)){
  if(!v4nActive(o,NO))return NO;
  P tr=v4nTr(o);unsigned char no=0;invoke(tr,"SetParent",2,(P[]){0,&no});
  if(fault||invoke(tr,"get_parent",0,0)||fault)return NO;
  call(unityObj,0,"Destroy",1,(P[]){o});if(fault)return NO;
 }
 if(fault)return NO;gchandle_free(*h);*h=0;return YES;
}
static BOOL vsCleanup(void){
 ++vsLeaseSerial;vsLeaseMode=0; /* invalidate pending bounded lease */
 int old=fault;fault=0;BOOL ok=YES;
 @try{
  // Deactivate full owned blocker first so native game is never left behind it.
  P root=managed(vsRootH);
  if(root&&root!=vsOwner.originalBg&&existsUnity(root)&&!v4nActive(root,NO)){
   // Emergency fail-closed fallback affects ONLY components on the owned
   // blocker. Disable its graphics/raycaster even if SetActive failed.
   ok=NO;fault=0;P c=typed(root,vsCanvasClass());
   if(c&&c==vsCanvas)v4cBoolSet(c,"set_enabled","get_enabled",NO);
   fault=0;P ray=typed(root,vsRayClass());
   if(ray&&ray==vsRaycaster)v4cBoolSet(ray,"set_enabled","get_enabled",NO);
  }
  fault=0;if(!vsDrop(&vsWalkH,vsOwner.source))ok=NO;
  fault=0;if(!vsDrop(&vsReturnH,vsOwner.source))ok=NO;
  fault=0;if(!vsDrop(&vsTitleH,vsOwner.source))ok=NO;
  fault=0;if(!vsDrop(&vsRootH,vsOwner.originalBg))ok=NO;
  fault=0;if(!vsDrop(&vsSentinelH,0))ok=NO;
  if(ok){vsOwner=(VSC){0};vsWalkAction=(VSAction){0};vsCloseAction=(VSAction){0};vsSprite0=vsCanvas=vsRaycaster=vsTitleEvent=0;vsTitle=vsKey=nil;}
  return ok;
 }@finally{fault=old;if(!ok)vsReason=@"VS15 FAIL cleanup unverified; owned blocker deactivation attempted";}
}
static BOOL vsPresent(S key,S title,int templatePos,const VLOC*fromMove){
 if(vsRootH||vsSentinelH||vlRow||vlSentinel||nnHandle||nbeArmed||!storyString(key,1,64)||!nnLiteral(title)||title.length>24)return NO;
 int saved=fault;fault=0;BOOL ok=NO;
 @try{
  VSC a={0};vsReason=@"VS01 stable native scene";
  if(fromMove){a.fromMove=YES;a.move=*fromMove;}
  if(!nraCapture(king(),&a.native))return NO;
  vsReason=@"VS01B original scene / no active prior selection";if(!vsOriginal(&a,YES))return NO;
  vsReason=@"VS01C native empty move button resource";if(!vsPrefab(&a,YES))return NO;
  vsOwner=a;vsTitle=title;vsKey=key;
  vsReason=@"VS03 source visual shape / unique names / native canvas set";
  P original=a.originalBg,tr=v4nTr(original),anim=typed(original,nnAnimatorClass());
  P cgcls=v4cType("UnityEngine.UIModule.dll","UnityEngine","CanvasGroup");
  if(!tr||!anim||!cgcls||!typed(original,cgcls)||component(original,"Button")||val(tr,"get_childCount")!=0||
    find(vsName)||find(vsSentinelName)||fault)return NO;
  vsReason=@"VS03B exact original root canvas set";if(!vsCanvases(0))return NO;
  vsReason=@"VS03C exact original GraphicRaycaster set";if(!vsRaycasterSet(0))return NO;
  vsReason=@"VS04 exact native background sprite";
  vsSprite0=vsLoadSprite(templatePos,&vsBgID);if(!vsSprite0||fault)return NO;
  vsReason=@"VS05 owned visual clone";
  P root=call(unityObj,0,"Internal_CloneSingle",1,(P[]){original});
  if(!root||root==original||fault)return NO;
  vsReason=@"VS05B pinned inactive owned clone";
  vsRootH=gchandle_new(root,0);if(!vsRootH){call(unityObj,0,"Destroy",1,(P[]){root});return NO;}
  if(!v4nActive(root,NO))return NO;
  vsReason=@"VS05C detached root transform";P rt=v4nTr(root);unsigned char no=0;
  invoke(root,"set_name",1,(P[]){string_new(vsName)});invoke(rt,"SetParent",2,(P[]){0,&no});
  CandidateVec scale={1,1,1};CandidateVec origin={0,0,0};float quat[4]={0,0,0,1};
  invoke(rt,"set_localScale",1,(P[]){&scale});invoke(rt,"set_localRotation",1,(P[]){quat});invoke(rt,"set_localPosition",1,(P[]){&origin});
  P an=typed(root,nnAnimatorClass()),cg=typed(root,cgcls),im=component(root,"Image");
  if(fault||invoke(rt,"get_parent",0,0)||!an||!cg||!im||!v4cBoolSet(an,"set_enabled","get_enabled",NO))return NO;
  vsReason=@"VS05D exact owned image sprite/raycast";if(!vsSetImage(root,im,vsSprite0))return NO;
  vsReason=@"VS05E owned CanvasGroup controls";
  float alpha=1;invoke(cg,"set_alpha",1,(P[]){&alpha});
  if(fault||real(invoke(cg,"get_alpha",0,0))!=1||!v4cBoolSet(cg,"set_enabled","get_enabled",YES)||
   !v4cBoolSet(cg,"set_interactable","get_interactable",YES)||!v4cBoolSet(cg,"set_blocksRaycasts","get_blocksRaycasts",YES))return NO;
  vsReason=@"VS06 owned overlay canvas/raycaster";
  P cc=vsCanvasClass(),rc=vsRayClass();
  if(!cc||!rc||typed(root,cc)||typed(root,rc)||fault)return NO;
  vsReason=@"VS06B owned Canvas / GraphicRaycaster add";
  vsCanvas=addUI(root,cc);vsRaycaster=addUI(root,rc);
  if(!vsCanvas||!vsRaycaster||fault)return NO;
  vsReason=@"VS06C owned overlay render/sort/scale";
  int mode=0,order=3000,layer=0;vsScale=(float)smaller(a.width/768.0,a.height/438.0);
  invoke(vsCanvas,"set_renderMode",1,(P[]){&mode});invoke(vsCanvas,"set_overrideSorting",1,(P[]){&no});
  invoke(vsCanvas,"set_sortingLayerID",1,(P[]){&layer});invoke(vsCanvas,"set_sortingOrder",1,(P[]){&order});
  invoke(vsCanvas,"set_scaleFactor",1,(P[]){&vsScale});
  if(fault||!vsEnum(vsCanvas,"get_renderMode","RenderMode",0)||val(vsCanvas,"get_sortingOrder")!=order||val(vsCanvas,"get_sortingLayerID")!=0)return NO;
  vsReason=@"VS06D owned canvas/raycaster enabled and blocking enum";
  if(!v4cBoolSet(vsCanvas,"set_enabled","get_enabled",YES)||!v4cBoolSet(vsRaycaster,"set_enabled","get_enabled",YES)||
   !vsEnum(vsRaycaster,"get_blockingObjects","BlockingObjects",0))return NO;
  vsReason=@"VS07 owned invisible walk sentinel and native action";
  P sentinel=object_new(go);if(!sentinel||fault)return NO;
  call(go,sentinel,".ctor",1,(P[]){string_new(vsSentinelName)});if(fault||!existsUnity(sentinel))return NO;
  vsSentinelH=gchandle_new(sentinel,0);if(!vsSentinelH){call(unityObj,0,"Destroy",1,(P[]){sentinel});return NO;}
  if(!v4nActive(sentinel,YES)||invoke(v4nTr(sentinel),"get_parent",0,0)||val(v4nTr(sentinel),"get_childCount")!=0||fault)return NO;
  if(!vsMakeButton(root,&vsTitleH,"ZZLocalTitle",title,(XY){.06,.83},(XY){.46,.96},0,0)||
   !vsMakeButton(root,&vsWalkH,"ZZLocalWalk",@"漫步",(XY){.72,.08},(XY){.92,.19},sentinel,&vsWalkAction)||
   !vsMakeButton(root,&vsReturnH,"ZZLocalReturn",@"返回",(XY){.08,.08},(XY){.28,.19},root,&vsCloseAction))return NO;
  vsReason=@"VS08 activated overlay geometry / original untouched";
  if(!vsOriginal(&vsOwner,NO)||!vsPrefab(&vsOwner,NO)||fault||!v4nActive(root,YES))return NO;
  call(cc,0,"ForceUpdateCanvases",0,0);
  Frame4 r;P walk=managed(vsWalkH),back=managed(vsReturnH),label=managed(vsTitleH);
  float actualScale=real(invoke(vsCanvas,"get_scaleFactor",0,0));
  vsReason=@"VS08B owned overlay screen geometry read";
  if(fault||!candidateRect(rt,&r)||fault)return NO;
  if(!swNear(actualScale,vsScale)||!swNear(r.w*actualScale,(float)a.width)||!swNear(r.h*actualScale,(float)a.height)){
   vsReason=fmt(@"VS08C screen size got=%.1fx%.1f scale=%.3f expected=%dx%d scale=%.3f",r.w*actualScale,r.h*actualScale,actualScale,a.width,a.height,vsScale);return NO;
  }
  vsReason=@"VS08D exact canvas / raycaster ownership";
  if(!vsCanvases(vsCanvas)||!vsRaycasterSet(vsRaycaster)||invoke(vsRaycaster,"get_eventCamera",0,0)||fault)return NO;
  vsReason=@"VS08E owned control paths";
  if(childObj(rt,"ZZLocalWalk")!=walk||childObj(rt,"ZZLocalReturn")!=back||childObj(rt,"ZZLocalTitle")!=label||fault)return NO;
  vsReason=@"VS08F owned exact button actions";
  if(!vsExactAction(walk,sentinel,vsWalkAction)||!vsExactAction(back,root,vsCloseAction)||fault)return NO;
  vsReason=@"VS08G exact label readback";
  if(!vsCheckLabel(walk,@"漫步")||!vsCheckLabel(back,@"返回")||!vsCheckLabel(label,title)||fault)return NO;
  vsReason=@"VS08H original native scene unchanged / exact background";
  if(!vsOriginal(&vsOwner,NO)||invoke(im,"get_activeSprite",0,0)!=vsSprite0||fault)return NO;
  vsReason=@"VS10 real EventSystem top-hit coverage";
  if(!vsRaycastGrid(root,walk,back)||!vsOriginal(&vsOwner,NO)||fault)return NO;
  vsReason=fmt(@"VS00 READY local scene %@ bg%d; 27 top hits owned",title,vsBgID);ok=YES;vsLeaseArm(2,60);return YES;
 }@finally{if(!ok){S why=vsReason;BOOL clean=vsCleanup();vsReason=fmt(@"%@; cleanup=%d",why?:@"VS27 local scene rejected",clean);generalTraceNote(@"VS.scene.result",vsReason);}fault=saved;}
}
/* Explicit lease poll: a caller supplies the exact private virtual key.
 * A walk receipt is only a local button action, never native "漫步".
 * If it will be used repeatedly, rearm only the exact owned sentinel
 * after consuming a valid walk and while the verified overlay is active. */
static BOOL vsReadReceipt(S expectedKey,BOOL*walked,BOOL*returned){
 if(!walked||!returned||!vsRootH||!vsSentinelH||!expectedKey||![expectedKey isEqual:vsKey])return NO;
 *walked=*returned=NO;P root=managed(vsRootH),sentinel=managed(vsSentinelH),walk=managed(vsWalkH),back=managed(vsReturnH),title=managed(vsTitleH);
 P rt=v4nTr(root),img=component(root,"Image"),titleBtn=component(title,"Button");
 if(!root||!sentinel||!walk||!back||!title||!rt||!img||!titleBtn||!existsUnity(root)||!existsUnity(sentinel)||fault||
   !vsOriginal(&vsOwner,NO)||!vsPrefab(&vsOwner,NO)||
   invoke(rt,"get_parent",0,0)||childObj(rt,"ZZLocalWalk")!=walk||childObj(rt,"ZZLocalReturn")!=back||childObj(rt,"ZZLocalTitle")!=title||
   invoke(img,"get_activeSprite",0,0)!=vsSprite0||invoke(titleBtn,"get_onClick",0,0)!=vsTitleEvent||swCount(vsTitleEvent)!=0||
   !vsExactAction(walk,sentinel,vsWalkAction)||!vsExactAction(back,root,vsCloseAction)||
   !vsCheckLabel(walk,@"漫步")||!vsCheckLabel(back,@"返回")||!vsCheckLabel(title,vsTitle)||fault)return NO;
 BOOL active=boolean(invoke(root,"get_activeSelf",0,0)),walkActive=boolean(invoke(sentinel,"get_activeSelf",0,0));
 if(fault)return NO;
 if(active&&(!vsCanvases(vsCanvas)||!vsRaycasterSet(vsRaycaster)||!vsRaycastGrid(root,walk,back)||fault))return NO;
 *walked=!walkActive;*returned=!active;return YES;
}
static __attribute__((used)) BOOL vsRearmWalk(S expectedKey){
 BOOL walked=NO,back=NO;int old=fault;fault=0;BOOL ok=NO;
 @try{
  if(!vsReadReceipt(expectedKey,&walked,&back)||!walked||back)return NO;
  P sentinel=managed(vsSentinelH);
  if(!v4nActive(sentinel,YES)||!vsReadReceipt(expectedKey,&walked,&back)||walked||back)return NO;
  ok=YES;return YES;
 }@finally{if(!ok)vsCleanup();fault=old;}
}
/* Core check is allowed while the UIKit menu is open; original scene
 * identity still has to match. Full native UI checks/poll require fold.
 * No game action is invoked regardless of result. */
static BOOL vsLeaseCore(NRAContext a,int raw){
 P r=0;int current=-1;
 return a.root&&ready&&thread_current()&&!privateFault&&!slotLabLocked()&&!studio&&!artPick&&
  stateNow(&r)==3&&r==a.root&&campaign==a.run&&king()==a.king&&
  val(r,"get_year")==a.year&&val(r,"get_month")==a.month&&person(a.pid)==a.actor&&
  candidateInt(r,"nowpos",&current)&&current==raw&&!partyActive(r)&&!fault;
}
static void vsFinishScene(void){
 BOOL walked=NO,returned=NO;BOOL scope=vsReadReceipt(vsKey,&walked,&returned);
 VSC previous=vsOwner;BOOL clean=vsCleanup();if(clean&&scope)scope=vsOriginal(&previous,NO);
 vsReason=clean?fmt(@"%@ entry=%d walk=%d return=%d original=%d cleanup=1; local visual only, no native movement",
   scope&&walked&&returned?@"VS20 PASS":@"VS21 FAIL",vsLinkedReceipt,walked,returned,scope):@"VS15 FAIL cleanup unverified";
}
static void vsFailLease(S why){
 BOOL clean=NO;
 if(vsLeaseMode==1||vsEntryOwned){
  ++vsLeaseSerial;vsLeaseMode=0;vsEntryOwned=NO;clean=vlClose();
 }else clean=vsCleanup();
 vsReason=fmt(@"%@; owned cleanup=%d; no gameplay trigger",why,clean);generalTraceNote(@"VS.scene.result",vsReason);
}
static void vsLeaseTick(U serial){
 if(!vsLeaseMode||serial!=vsLeaseSerial)return;
 int old=fault;fault=0;BOOL another=NO;
 @try{
  if(--vsLeaseBudget<=0||[NSDate.date timeIntervalSinceReferenceDate]>=vsLeaseDeadline){vsFailLease(@"VS24 timeout");return;}
  if(vsLeaseMode==1){
   if(!vsEntryOwned||!vlRow||!vlSentinel||!vsLeaseCore(vlScope.nra,vlScope.raw)){vsFailLease(@"VS25 move receipt scope lost");return;}
   if(panel||UIApplication.sharedApplication.applicationState){another=YES;return;}
   P row=managed(vlRow),sentinel=managed(vlSentinel);
   if(!existsUnity(row)||!existsUnity(sentinel)||!vlNativeRows(&vlScope,NO,10)||!vlPrefab(&vlScope,NO)||
    !vlOwnedRow(row)||!vlReceipt(row,sentinel)||!vlLabelMatches(row)||fault){vsFailLease(@"VS25 move receipt scope lost");return;}
   BOOL fired=!boolean(invoke(sentinel,"get_activeSelf",0,0));if(fault){vsFailLease(@"VS25 move receipt unreadable");return;}
   if(!fired){another=YES;return;}
   // Existing real-device-passed VL00 ownership and cleanup sequence.
   // Never trigger the original move callback or close the original list.
   VLOC from=vlScope;++vsLeaseSerial;vsLeaseMode=0;vsEntryOwned=NO;
   if(!vlClose()){vsReason=@"VS26 entry row cleanup failed; no scene opened";return;}
   vsLinkedReceipt=YES;generalTraceNote(@"VS.entry.receipt",@"verified local row click; original movement unchanged");
   if(!vsPresent(vsEntryKey,vsEntryTitle,vsEntryTemplate,&from)&&!vsReason)vsReason=@"VS27 local scene rejected";
   return;
  }
  if(vsLeaseMode!=2||!vsRootH||!vsSentinelH||!vsLeaseCore(vsOwner.native,vsOwner.raw)){vsFailLease(@"VS28 scene scope lost");return;}
  P root=managed(vsRootH);if(!existsUnity(root)||fault){vsFailLease(@"VS28 owned scene lost");return;}
  BOOL active=boolean(invoke(root,"get_activeSelf",0,0));if(fault){vsFailLease(@"VS28 owned scene unreadable");return;}
  // When menu is open it owns input; deadline still applies. After fold,
  // revalidate before ever reporting a receipt.
  if(panel||UIApplication.sharedApplication.applicationState){another=YES;return;}
  if(!vsOriginal(&vsOwner,NO)||!vsPrefab(&vsOwner,NO)||fault){vsFailLease(@"VS28 original scene changed");return;}
  if(!active){vsFinishScene();return;}
  if(!vsCanvases(vsCanvas)||!vsRaycasterSet(vsRaycaster)||fault){vsFailLease(@"VS28 canvas ownership changed");return;}
  another=YES;
 }@catch(id ex){vsFailLease(@"VS29 lease exception");}
 @finally{
  fault=old;
  if(another&&vsLeaseMode&&serial==vsLeaseSerial)later(vsLeaseMode==1?.30:.80,^{vsLeaseTick(serial);});
 }
}
static BOOL vsEntryRequest(S key,S title,int templatePos){
 if(vsEntryOwned||vsLeaseMode||vsRootH||vlRow||vlSentinel||templatePos<0||templatePos>7||
  !storyString(key,1,64)||!nnLiteral(title)||title.length>24)return NO;
 if(!vlPresent(title)){vsReason=vlStage?:@"VS25 movement entry rejected";return NO;}
 vsEntryOwned=YES;vsEntryKey=key;vsEntryTitle=title;vsEntryTemplate=templatePos;
 vsReason=@"VS00 entry armed; tap the authored location";generalTraceNote(@"VS.entry.arm",vsReason);vsLeaseArm(1,45);return YES;
}
static S vsLatestResult(void){return vsStarted?vsReason:nil;}
static void vsManualDiagnostic(void){
 if(vsBusy)return;vsBusy=YES;int saved=fault;fault=0;BOOL showResult=YES;
 @try{
  fold();
  if(!vsStarted&&!vsRootH&&!vsSentinelH){
   vsStarted=YES;vsLinkedReceipt=NO;
   if(bdMailActive(find("Canvas1/movelist"))&&!fault){
    if(vsEntryRequest(@"private:visual-scene",@"试演地点",7)){showResult=NO;return;}
    vsReason=vlStage?:@"VS25 movement entry rejected";
   }else if(!fault&&vsPresent(@"private:visual-scene",@"试演地点",7,0)){showResult=NO;return;}
  }else if(vsLeaseMode==1){vsFailLease(@"VS30 entry manually cancelled");}
  else if(vsRootH&&vsSentinelH){vsFinishScene();}
 }@catch(id ex){vsFailLease(@"VS22 EXCEPTION no replay");}
 @finally{
  vsBusy=NO;fault=saved;
  if(showResult){S result=vsReason?:@"VS23 FAIL no result";Box b=box(@"独立场景试演验收",result);item(b,@"复制验收结果",^{UIPasteboard.generalPasteboard.string=result;});closeBox(b,@"关闭");}
 }
}
