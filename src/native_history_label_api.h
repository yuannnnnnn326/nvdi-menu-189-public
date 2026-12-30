static const unsigned char nlHistoryBytes[]={NV189_VERIFY_030};
/* Native history is read-only during callback: no gameplay writes; unknown extension IDs render their original managed key; no resource modification.
 * The external host owns cross-branch numeric ID reservation and commits before native scene entry.
 */
static unsigned nlHistoryHandles[91];
static P nlHistoryRoot;
static U nlHistoryRun;
static S nlHistoryBranch;
static NSArray *nlHistoryPublishedRows;
static int (*nlHistoryMainThread)(void);
static unsigned char *nlHistoryVerifiedBase(void){
 unsigned char *b=nlNativeVerifiedBase();if(!b)return 0;
 if(*(unsigned*)(b+0x100cb08)!=0x94873c3eu||*(unsigned*)(b+0xe8024c)!=0x948d6e6du||*(unsigned*)(b+0xe54878)!=0x948e1ce2u||
 *(unsigned*)(b+0xe82ab8)!=0x948d6452u||*(unsigned*)(b+0xe85518)!=0x948d59bau)return 0;
 for(U i=0;i<sizeof(nlHistoryBytes);i++)if(b[0x31dbc00+i]!=nlHistoryBytes[i])return 0;return b;
}
static int nlHistoryKeyId(P key){
 if(!key)return 0;int len=*(int*)((char*)key+0x10);if(len!=4&&len!=5)return 0;
 const unsigned short *c=(const unsigned short*)((char*)key+0x14);if(c[0]!=112||c[1]!=97||c[2]!=108||c[3]<48||c[3]>57)return 0;
 int n=c[3]-48;if(len==5){if(n==0||c[4]<48||c[4]>57)return 0;n=n*10+c[4]-48;}return n>=8&&n<=98?n:0;
}
static BOOL nlHistorySameOwner(P root){
 return nlHistoryMainThread&&nlHistoryMainThread()&&ready&&thread_current()&&root&&campaign&&nlHistoryRun==campaign&&nlHistoryRoot==root&&storySameBranch(nlHistoryBranch,privateGeneration)&&!privateFault&&!dualBlocked&&!slotLabLoading&&!slotLabLocked();
}
static P nlHistoryLookup(P dictionary,P key,P method){
 (void)method;if(!nlHistoryMainThread||!nlHistoryMainThread())return 0;int n=nlHistoryKeyId(key);if(!n||!nlHistoryHandles[n-8])return 0;
 // Keep fault state exactly as the caller left it. Root/af identity checked through the existing readonly IL2CPP static-field API.
 int oldFault=fault;P out=0;@try{fault=0;P r=field("root0");if(!fault&&nlHistorySameOwner(r)&&field("af")==dictionary&&!fault)out=gchandle_get_target(nlHistoryHandles[n-8]);}@catch(id e){(void)e;out=0;}@finally{fault=oldFault;}
 return out;
}
static BOOL nlHistoryText(id text,U max){
 if(![text isKindOfClass:[NSString class]]||![text length]||[text length]>max)return NO;
 for(U i=0;i<[text length];i++){unsigned short c=[text characterAtIndex:i];if(c<32||c==127||c=='<'||c=='>'||c==0x2028||c==0x2029)return NO;}return YES;
}
static BOOL nlHistoryRowsValid(NSArray *rows){
 if(!storyArray(rows,0,91))return NO;BOOL seen[91]={0};
 for(U i=0;i<rows.count;i++){NSArray *r=rows[i];int n=0;if(!storyArray(r,4,4)||!storyInt(r[0],8,98,&n)||seen[n-8]||!nlHistoryText(r[1],128)||!nlHistoryText(r[2],128)||!nlHistoryText(r[3],40))return NO;seen[n-8]=YES;
  for(U j=0;j<i;j++){NSArray *a=rows[j];if([a[1]isEqual:r[1]]&&[a[2]isEqual:r[2]]&&[a[3]isEqual:r[3]])return NO;}
 }return YES;
}
static __attribute__((unused)) void nlNativeHistoryClear(void){
 if(!nlHistoryMainThread||!nlHistoryMainThread())return;
 nlHistoryRun=0;nlHistoryRoot=0;nlHistoryBranch=nil;nlHistoryPublishedRows=nil;
 for(int i=0;i<91;i++){unsigned h=nlHistoryHandles[i];nlHistoryHandles[i]=0;if(h)gchandle_free(h);}
}
static BOOL nlHistoryInstall(void){
 unsigned char *b=nlHistoryVerifiedBase();if(!b)return NO;
 if(!nlHistoryMainThread)nlHistoryMainThread=dlsym((P)(long)-2,"pthread_main_np");if(!nlHistoryMainThread||!nlHistoryMainThread())return NO;
 P *slot=(P*)(b+0x38f7950);P expected=0,replacement=(P)nlHistoryLookup;
 if(__atomic_compare_exchange_n(slot,&expected,replacement,0,__ATOMIC_ACQ_REL,__ATOMIC_ACQUIRE))return YES;return expected==replacement;
}
static BOOL nlHistoryValidRoot(P root){
 return root&&root==field("root0")&&campaign&&!privateFault&&!dualBlocked&&!slotLabLoading&&!slotLabLocked()&&!fault&&inGame()&&!fault;
}
static __attribute__((unused)) BOOL nlNativeHistoryPublish(P root){
 if(!nlHistoryInstall()||!nlHistoryValidRoot(root))return NO;
 NSArray *rows=privateArray(setting(@"ZZNativePlaceHistory1"))?:@[];
 if(!nlHistoryRowsValid(rows)){nlNativeHistoryClear();return NO;}
 if(nlHistorySameOwner(root)&&[nlHistoryPublishedRows isEqual:rows])return YES;
 unsigned fresh[91]={0};for(U i=0;i<rows.count;i++){
  NSArray *r=rows[i];int n=[r[0]intValue];P s=string_new([r[3] UTF8String]);if(!s||!(fresh[n-8]=gchandle_new(s,0))||fault)goto fail;
 }
 nlNativeHistoryClear();for(int i=0;i<91;i++){nlHistoryHandles[i]=fresh[i];fresh[i]=0;}
 nlHistoryBranch=privateGeneration;nlHistoryRoot=root;nlHistoryRun=campaign;nlHistoryPublishedRows=[rows copy];return YES;
fail:
 for(int i=0;i<91;i++)if(fresh[i])gchandle_free(fresh[i]);nlNativeHistoryClear();return NO;
}
static __attribute__((unused)) BOOL nlNativeHistoryCommit(P root,NSArray *rows){
 if(!nlHistoryInstall()||!nlHistoryValidRoot(root)||!nlHistoryRowsValid(rows))return NO;
 NSArray *old=privateArray(setting(@"ZZNativePlaceHistory1"))?:@[];if(!nlHistoryRowsValid(old))return NO;
 // Existing name/ID rows are immutable. Renames allocate new IDs in the external reservation ledger.
 for(U i=0;i<old.count;i++){if(![rows containsObject:old[i]])return NO;}
 if(![old isEqual:rows]){privateSet(setting(@"ZZNativePlaceHistory1"),rows);if(fault||![privateArray(setting(@"ZZNativePlaceHistory1"))isEqual:rows]){nlNativeHistoryClear();return NO;}}
 return nlNativeHistoryPublish(root);
}

