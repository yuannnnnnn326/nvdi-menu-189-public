/* Additional native-page category only: original lists and character state remain untouched. */
static BOOL apEnabled; // Deliberately session-only, zero initialized; no saved preference.
static U apRun;static P apRoot;
static S apBranch;
static int apKing,apSlot,apKind,apIndex,apSerial;
static unsigned apContent,apHeader,apDiplomacyHeader,apBody,apPrevious,apNext;
static NSMutableArray *apButtons,*apFaces;
static NSArray *apIDs;
static BOOL apExpanded,apDiplomacy;
static double apNextTick;
static BOOL apActive(P o){return o&&existsUnity(o)&&boolean(invoke(o,"get_activeInHierarchy",0,0))&&!fault;}
/* Native UnityEventBase.GetPersistentEventCount is stripped. Require all real lists. */
static P apExactDelegate(P btn,const char *expected,P *targetOut){
 if(!btn||!targetOut||fault)return 0;*targetOut=0;
 P e=invoke(btn,"get_onClick",0,0);
 P c=startTraceCore("UnityEngine.Events","UnityEventBase"),l=startTraceCore("UnityEngine.Events","InvokableCallList"),pg=startTraceCore("UnityEngine.Events","PersistentCallGroup");
 if(!e||!c||!l||!pg||fault)return 0;
 P calls=startTraceField(c,e,"m_Calls"),persistent=startTraceField(c,e,"m_PersistentCalls");
 P serialized=startTraceField(pg,persistent,"m_Calls"),rebuilt=startTraceField(l,calls,"m_PersistentCalls"),runtime=startTraceField(l,calls,"m_RuntimeCalls");
 if(!serialized||!rebuilt||!runtime||fault||val(serialized,"get_Count")!=0||val(rebuilt,"get_Count")!=0||val(runtime,"get_Count")!=1||fault)return 0;
 int ix=0;P inv=invoke(runtime,"get_Item",1,(P[]){&ix});
 if(!inv||fault||strcmp(class_get_name(object_get_class(inv)),"InvokableCall"))return 0;
 P dg=dataOf(inv,"Delegate"),target=dg?invoke(dg,"get_Target",0,0):0;
 if(!dg||!target||fault)return 0;
 P wanted=class_get_method_from_name(object_get_class(target),expected,0),f=class_get_field_from_name(object_get_class(dg),"method"),actual=0;
 if(!wanted||fault)return 0;if(f)field_get_value(dg,f,&actual);
 if(fault)return 0;
 if(actual!=wanted){
  P reflected=invoke(dg,"get_Method",0,0);
  if(!reflected||fault||![asText(invoke(reflected,"get_Name",0,0))isEqual:fmt(@"%s",expected)]||fault)return 0;
 }
 *targetOut=target;return dg;
}
static BOOL apNativeDelegate(P btn,P root,const char *expected){
 P target=0;return apExactDelegate(btn,expected,&target)&&target==root&&!fault;
}
static BOOL apHeaderOwner(P obj,P root,int kind,int group){
 P target=0;int n=-1;const char *cls=kind==2?"<>c__DisplayClass99_0":"<>c__DisplayClass209_0";
 const char *method=kind==2?"<choosepforj>b__2":"<showpeople>b__1";
 return apExactDelegate(usable(obj),method,&target)&&candidateClosure(target,root,cls)&&candidateInt(target,"n",&n)&&n==group&&!fault;
}
static BOOL apCardOwner(P card,P root,int kind,int pid){
 P target=0;int actual=-1,mode=-1;
 const char *cls=kind==2?"<>c__DisplayClass420_0":"<>c__DisplayClass212_0";
 const char *method=kind==2?"<showchoosemapeopleface>b__0":"<showpeopleface>b__0";
 return apExactDelegate(usable(childObj(v4nTr(card),"namebt")),method,&target)&&candidateClosure(target,root,cls)&&candidateInt(target,"pid",&actual)&&actual==pid&&(kind!=2||(candidateInt(target,"num",&mode)&&mode==4))&&!fault;
}
static P apPage(P r,int kind){
 if(!r||r!=field("root0")||!inGame()||busy(r)||tutor()||slotLabLocked()||studio||fault)return 0;
 const char *blocked[]={"Canvas/alllog","Canvas5/alllog","Canvas/config","Canvas1/startgame","Canvas/applydetail",0};
 for(int i=0;blocked[i];i++)if(apActive(find(blocked[i]))||fault)return 0;
 if(kind==1){
  if(apActive(find("Canvas1/chooselist1"))||apActive(find("Canvas1/info"))||apActive(find("Canvas/infotoface"))||fault)return 0;
  P p=childObj(v4nTr(r),"apply"),ct=childObj(v4nTr(p),"content");
  P back=usable(childObj(v4nTr(p),"bts/backbt"));
  if(!apActive(p)||!apActive(ct)||!apNativeDelegate(back,r,"<showpeople>b__209_0")||fault)return 0;
  P header=childObj(v4nTr(ct),"bt4");
  return apHeaderOwner(header,r,1,4)?ct:0;
 }
 if(kind==2&&apEnabled){
  P nativePage=find("Canvas1/chooselist1"),p=find("Canvas1/chooselist1/content");
  if(!apActive(nativePage)||!apActive(p)||candidateJob()<=0||fault)return 0;
  for(int i=0;i<4;i++)if(!apHeaderOwner(childObj(v4nTr(p),fmt(@"bt%d",i).UTF8String),r,2,i)||fault)return 0;
  return p;
 }
 return 0;
}
static BOOL apCurrent(void){
 P r=field("root0");
 return apKind&&r==apRoot&&campaign==apRun&&king()==apKing&&[(privateGeneration?:@"")isEqual:apBranch]&&(! (apKind==2)||candidateJob()==apSlot)&&apPage(r,apKind)==managed(apContent)&&!fault;
}
static void apLayout(void){
 P ct=managed(apContent);if(ct&&existsUnity(ct)&&!fault){P tr=v4nTr(ct);if(tr)invoke(apRoot,"refreshLayoutHeight",1,(P[]){tr});}
 fault=0;
}
static void apDrop146(NSArray *r){
 unsigned ch=[r[0]unsignedLongValue],ih=[r[1]unsignedLongValue],fh=[r[2]unsignedLongValue];
 fault=0;P img=managed(ih),fc=managed(fh);
 if(existsUnity(img)&&existsUnity(fc)&&!fault)invoke(fc,"cancelface",1,(P[]){img});
 fault=0;if(ih)gchandle_free(ih);if(fh)gchandle_free(fh);v4nDestroy(ch,YES);
}
static void apClearFaces(void){
 for(U i=0;i<apFaces.count;i++)apDrop146(apFaces[i]);
 apFaces=nil;
}
static void apCloseSection(void){
 apClearFaces();apExpanded=NO;apDiplomacy=NO;apIDs=nil;apIndex=0;fault=0;
 if(apBody&&existsUnity(managed(apBody)))v4nActive(managed(apBody),NO);
 fault=0;if(apPrevious&&existsUnity(managed(apPrevious)))v4nActive(managed(apPrevious),NO);
 fault=0;if(apNext&&existsUnity(managed(apNext)))v4nActive(managed(apNext),NO);
 fault=0;
 if(apHeader&&existsUnity(managed(apHeader)))v4nText(managed(apHeader),"Text",apKind==2?@"所有候选":@"所有人物");
 fault=0;if(apDiplomacyHeader&&existsUnity(managed(apDiplomacyHeader)))v4nText(managed(apDiplomacyHeader),"Text",@"外交");
 fault=0;apLayout();
}
static void apDetach(void){
 ++apSerial;apClearFaces();v4nFree(apButtons);apButtons=nil;
 v4nDestroy(apNext,YES);v4nDestroy(apPrevious,YES);v4nDestroy(apBody,YES);v4nDestroy(apDiplomacyHeader,YES);v4nDestroy(apHeader,YES);
 if(apContent){fault=0;P r0=field("root0");if(r0==apRoot&&campaign==apRun&&apActive(managed(apContent)))apLayout();gchandle_free(apContent);}apDiplomacyHeader=apHeader=apBody=apPrevious=apNext=apContent=0;
 apKind=0;apExpanded=NO;apDiplomacy=NO;apIDs=nil;apIndex=0;apNextTick=[NSDate.date timeIntervalSinceReferenceDate]+1.5;fault=0;
}
static NSArray *apRead(P r,int kind){
 P source=field("liveperson"),dict=field("persons");int total=val(source,"get_Count"),emperor=king();
 if(!source||!dict||fault||total<=0||total>50000)return nil;
 NSArray *live=ids();NSMutableArray *out=[NSMutableArray new];NSMutableDictionary *seen=[NSMutableDictionary new];
 if(!live||fault)return nil;
 for(U i=0;i<live.count;i++){
  int pid=[live[i]intValue];if(pid<=0||pid==emperor||seen[@(pid)])continue;seen[@(pid)]=@1;
  P actor=person(pid);if(fault)return nil;if(!actor)continue;
  // Canonical pjob 82/85/92/95 are the two nations' envoys/hostages, not generals or nobles.
  if(kind==1&&apDiplomacy){int rank=val(actor,"get_pjob");if(fault)return nil;if(rank!=82&&rank!=85&&rank!=92&&rank!=95)continue;}
  if(kind==2&&!boolean(call(dns,0,"cansetjob",1,(P[]){&pid}))){if(fault)return nil;continue;}
  [out addObject:@(pid)];
 }
 return apCurrent()&&r==field("root0")&&source==field("liveperson")&&dict==field("persons")&&val(source,"get_Count")==total&&emperor==king()&&!fault?out:nil;
}
static BOOL apCard(P holder,int pid,int index,int height){
 P root=apRoot,body=v4nTr(holder);if(!body||!person(pid)||fault)return NO;
 int mode=4;P card=0;
 if(apKind==2){
  if(!boolean(call(dns,0,"cansetjob",1,(P[]){&pid}))||fault)return NO;
  invoke(root,"showchoosemapeopleface",3,(P[]){&pid,body,&mode});
  card=childObj(body,fmt(@"face%d",pid).UTF8String);
 }else{
  card=invoke(root,"showpeopleface",2,(P[]){&pid,body});
 }
 if(!card||fault||invoke(v4nTr(card),"get_parent",0,0)!=body||fault)return NO;
 // Register only our own generated cards and their original camera requests, for scoped teardown.
 P img=component(childObj(v4nTr(card),"Image"),"Image"),fc=rootedFaceCamera(root,"facecamera2");
 unsigned ch=gchandle_new(card,0),ih=img?gchandle_new(img,0):0,fh=fc?gchandle_new(fc,0):0;
 if(!ch||!ih||!fh||fault){if(img&&fc){fault=0;invoke(fc,"cancelface",1,(P[]){img});}if(ch)v4nDestroy(ch,YES);else{fault=0;v4nActive(card,NO);call(unityObj,0,"Destroy",1,(P[]){card});}if(ih)gchandle_free(ih);if(fh)gchandle_free(fh);return NO;}
 [apFaces addObject:@[@((U)ch),@((U)ih),@((U)fh),@(index)]];
 if(!apCardOwner(card,root,apKind,pid))return NO;
 float h=apKind==2?300:252;
 return !fault&&v4nRect(card,(XY){-441+(index%5)*176,height*.5f-8-(index/5)*(h+12)},(XY){160,h},1)&&v4nActive(card,YES);
}
#include "view146.h"
static int first146=-1,last146=-1;
static BOOL visible146(void){
 P holder=managed(apBody),tr=v4nTr(holder),ct=v4nTr(managed(apContent));
 P view=ct?invoke(ct,"get_parent",0,0):0;
 Frame4 vr,body;CandidateVec top,low;
 if(!view||!tr||!candidateRect(view,&vr)||!candidateRect(tr,&body)||
 !candidatePoint(view,tr,(CandidateVec){0,vr.y+vr.h,0},&top)||
 !candidatePoint(view,tr,(CandidateVec){0,vr.y,0},&low)||fault)return NO;
 int first,last;window146((int)apIDs.count,body.y+body.h-top.y,top.y-low.y,&first,&last);
 if(first==first146&&last==last146)return YES;
 int height=((int)apIDs.count+4)/5*264+16;
 for(U j=apFaces.count;j>0;j--){
  NSArray *row=apFaces[j-1];int ix=[row[3]intValue];
  if(ix<first||ix>=last){apDrop146(row);[apFaces removeObjectAtIndex:j-1];}
 }
 for(int i=first;i<last;i++){
  if(i>=first146&&i<last146)continue;
  if(!apCard(holder,[apIDs[i]intValue],i,height))return NO;
 }
 first146=first;last146=last;return !fault;
}
static void expand146(void){
 apClearFaces();apFaces=[NSMutableArray new];first146=last146=-1;
 P holder=managed(apBody),tr=v4nTr(holder),head=managed(apDiplomacy?apDiplomacyHeader:apHeader);
 P raw=tr?unbox(invoke(tr,"get_sizeDelta",0,0),"Vector2"):0;
 if(!holder||!head||!tr||!raw||fault){apDetach();return;}
 XY frame=*(XY*)raw;if(frame.x<800||frame.x>1200){apDetach();return;}
 int lines=((int)apIDs.count+4)/5;
 XY size={frame.x,lines?lines*264+16:32};
 invoke(v4nTr(managed(apHeader)),"SetAsLastSibling",0,0);
 if(apDiplomacy)invoke(v4nTr(managed(apDiplomacyHeader)),"SetAsLastSibling",0,0);
 invoke(tr,"SetAsLastSibling",0,0);
 if(!apDiplomacy)invoke(v4nTr(managed(apDiplomacyHeader)),"SetAsLastSibling",0,0);
 invoke(tr,"set_sizeDelta",1,(P[]){&size});
 if(fault||!v4nActive(holder,YES)||!v4nText(head,"Text",fmt(@"%@ · %lu 人",apDiplomacy?@"外交":@"所有人物",apIDs.count))){apDetach();return;}
 apExpanded=YES;apLayout();
 if(!visible146()){apDetach();generalTraceNote(@"AP.scroll",@"native viewport unavailable");}
}
static void apRender(int page){
 if(!apCurrent()){apDetach();return;}
 if(!apIDs)return;
 apClearFaces();apFaces=[NSMutableArray new];
 int pages=apIDs.count?(int)(apIDs.count+9)/10:1;apIndex=page<0?0:page>=pages?pages-1:page;
 P holder=managed(apBody),head=managed(apDiplomacy?apDiplomacyHeader:apHeader),prev=managed(apPrevious),next=managed(apNext),tr=v4nTr(holder);
 if(!holder||!head||!prev||!next||!tr||fault){apDetach();return;}
 int begin=apIndex*10,end=(int)apIDs.count<begin+10?(int)apIDs.count:begin+10,n=end-begin,rows0=n?(n+4)/5:1;
 int height=rows0*(apKind==2?312:264)+16;
 XY oldSize={0};P raw=unbox(invoke(tr,"get_sizeDelta",0,0),"Vector2");if(raw)oldSize=*(XY*)raw;
 if(!raw||fault||oldSize.x<800||oldSize.x>1200){apDetach();return;}
 XY size={oldSize.x,(float)height};invoke(tr,"set_sizeDelta",1,(P[]){&size});
 if(!v4nActive(holder,YES)||fault){apDetach();return;}
 BOOL ok=YES;for(int i=begin;i<end;i++){int pid=[apIDs[i]intValue];if(!apCurrent()||!apCard(holder,pid,i-begin,height)){ok=NO;break;}}
 if(!ok){apDetach();apNextTick=[NSDate.date timeIntervalSinceReferenceDate]+3;generalTraceNote(@"AP.render",@"native card creation/identity/layout unavailable");return;}
 S text=fmt(@"%@ · %lu 人 · %d/%d",apKind==2?@"所有候选":apDiplomacy?@"外交":@"所有人物",apIDs.count,apIndex+1,pages);
 if(!v4nText(head,"Text",text)||!v4nActive(prev,apIndex>0)||!v4nActive(next,apIndex+1<pages)||fault){apDetach();return;}
 apExpanded=YES;apLayout();
}
static void apToggle(BOOL diplomacy){
 if(!apCurrent()||(diplomacy&&apKind!=1)){apDetach();return;}
 if(apExpanded){BOOL same=apDiplomacy==diplomacy;apCloseSection();if(same)return;}
 apDiplomacy=diplomacy;
 // Native four/five sections collapse first, before our separate section is shown.
 int mode=apKind==2?4:0,g=-1,count=apKind==2?4:5;
 invoke(apRoot,apKind==2?"refrechoosema":"refreshapply",3,(P[]){&mode,&g,&count});
 if(fault||!apCurrent()){apDetach();return;}
 apIDs=apRead(apRoot,apKind);
 if(!apIDs||fault){apCloseSection();generalTraceNote(@"AP.list",@"live-person snapshot/cansetjob failed");return;}
 if(apKind==1)expand146();else apRender(0);
}
static unsigned apNewButton(P src,P ct,const char *name,S title,Action a){
 P o=v4nClone(src,ct,name);if(!o||fault)return 0;
 unsigned g=gchandle_new(o,0);if(!g){call(unityObj,0,"Destroy",1,(P[]){o});return 0;}
 if(!v4nText(o,"Text",title)||!v4nBind(o,apButtons,a)){v4nDestroy(g,YES);return 0;}
 P help=childObj(v4nTr(o),"helpbt");fault=0;if(help)v4nActive(help,NO);
 if(fault){v4nDestroy(g,YES);return 0;}return g;
}
static void apAttach(P root,P content,int kind){
 if(apKind||!content||!swClasses()||!swSelfTest()||fault)return;
 apRoot=root;apRun=campaign;apKing=king();apBranch=privateGeneration?:@"";apKind=kind;apSlot=kind==2?candidateJob():0;
 apContent=gchandle_new(content,0);apButtons=[NSMutableArray new];++apSerial;
 P ct=v4nTr(content),src=childObj(ct,kind==2?"bt3":"bt4"),bg=v4nResource(kind==2?"choosemapeoplebg0":"peoplebg0");
 if(!apContent||!ct||!src||!bg||fault){apDetach();return;}
 apHeader=apNewButton(src,ct,"ZZAllPersonsHeader",kind==2?@"所有候选":@"所有人物",^{apToggle(NO);});
 if(kind==1)apDiplomacyHeader=apNewButton(src,ct,"ZZDiplomacyHeader",@"外交",^{apToggle(YES);});
 P b=v4nClone(bg,ct,"ZZAllPersonsBody");apBody=b?gchandle_new(b,0):0;
 if(kind==2){apPrevious=apNewButton(src,ct,"ZZAllPersonsPrev",@"上一页",^{if(apExpanded)apRender(apIndex-1);});
 apNext=apNewButton(src,ct,"ZZAllPersonsNext",@"下一页",^{if(apExpanded)apRender(apIndex+1);});}
 if(!apHeader||(kind==1&&!apDiplomacyHeader)||!apBody||(kind==2&&(!apPrevious||!apNext))||fault||!v4nActive(managed(apHeader),YES)||(kind==1&&!v4nActive(managed(apDiplomacyHeader),YES))||!apCurrent()){apDetach();return;}
 apLayout();
}
static BOOL apDispatch(P target){
 for(U i=0;i<apButtons.count;i++){NSArray *r=apButtons[i];if(target!=managed([r[0]unsignedLongValue]))continue;
  int old=fault;fault=0;P obj=invoke(target,"get_gameObject",0,0),b=obj?component(obj,"Button"):0,ev=b?invoke(b,"get_onClick",0,0):0;
  P dg=ev&&swCount(ev)==1?swActualDelegate(swAt(ev,0)):0;
  BOOL ok=apCurrent()&&!panel&&dg&&swDelegateGet(dg,"m_target")==target&&swDelegateGet(dg,"invoke_impl")== (P)swEvent&&!fault;
  fault=old;if(!ok)return YES;Action fn=r[1];int serial=apSerial;
  dispatch_async(&_dispatch_main_q,^{if(trialUIBlocked())return;int keep=fault;fault=0;@try{if(serial==apSerial&&apCurrent()&&!panel&&!fault)fn();}@catch(id ex){apDetach();}@finally{fault=keep;}});return YES;
 }
 return NO;
}
static void apTick(void){
 double now=[NSDate.date timeIntervalSinceReferenceDate];if(now<apNextTick)return;apNextTick=now+(apExpanded&&apKind==1?.065:.4);
 int old=fault;fault=0;
 @try{
  P r=field("root0");if(!r||fault)return;
  if(apRoot&&(apRoot!=r||apRun!=campaign||apKing!=king()||![(privateGeneration?:@"")isEqual:apBranch])){apDetach();apEnabled=NO;apRoot=0;}
  if(apKind&&!apCurrent()){apDetach();fault=0;}
  if(apExpanded){
   if(apKind==1){
    // Native refreshapply@FF5B90 stores page in expandedShowPeoplePage (+0x110).
    // SetShowPeopleSectionExpanded@FF5394 keeps collapsed bg objects active;
    // CanvasGroup alpha/interactivity and LayoutElement, not activeInHierarchy, encode expansion.
    int page=-1;if(!candidateInt(r,"expandedShowPeoplePage",&page)||fault||page < -1||page>4){apDetach();return;}
    if(page>=0)apCloseSection();else if(!visible146()){apDetach();generalTraceNote(@"AP.scroll",@"viewport update stopped");}
   }else if(apKind==2){P ct=v4nTr(managed(apContent));
    for(int i=0;i<4;i++){fault=0;P g=childObj(ct,fmt(@"bg%d",i).UTF8String);if(apActive(g)){apCloseSection();break;}}}
  }
  if(apKind||panel||fault)return;
  P p=apPage(r,2);if(p){apAttach(r,p,2);return;}
  fault=0;p=apPage(r,1);if(p)apAttach(r,p,1);
 }@catch(id ex){apDetach();}@finally{fault=old;}
}
static BOOL apClearExtraPreview(P r){
 int pid=-1;if(!candidateInt(r,"temppid",&pid)||fault)return NO;if(pid<=0)return YES;
 for(int g=0;g<4;g++){int mode=4;P bucket=invoke(r,"refreshchoosemapeople",2,(P[]){&mode,&g});
  if(!bucket||fault||strcmp(class_get_name(object_get_class(bucket)),"HashSet`1"))return NO;
  if(boolean(invoke(bucket,"Contains",1,(P[]){&pid})))return !fault;
  if(fault)return NO;
 }
 // Only reset the native *unconfirmed preview* field when it is outside all original groups.
 // choosepforj reuses this root field. The native confirm treats -1 as no selection (1090118).
 P f=class_get_field_from_name(object_get_class(r),"temppid");int check=-1,none=-1;
 if(!f||!candidateInt(r,"temppid",&check)||check!=pid||fault||r!=field("root0"))return NO;
 field_set_value(r,f,&none);
 return !fault&&candidateInt(r,"temppid",&check)&&check==-1&&!fault;
}
static void apSetToggle(void){
 P r=permit();if(!r)return;
 if(apEnabled&&(apRoot!=r||apRun!=campaign||apKing!=king()||![(privateGeneration?:@"")isEqual:apBranch]))apEnabled=NO;
 // Do not leave a previously selected extra candidate in a still-open appointment panel when switching off.
 P c=find("Canvas1/chooselist1/content");if(apActive(c)){note(@"请先关闭原版任命候选页面，然后切换此开关。",^{home();});return;}
 if(apEnabled&&!apClearExtraPreview(r)){note(@"未能核实原版待选人物，开关保持不变。请重新打开并关闭原版任命页面后再试。",^{home();});return;}
 apEnabled=!apEnabled;apRoot=r;apRun=campaign;apKing=king();apBranch=privateGeneration?:@"";home();
}