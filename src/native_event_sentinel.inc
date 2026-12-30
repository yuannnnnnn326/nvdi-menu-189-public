/* Unregistered, manually armed event-dispatch diagnostic.
 * No original action invocation, replacement, hook, timer, save, native state
 * write or C trampoline. A fresh native UnityAction hides only an invisible
 * owned sentinel. An observed dispatch is NOT a player-click or game success. */
enum {NBE_CHAT=1,NBE_PARTY_REFRESH=2,NBE_FLIRT=3};
enum {NBE_REJECT=0,NBE_NOT_OBSERVED=1,NBE_EVENT_DISPATCH=2,NBE_AMBIGUOUS=3};
typedef struct {P root,actor,button,event,original;U run;int kind,pid,year,month,king0,pos,party;} NBEContext;
static NBEContext nbeOwner;
static unsigned nbeButtonH,nbeEventH,nbeOriginalH,nbeSentinelH,nbeTargetH;
static P nbeMethodInfo;
static BOOL nbeArmed;
static S nbeStatus;
static P nbeClass(const char *name){
 U n=0;P*a=domain_get_assemblies(domain_get(),&n);if(!a||n>1024||fault)return 0;
 for(U i=0;i<n;i++){P im=assembly_get_image(a[i]);const char*nm=im?image_get_name(im):0;if(nm&&!strcmp(nm,"Assembly-CSharp.dll"))return class_from_name(im,"",name);}
 return 0;
}
static P nbeMethod(P cls,const char *name,U rva,const unsigned char*bytes,int len){
 unsigned char*b=nraBase();P m=cls?class_get_method_from_name(cls,name,0):0;
 if(!b||!m||*(P*)m!=b+rva||fault)return 0;
 for(int i=0;i<len;i++)if(b[rva+i]!=bytes[i])return 0;return m;
}
static int nbeCalls(P e,P*out,int max){
 P base=startTraceCore("UnityEngine.Events","UnityEventBase"),list=startTraceCore("UnityEngine.Events","InvokableCallList"),group=startTraceCore("UnityEngine.Events","PersistentCallGroup");
 if(!e||!base||!list||!group||fault)return -1;
 P calls=startTraceField(base,e,"m_Calls"),pg=startTraceField(base,e,"m_PersistentCalls");
 P serial=startTraceField(group,pg,"m_Calls"),rebuilt=startTraceField(list,calls,"m_PersistentCalls"),runtime=startTraceField(list,calls,"m_RuntimeCalls");
 if(!serial||!rebuilt||!runtime||fault)return -1;
 int ns=val(serial,"get_Count"),nb=val(rebuilt,"get_Count"),nr=val(runtime,"get_Count");
 if(fault||ns!=0||nb!=0||nr<0||nr>max)return -1;
 for(int i=0;i<nr;i++){out[i]=invoke(runtime,"get_Item",1,(P[]){&i});if(!out[i]||fault)return -1;}return nr;
}
static P nbeDelegate(P call0){
 if(!call0||strcmp(class_get_name(object_get_class(call0)),"InvokableCall")||fault)return 0;
 P dg=swActualDelegate(call0),mc=candidateSystemClass("MulticastDelegate");
 if(!dg||!mc||strcmp(class_get_name(object_get_class(dg)),"UnityAction")||fault)return 0;
 P f=class_get_field_from_name(mc,"delegates"),multi=0;if(!f)return 0;field_get_value(dg,f,&multi);
 return !multi&&!fault?dg:0;
}
static BOOL nbeNPCAction(int kind){return kind==NBE_CHAT||kind==NBE_FLIRT;}
static const char*nbeNPCPath(int kind){return kind==NBE_CHAT?"Canvas/infotoface/bts/mask/content/bt0":kind==NBE_FLIRT?"Canvas/infotoface/bts/mask/content/bt1":0;}
static BOOL nbeOriginal(P call0,NBEContext a){
 static const unsigned char closure[]={NV189_VERIFY_023};
 static const unsigned char chat[]={NV189_VERIFY_024};
 static const unsigned char party[]={NV189_VERIFY_025};
 /* Original closure RID1931, no parameters, void, full 60-byte body: playsebt then tail branch root.act1 RID1510. */
 static const unsigned char flirtClosure[]={NV189_VERIFY_026};
 static const unsigned char flirt[]={NV189_VERIFY_027};
 P d=nbeDelegate(call0),target=d?swDelegateGet(d,"m_target"):0;
 if(!target||target!=invoke(d,"get_Target",0,0)||fault)return NO;
 P cls=object_get_class(target),m=0;U rva=0;
 if(a.kind==NBE_CHAT){
  if(strcmp(class_get_name(cls),"<>c__DisplayClass437_0")||!candidateClosure(target,a.root,"<>c__DisplayClass437_0")||
    !nbeMethod(game,"act0",0x1072078,chat,16))return NO;
  rva=0xd4aeb0;m=nbeMethod(cls,"<refreshtofacebt>b__1",rva,closure,16);
 }else if(a.kind==NBE_FLIRT){
  if(strcmp(class_get_name(cls),"<>c__DisplayClass437_0")||!candidateClosure(target,a.root,"<>c__DisplayClass437_0")||
    !nbeMethod(game,"act1",0x1074854,flirt,16))return NO;
  rva=0xd4aeec;m=nbeMethod(cls,"<refreshtofacebt>b__2",rva,flirtClosure,sizeof(flirtClosure));
 }else if(a.kind==NBE_PARTY_REFRESH){
  if(target!=a.root||cls!=game||!nbeMethod(game,"refreshpartyface",0xffac84,party,16))return NO;
  rva=0x10902e0;m=nbeMethod(cls,"<showparty0>b__181_1",rva,closure,16);
 }else return NO;
 unsigned char*b=nraBase();P mp=swDelegateGet(d,"method_ptr");
 return m&&b&&swDelegateGet(d,"method")==m&&mp==(P)(b+rva)&&swDelegateGet(d,"invoke_impl")==mp&&!fault;
}
static P nbeResolve(NBEContext a){
 P r=0;if(panel||!ready||!thread_current()||!nraBaseIdentity()||stateNow(&r)!=3||r!=a.root||campaign!=a.run||
  king()!=a.king0||val(r,"get_year")!=a.year||val(r,"get_month")!=a.month||rootInt(r,"nowpos")!=a.pos||
  partyActive(r)!=a.party||fault)return 0;
 const char*no[]={"Canvas1/config","Canvas1/info","Canvas1/yesorno","Canvas1/yesornowithrect","Canvas1/yesornowithbt",
 "Canvas1/enter","Canvas1/enterwithbt","Canvas1/enterwithrect","Canvas1/punish","Canvas1/startgame","Canvas1/chooseking","Canvas1/blackevent","Canvas/eventwithbt","Canvas1/movelist","Canvas/applydetail",0};
 for(int i=0;no[i];i++)if(find(no[i])||fault)return 0;
 if(nbeNPCAction(a.kind)){
  if(!a.actor||a.pid<=0||a.pid==a.king0||rootInt(r,"tofaceid")!=a.pid||person(a.pid)!=a.actor||
   boolean(invoke(a.actor,"get_leave",0,0))||fault)return 0;
  if(a.kind==NBE_FLIRT&&(!nraMethod(object_get_class(a.actor),"person","get_id",0)||val(a.actor,"get_id")!=a.pid||!boolean(call(dns,0,"checklive",1,(P[]){&a.pid}))||fault))return 0;
  P obj=find(nbeNPCPath(a.kind));
  P expected=childObj(v4nTr(r),a.kind==NBE_CHAT?"infotoface/bts/mask/content/bt0":"infotoface/bts/mask/content/bt1");
  return obj&&obj==expected&&!fault?usable(obj):0;
 }
 if(a.kind==NBE_PARTY_REFRESH&&a.party&&!find("Canvas/infotoface")&&!fault){
  P obj=find("Canvas/move/bts/bt1"),expected=childObj(v4nTr(r),"move/bts/bt1");
  return obj&&obj==expected&&!fault?usable(obj):0;
 }
 return 0;
}
static BOOL nbeOwn(P call0){
 P d=nbeDelegate(call0),t=managed(nbeTargetH);unsigned char*b=nraBase();P mp=d?swDelegateGet(d,"method_ptr"):0;
 return d&&t&&b&&swDelegateGet(d,"m_target")==t&&swDelegateGet(d,"method")==nbeMethodInfo&&
  mp==(P)(b+0xed5764)&&swDelegateGet(d,"invoke_impl")==mp&&!fault;
}
static BOOL nbeMakeSentinel(void){
 static const unsigned char ret[]={0xc0,0x03,0x5f,0xd6};
 static const unsigned char dis[]={NV189_VERIFY_028};
 P cls=nbeClass("dishelp");
 if(!cls||!nbeMethod(cls,"Start",0xed5760,ret,4)||!nbeMethod(cls,"Update",0xed578c,ret,4))return NO;
 nbeMethodInfo=nbeMethod(cls,"dis",0xed5764,dis,16);if(!nbeMethodInfo)return NO;
 // Fresh invisible GameObject, only Transform and exact dishelp component.
 P o=object_new(go);if(!o||fault)return NO;
 call(go,o,".ctor",1,(P[]){string_new("ZZEventDispatchSentinel")});
 if(fault){fault=0;if(existsUnity(o)&&!fault)call(unityObj,0,"Destroy",1,(P[]){o});return NO;}
 nbeSentinelH=gchandle_new(o,0);if(!nbeSentinelH){call(unityObj,0,"Destroy",1,(P[]){o});return NO;}
 P type=type_get_object(class_get_type(cls)),target=type?invoke(o,"AddComponent",1,(P[]){type}):0;
 if(!target||object_get_class(target)!=cls||invoke(target,"get_gameObject",0,0)!=o||typed(o,cls)!=target||
  !boolean(invoke(o,"get_activeSelf",0,0))||!bdMailActive(o)||fault)return NO;
 nbeTargetH=gchandle_new(target,0);return nbeTargetH!=0;
}
static P nbeNewAction(void){
 P t=managed(nbeTargetH),d=object_new(swActionClass),m=nbeMethodInfo;unsigned char*b=nraBase();
 if(!t||!d||!m||!b||fault)return 0;call(swActionClass,d,".ctor",2,(P[]){t,&m});P mp=swDelegateGet(d,"method_ptr");
 return !fault&&swDelegateGet(d,"method")==m&&swDelegateGet(d,"m_target")==t&&swDelegateGet(d,"method_code")==t&&
  mp==(P)(b+0xed5764)&&swDelegateGet(d,"invoke_impl")==mp&&!fault?d:0;
}
static void nbeRelease(void){
 unsigned hs[]={nbeButtonH,nbeEventH,nbeOriginalH,nbeSentinelH,nbeTargetH};
 for(int i=0;i<5;i++)if(hs[i])gchandle_free(hs[i]);
 nbeButtonH=nbeEventH=nbeOriginalH=nbeSentinelH=nbeTargetH=0;nbeMethodInfo=0;nbeArmed=NO;nbeOwner=(NBEContext){0};
}
/* Cleanup only our exact listener from same still-current event.
 * A stale/dead/replaced event is not mutated; destroyed Unity target becomes
 * inert in BaseInvokableCall.AllowInvoke. Report ambiguity, not clean detach. */
