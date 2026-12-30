/* Rollback: 3L accepted startup logic; no post-3H runtime or timeline dependency.
   These macros only elide diagnostic observation, preserving every actual branch. */
#define SW_T(stage,detail) ((void)0)
#define swTraceFail(fail,stage) (!!(fail))
#define swTraceDesired(wear,ear,clothing,selected) ((void)0)
#define swTraceKey(key) ((void)0)
// Isolated opt-in creation UI: no global hooks, no original button replacement.
@interface NSObject(ZZStartWearType)
+(P)class;-(BOOL)isKindOfClass:(P)cls;
@end
@interface NSString(ZZStartWearJSON)
-(NSData*)dataUsingEncoding:(U)encoding;
@end
@interface NSDictionary:NSObject
@property(readonly) NSArray *allValues;
@end
@interface NSJSONSerialization:NSObject
+(id)JSONObjectWithData:(NSData*)data options:(U)options error:(P)error;
@end

typedef struct {
 unsigned content,enter,group,observerTarget,observerEvent,originalCall,cam,person,root;
 unsigned target[6],slider[6],label[3],oldLayer[3],oldMat[2],node[8],renderer[8],sprite[8],material[8];
 unsigned char oldActive[3];
 unsigned fixedFace,oldFace,oldLeft[2],sliderLabel[6];
 XY leftOriginal[2],leftApplied[2];
 BOOL faceDisabled,leftTouched;
 XY oldContent,newContent,oldEnter,newEnter;
 BOOL active,layoutTouched,observerAdded,observerSeen,confirmed,disabled;
 U run;int choice[9];int uniformInitial[9];
} SWState;
static SWState sw;
static S swEarChoice;
static unsigned swEarRenderer,swEarNode,swEarOld,swEarSprite;
static unsigned char swEarWasActive,swEarWasEnabled;
static P swMethod,swDelegateClass,swActionClass,swEventBase,swCallsClass;
static S swSelfReason;
static P swSelfTarget;static int swSelfCalls;
static S startWearStatus,swFinalFailure;
static BOOL startWearLab(void){return prodTrialEnabled();}
static BOOL swRender(void);
static BOOL swLayerVisible(P obj,BOOL yes);
static void swCleanup(void);
static BOOL swUpdateLabels(void);
static void swEvent(P target,P method);
static BOOL swNear(float a,float b){return a>=b-.2f&&a<=b+.2f;}
static BOOL swXY(XY a,XY b){return swNear(a.x,b.x)&&swNear(a.y,b.y);}
static XY swVec2(P tr,const char *getter){P p=unbox(invoke(tr,getter,0,0),"Vector2");return p?*(XY*)p:(XY){0,0};}
static BOOL swAnchors(P tr,XY lo,XY hi,XY pivot){return swXY(swVec2(tr,"get_anchorMin"),lo)&&swXY(swVec2(tr,"get_anchorMax"),hi)&&swXY(swVec2(tr,"get_pivot"),pivot)&&!fault;}
static P swChild(P tr,const char *path){P child=invoke(tr,"Find",1,(P[]){string_new(path)});return child?invoke(child,"get_gameObject",0,0):0;}
static P swTr(P obj){return obj?invoke(obj,"get_transform",0,0):0;}
static P swField(P cls,P obj,const char *name){return startTraceField(cls,obj,name);}
static P swList(P ev){P calls=swField(swEventBase,ev,"m_Calls");return swField(swCallsClass,calls,"m_RuntimeCalls");}
static int swCount(P ev){return startTraceCount(swList(ev));}
static P swAt(P ev,int i){P list=swList(ev);if(!list||fault)return 0;return invoke(list,"get_Item",1,(P[]){&i});}
static P swActualDelegate(P call0){return call0?swField(object_get_class(call0),call0,"Delegate"):0;}
static P swDelegateGet(P d,const char *name){return swField(swDelegateClass,d,name);}
static BOOL swPrivateSet(P d,const char *name,P value){P f=class_get_field_from_name(swDelegateClass,name);if(!f)return NO;field_set_value(d,f,&value);return swDelegateGet(d,name)==value;}
static BOOL swClasses(void){
 if(!swEventBase)swEventBase=startTraceCore("UnityEngine.Events","UnityEventBase");
 if(!swCallsClass)swCallsClass=startTraceCore("UnityEngine.Events","InvokableCallList");
 if(!swActionClass)swActionClass=startTraceCore("UnityEngine.Events","UnityAction");
 if(!swMethod){P c=startTraceCore("UnityEngine","Transform");if(c)swMethod=class_get_method_from_name(c,"SetAsLastSibling",0);}
 if(!swDelegateClass){U n=0;P *a=domain_get_assemblies(domain_get(),&n);if(!a||n>1024)return NO;for(U i=0;i<n;i++){P im=assembly_get_image(a[i]);const char *nm=im?image_get_name(im):0;if(nm&&!strcmp(nm,"mscorlib.dll")){swDelegateClass=class_from_name(im,"System","Delegate");break;}}}
 return swEventBase&&swCallsClass&&swActionClass&&swDelegateClass&&swMethod&&!fault;
}
// The only writable delegate is freshly allocated here. Legitimate MethodInfo/target, then
// own IntPtr invoke_impl. Actual AOT UnityAction/InvokableCall.Invoke branches through it.
static P swDelegate(P target){
 swSelfReason=@"S04 delegate class/target";if(!swClasses()||!target)return 0;P d=object_new(swActionClass);P m=swMethod;
 swSelfReason=@"S05 delegate allocation";if(!d||fault)return 0;call(swActionClass,d,".ctor",2,(P[]){target,&m});
 if(fault){swSelfReason=fmt(@"S06 UnityAction constructor fault=%d",fault);return 0;}
 BOOL a=swDelegateGet(d,"method")==m,b=swDelegateGet(d,"m_target")==target,c=swDelegateGet(d,"method_code")==target;P mp=swDelegateGet(d,"method_ptr"),imp=swDelegateGet(d,"invoke_impl");
 if(fault||!a||!b||!c||!mp||imp!=mp){swSelfReason=fmt(@"S07 native delegate fields method=%d target=%d methodCode=%d pointer=%d invokeMatch=%d fault=%d",a,b,c,mp!=0,imp==mp,fault);return 0;}
 swSelfReason=@"S08 delegate callback readback";if(!swPrivateSet(d,"invoke_impl",(P)swEvent))return 0;return d;
}
static P swReflectionMethod(void){P (*get)(P,P)=dlsym(handle,"il2cpp_method_get_object");P cls=startTraceCore("UnityEngine","Transform");return get&&cls&&swMethod?get(swMethod,cls):0;}
static BOOL swRemove(P ev,P target){P method=swReflectionMethod();if(!ev||!target||!method||fault)return NO;call(swEventBase,ev,"RemoveListener",2,(P[]){target,method});return !fault;}
static BOOL swAdd(P ev,P target,int expected){
 swSelfReason=@"S09 runtime event count";if(!ev||!target||swCount(ev)!=expected||fault)return NO;P d=swDelegate(target);if(!d||fault)return NO;
 swSelfReason=@"S10 AddListener";invoke(ev,"AddListener",1,(P[]){d});if(fault){swSelfReason=fmt(@"S10 AddListener fault=%d",fault);return NO;}
 P actual=swActualDelegate(swAt(ev,expected));BOOL ok=!fault&&swCount(ev)==expected+1&&actual&&swDelegateGet(actual,"m_target")==target&&swDelegateGet(actual,"invoke_impl")== (P)swEvent;
 if(!ok)swSelfReason=fmt(@"S11 runtime listener readback count=%d fault=%d",swCount(ev),fault);return ok;
}
static BOOL swSelfTest(void){
 fault=0;swSelfReason=@"S01 required Unity classes";if(!swClasses())return NO;P obj=object_new(go);swSelfReason=@"S02 selftest GameObject";if(!obj)return NO;call(go,obj,".ctor",1,(P[]){string_new("ZZStartWearSelfTest")});
 P target=swTr(obj),ec=startTraceCore("UnityEngine.Events","UnityEvent"),ev=ec?object_new(ec):0;BOOL ok=NO;@try{
 swSelfReason=@"S03 UnityEvent ctor";if(!target||!ev||fault)return NO;call(ec,ev,".ctor",0,0);if(fault||swCount(ev)!=0)return NO;
 swSelfTarget=target;swSelfCalls=0;if(!swAdd(ev,target,0))return NO;
 invoke(ev,"Invoke",0,0);swSelfReason=fmt(@"S12 callback selftest calls=%d fault=%d",swSelfCalls,fault);if(fault||swSelfCalls!=1)return NO;
 swSelfReason=@"S13 selftest RemoveListener";if(!swRemove(ev,target)||swCount(ev)!=0)return NO;invoke(ev,"Invoke",0,0);ok=!fault&&swSelfCalls==1;if(ok)swSelfReason=@"S00 passed";
 }@finally{swSelfTarget=0;swSelfCalls=0;fault=0;call(unityObj,0,"Destroy",1,(P[]){obj});fault=0;}
 return ok;
}
static BOOL swSetFlag(P obj,const char *setter,const char *getter,BOOL yes){
 unsigned char value=yes;invoke(obj,setter,1,(P[]){&value});
 return !fault&&boolean(invoke(obj,getter,0,0))==value&&!fault;
}
static BOOL swPinLeft(void){
 P ct=swTr(managed(sw.content));if(!ct||fault)return NO;
 XY off=swVec2(ct,"get_anchoredPosition");if(fault||!swNear(off.x,0)||off.y < -1000||off.y>2000)return NO;
 for(int j=0;j<2;j++){
 P tr=swTr(managed(sw.oldLeft[j]));if(!tr||fault)return NO;
 XY expected=sw.leftApplied[j],current=swVec2(tr,"get_anchoredPosition");
 if(!swXY(current,expected)||fault)return NO;
 XY next={sw.leftOriginal[j].x-off.x,sw.leftOriginal[j].y-off.y};
 if(!swXY(current,next)){sw.leftApplied[j]=next;invoke(tr,"set_anchoredPosition",1,(P[]){&next});if(fault||!swXY(swVec2(tr,"get_anchoredPosition"),next))return NO;}
 }
 return YES;
}
static BOOL swPinInstall(P ct,P rt){
 P parent=invoke(ct,"get_parent",0,0),parentObj=parent?invoke(parent,"get_gameObject",0,0):0;
 P left0=swChild(ct,"bg0"),left1=swChild(ct,"bg1"),face=left1?swChild(swTr(left1),"face"):0,raw=face?component(face,"RawImage"):0;
 P scroll=parentObj?component(parentObj,"ScrollRect"):0;
 if(!parent||!left0||!left1||!raw||!scroll||invoke(scroll,"get_content",0,0)!=ct||!boolean(invoke(scroll,"get_vertical",0,0))||boolean(invoke(scroll,"get_horizontal",0,0))||fault)return NO;
 P l[]={left0,left1};XY old[]={ {-403.4f,-47.0f},{-403.4f,-388.5f} };
 for(int j=0;j<2;j++){P tr=swTr(l[j]);XY pos=swVec2(tr,"get_anchoredPosition");if(!swXY(pos,old[j])||!swAnchors(tr,(XY){.5f,1},(XY){.5f,1},(XY){.5f,.5f})||fault)return NO;sw.oldLeft[j]=gchandle_new(l[j],0);if(!sw.oldLeft[j])return NO;sw.leftOriginal[j]=sw.leftApplied[j]=pos;}
 P bt=swTr(left1),ft=swTr(face);XY leftSize=swVec2(bt,"get_sizeDelta"),faceSize=swVec2(ft,"get_sizeDelta"),facePos=swVec2(ft,"get_anchoredPosition");
 if(!swXY(leftSize,(XY){348.7f,589.2f})||!swXY(faceSize,(XY){306,305})||!swXY(facePos,(XY){2.5f,-18.3f})||!swAnchors(ft,(XY){.5f,1},(XY){.5f,1},(XY){.5f,1})||invoke(raw,"get_texture",0,0)!=rt||!boolean(invoke(raw,"get_enabled",0,0))||fault)return NO;
 sw.oldFace=gchandle_new(raw,0);P clone=call(unityObj,0,"Internal_CloneSingle",1,(P[]){face});
 if(!sw.oldFace||!clone||clone==face||fault)return NO;sw.fixedFace=gchandle_new(clone,0);if(!sw.fixedFace||!swLayerVisible(clone,NO))return NO;
 P tr=swTr(clone),cr=component(clone,"RawImage");unsigned char no=0;
 if(!tr||!cr||cr==raw||invoke(cr,"get_texture",0,0)!=rt||fault)return NO;
 invoke(tr,"SetParent",2,(P[]){parent,&no});invoke(clone,"set_name",1,(P[]){string_new("ZZStartWearFixedPreview")});
 XY size={330,330},pos={-400.9f,-95.0f};invoke(tr,"set_sizeDelta",1,(P[]){&size});invoke(tr,"set_anchoredPosition",1,(P[]){&pos});invoke(tr,"SetAsLastSibling",0,0);
 if(fault||!swXY(swVec2(tr,"get_sizeDelta"),size)||!swXY(swVec2(tr,"get_anchoredPosition"),pos)||!swSetFlag(cr,"set_raycastTarget","get_raycastTarget",NO))return NO;
 sw.faceDisabled=YES;if(!swSetFlag(raw,"set_enabled","get_enabled",NO))return NO;
 sw.leftTouched=YES;if(!swPinLeft()||!swLayerVisible(clone,YES))return NO;
 return YES;
}
static BOOL swPinRestore(void){
 BOOL ok=YES;P fixed=managed(sw.fixedFace);if(existsUnity(fixed)&&!swLayerVisible(fixed,NO))ok=NO;fault=0;disposeArt(sw.fixedFace);sw.fixedFace=0;
 if(sw.faceDisabled){P raw=managed(sw.oldFace);fault=0;if(existsUnity(raw)&&!swSetFlag(raw,"set_enabled","get_enabled",YES))ok=NO;}
 if(sw.leftTouched)for(int j=0;j<2;j++){
 fault=0;P obj=managed(sw.oldLeft[j]),tr=existsUnity(obj)?swTr(obj):0;
 if(tr){XY current=swVec2(tr,"get_anchoredPosition");if(swXY(current,sw.leftApplied[j])){invoke(tr,"set_anchoredPosition",1,(P[]){&sw.leftOriginal[j]});if(fault||!swXY(swVec2(tr,"get_anchoredPosition"),sw.leftOriginal[j]))ok=NO;}else if(!swXY(current,sw.leftOriginal[j]))ok=NO;}
 if(fault)ok=NO;
 }
 fault=0;return ok;
}
static P swDictPerson(void){P ps=field("persons");int id0=1;return ps&&!fault&&boolean(invoke(ps,"ContainsKey",1,(P[]){&id0}))?invoke(ps,"get_Item",1,(P[]){&id0}):0;}
static BOOL swOwner(BOOL visible){
 if(!startWearLab()||!sw.active||campaign!=sw.run||fault||!inGame())return NO;
 P r=field("root0"),p=swDictPerson(),content=find("Canvas1/startgame/content");
 if(!r||!p||r!=managed(sw.root)||p!=managed(sw.person)||fault)return NO;
 if(visible?(content!=managed(sw.content)):content!=0)return NO;
 return val(p,"get_id")==1&&boolean(invoke(p,"get_live",0,0))&&val(p,"get_sex")==4&&val(p,"get_age")>=16&&val(p,"get_job")==1&&!fault;
}
static BOOL swFullSave(void){
 S text=startTraceSavedFace();if(!text.length||fault){swFinalFailure=@"原版saveface[1]不可读";do {SW_T(@"F01",@"returned");return NO;}while(0);}
 // Resolve only when the user has explicitly confirmed the original creation flow; no extra startup class import.
 Class (*lookup)(const char*)=(Class (*)(const char*))dlsym((P)(long)-2,"objc_getClass");
 Class jsonClass=lookup?lookup("NSJSONSerialization"):(Class)0,dictClass=lookup?lookup("NSDictionary"):(Class)0;
 if(!jsonClass||!dictClass){swFinalFailure=@"原生保存JSON解析类未能核实";do {SW_T(@"F02",@"returned");return NO;}while(0);}
 id json=[jsonClass JSONObjectWithData:[text dataUsingEncoding:4] options:0 error:0];
 NSArray *values=nil;if([json isKindOfClass:[NSArray class]])values=json;
 else if([json isKindOfClass:(__bridge P)dictClass]){NSArray *v=[(NSDictionary*)json allValues];if(v.count==1&&[v[0]isKindOfClass:[NSArray class]])values=v[0];}
 P a=faceOf(1);int *f=ints(a,46);if(!f||array_length(a)!=46||values.count!=46||fault){swFinalFailure=fmt(@"原生脸/保存JSON长度未核实（原生=%u JSON=%lu）",a?array_length(a):0,values.count);do {SW_T(@"F03",@"returned");return NO;}while(0);}
 for(int j=0;j<46;j++)if(![values[j]isKindOfClass:[NSNumber class]]||![values[j]isEqual:@(f[j])]){swFinalFailure=fmt(@"原生保存与当前脸槽%d不一致",j);do {SW_T(@"F04",@"returned");return NO;}while(0);}
 return YES;
}
static BOOL swDraftMatches(void){
 NSArray *draft=startTraceDraftValues();P a=faceOf(1);int *f=ints(a,46);if(draft.count!=11||!f||fault)do {SW_T(@"M01",@"returned");return NO;}while(0);
 for(int j=0;j<6;j++)if(f[slots[j]]!=[draft[j]intValue])do {SW_T(@"M02",@"returned");return NO;}while(0);
 for(int j=0;j<3;j++)if(f[16+j]!=[draft[8+j]intValue])do {SW_T(@"M03",@"returned");return NO;}while(0);
 // disstartgame FB80A4/FB81BC reads the original Int32[][] color triples; plural fields are packed preview Int32[].
 const char *fields[]={"bodycolor","eyecolor"};for(int j=0;j<2;j++){
 P arr=field(fields[j]);int ix=[draft[6+j]intValue];if(!arr||array_object_header_size()!=32||strcmp(class_get_name(object_get_class(arr)),"Int32[][]")||ix<0||(unsigned)ix>=array_length(arr)||fault)do {SW_T(@"M04",@"returned");return NO;}while(0);
 P entry=((P*)((char*)arr+32))[ix];int *v=ints(entry,3);if(!v)do {SW_T(@"M05",@"returned");return NO;}while(0);for(int k=0;k<3;k++)if(f[(j?13:10)+k]!=v[k])do {SW_T(@"M06",@"returned");return NO;}while(0);
 }
 return YES;
}
static S swFinalKey(void){
 swFinalFailure=nil;if(!swOwner(NO)){swFinalFailure=@"当前本局、主控或原版页面状态不匹配";do {SW_T(@"K01",@"returned");return nil;}while(0);}
 if(!swFullSave())do {SW_T(@"K02",@"returned");return nil;}while(0);if(!swDraftMatches()||fault){swFinalFailure=@"原生五官与最终创角草稿未能逐项核实";do {SW_T(@"K03",@"returned");return nil;}while(0);}if(king()!=1||fault){swFinalFailure=@"原版主控ID不是1或未就绪";do {SW_T(@"K04",@"returned");return nil;}while(0);}
 P p=managed(sw.person),helps=field("helps");if(!p||!helps||strcmp(class_get_name(object_get_class(helps)),"mydicstring")||fault){swFinalFailure=@"最终原版身份字典未就绪";do {SW_T(@"K05",@"returned");return nil;}while(0);}
 if(!boolean(invoke(p,"get_namels",0,0))||!boolean(invoke(p,"get_namefs",0,0))||val(p,"get_namef")!=0||fault){swFinalFailure=@"原版自定义姓名标志不符合主控提交分支";do {SW_T(@"K06",@"returned");return nil;}while(0);}
 const char *keys[]={"hnamel","hnamef0","dname","dyear0"};NSMutableArray *names=[NSMutableArray new];for(int j=0;j<4;j++){S v=asText(invoke(helps,"get_Item",1,(P[]){string_new(keys[j])}));if(!v.length||[v containsString:@"/"]||fault){swFinalFailure=fmt(@"原版姓名/年号字段%d未核实",j);do {SW_T(@"K07",@"returned");return nil;}while(0);}[names addObject:v];}
 S nm=fmt(@"%@%@",names[0],names[1]);int m=val(p,"get_birthm"),d=val(p,"get_birthd");if(m<1||m>12||d<1||d>31||fault){swFinalFailure=@"主控生日未核实";do {SW_T(@"K08",@"returned");return nil;}while(0);}
 // Both custom name flags proven true: dns.rename follows read-only hnamel/hnamef0 concatenation branch.
 S key=fmt(@"1/%@/1/%@/%d/%d",nm,nm,m,d);if(![key isEqual:speechKey(1)]||fault){swFinalFailure=@"最终独立衣饰钥匙与原版主控身份不一致";do {SW_T(@"K09",@"returned");return nil;}while(0);}return key;
}
static NSArray *swValues(void){NSMutableArray *a=[NSMutableArray new];for(int j=0;j<9;j++)[a addObject:@(sw.choice[j])];return a;}
static BOOL swLayerVisible(P obj,BOOL yes){unsigned char f=yes;invoke(obj,"SetActive",1,(P[]){&f});return !fault&&boolean(invoke(obj,"get_activeSelf",0,0))==f&&!fault;}
static BOOL swHideRestore(void){
 BOOL ok=YES;for(int j=0;j<3;j++){fault=0;P obj=managed(sw.oldLayer[j]);if(existsUnity(obj)&&!swLayerVisible(obj,sw.oldActive[j]))ok=NO;if(fault)ok=NO;}
 fault=0;return ok;
}
static BOOL swVerifyDepth(P cam){
 const char *names[]={"body","bhair","mou","fhair"};const float z[]={5,4.5f,1.5f,1};
 for(int j=0;j<4;j++){P node=swChild(cam,names[j]),tr=swTr(node),r=node?typed(node,unitySpriteRenderer):0;
 P raw=tr?unbox(invoke(tr,"get_localPosition",0,0),"Vector3"):0;
 if(!raw||!r||!swNear(((float*)raw)[0],0)||!swNear(((float*)raw)[1],0)||!swNear(((float*)raw)[2],z[j])||val(r,"get_sortingLayerID")!=0||val(r,"get_sortingOrder")!=0||fault)return NO;}
 return YES;
}
static BOOL swNewLayers(P cam){
 const float zs[]={4.0f,4.25f,1.25f,5.5f,.5f,1.375f,6.0f,.75f};
 for(int j=0;j<8;j++){
 P node=object_new(go);if(!node)return NO;call(go,node,".ctor",1,(P[]){string_new(fmt(@"ZZStartWearLayer%d",j).UTF8String)});if(fault)return NO;
 sw.node[j]=gchandle_new(node,0);if(!sw.node[j]||!swLayerVisible(node,NO))return NO;
 P tr=swTr(node);unsigned char no=0;float pos[]={0,0,zs[j]},scale[]={1,1,1};
 invoke(tr,"SetParent",2,(P[]){cam,&no});invoke(tr,"set_localPosition",1,(P[]){pos});invoke(tr,"set_localScale",1,(P[]){scale});
 int layer=0;invoke(node,"set_layer",1,(P[]){&layer});P sr=addUI(node,unitySpriteRenderer);if(!sr||fault)return NO;
 sw.renderer[j]=gchandle_new(sr,0);P got=unbox(invoke(tr,"get_localPosition",0,0),"Vector3");if(!got||!swNear(((float*)got)[2],zs[j])||val(sr,"get_sortingOrder")!=0||val(sr,"get_sortingLayerID")!=0||fault)return NO;
 }
 return YES;
}
static BOOL swEarRestore(void){
 BOOL ok=YES;fault=0;P r=managed(swEarRenderer),node=managed(swEarNode),own=managed(swEarSprite);
 if(own&&existsUnity(r)){
 P current=invoke(r,"get_sprite",0,0);if(fault){ok=NO;fault=0;}
 if(ok&&current==own){
 invoke(r,"set_sprite",1,(P[]){managed(swEarOld)});ok&=!fault;fault=0;
 invoke(r,"set_enabled",1,(P[]){&swEarWasEnabled});ok&=!fault;fault=0;
 if(existsUnity(node))ok&=swLayerVisible(node,swEarWasActive);fault=0;
 ok&=invoke(r,"get_sprite",0,0)==managed(swEarOld)&&!fault;
 ok&=boolean(invoke(r,"get_enabled",0,0))==swEarWasEnabled&&!fault;
 if(existsUnity(node))ok&=boolean(invoke(node,"get_activeSelf",0,0))==swEarWasActive&&!fault;
 }}
 if(fault)ok=NO;
 if(swEarOld)gchandle_free(swEarOld);
 if(swEarSprite){if(ok)disposeArt(swEarSprite);else gchandle_free(swEarSprite);}
 swEarOld=swEarSprite=0;fault=0;return ok;
}
static BOOL swEarRender(void){
 if(!swEarRenderer)return !swEarChoice.length;
 P r=managed(swEarRenderer),node=managed(swEarNode);if(!existsUnity(r)||!existsUnity(node)||fault)return NO;
 P previous=invoke(r,"get_sprite",0,0);if(fault)return NO;
 if(swEarSprite&&previous==managed(swEarSprite)&&[earSpriteName(previous)isEqual:swEarChoice])return !fault;
 if(!swEarRestore())return NO;if(!swEarChoice.length)return YES;
 previous=invoke(r,"get_sprite",0,0);if(fault)return NO;
 swEarWasActive=boolean(invoke(node,"get_activeSelf",0,0));swEarWasEnabled=boolean(invoke(r,"get_enabled",0,0));
 if(previous)swEarOld=gchandle_new(previous,0);if((previous&&!swEarOld)||fault){swEarRestore();return NO;}
 P fresh=earNewSprite(4,swEarChoice);if(!fresh||fault){swEarRestore();return NO;}
 swEarSprite=gchandle_new(fresh,0);if(!swEarSprite){call(unityObj,0,"Destroy",1,(P[]){fresh});swEarRestore();return NO;}
 unsigned char yes=1;invoke(r,"set_sprite",1,(P[]){fresh});invoke(r,"set_enabled",1,(P[]){&yes});
 if(fault||!swLayerVisible(node,YES)||invoke(r,"get_sprite",0,0)!=fresh||fault){swEarRestore();return NO;}
 return YES;
}
static BOOL swEarStep(int side){
 NSArray *names=earCatalog(4);if(!names.count||!swEarRenderer)return NO;
 int n=(int)names.count+1,i=0;for(int j=1;j<n;j++)if([names[j-1]isEqual:swEarChoice])i=j;
 int next=(i+(side?1:n-1))%n;S old=swEarChoice;swEarChoice=next?names[next-1]:@"";
 if(swEarRender())return YES;swEarChoice=old;fault=0;if(!swEarRender()){swEarChoice=@"";swEarRestore();fault=0;}return NO;
}
static BOOL swRender(void){
 if(!swOwner(YES))return NO;NSArray *v=swValues();if(!wearValid(v)||fault)return NO;
 int cl=sw.choice[1],hd=sw.choice[5];unsigned cm=wearMask(4,0,cl),hm=wearMask(4,1,hd);
 P atlas=(cl>=0||hd>=0)?wearAtlas(4):0;if((cl>=0||hd>=0)&&(!atlas||fault))return NO;
 P root=managed(sw.root),camera0=dataOf(root,"facecamera0");P fc=camera0&&object_get_class(camera0)==faceClass?camera0:typed(camera0,faceClass);
 if(!fc||fault)return NO;
 unsigned spr[8]={0},mat[8]={0};BOOL ok=NO;
 const char *suffix[]={"","_c","","_b","_u","_c","_b_c","_u_c"};
 @try{
 for(int j=0;j<8;j++){
 BOOL show=j<2?(cm&(1u<<j))!=0:(hm&(1u<<(j-2)))!=0;if(!show)continue;
 S name=fmt(@"c4_%s%d%s",j<2?"cloth":"acch",j<2?cl:hd,suffix[j]);P s=invoke(atlas,"GetSprite",1,(P[]){string_new(name.UTF8String)});
 if(!s||fault)return NO;S actual=asText(invoke(s,"get_name",0,0));if(![actual isEqual:[name stringByAppendingString:@"(Clone)"]]||fault)return NO;
 spr[j]=gchandle_new(s,0);if(!spr[j])return NO;
 if(dyeLayer(j,cm,hm,sw.choice[2]!=0||sw.choice[3]!=100||sw.choice[4]!=100,sw.choice[6]!=0||sw.choice[7]!=100||sw.choice[8]!=100)){P original=dataOf(fc,j<2?"clothm":"acchm");P copy=original?call(unityObj,0,"Internal_CloneSingle",1,(P[]){original}):0;
 if(!copy||copy==original||fault)return NO;mat[j]=gchandle_new(copy,0);if(!mat[j]||!wearMaterialColor(copy,sw.choice[j<2?2:6],sw.choice[j<2?3:7],sw.choice[j<2?4:8]))return NO;}
 }
 for(int j=0;j<8;j++){
 P renderer=managed(sw.renderer[j]),node=managed(sw.node[j]);if(!renderer||!node||fault)return NO;
 if(spr[j]){invoke(renderer,"set_sprite",1,(P[]){managed(spr[j])});invoke(renderer,"set_sharedMaterial",1,(P[]){mat[j]?managed(mat[j]):managed(sw.oldMat[j<2?0:1])});}
 if(!swLayerVisible(node,spr[j]!=0))return NO;
 }
 for(int j=0;j<3;j++){BOOL show=(j==0?cl:hd)<0&&sw.oldActive[j];if(!swLayerVisible(managed(sw.oldLayer[j]),show))return NO;}
 // Release previous temporary assets only after every owned renderer has the verified new sprite.
 for(int j=0;j<8;j++){if(!spr[j]){invoke(managed(sw.renderer[j]),"set_sprite",1,(P[]){0});invoke(managed(sw.renderer[j]),"set_sharedMaterial",1,(P[]){managed(sw.oldMat[j<2?0:1])});if(fault)return NO;}}
 for(int j=0;j<8;j++){disposeArt(sw.sprite[j]);disposeArt(sw.material[j]);sw.sprite[j]=spr[j];sw.material[j]=mat[j];spr[j]=mat[j]=0;}
 ok=YES;
 }@finally{if(!ok){for(int j=0;j<8;j++){fault=0;P o=managed(sw.node[j]);if(existsUnity(o)){swLayerVisible(o,NO);fault=0;P renderer=managed(sw.renderer[j]);if(renderer){invoke(renderer,"set_sprite",1,(P[]){0});fault=0;invoke(renderer,"set_sharedMaterial",1,(P[]){managed(sw.oldMat[j<2?0:1])});}}disposeArt(spr[j]);disposeArt(mat[j]);}swHideRestore();}fault=0;}
 return ok;
}
static BOOL swText(P obj,S text){P c=tmpImage?class_from_name(tmpImage,"TMPro","TextMeshProUGUI"):0;P label=obj&&c?typed(obj,c):0;if(!label||fault)return NO;invoke(label,"set_text",1,(P[]){string_new(text.UTF8String)});return !fault;}
static BOOL swEventFresh(P component0,BOOL slider){
 const char *get=slider?"get_onValueChanged":"get_onClick",*set=slider?"set_onValueChanged":"set_onClick";
 P old=invoke(component0,get,0,0);if(!old||fault)return NO;P cls=object_get_class(old),ev=object_new(cls);if(!ev||ev==old||fault)return NO;
 call(cls,ev,".ctor",0,0);if(fault||swCount(ev)!=0)return NO;
 invoke(component0,set,1,(P[]){ev});return !fault&&invoke(component0,get,0,0)==ev&&!fault;
}
static BOOL swBindButton(P row,P source,const char *path,int i){
 P obj=swChild(row,path),original=swChild(source,path),btn=obj?component(obj,"Button"):0,originalBtn=original?component(original,"Button"):0,target=swTr(obj);
 if(!btn||!target||!originalBtn||obj==original||btn==originalBtn||fault)return NO;P before=invoke(originalBtn,"get_onClick",0,0),prior=swAt(before,0);
 if(!before||!prior||swCount(before)!=1||fault||!swEventFresh(btn,NO))return NO;P ev=invoke(btn,"get_onClick",0,0);
 if(ev==before||!swAdd(ev,target,0)||invoke(originalBtn,"get_onClick",0,0)!=before||swCount(before)!=1||swAt(before,0)!=prior||fault)return NO;
 sw.target[i]=gchandle_new(target,0);return sw.target[i]!=0;
}
static BOOL swSliderRefs(P slider,P obj,P old,P original){
 P tr=swTr(obj),orig=swTr(original);
 const char *paths[]={"Handle Slide Area/Handle","Fill Area/Fill","Background"};
 P nodes[3],srcNodes[3],images[3],srcImages[3];
 for(int j=0;j<3;j++){nodes[j]=swChild(tr,paths[j]);srcNodes[j]=swChild(orig,paths[j]);images[j]=nodes[j]?component(nodes[j],"Image"):0;srcImages[j]=srcNodes[j]?component(srcNodes[j],"Image"):0;
 if(!nodes[j]||!srcNodes[j]||nodes[j]==srcNodes[j]||!images[j]||!srcImages[j]||images[j]==srcImages[j]||fault)return NO;}
 P oldHandle=invoke(old,"get_handleRect",0,0),oldFill=invoke(old,"get_fillRect",0,0),oldTarget=invoke(old,"get_targetGraphic",0,0);
 if(oldHandle!=swTr(srcNodes[0])||oldFill!=swTr(srcNodes[1])||oldTarget!=srcImages[0]||fault)return NO;
 P handle=swTr(nodes[0]),fill=swTr(nodes[1]);invoke(slider,"set_handleRect",1,(P[]){handle});invoke(slider,"set_fillRect",1,(P[]){fill});invoke(slider,"set_targetGraphic",1,(P[]){images[0]});
 if(fault||invoke(slider,"get_handleRect",0,0)!=handle||invoke(slider,"get_fillRect",0,0)!=fill||invoke(slider,"get_targetGraphic",0,0)!=images[0]||invoke(old,"get_handleRect",0,0)!=oldHandle||invoke(old,"get_fillRect",0,0)!=oldFill||invoke(old,"get_targetGraphic",0,0)!=oldTarget||fault)return NO;
 for(int j=0;j<3;j++)if(!swSetFlag(images[j],"set_raycastTarget","get_raycastTarget",YES))return NO;
 return swSetFlag(slider,"set_enabled","get_enabled",YES);
}
static BOOL swSlider(P row,P source,int i,S name){
 P obj=swChild(row,"Slider"),original=swChild(source,"Slider"),slider=obj?component(obj,"Slider"):0,old=original?component(original,"Slider"):0;
 if(!slider||!old||slider==old||fault||!swSliderRefs(slider,obj,old,original))return NO;P before=invoke(old,"get_onValueChanged",0,0),prior=swAt(before,0);
 if(!before||!prior||swCount(before)!=1||fault||!swEventFresh(slider,YES)||invoke(slider,"get_onValueChanged",0,0)==before||invoke(old,"get_onValueChanged",0,0)!=before||swCount(before)!=1||swAt(before,0)!=prior||fault)return NO;
 P parent=invoke(row,"get_gameObject",0,0);if(!swText(parent,name))return NO;
 float low=0,high=i%3==1?119:i%3==2?159:359,value=sw.choice[i>=3?i+3:i+2];unsigned char yes=1;
 invoke(slider,"set_minValue",1,(P[]){&low});invoke(slider,"set_maxValue",1,(P[]){&high});invoke(slider,"set_wholeNumbers",1,(P[]){&yes});invoke(slider,"SetValueWithoutNotify",1,(P[]){&value});
 if(fault)return NO;sw.slider[i]=gchandle_new(slider,0);sw.sliderLabel[i]=gchandle_new(parent,0);return sw.slider[i]&&sw.sliderLabel[i];
}
static BOOL swUpdateLabels(void){
 for(int j=0;j<2;j++){P label=managed(sw.label[j]);int v=sw.choice[j?5:1];if(!label||!swText(label,v<0?@"—":fmt(@"%d",v)))return NO;}
 if(sw.label[2]&&!swText(managed(sw.label[2]),earLabel(swEarChoice)))return NO;
 unsigned cm=wearMask(4,0,sw.choice[1]),hm=wearMask(4,1,sw.choice[5]);
 NSArray *names=@[@"衣服色相",@"衣服饱和度",@"衣服明暗",@"头饰色相",@"头饰饱和度",@"头饰明度"];
 for(int j=0;j<6;j++){P slider=managed(sw.slider[j]);BOOL on=j<3?cm!=0:hm!=0;if(!slider||!swSetFlag(slider,"set_interactable","get_interactable",on)||!swText(managed(sw.sliderLabel[j]),on?names[j]:@"请先选款"))return NO;}
 return !fault;
}
static BOOL swOriginalEventStill(void){P enter=managed(sw.enter),button0=enter?component(enter,"Button"):0,ev=button0?invoke(button0,"get_onClick",0,0):0;
 if(!ev||ev!=managed(sw.observerEvent)||swCount(ev)!=2||swAt(ev,0)!=managed(sw.originalCall)||fault)return NO;
 P d=swActualDelegate(swAt(ev,1));return d&&swDelegateGet(d,"m_target")==managed(sw.observerTarget)&&swDelegateGet(d,"invoke_impl")== (P)swEvent&&!fault;
}
static void swEvent(P target,P method){
 if(swSelfTarget){if(target==swSelfTarget&&method==swMethod)swSelfCalls++;return;}
 if(method==swMethod&&v4NativeDispatch(target))return;
 if(method==swMethod&&apDispatch(target))return;
 if(!sw.active||sw.disabled||method!=swMethod)return;int saved=fault;fault=0;
 @try{
 if(target==managed(sw.observerTarget)){
 // Original listener is still first and has returned. A successful native save and final key are mandatory.
 sw.observerSeen=YES;SW_T(@"enter.callback",@"observed");if(!swOriginalEventStill()){sw.observerSeen=NO;SW_T(@"enter.callback",@"original listener mismatch");swFinalFailure=@"原确认事件监听身份变化";return;}
 if(find("Canvas1/startgame/content")){SW_T(@"enter.confirm",@"creation still visible");swFinalFailure=@"原版确认未通过，创角仍可见";return;}sw.confirmed=YES;SW_T(@"enter.confirm",@"native confirm left creation");
 return;
 }
 if(!swOwner(YES))return;
 for(int j=0;j<6;j++)if(sw.target[j]&&target==managed(sw.target[j])){
 if(j>=4){if(!swEarStep(j%2)||!swUpdateLabels()){startWearStatus=@"ZZ-START-EAR-PREVIEW 耳朵预览未通过，已撤回本次选择";}return;}
 int group=j/2,index=group?5:1;const WearStyle *a=wearChoices[3][group];int choices[53]={0},n=0,current=0;
 for(int k=0;k<52&&a[k].id>=0;k++){choices[n]=a[k].id;if(a[k].id==sw.choice[index])current=n;n++;}
 sw.choice[index]=choices[(current+(j%2?1:n-1))%n];
 if(!swRender()){startWearStatus=@"ZZ-START-WEAR-PREVIEW 原版预览未通过，已撤回本次操作";swCleanup();return;}
 if(!swUpdateLabels()){startWearStatus=@"ZZ-START-WEAR-UI 控件更新异常，已撤回";swCleanup();}return;
 }
 }@catch(id e){startWearStatus=@"ZZ-START-WEAR-UI 原版衣饰操作异常，已撤回";swCleanup();}
 @finally{fault=saved;}
}
static void swCleanup(void){
 if(!sw.active)return;sw.active=NO;fault=0;P group0=managed(sw.group);if(existsUnity(group0))swLayerVisible(group0,NO);fault=0;
 BOOL clean=YES;
 if(sw.observerAdded){P ev=managed(sw.observerEvent),target=managed(sw.observerTarget);if(!swRemove(ev,target)||swCount(ev)!=1||swAt(ev,0)!=managed(sw.originalCall))clean=NO;fault=0;}
 SW_T(@"cleanup.listener",fmt(@"ok=%d",clean));if(sw.layoutTouched){P content=managed(sw.content),enter=managed(sw.enter);P ct=existsUnity(content)?swTr(content):0,et=existsUnity(enter)?swTr(enter):0;
 if(ct){XY current=swVec2(ct,"get_sizeDelta");if(swXY(current,sw.newContent)){invoke(ct,"set_sizeDelta",1,(P[]){&sw.oldContent});clean&=!fault&&swXY(swVec2(ct,"get_sizeDelta"),sw.oldContent);}else if(!swXY(current,sw.oldContent))clean=NO;}fault=0;
 if(et){XY current=swVec2(et,"get_anchoredPosition");if(swXY(current,sw.newEnter)){invoke(et,"set_anchoredPosition",1,(P[]){&sw.oldEnter});clean&=!fault&&swXY(swVec2(et,"get_anchoredPosition"),sw.oldEnter);}else if(!swXY(current,sw.oldEnter))clean=NO;}fault=0;}
 SW_T(@"cleanup.listener_layout",fmt(@"ok=%d",clean));BOOL pinOK=swPinRestore();clean&=pinOK;SW_T(@"cleanup.pin",fmt(@"ok=%d",pinOK));
 BOOL hideOK=swHideRestore();clean&=hideOK;SW_T(@"cleanup.hide",fmt(@"ok=%d",hideOK));BOOL earRestoreOK=swEarRestore();clean&=earRestoreOK;SW_T(@"cleanup.ear",fmt(@"ok=%d",earRestoreOK));
 if(swEarRenderer)gchandle_free(swEarRenderer);if(swEarNode)gchandle_free(swEarNode);
 swEarRenderer=swEarNode=0;swEarChoice=nil;
 for(int j=0;j<8;j++){fault=0;P node=managed(sw.node[j]);if(existsUnity(node)&&!swLayerVisible(node,NO))clean=NO;disposeArt(sw.node[j]);if(sw.renderer[j])gchandle_free(sw.renderer[j]);disposeArt(sw.sprite[j]);disposeArt(sw.material[j]);}
 fault=0;P group=managed(sw.group);if(existsUnity(group))swLayerVisible(group,NO);disposeArt(sw.group);
 unsigned refs[]={sw.content,sw.enter,sw.observerTarget,sw.observerEvent,sw.originalCall,sw.cam,sw.person,sw.root,sw.target[0],sw.target[1],sw.target[2],sw.target[3],sw.target[4],sw.target[5],sw.slider[0],sw.slider[1],sw.slider[2],sw.slider[3],sw.slider[4],sw.slider[5],sw.label[0],sw.label[1],sw.label[2],sw.oldLayer[0],sw.oldLayer[1],sw.oldLayer[2],sw.oldMat[0],sw.oldMat[1],sw.oldFace,sw.oldLeft[0],sw.oldLeft[1],sw.sliderLabel[0],sw.sliderLabel[1],sw.sliderLabel[2],sw.sliderLabel[3],sw.sliderLabel[4],sw.sliderLabel[5]};
 for(U i=0;i<sizeof(refs)/sizeof(refs[0]);i++)if(refs[i])gchandle_free(refs[i]);sw=(SWState){0};
 if(!clean){sw.disabled=YES;startWearStatus=@"ZZ-START-WEAR-RESTORE 原版监听或布局恢复未回读，停止本进程操作，请重启";}fault=0;
}
static BOOL swInstall(void){
 if(!startWearLab()||sw.active||sw.disabled||!ready||!thread_current()||!inGame()||fault)do {SW_T(@"I01",@"returned");return NO;}while(0);
 P content=find("Canvas1/startgame/content"),bg=find("Canvas1/startgame/content/bg6"),enter=find("Canvas1/startgame/content/enterbt"),cam=find("faceCamera1"),root=field("root0"),p=swDictPerson();
 if(!content||!bg||!enter||!cam||!root||!p||fault||val(p,"get_id")!=1||val(p,"get_sex")!=4||val(p,"get_job")!=1||val(p,"get_age")<16||!boolean(invoke(p,"get_live",0,0))||fault)do {SW_T(@"I02",@"returned");return NO;}while(0);
 P ct=swTr(content),bt=swTr(bg),et=swTr(enter),cameraTr=swTr(cam),parent=invoke(et,"get_parent",0,0);
 XY contentSize=swVec2(ct,"get_sizeDelta"),enterPos=swVec2(et,"get_anchoredPosition"),bgSize=swVec2(bt,"get_sizeDelta"),bgPos=swVec2(bt,"get_anchoredPosition");
 if(fault||parent!=ct||!swAnchors(ct,(XY){0,1},(XY){1,1},(XY){0,1})||!swAnchors(bt,(XY){.5f,1},(XY){.5f,1},(XY){.5f,.5f})||!swAnchors(et,(XY){.5f,1},(XY){.5f,1},(XY){.5f,.5f})||val(ct,"get_childCount")!=9||val(bt,"get_childCount")!=5||!swXY(contentSize,(XY){0,787.0375f})||!swXY(enterPos,(XY){5.1006f,-729})||!swXY(bgSize,(XY){799.1f,330.845f})||!swXY(bgPos,(XY){188.4f,-517.7f})||fault)do {SW_T(@"I03",@"returned");return NO;}while(0);
 P camClass=typed(cam,camera),rt=camClass?invoke(camClass,"get_targetTexture",0,0):0;
 if(!rt||val(rt,"get_width")!=320||val(rt,"get_height")!=320||fault)do {SW_T(@"I04",@"returned");return NO;}while(0);
 P bodyNode=swChild(cameraTr,"body"),body=bodyNode?typed(bodyNode,unitySpriteRenderer):0,sprite=body?invoke(body,"get_sprite",0,0):0;
 if(!sprite||![asText(invoke(sprite,"get_name",0,0))hasPrefix:@"c4_"]||fault||!swVerifyDepth(cameraTr))do {SW_T(@"I05",@"returned");return NO;}while(0);
 P btn=component(enter,"Button"),ev=btn?invoke(btn,"get_onClick",0,0):0;
 if(!ev||!swClasses()||swCount(ev)!=1||![startTraceListeners(ev)isEqual:@"监听 serialized=0 runtime=1 rebuilt=0"]||fault)do {SW_T(@"I06",@"returned");return NO;}while(0);
 if(!swSelfTest()){startWearStatus=@"ZZ-START-WEAR-DELEGATE 私有原生委托自测未通过，未安装任何控件";do {SW_T(@"I07",@"returned");return NO;}while(0);}
 sw.active=YES;sw.run=campaign;sw.root=gchandle_new(root,0);sw.person=gchandle_new(p,0);sw.content=gchandle_new(content,0);sw.enter=gchandle_new(enter,0);sw.cam=gchandle_new(cam,0);
 sw.oldContent=contentSize;sw.oldEnter=enterPos;P originalCall=swAt(ev,0);if(!originalCall||fault)do {SW_T(@"I08",@"returned");return NO;}while(0);sw.observerEvent=gchandle_new(ev,0);sw.originalCall=gchandle_new(originalCall,0);
 int defaults[]={4,-1,0,100,100,-1,0,100,100};for(int j=0;j<9;j++)sw.choice[j]=defaults[j];
 if(!sw.root||!sw.person||!sw.content||!sw.enter||!sw.cam||!sw.observerEvent||!sw.originalCall)do {SW_T(@"I09",@"returned");return NO;}while(0);
 const char *oldNames[]={"cloth","acch_b","acch"};
 for(int j=0;j<3;j++){P node=swChild(cameraTr,oldNames[j]),renderer=node?typed(node,unitySpriteRenderer):0;if(!node||!renderer||fault)do {SW_T(@"I10",@"returned");return NO;}while(0);
 P tr=swTr(node),raw=unbox(invoke(tr,"get_localPosition",0,0),"Vector3");const float z[]={4,5.5f,.5f};if(!raw||!swNear(((float*)raw)[0],0)||!swNear(((float*)raw)[1],0)||!swNear(((float*)raw)[2],z[j])||val(renderer,"get_sortingLayerID")!=0||val(renderer,"get_sortingOrder")!=0||fault)do {SW_T(@"I11",@"returned");return NO;}while(0);
 int style=activeStyle(renderer,4,j!=0);if(style>=0)sw.choice[j?5:1]=style;
 sw.oldLayer[j]=gchandle_new(node,0);sw.oldActive[j]=boolean(invoke(node,"get_activeSelf",0,0));if(!sw.oldLayer[j]||!sw.oldActive[j]||fault)do {SW_T(@"I12",@"returned");return NO;}while(0);if(j<2){P mat=invoke(renderer,"get_sharedMaterial",0,0);if(!mat||fault)do {SW_T(@"I13",@"returned");return NO;}while(0);sw.oldMat[j]=gchandle_new(mat,0);}}
 for(int j=0;j<9;j++)sw.uniformInitial[j]=sw.choice[j];
 if(!swNewLayers(cameraTr))do {SW_T(@"I14",@"returned");return NO;}while(0);
 P group=call(unityObj,0,"Internal_CloneSingle",1,(P[]){bg});if(!group||group==bg||fault)do {SW_T(@"I15",@"returned");return NO;}while(0);
 sw.group=gchandle_new(group,0);if(!sw.group||!swLayerVisible(group,NO))do {SW_T(@"I16",@"returned");return NO;}while(0);
 invoke(group,"set_name",1,(P[]){string_new("ZZStartWear")});P gt=swTr(group);unsigned char no=0;invoke(gt,"SetParent",2,(P[]){ct,&no});
 if(val(gt,"get_childCount")!=5||fault)do {SW_T(@"I17",@"returned");return NO;}while(0);
 const char *styleNames[]={"face6","face8"};for(int j=0;j<2;j++){
 P row=swChild(gt,styleNames[j]),tr=swTr(row),label=swChild(tr,"Text");if(!row||!label||!swText(row,j?@"发饰":@"服饰")||!swText(label,@"原版"))do {SW_T(@"I18",@"returned");return NO;}while(0);
 P srcRow=swTr(swChild(bt,styleNames[j]));if(!srcRow||srcRow==tr||fault)do {SW_T(@"I19",@"returned");return NO;}while(0);sw.label[j]=gchandle_new(label,0);if(!sw.label[j]||!swBindButton(tr,srcRow,"lbt",j*2)||!swBindButton(tr,srcRow,"rbt",j*2+1))do {SW_T(@"I20",@"returned");return NO;}while(0);}
 const char *sliders[]={"face7","face9","face10"};NSArray *labels=@[@"衣服色相",@"衣服饱和度",@"衣服明度",@"头饰色相",@"头饰饱和度",@"头饰明度"];
 for(int j=0;j<3;j++){P row=swChild(gt,sliders[j]),srcRow=swChild(bt,sliders[j]);if(!row||!srcRow||row==srcRow||!swSlider(swTr(row),swTr(srcRow),j,labels[j]))do {SW_T(@"I21",@"returned");return NO;}while(0);}
 XY top=swVec2(swTr(swChild(gt,"face7")),"get_anchoredPosition"),mid=swVec2(swTr(swChild(gt,"face9")),"get_anchoredPosition"),last=swVec2(swTr(swChild(gt,"face10")),"get_anchoredPosition");float rowGap=top.y-mid.y;
 if(!swNear(rowGap,83.7f)||!swNear(mid.y-last.y,rowGap)||fault)do {SW_T(@"I22",@"returned");return NO;}while(0);
 const char *extraNames[]={"ZZStartWearHeadHue","ZZStartWearHeadSat","ZZStartWearHeadVal"};
 for(int q=0;q<3;q++){
 P template=swChild(bt,sliders[q]),extra=template?call(unityObj,0,"Internal_CloneSingle",1,(P[]){template}):0;
 if(!extra||extra==template||fault)do {SW_T(@"I23",@"returned");return NO;}while(0);if(!swLayerVisible(extra,NO)){fault=0;call(unityObj,0,"Destroy",1,(P[]){extra});do {SW_T(@"I24",@"returned");return NO;}while(0);}P extraTr=swTr(extra);invoke(extraTr,"SetParent",2,(P[]){gt,&no});if(fault){fault=0;call(unityObj,0,"Destroy",1,(P[]){extra});do {SW_T(@"I25",@"returned");return NO;}while(0);}invoke(extra,"set_name",1,(P[]){string_new(extraNames[q])});
 XY extraPos={last.x,last.y-rowGap*(q+1)};invoke(extraTr,"set_anchoredPosition",1,(P[]){&extraPos});if(!swSlider(extraTr,swTr(template),3+q,labels[3+q])||!swLayerVisible(extra,YES))do {SW_T(@"I26",@"returned");return NO;}while(0);
 }
 int earRowsAdded=0;P earNode=swChild(cameraTr,"ear"),earRenderer=earNode?typed(earNode,unitySpriteRenderer):0;
 if(earRenderer&&!fault&&earCatalog(4).count){
 swEarRenderer=gchandle_new(earRenderer,0);swEarNode=gchandle_new(earNode,0);if(!swEarRenderer||!swEarNode)do {SW_T(@"I27",@"returned");return NO;}while(0);
 swEarChoice=@"";P template=swChild(bt,"face6"),extra=template?call(unityObj,0,"Internal_CloneSingle",1,(P[]){template}):0;
 if(!extra||extra==template||fault)do {SW_T(@"I28",@"returned");return NO;}while(0);if(!swLayerVisible(extra,NO)){fault=0;call(unityObj,0,"Destroy",1,(P[]){extra});do {SW_T(@"I29",@"returned");return NO;}while(0);}
 P extraTr=swTr(extra);invoke(extraTr,"SetParent",2,(P[]){gt,&no});if(fault){fault=0;call(unityObj,0,"Destroy",1,(P[]){extra});do {SW_T(@"I30",@"returned");return NO;}while(0);}
 invoke(extra,"set_name",1,(P[]){string_new("ZZStartWearEar")});XY pos={last.x,last.y-rowGap*4};invoke(extraTr,"set_anchoredPosition",1,(P[]){&pos});
 P label=swChild(extraTr,"Text");if(!label||!swText(extra,@"耳朵")||!swText(label,@"原版")||fault)do {SW_T(@"I31",@"returned");return NO;}while(0);
 sw.label[2]=gchandle_new(label,0);if(!sw.label[2]||!swBindButton(extraTr,swTr(template),"lbt",4)||!swBindButton(extraTr,swTr(template),"rbt",5)||!swLayerVisible(extra,YES))do {SW_T(@"I32",@"returned");return NO;}while(0);
 earRowsAdded=1;
 }else fault=0;
 float added=bgSize.y+(3+earRowsAdded)*rowGap+10;XY groupSize={bgSize.x,bgSize.y+(3+earRowsAdded)*rowGap},groupPos={bgPos.x,bgPos.y-bgSize.y*.5f-10-groupSize.y*.5f};
 invoke(gt,"set_sizeDelta",1,(P[]){&groupSize});invoke(gt,"set_anchoredPosition",1,(P[]){&groupPos});
 if(fault||!swXY(swVec2(gt,"get_sizeDelta"),groupSize)||!swXY(swVec2(gt,"get_anchoredPosition"),groupPos))do {SW_T(@"I33",@"returned");return NO;}while(0);
 sw.newContent=(XY){contentSize.x,contentSize.y+added};sw.newEnter=(XY){enterPos.x,enterPos.y-added};sw.layoutTouched=YES;
 invoke(ct,"set_sizeDelta",1,(P[]){&sw.newContent});invoke(et,"set_anchoredPosition",1,(P[]){&sw.newEnter});
 if(fault||!swXY(swVec2(ct,"get_sizeDelta"),sw.newContent)||!swXY(swVec2(et,"get_anchoredPosition"),sw.newEnter)||invoke(btn,"get_onClick",0,0)!=ev||swCount(ev)!=1||swAt(ev,0)!=managed(sw.originalCall))do {SW_T(@"I34",@"returned");return NO;}while(0);
 sw.observerTarget=gchandle_new(gt,0);if(!sw.observerTarget)do {SW_T(@"I35",@"returned");return NO;}while(0);
 sw.observerAdded=YES;SW_T(@"enter.arm",@"begin");if(!swAdd(ev,gt,1)||swAt(ev,0)!=managed(sw.originalCall)){SW_T(@"enter.arm",@"failed");do {SW_T(@"I36",@"returned");return NO;}while(0);}SW_T(@"enter.arm",@"original+observer verified");
 if(!swUpdateLabels()||!swLayerVisible(group,YES)||!swPinInstall(ct,rt))do {SW_T(@"I37",@"returned");return NO;}while(0);
 startWearStatus=@"ZZ-START-WEAR-READY 原版衣饰操作入口已建立，未修改原版角色数据";SW_T(@"install",@"ready");return YES;
}
static void startWearRequest(void){
 fault=0;@try{if(!startWearLab()){note(@"当前正在恢复存档，暂时无法调整衣饰。",^{fold();});return;}if(sw.active){note(@"创角衣饰已加载，请重新点奏折调整。",^{fold();});return;}if(sw.disabled){note(startWearStatus?:@"衣饰调整已暂停，请重启。",^{fold();});return;}startWearStatus=nil;swFinalFailure=nil;
 if(!swInstall()){if(sw.active)swCleanup();if(!startWearStatus)startWearStatus=@"ZZ-START-WEAR-BLOCK 原版创角环境或操作绑定未通过，未改原版";note(startWearStatus,^{fold();});return;}
 swControlPage();
 }@catch(id e){if(sw.active)swCleanup();startWearStatus=@"ZZ-START-WEAR-BLOCK 原版创角操作异常，已停止";note(startWearStatus,^{fold();});}fault=0;
}

