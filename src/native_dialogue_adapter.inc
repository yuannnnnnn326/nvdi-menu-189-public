/* UI-only presentation adapter; no hooks, registration, persistence or auto
 * actions. Explicit caller-confirmed actor ID and current native face page.
 * No automatic retry after native call, even on unverifiable receipt. */
typedef enum {NDP_REJECT=0,NDP_ALREADY_VISIBLE=1,NDP_RENDERED=2,NDP_INVOKED_UNVERIFIED=3} NDPResult;
typedef struct {P root,face,container;NRAContext actor;} NDPContext;
static BOOL ndpMethod(const char*m,int n,U rva,const unsigned char*expected){
 unsigned char*b=nraBase();if(!b||fault)return NO;
 P method=class_get_method_from_name(game,m,n);
 if(!method||*(P*)method!=b+rva||fault)return NO;
 for(int i=0;i<16;i++)if(b[rva+i]!=expected[i])return NO;
 return YES;
}
static BOOL ndpEvidence(void){
 static const unsigned char a[]={NV189_VERIFY_020};
 static const unsigned char b[]={NV189_VERIFY_021};
 static const unsigned char c[]={NV189_VERIFY_022};
 return ndpMethod("showtofacetalk",1,0x1071f30,a)&&ndpMethod("showtextwithbt",3,0xfe8910,b)&&ndpMethod("clearobj",1,0xfc9c50,c);
}
static BOOL ndpLiteral(S text){
 if(!plain(text)||!text.UTF8String||[text containsString:@"n"])return NO;
 BOOL visible=NO;
 for(U i=0;i<text.length;i++){unsigned short ch=[text characterAtIndex:i];
  if(ch<32||ch==127||(ch>=0x80&&ch<=0x9f)||ch==0x2028||ch==0x2029)return NO;
  if(ch>32)visible=YES;
 }
 return visible;
}
static BOOL ndpScope(NDPContext a){
 if(!nraScope(a.actor)||a.root!=a.actor.root||!ndpEvidence()||rootInt(a.root,"tofaceid")!=a.actor.pid||partyActive(a.root)||fault)return NO;
 const char*no[]={"Canvas1/config","Canvas1/info","Canvas1/yesorno","Canvas1/yesornowithrect","Canvas1/yesornowithbt","Canvas1/enter","Canvas1/enterwithbt","Canvas1/enterwithrect","Canvas1/punish","Canvas1/startgame","Canvas1/chooseking","Canvas1/blackevent","Canvas/eventwithbt","Canvas1/movelist","Canvas/applydetail",0};
 for(int j=0;no[j];j++)if(find(no[j])||fault)return NO;
 P face=find("Canvas/infotoface"),container=find("Canvas/infotoface/face/talk/Text");
 P rootTr=invoke(a.root,"get_transform",0,0);
 P actual=childObj(rootTr,"infotoface");
 return face&&container&&face==a.face&&container==a.container&&actual==face&&bdMailActive(face)&&bdMailActive(container)&&tmpImage&&!fault;
}
static S ndpRead(NDPContext a){
 if(!ndpScope(a))return nil;
 P tr=invoke(a.container,"get_transform",0,0);int count=val(tr,"get_childCount");if(fault||count<0||count>32)return nil;
 P cls=class_from_name(tmpImage,"TMPro","TextMeshProUGUI");if(!cls||fault)return nil;
 S text=@"";
 for(int i=0;i<count;i++){
  P ch=invoke(tr,"GetChild",1,(P[]){&i}),obj=invoke(ch,"get_gameObject",0,0);
  if(!obj||fault)return nil;
  if(!bdMailActive(obj)){if(fault)return nil;continue;}
  P label=typed(obj,cls);if(!label||fault)return nil;
  S s=asText(invoke(label,"get_text",0,0));if(!s||fault||text.length+s.length>8192)return nil;
  text=[text stringByAppendingString:s];
 }return ndpScope(a)?text:nil;
}
static __attribute__((used)) BOOL ndpCapture(int pid,NDPContext*out){
 if(!out)return NO;*out=(NDPContext){0};int saved=fault;fault=0;BOOL ok=NO;
 @try{NRAContext a;if(!nraCapture(pid,&a))return NO;
  NDPContext c={a.root,find("Canvas/infotoface"),find("Canvas/infotoface/face/talk/Text"),a};
  if(!ndpScope(c))return NO;*out=c;ok=YES;return YES;
 }@finally{fault=saved;if(!ok)*out=(NDPContext){0};}
}
static __attribute__((used)) NDPResult ndpPresent(NDPContext a,S text){
 int saved=fault;fault=0;
 @try{
  if(!ndpLiteral(text)||!ndpScope(a))return NDP_REJECT;
  S before=ndpRead(a);if(!before||fault)return NDP_REJECT;
  if([before isEqual:text])return NDP_ALREADY_VISIBLE;
  if(!ndpScope(a))return NDP_REJECT;
  // Existing 3O say() uses exact native showtofacetalk and sets its own
  // ephemeral rendered marker to prevent custom-text watcher re-recording.
  // From here on, do not replay even if native call or receipt fails.
  if(!say(a.root,a.actor.pid,text)||fault)return NDP_INVOKED_UNVERIFIED;
  S after=ndpRead(a);
  return after&&!fault&&[after isEqual:text]?NDP_RENDERED:NDP_INVOKED_UNVERIFIED;
 }@finally{fault=saved;}
}