static BOOL nbeDetachMode(BOOL retired){
 int saved=fault;fault=0;BOOL clean=YES,destroyed=YES;
 @try{
  P bt=managed(nbeButtonH),ev=managed(nbeEventH),target=managed(nbeTargetH);
  if(bt&&ev&&target&&nbeMethodInfo){
   BOOL current=existsUnity(bt);if(!fault&&current)current=invoke(bt,"get_onClick",0,0)==ev&&!fault;
   if(current&&!fault){
    P before[16]={0},after[16]={0};int count=nbeCalls(ev,before,16),owned=-1;
    if(count<0)clean=NO;
    else{
     for(int i=0;i<count;i++){if(nbeOwn(before[i])){if(owned>=0){clean=NO;break;}owned=i;}if(fault){clean=NO;break;}}
     if(clean&&owned>=0){
      P(*get)(P,P)=dlsym(handle,"il2cpp_method_get_object");P reflect=get?get(nbeMethodInfo,object_get_class(target)):0;
      if(!reflect||fault)clean=NO;
      else{
       call(swEventBase,ev,"RemoveListener",2,(P[]){target,reflect});
       int nr=fault?-1:nbeCalls(ev,after,16);clean=nr==count-1;
       if(clean)for(int i=0,j=0;i<count;i++)if(i!=owned&&before[i]!=after[j++])clean=NO;
       if(fault)clean=NO;
      }
     }
    }
   }else clean=retired&&!fault&&!existsUnity(bt)&&!fault;
  }else if(retired)clean=NO;
  fault=0;P sentinel=managed(nbeSentinelH);if(sentinel){
   BOOL exists=existsUnity(sentinel);if(fault)destroyed=NO;
   else if(exists){if(!v4nActive(sentinel,NO))destroyed=NO;fault=0;call(unityObj,0,"Destroy",1,(P[]){sentinel});if(fault)destroyed=NO;}
  }
  if(destroyed)nbeRelease();return clean&&destroyed;
 }@finally{fault=saved;}
}
static __attribute__((used)) BOOL nbeDetach(void){return nbeDetachMode(NO);}
static __attribute__((used)) BOOL nbeArm(int kind,int confirmedPID){
 if(nbeArmed||nbeSentinelH||nbeEventH)return NO;
 int saved=fault;fault=0;BOOL ok=NO;nbeStatus=@"BE01 FAIL scope/native button";
 @try{
  P r=0;if((!nbeNPCAction(kind)&&kind!=NBE_PARTY_REFRESH)||stateNow(&r)!=3||!r||!swClasses()||fault)return NO;
  int pid=nbeNPCAction(kind)?confirmedPID:0;
  NBEContext a={r,pid>0?person(pid):0,0,0,0,campaign,kind,pid,val(r,"get_year"),val(r,"get_month"),king(),rootInt(r,"nowpos"),partyActive(r)};
  a.button=nbeResolve(a);a.event=a.button?invoke(a.button,"get_onClick",0,0):0;P calls[2]={0};
  nbeStatus=@"BE02 FAIL exact one native delegate/persistent list";
  if(!a.event||nbeCalls(a.event,calls,2)!=1||!nbeOriginal(calls[0],a)||fault)return NO;a.original=calls[0];
  nbeOwner=a;nbeButtonH=gchandle_new(a.button,0);nbeEventH=gchandle_new(a.event,0);nbeOriginalH=gchandle_new(a.original,0);
  nbeStatus=@"BE03 FAIL invisible owned sentinel";
  if(!nbeButtonH||!nbeEventH||!nbeOriginalH||!nbeMakeSentinel()||fault)return NO;
  P action=nbeNewAction();
  nbeStatus=@"BE04 FAIL exact event changed before attach";
  if(!action||nbeResolve(a)!=a.button||invoke(a.button,"get_onClick",0,0)!=a.event||nbeCalls(a.event,calls,2)!=1||
   calls[0]!=a.original||!nbeOriginal(calls[0],a)||fault)return NO;
  // Append only. No Invoke, RemoveAllListeners, set_onClick, or original delegate field writes.
  nbeStatus=@"BE05 FAIL append/readback";invoke(a.event,"AddListener",1,(P[]){action});
  if(fault||nbeCalls(a.event,calls,2)!=2||calls[0]!=a.original||!nbeOriginal(calls[0],a)||!nbeOwn(calls[1])||
   nbeResolve(a)!=a.button||invoke(a.button,"get_onClick",0,0)!=a.event||fault)return NO;
  nbeArmed=YES;ok=YES;nbeStatus=@"BE00 ARMED native event only; manual player action, no success claim";return YES;
 }@finally{if(!ok){BOOL clean=nbeDetach();if(!clean)nbeStatus=@"BE06 FAIL cleanup or stale event; no success";}fault=saved;}
}
static __attribute__((used)) int nbeReadDetach(void){
 if(!nbeArmed)return NBE_REJECT;int saved=fault;fault=0;int receipt=NBE_AMBIGUOUS;
 int active=-1,scope=-1,event0=-1,original=-1,observer=-1,clean0=0;
 @try{
  NBEContext a=nbeOwner;P o=managed(nbeSentinelH),calls[2]={0};
  if(o&&existsUnity(o)&&!fault){BOOL v=boolean(invoke(o,"get_activeSelf",0,0));if(!fault)active=v?1:0;}
  fault=0;P buttonNow=nbeResolve(a);
  if(!fault)scope=buttonNow==a.button?1:0;
  if(scope==1){
   P e=invoke(a.button,"get_onClick",0,0);if(!fault)event0=e==a.event?1:0;
   if(event0==1&&nbeCalls(a.event,calls,2)==2){
    BOOL v=calls[0]==a.original&&nbeOriginal(calls[0],a);if(!fault)original=v?1:0;
    if(!fault){v=nbeOwn(calls[1]);if(!fault)observer=v?1:0;}
   }
  }
  if(active>=0&&scope==1&&event0==1&&original==1&&observer==1&&!fault)receipt=active?NBE_NOT_OBSERVED:NBE_EVENT_DISPATCH;
 }@finally{BOOL clean=nbeDetach();clean0=clean?1:0;if(!clean)receipt=NBE_AMBIGUOUS;fault=saved;}
 S status=receipt==NBE_EVENT_DISPATCH?@"BE10 EVENT_DISPATCH (not physical click or gameplay success)":receipt==NBE_NOT_OBSERVED?@"BE11 NOT_OBSERVED":@"BE12 AMBIGUOUS, no trigger";
 nbeStatus=fmt(@"%@; sentinel_active=%d scope=%d event=%d native_delegate=%d observer=%d cleanup=%d",status,active,scope,event0,original,observer,clean0);
 return receipt;
}
