/* Native menu controls and dialog lifecycle. */
static BOOL swClasses(void),swSelfTest(void),swEventFresh(P,BOOL),swAdd(P,P,int),swText(P,S);
static int swCount(P);static P swAt(P,int),swActualDelegate(P),swDelegateGet(P,const char*);
static void swEvent(P,P);
/* Session state declarations live in native_menu_session_state.inc. */
static void v4nSetOwner(StoryIdentity a,S branch,NativeMenuScope scope){v4nOwner=a;v4nBranch=branch;v4nScope=scope;}

static P v4nResource(const char *name){P c=startTraceCore("UnityEngine","Resources"),t=type_get_object(class_get_type(go));P r=c&&t?call(c,0,"Load",2,(P[]){string_new(name),t}):0;return r&&object_get_class(r)==go&&!fault?r:0;}
static void v4nClose(void){
 v4nSerial++;v4nToken=nil;
 for(U i=0;i<v4nFaces.count;i++){NSArray *q=v4nFaces[i];unsigned a=[q[0]unsignedLongValue],b=[q[1]unsignedLongValue];P fc=managed(a),img=managed(b);fault=0;if(existsUnity(fc)&&existsUnity(img)&&!fault)invoke(fc,"cancelface",1,(P[]){img});fault=0;gchandle_free(a);gchandle_free(b);}
 v4nFaces=nil;v4nFree(v4nDialogButtons);v4nDialogButtons=nil;v4nDestroy(v4nDetail,NO);v4nDetail=0;
}
static BOOL v4nSame(void){return v4nOwner.root&&v4nScope&&v4nScope(v4nOwner,v4nBranch);}
// Only fresh cloned Button events target this dispatch. Original listeners never enter it.
static BOOL v4NativeDispatch(P target){
 NSArray *ls=v4nDialogButtons?:@[];for(U i=0;i<ls.count;i++){NSArray *q=ls[i];unsigned h=[q[0]unsignedLongValue];if(!h||target!=managed(h))continue;
  int old=fault;fault=0;BOOL valid=v4nSame()&&!panel&&!fault;P obj=valid?invoke(target,"get_gameObject",0,0):0;P b=obj?component(obj,"Button"):0;P ev=b?invoke(b,"get_onClick",0,0):0;P d=ev&&swCount(ev)==1?swActualDelegate(swAt(ev,0)):0;
  valid=valid&&d&&swDelegateGet(d,"m_target")==target&&swDelegateGet(d,"invoke_impl")== (P)swEvent&&!fault;fault=old;if(!valid)return YES;
  U serial=v4nSerial;Action a=q[1];dispatch_async(&_dispatch_main_q,^{if(trialUIBlocked())return;int keep=fault;fault=0;@try{if(serial==v4nSerial&&v4nSame()&&!panel&&!fault)a();}@catch(id ex){v4uiReason=@"N09 原生按钮回调异常";v4nClose();}@finally{fault=keep;}});return YES;
 }return NO;
}
static BOOL v4nEnsure(void){if(v4nReady)return YES;if(!swClasses()||!swSelfTest()||fault){v4uiReason=fmt(@"N01 原生按钮监听自检失败 %@ fault=%d",swSelfReason?:@"类未核实",fault);return NO;}v4nReady=YES;return YES;}