static unsigned pendingRoot,pendingPerson;static U pendingRun;static NSArray *pendingOutfit,*pendingDraft;static S pendingEar,pendingBranch,pendingPrivateRoot,pendingKey;static int pendingTicks,pendingBirthM,pendingBirthD;static double pendingUntil;static S pendingGate;
static void discardOutfit(void){
 if(pendingOutfit)SW_T(@"pending.discard",pendingGate?:@"before first gate");
 if(pendingRoot)gchandle_free(pendingRoot);if(pendingPerson)gchandle_free(pendingPerson);
 pendingPerson=pendingRoot=0;pendingOutfit=pendingDraft=nil;pendingEar=pendingBranch=pendingPrivateRoot=pendingKey=nil;pendingTicks=pendingBirthM=pendingBirthD=0;pendingUntil=0;pendingGate=nil;
}
static void finishOutfit(BOOL setup){
 if(!pendingOutfit)do {SW_T(@"Q01",@"returned");return;}while(0);
 double now=[NSDate.date timeIntervalSinceReferenceDate];
 if(swTraceFail(setup,@"scope.setup reappeared")||swTraceFail(!prodTrialStartAllowed(),@"scope.save transaction blocked")||swTraceFail(slotLabLocked(),@"scope.slot locked")||swTraceFail(slotLabArm,@"scope.slot armed")||swTraceFail(slotLabLoading,@"scope.slot loading")||swTraceFail(revLabFailed(),@"scope.revival failed")||swTraceFail(campaign!=pendingRun,@"scope.campaign changed")||swTraceFail(!storySameBranch(pendingBranch,privateGeneration),@"scope.private generation changed")||swTraceFail(![pendingPrivateRoot isEqual:privateRoot()],@"scope.private root changed")||swTraceFail(!pendingRoot,@"scope.root handle absent")||swTraceFail(!pendingPerson,@"scope.person handle absent")||swTraceFail(now>pendingUntil,@"scope.timeout")||swTraceFail(now<pendingUntil-20,@"scope.clock reversed")||swTraceFail(++pendingTicks>600,@"scope.tick cap")){S gate0=pendingGate;SW_T(@"pending.stop",gate0?:@"P00");discardOutfit();startWearStatus=fmt(@"ZZ-START-44 创角保存取消/超时，最后检查：%@",gate0?:@"P00");do {SW_T(@"Q02",@"returned");return;}while(0);}
 pendingGate=@"P01 原生游戏/根/人物身份";startWearStatus=pendingGate;SW_T(pendingGate,@"entered");fault=0;if(!inGame()||field("root0")!=managed(pendingRoot)||swDictPerson()!=managed(pendingPerson)||king()!=1||fault)do {SW_T(@"Q03",@"returned");return;}while(0);
 pendingGate=@"P02 人物身份与状态";startWearStatus=pendingGate;SW_T(pendingGate,@"entered");P p=person(1);if(!p||p!=managed(pendingPerson)||val(p,"get_id")!=1||val(p,"get_job")!=1||val(p,"get_sex")!=4||!lockAlive(p)||fault)do {SW_T(@"Q04",@"returned");return;}while(0);
 pendingGate=@"P03 原生姓名标志";startWearStatus=pendingGate;SW_T(pendingGate,@"entered");if(!boolean(invoke(p,"get_namels",0,0))||!boolean(invoke(p,"get_namefs",0,0))||val(p,"get_namef")!=0||fault)do {SW_T(@"Q05",@"returned");return;}while(0);
 pendingGate=@"P04 原生姓名字典";startWearStatus=pendingGate;SW_T(pendingGate,@"entered");S key=speechKey(1);
 // Native disstartgame and dns.rename use dns.helps (+0x120), NOT sf (+0x118).
 // It is mydicstring, not Dictionary<String,String>. Its original getter
 // owns missing-key semantics; startTraceNameFields validates the wrapper type.
 NSArray *names=startTraceNameFields();S l=names.count==2?names[0]:nil,f=names.count==2?names[1]:nil;
 SW_T(@"pending.helps",fmt(@"key=%d typed_names=%d nonempty=%d fault=%d",key!=nil,names.count==2,l.length>0&&f.length>0,fault));if(fault||!key||!l.length||!f.length)do {SW_T(@"Q06",@"returned");return;}while(0);
 pendingGate=@"P05 生日/实际姓名对应";startWearStatus=pendingGate;SW_T(pendingGate,@"entered");if(val(p,"get_birthm")!=pendingBirthM||val(p,"get_birthd")!=pendingBirthD||!key||!l.length||!f.length||![rawName(1)isEqual:fmt(@"%@%@",l,f)]||fault)do {SW_T(@"Q07",@"returned");return;}while(0);
 SW_T(@"pending.name_birth",@"native name and birth matched");if(pendingKey&&![pendingKey isEqual:key]){discardOutfit();startWearStatus=@"ZZ-START-45 本次创角身份已变化";do {SW_T(@"Q08",@"returned");return;}while(0);}
 pendingGate=@"P06 11槽草稿一致性";startWearStatus=pendingGate;SW_T(pendingGate,@"entered");if(!pendingDraft||![pendingDraft isEqual:startTraceDraftValues()]||fault){fault=0;do {SW_T(@"Q09",@"returned");return;}while(0);}
 pendingGate=@"P07 46槽原生保存内存一致性";startWearStatus=pendingGate;SW_T(pendingGate,@"entered");if(!swFullSave()||fault){startWearStatus=pendingGate=fmt(@"P07 %@",swFinalFailure?:@"46槽未就绪");SW_T(@"pending.face46",pendingGate);fault=0;do {SW_T(@"Q10",@"returned");return;}while(0);}SW_T(@"pending.face46",@"full 46 readback matches");
 pendingGate=@"P08 11槽与46槽实际对应";startWearStatus=pendingGate;SW_T(pendingGate,@"entered");if(!swDraftMatches()||fault){SW_T(@"pending.draft_map",@"mismatch");fault=0;do {SW_T(@"Q11",@"returned");return;}while(0);}SW_T(@"pending.draft_map",@"11 to 46 matched");
 pendingKey=key;swTraceKey(key);
 // A prior/other edit under this exact key is not success. Never overwrite it.
 pendingGate=@"P09 衣饰/耳朵记录检查";startWearStatus=pendingGate;SW_T(pendingGate,@"entered");BOOL chosen=wearSelected(pendingOutfit);NSArray *want=@[key,pendingOutfit,@1];S path=wearPath(key);NSArray *existing=chosen?[NSArray arrayWithContentsOfFile:path]:nil;
 BOOL present=chosen&&[NSFileManager.defaultManager fileExistsAtPath:path];S oldEar=pendingEar.length?earSaved(key,4):@"";
 SW_T(@"pending.store_pre",fmt(@"wear_requested=%d wear_exists=%d wear_matches=%d ear_requested=%d ear_existing=%d fault=%d",chosen,present,present?[existing isEqual:want]:-1,pendingEar.length>0,oldEar.length>0,fault));if(fault)do {SW_T(@"Q12",@"returned");return;}while(0);
 if(pendingEar.length&&(!earNameValid(4,pendingEar)||![earCatalog(4)containsObject:pendingEar]||fault))do {SW_T(@"Q13",@"returned");return;}while(0);
 if((present&&![existing isEqual:want])||(oldEar.length&&![oldEar isEqual:pendingEar])){discardOutfit();startWearStatus=@"ZZ-START-46 发现另一个衣饰或耳朵选择，未覆盖";do {SW_T(@"Q14",@"returned");return;}while(0);}
 pendingGate=@"P10 衣服与首饰精确写回";startWearStatus=pendingGate;SW_T(pendingGate,@"entered");BOOL clothing=!chosen||(present&&[existing isEqual:want])||(persistWear(key,pendingOutfit)&&[want isEqual:[NSArray arrayWithContentsOfFile:path]]);
 SW_T(@"pending.wear_write",fmt(@"ok=%d fault=%d",clothing,fault));if(clothing&&chosen&&!fault){if(!wears)wears=[NSMutableDictionary new];wears[key]=pendingOutfit;styleDirty=YES;}
 if(clothing){pendingGate=@"P11 耳朵精确写回";startWearStatus=pendingGate;SW_T(pendingGate,@"entered");}
 BOOL earOK=clothing&&!fault&&(!pendingEar.length||[oldEar isEqual:pendingEar]||(persistEar(key,4,pendingEar)&&[earSaved(key,4)isEqual:pendingEar]));
 SW_T(@"pending.ear_write",fmt(@"ok=%d fault=%d",earOK,fault));if(earOK&&!fault&&(!chosen||[want isEqual:[NSArray arrayWithContentsOfFile:path]])&&(!pendingEar.length||[earSaved(key,4)isEqual:pendingEar])&&!fault){SW_T(@"pending.commit",@"exact requested records read back");discardOutfit();startWearStatus=@"创角衣饰与耳朵已保存";}
}