/* A no-actor, no-history diagnostic does not establish persistent registration. */
static S nlHistoryReason;
static BOOL nlHistoryTransient(P root,int n,S title){
 nlHistoryReason=@"T01 exact history wrapper and current owner";
 if(!nlRegAllowed(n,-1)||!nlHistoryText(title,40)||!nlHistoryInstall()||!nlHistoryValidRoot(root)||nlHistoryRoot)return NO;
 nlHistoryReason=@"T02 existing reservation validation";
 NSArray *legacy=privateArray(setting(@"ZZNativePlaceHistory1"))?:@[];if(!nlHistoryRowsValid(legacy)||fault)return NO;
 nlHistoryReason=@"T03 prior reservation collision";
 for(U j=0;j<legacy.count;j++){NSArray *a=legacy[j];if([a[0]intValue]==n)return NO;}
 nlHistoryReason=@"T04 exact native af/key/ContainsKey method";
 P af=field("af"),key=string_new([fmt(@"pal%d",n) UTF8String]);if(!af||!key||!class_get_method_from_name(object_get_class(af),"ContainsKey",1)||fault)return NO;
 nlHistoryReason=@"T05 native key collision or lookup failed";if(boolean(invoke(af,"ContainsKey",1,(P[]){key}))||fault)return NO;
 nlHistoryReason=@"T06 native title allocation/pin";
 P v=string_new(title.UTF8String);unsigned h=v?gchandle_new(v,0):0;if(!h||fault)return NO;
 nlHistoryHandles[n-8]=h;nlHistoryRoot=root;nlHistoryRun=campaign;nlHistoryBranch=privateGeneration;
 nlHistoryReason=@"T07 exact callback lookup/readback";
 return nlHistoryLookup(field("af"),string_new([fmt(@"pal%d",n) UTF8String]),0)==v&&!fault;
}
