static const unsigned char nlHostClosureBytes[]={NV189_VERIFY_031};
/* Native location host candidate. Use the original move-list closure on a new owned instance,
 * not a guessed call chain. This is a single active independent location; actor changes after
 * entry are not implemented by this host. No save/disable may finalize until nlNativeHostLeave succeeds.
 */
static NLNativeObjects nlHostObjects;
static StoryIdentity nlHostOwner;
static S nlHostBranch,nlHostProject,nlHostLocation,nlHostTitle;
static NSArray *nlHostActors;
static P nlHostClass;
static S nlHostReason,nlNativeCallReason,nlHostReceiptReason;
static int nlHostID,nlHostTemplate,nlHostState; // 0 idle, 1 preparing, 2 confirmed, 3 blocked/restore needed
static BOOL nlHostWorld(StoryIdentity a,S branch){
 return a.root&&a.actor&&a.run==campaign&&field("root0")==a.root&&king()==a.king&&person(a.king)==a.actor&&val(a.root,"get_year")==a.year&&val(a.root,"get_month")==a.month&&storySameBranch(branch,privateGeneration)&&inGame()&&!fault;
}
static BOOL nlHostExitAllowed(void){
 const char *blocked[]={"Canvas1/info","Canvas/infotoface","Canvas1/yesorno","Canvas1/yesornowithbt","Canvas1/yesornowithrect","Canvas/eventwithbt","Canvas1/blackevent","Canvas1/startgame","Canvas1/chooseking","Canvas1/config","Canvas1/map",0};
 for(int i=0;blocked[i];i++){nlNativeCallReason=fmt(@"H04-%d blocked original modal",i);if(apActive(find(blocked[i]))||fault)return NO;}return !fault;
}
static P nlHostOriginalClosure(P root,P sourceButton){
 nlNativeCallReason=@"C01 original move page/source row";
 P list=storyNativePage(root,"Canvas1","movelist"),ct=list?childObj(invoke(list,"get_transform",0,0),"content"):0,buttonObject=sourceButton?invoke(sourceButton,"get_gameObject",0,0):0;
 P bt=buttonObject?invoke(buttonObject,"get_transform",0,0):0;
 if(!apActive(list)||!apActive(ct)||!apActive(buttonObject)||!bt||invoke(bt,"get_parent",0,0)!=invoke(ct,"get_transform",0,0)||fault)return 0;
 nlNativeCallReason=@"C02 exact original row listener";
 P t=candidateListener(sourceButton,"<>c__DisplayClass193_0","<showmove>b__1");int n=-1;if(!candidateClosure(t,root,"<>c__DisplayClass193_0")||!candidateInt(t,"n",&n)||((n<0||n>7)&&n!=99)||fault)return 0;return object_get_class(t);
}
static BOOL nlHostCallNative(P cls,P root,int n){
 nlNativeCallReason=@"C03 exact original closure image";
 unsigned char *b=nlNativeVerifiedBase();if(!b||!cls||!root||fault)return NO;
 for(U j=0;j<sizeof(nlHostClosureBytes);j++)if(b[0xd40fe0+j]!=nlHostClosureBytes[j])return NO;
 P f1=class_get_field_from_name(cls,"n"),f2=class_get_field_from_name(cls,"<>4__this"),ctor=class_get_method_from_name(cls,".ctor",0),method=class_get_method_from_name(cls,"<showmove>b__1",0);
 nlNativeCallReason=@"C04 closure fields/method offsets and exports";
 U (*offset)(P)=dlsym(handle,"il2cpp_field_get_offset");void (*setobj)(P,P,P)=dlsym(handle,"il2cpp_field_set_value_object");
 if(!offset||!setobj||(U)offset-(U)b!=0xc7e6e4||(U)setobj-(U)b!=0xc7e6fc||!f1||!f2||offset(f1)!=0x10||offset(f2)!=0x18||!ctor||!method||*(P*)ctor!=b+0xd40fe0||*(P*)method!=b+0xd40fe8||fault)return NO;
 nlNativeCallReason=@"C05 owned closure allocation/pin";
 P t=object_new(cls);unsigned pin=t?gchandle_new(t,0):0;if(!pin||fault)return NO;
 BOOL ok=NO;@try{nlNativeCallReason=@"C06 owned closure construction";call(cls,t,".ctor",0,0);if(fault)return NO;field_set_value(t,f1,&n);setobj(t,f2,root);int ver=-1;nlNativeCallReason=@"C07 closure argument/root equality";
  if(candidateClosure(t,root,"<>c__DisplayClass193_0")&&candidateInt(t,"n",&ver)&&ver==n&&!fault){nlNativeCallReason=@"C08 original native closure invocation";invoke(t,"<showmove>b__1",0,0);ok=!fault;}
 }@finally{gchandle_free(pin);}return ok;
}
static BOOL (*nlHostOwnedCard)(P,int,P);
static __attribute__((unused)) void nlNativeHostBindActorVerifier(BOOL (*fn)(P root,int pid,P content)){nlHostOwnedCard=fn;}
static BOOL nlHostOriginalCard(P content,P root,int pid){
 P tr=invoke(content,"get_transform",0,0),c=childObj(tr,[fmt(@"face%d",pid) UTF8String]);if(!apActive(c)||fault)return NO;
 P btn=usable(childObj(invoke(c,"get_transform",0,0),"namebt")),t=0;int actual=-1;
 if(!apExactDelegate(btn,"<showmoveto>b__2",&t)||!t||strcmp(class_get_name(object_get_class(t)),"<>c__DisplayClass195_1")||!candidateInt(t,"pid",&actual)||actual!=pid||fault)return NO;
 P owner=dataOf(t,"CS$<>8__locals1");return candidateClosure(owner,root,"<>c__DisplayClass195_0")&&!fault;
}
static BOOL nlHostCard(P content,P root,int pid){
 BOOL original=nlHostOriginalCard(content,root,pid);if(original&&!fault)return YES;
 fault=0;return nlHostOwnedCard&&nlHostOwnedCard(root,pid,content)&&!fault;
}
static BOOL nlHostRowsMatch(NSArray *rows,BOOL cards){
 if(!storyArray(rows,0,8))return NO;P r=nlHostOwner.root,ct=cards?find("Canvas/move/rrect/content"):0;
 if(cards&&!apActive(ct))return NO;
 NSMutableArray *ids=[NSMutableArray new];for(U i=0;i<rows.count;i++){
  NSArray *a=rows[i];int pid=0;if(!storyArray(a,2,2)||!storyInt(a[0],1,2147483647,&pid)||pid==nlHostOwner.king||[ids containsObject:@(pid)]||!alive(pid)||![a[1]isEqual:speechKey(pid)]||fault)return NO;
  if(cards&&!nlHostCard(ct,r,pid))return NO;[ids addObject:@(pid)];
 }
 return nlNativeListExact(dataOf(r,"toface"),ids)&&!fault;
}
static BOOL nlHostScopeIdentity(void){
 P r=nlHostOwner.root;return nlHostWorld(nlHostOwner,nlHostBranch)&&rootInt(r,"nowpos")==nlHostID&&saveTraceFlag(r,"onparty")==0&&saveTraceFlag(r,"onpal")==1&&!fault;
}
static BOOL nlHostReceipt(void){
 nlHostReceiptReason=@"R01 owned entry state";if(nlHostState!=2&&nlHostState!=1)return NO;
 nlHostReceiptReason=@"R02 native nowpos/onpal/root identity";if(!nlHostScopeIdentity())return NO;
 nlHostReceiptReason=@"R03 real Canvas/move and list exit";
 P tr=v4nTr(nlHostOwner.root),mv=tr?childObj(tr,"move"):0,ct=tr?childObj(tr,"move/rrect/content"):0;
 if(!apActive(mv)||!apActive(ct)||apActive(storyNativePage(nlHostOwner.root,"Canvas1","movelist"))||fault)return NO;
 nlHostReceiptReason=@"R04 real native TMP title";
 P cls=tmpImage?class_from_name(tmpImage,"TMPro","TextMeshProUGUI"):0;P label=cls&&tr?typed(childObj(tr,"move/bts/posimg/Text"),cls):0;
 if(!label||![asText(invoke(label,"get_text",0,0))isEqual:nlHostTitle]||fault)return NO;
 nlHostReceiptReason=@"R05 real native Sprite and scoped map";
 NLRefField f={0};P ar=0;if(!nlNativeRefRead(&nlHostObjects,0,NO,&f,&ar)||ar!=managed(nlHostObjects.newRef[0])||!nlRegMap(ar))return NO;int *map=ints(ar,nlHostID+1);
 P img=component(tr?childObj(tr,"bgimage"):0,"Image"),sp=img?invoke(img,"get_sprite",0,0):0;
 if(!sp||!map||![asText(invoke(sp,"get_name",0,0))isEqual:fmt(@"bg%d",map[nlHostID])]||fault)return NO;
 nlHostReceiptReason=@"R06 real native actor list";return nlHostRowsMatch(nlHostActors,YES);
}
static BOOL nlHostNativeDetail(void){
 if(nlHostState!=2||!nlHostScopeIdentity()||!apActive(find("Canvas/infotoface"))||apActive(find("Canvas1/info"))||fault||!nlHostRowsMatch(nlHostActors,NO))return NO;
 int pid=rootInt(nlHostOwner.root,"tofaceid");for(U j=0;j<nlHostActors.count;j++)if([nlHostActors[j][0]intValue]==pid)return !fault;
 return NO;
}
static __attribute__((unused)) BOOL nlNativeHostCommitActors(NSArray *rows){
 if(rows.count)return NO; // no business behavior in this private acceptance
 // Called only after the trusted native actor transaction has actually completed.
 if(nlHostState!=2||!nlHostScopeIdentity()||!apActive(find("Canvas/move"))||apActive(find("Canvas/infotoface"))||fault||!nlHostRowsMatch(rows,YES))return NO;
 NSArray *prior=nlHostActors;nlHostActors=[rows copy];if(!nlHostReceipt()){nlHostActors=prior;return NO;}return YES;
}
static void nlHostClear(void){
 if(!nlNativeObjectsFree(&nlHostObjects)){nlHostState=3;return;}nlNativeHistoryClear();nlHostOwner=(StoryIdentity){0};nlHostBranch=nlHostProject=nlHostLocation=nlHostTitle=nil;nlHostActors=nil;nlHostClass=0;nlHostID=nlHostTemplate=nlHostState=0;
}
static BOOL nlHostBookroom(void){
 P r=nlHostOwner.root;return nlHostWorld(nlHostOwner,nlHostBranch)&&rootInt(r,"nowpos")==99&&saveTraceFlag(r,"onpal")==0&&!apActive(find("Canvas/move"))&&apActive(find("Canvas/top"))&&!fault;
}
static __attribute__((unused)) BOOL nlNativeHostLeave(void){
 if(!nlHostState)return YES;P r=nlHostOwner.root;
 if(!nlHostWorld(nlHostOwner,nlHostBranch))return NO;
 int pos=rootInt(r,"nowpos");if(fault)return NO;
 if(pos==nlHostID){
  if(!nlHostExitAllowed())return NO;fault=0;if(!nlHostCallNative(nlHostClass,r,99)||!nlHostBookroom()){nlHostState=3;return NO;}
  pos=99;
 }
 if(pos==99&&nlHostBookroom()){
  if(!nlNativeObjectsRestore(&nlHostObjects)){nlHostState=3;return NO;}nlHostClear();return nlHostState==0;
 }
 // Native player already changed to original location. Do not restore party lists mutable in place by cmovep.
 if(pos>=0&&pos<=7&&apActive(find("Canvas/move"))&&!fault){
  if(!nlNativeReleaseAfterOriginalMove(&nlHostObjects,NO)){nlHostState=3;return NO;}nlHostClear();return nlHostState==0;
 }
 nlHostState=3;return NO;
}
static __attribute__((unused)) BOOL nlNativeResolve(StoryIdentity a,S branch,int nativePos,S *project,S *location){
 if(!project||!location||nlHostState!=2||nativePos!=nlHostID||a.root!=nlHostOwner.root||a.actor!=nlHostOwner.actor||a.run!=nlHostOwner.run||a.king!=nlHostOwner.king||!storySameBranch(branch,nlHostBranch)||(!nlHostReceipt()&&!nlHostNativeDetail()))return NO;
 *project=nlHostProject;*location=nlHostLocation;return YES;
}
typedef struct {P cls,statics;int pos,hp;} NLHostPrepared;
static BOOL nlHostPrepare(StoryIdentity a,S branch,P sourceButton,int id0,int tpl,S project,S location,S title,NSArray *actors,NLNativeObjects *objects,NLHostPrepared *out){
 if(!objects||!out)return NO;*out=(NLHostPrepared){0};
 nlHostReason=@"H01 existing lease/definition shape";
 if(nlHostState||!nlRegDefinition(id0,tpl,project,location,title)||actors.count||tpl<0||tpl>7||!nlHistoryText(project,128)||!nlHistoryText(location,128)||!nlHistoryText(title,40)||fault)return NO;
 nlHostReason=@"H02 world/branch identity";if(!nlHostWorld(a,branch)||fault)return NO;
 nlHostReason=@"H03 verified original move page";if(!a.config||a.config!=storyNativePage(a.root,"Canvas1","movelist")||!apActive(a.config)||fault)return NO;
 nlHostReason=@"H04 other original modal/exit guard";if(!nlHostExitAllowed()||fault){nlHostReason=nlNativeCallReason?:nlHostReason;return NO;}
 nlHostReason=@"H05 original position/HP read";int pos=rootInt(a.root,"nowpos"),oldHP=val(a.root,"get_hp");if(((pos<0||pos>7)&&pos!=99)||fault)return NO;
 unsigned char *base=nlHistoryVerifiedBase();P type=base?*(P*)(base+0x3415378):0,statics=type?*(P*)((char*)type+0xb8):0;
 nlHostReason=@"H06 exact native static owner/no party";
 if(!statics||saveTraceFlag(a.root,"onparty")!=0||fault)return NO;
 P cls=nlHostOriginalClosure(a.root,sourceButton);if(!cls||fault){nlHostReason=nlNativeCallReason;return NO;}
 if(!nlNativeObjectsPrepare(id0,tpl,actors,objects)||fault){nlHostReason=nlScopeReason;return NO;}
 if(!nlHistoryTransient(a.root,id0,title)||fault){nlHostReason=nlHistoryReason;nlNativeHistoryClear();nlNativeObjectsFree(objects);return NO;}
 *out=(NLHostPrepared){cls,statics,pos,oldHP};nlHostReason=@"H00 exact preflight prepared";return YES;
}
static __attribute__((unused)) BOOL nlNativeHostEnter(StoryIdentity a,S branch,P sourceButton,int id0,int tpl,S project,S location,S title,NSArray *actors){
 NLHostPrepared prepared={0};
 if(!nlHostPrepare(a,branch,sourceButton,id0,tpl,project,location,title,actors,&nlHostObjects,&prepared))return NO;
 P cls=prepared.cls,statics=prepared.statics;int pos=prepared.pos,oldHP=prepared.hp;
 nlHostOwner=a;nlHostBranch=branch;nlHostProject=project;nlHostLocation=location;nlHostTitle=title;nlHostActors=[actors copy];nlHostID=id0;nlHostTemplate=tpl;nlHostClass=cls;nlHostState=1;
 // The fifth verified native wrapper directly resolves title from the registry.
 // No writes to the native af dictionary; fallback remains safe in both languages.
 BOOL published=NO,armed=NO,called=NO;int permit=-1;
 int nativeFault=0;
 @try{published=nlNativeObjectsPublish(&nlHostObjects);
  nlHostReason=nlScopeReason;
  if(published&&!fault){armed=nlNativePermitArm(a.root,id0,managed(nlHostObjects.newRef[0]),managed(nlHostObjects.newRef[1]),managed(nlHostObjects.newRef[2]),actors);
   nlHostReason=nlScopeReason;
   if(armed&&!fault){nlHostObjects.nativeStarted=YES;called=nlHostCallNative(cls,a.root,id0);nlHostReason=nlNativeCallReason;}}
 }@catch(id e){(void)e;called=NO;nlHostReason=@"H07 native transaction exception";}@finally{nativeFault=fault;fault=0;if(armed)permit=nlNativePermitFinish(a.root,id0);}
 fault=0;
 if(called&&permit==1){
  nlHostReason=@"R00 original HP readback";
  if(val(a.root,"get_hp")==oldHP&&!fault){
   if(nlHostReceipt()){nlHostState=2;return YES;}nlHostReason=nlHostReceiptReason;
  }
 }else if(called){nlHostReason=@"G01 native guard permit not consumed";}
 // Retain actual technical gates before any rollback overwrites native state.
 int savedReadFault=fault;fault=0;int now=rootInt(a.root,"nowpos"),onpal=saveTraceFlag(a.root,"onpal"),onparty=saveTraceFlag(a.root,"onparty");
 int mode=(statics&&field("root0")==a.root&&!fault)?*(int*)((char*)statics+0x4bc):-999;
 int pt=-999,pa=-1,pe=-1,eq=0;
 if(!fault&&field("root0")==a.root){P f=class_get_field_from_name(game,"inpartytime");if(f)field_get_value(a.root,f,&pt);
  NLRefField rf={0};P ap=0,ae=0;BOOL okP=nlNativeRefRead(&nlHostObjects,1,NO,&rf,&ap),okE=nlNativeRefRead(&nlHostObjects,2,NO,&rf,&ae);
  if(okP&&okE&&!fault){P np=managed(nlHostObjects.newRef[1]),ne=managed(nlHostObjects.newRef[2]);
   eq=(ap==np)+2*(ae==ne);pa=(ap==np||ap==managed(nlHostObjects.oldRef[1]))?val(ap,"get_Count"):-2;pe=(ae==ne||ae==managed(nlHostObjects.oldRef[2]))?val(ae,"get_Count"):-2;}}
 nlHostReason=fmt(@"%@ pub=%d arm=%d call=%d permit=%d pos=%d pal=%d party=%d mode=%d pt=%d lists=%d/%d eq=%d tried=%u applied=%u fault=%d",nlHostReason?:@"H08",published,armed,called,permit,now,onpal,onparty,mode,pt,pa,pe,eq,nlHostObjects.attempted,nlHostObjects.applied,nativeFault?:savedReadFault);
 fault=0;
 // No receipt: never claim success. If the native closure never reached its nowpos write,
 // restore exact objects and leave the original UI as-is. If it reached custom ID, exit n99.
 if(!armed||!published||(nlHostWorld(a,branch)&&rootInt(a.root,"nowpos")==pos&&!fault)){
  if(!nlNativeObjectsRestore(&nlHostObjects)){nlHostReason=fmt(@"%@ rollback=0 %@",nlHostReason,nlScopeReason?:@"restore");nlHostState=3;return NO;}nlHostClear();nlHostReason=fmt(@"%@ rollback=1",nlHostReason);return NO;
 }
 nlHostState=3;BOOL restored=nlNativeHostLeave();nlHostReason=fmt(@"%@ rollback=%d",nlHostReason,restored);return NO;
}

/* Call after original navigation and on every native runtime tick, including a disabled extension.
 * Never restore old actor lists into a new root/branch or newly entered original palace.
 */
static __attribute__((unused)) BOOL nlNativeHostPoll(void){
 if(!nlHostState)return YES;if(!ready||!thread_current()||fault)return NO;
 P r=field("root0");if(!r||fault)return NO;
 if(nlHostWorld(nlHostOwner,nlHostBranch)){
  if(rootInt(r,"nowpos")==nlHostID&&!fault)return nlHostState==2;
  return nlNativeHostLeave();
 }
 // Unexpected native load/reset: only relinquish stale scope once a real original position exists.
 // Normal load is blocked by the host until nlNativeHostLeave succeeds before it.
 int pos=rootInt(r,"nowpos");if((pos<0||pos>7)&&pos!=99)return NO;
 if(!inGame()||fault)return NO;
 if(!nlNativeReleaseAfterOriginalMove(&nlHostObjects,YES))return NO;
 // New root: reclaim only our exact immutable global map, never actor fields.
 nlHostClear();return nlHostState==0;
}
static __attribute__((unused)) BOOL nlNativeHostActive(void){return nlHostState!=0;}