static void startWearTick(BOOL setup){
 finishOutfit(setup);fault=0;if(!sw.active)return;
 @try{
 if(!startWearLab()){swCleanup();return;}if(!setup){
 if(sw.confirmed)for(int j=0;j<6;j++){P slider=managed(sw.slider[j]);if(existsUnity(slider)){float x=real(invoke(slider,"get_value",0,0));if(!fault)sw.choice[j>=3?j+3:j+2]=(int)(x+.5f);}fault=0;}
 BOOL seen=sw.observerSeen,confirmed=sw.confirmed||(seen&&swFinalKey()!=nil);SW_T(@"exit.gate",fmt(@"seen=%d confirmed=%d fault=%d",seen,confirmed,fault));fault=0;
 NSArray *values=swValues();BOOL touched=NO;for(int j=0;j<9;j++)touched|=sw.uniformInitial[j]!=sw.choice[j];BOOL clothingSelected=wearSelected(values)&&touched;BOOL selected=clothingSelected||swEarChoice.length;
 P finalRoot=managed(sw.root),finalPerson=managed(sw.person);U run=sw.run;SW_T(@"exit.selection",fmt(@"touched=%d clothing=%d ear=%d root=%d person=%d campaign=%d",touched,clothingSelected,swEarChoice.length>0,finalRoot!=0,finalPerson!=0,campaign==run));swTraceDesired(values,swEarChoice,clothingSelected,selected);
 // Complete exact original listener/visual/layout restoration before any persistent write.
 if(confirmed&&seen&&selected&&finalRoot&&finalPerson&&campaign==run){
 discardOutfit();pendingRun=run;pendingOutfit=clothingSelected?values:wearDefault(4);pendingEar=swEarChoice;pendingRoot=gchandle_new(finalRoot,0);pendingPerson=gchandle_new(finalPerson,0);
 pendingBranch=privateGeneration;pendingPrivateRoot=privateRoot();pendingUntil=[NSDate.date timeIntervalSinceReferenceDate]+20;pendingBirthM=val(finalPerson,"get_birthm");pendingBirthD=val(finalPerson,"get_birthd");pendingDraft=[startTraceDraftValues() copy];
 fault=0;pendingKey=swFinalKey();SW_T(@"pending.create",fmt(@"root=%d person=%d birth_range=%d draft11=%d key=%d fault=%d",pendingRoot!=0,pendingPerson!=0,pendingBirthM>=1&&pendingBirthM<=12&&pendingBirthD>=1&&pendingBirthD<=31,pendingDraft.count==11,pendingKey!=nil,fault));fault=0;
 if(!pendingRoot||!pendingPerson||pendingBirthM<1||pendingBirthM>12||pendingBirthD<1||pendingBirthD>31||pendingDraft.count!=11){discardOutfit();startWearStatus=@"ZZ-START-45 P00C 创角待提交状态未核实（根/人物/生日/草稿）";}
 }
 swCleanup();
 SW_T(@"cleanup.result",fmt(@"disabled=%d pending=%d",sw.disabled,pendingOutfit!=nil));if(sw.disabled){discardOutfit();return;}
 if(pendingOutfit){finishOutfit(NO);return;}
 if(!sw.disabled&&![startWearStatus hasPrefix:@"ZZ-START-45 P00C"])startWearStatus=confirmed&&!selected?@"P00B 未指定衣饰":fmt(@"ZZ-START-44 P00A 未确认本次创建，衣饰已弃用；回调=%d 确定=%d 选择=%d %@",seen,confirmed,selected,swFinalFailure?:@"");
 return;}
 if(swTraceFail(!swOwner(YES),@"active.owner_failed")||swTraceFail(!swOriginalEventStill(),@"active.listener_failed")||swTraceFail(!swPinLeft(),@"active.pin_failed")||swTraceFail(fault!=0,@"active.fault")){SW_T(@"active.owner",@"identity/listener/pin failed");startWearStatus=@"ZZ-START-WEAR-OWNER 创角身份/原监听已变化，操作已撤回";swCleanup();return;}
 SW_T(@"active.owner",@"identity/listener/pin valid");if(swEarChoice.length&&!swEarRender()){SW_T(@"active.ear",@"preview fallback to native");swEarChoice=@"";fault=0;swEarRestore();swUpdateLabels();fault=0;startWearStatus=@"ZZ-START-EAR-PREVIEW 耳朵已返回原版";}
 BOOL changed=NO;unsigned cm=wearMask(4,0,sw.choice[1]),hm=wearMask(4,1,sw.choice[5]);
 for(int j=0;j<6;j++){if(!(j<3?cm:hm))continue;int slot=j>=3?j+3:j+2;float f=real(invoke(managed(sw.slider[j]),"get_value",0,0));int v=(int)(f+.5f);if(fault){swCleanup();return;}if(v!=sw.choice[slot]){sw.choice[slot]=v;changed=YES;}}
 if(changed&&!swRender()){startWearStatus=@"ZZ-START-WEAR-PREVIEW 服饰调色未通过核验，操作撤回";swCleanup();}
 }@catch(id e){startWearStatus=@"ZZ-START-WEAR-BLOCK 原版创角操作异常，已撤回";swCleanup();}fault=0;
}

#undef SW_T
#undef swTraceFail
#undef swTraceDesired
#undef swTraceKey
