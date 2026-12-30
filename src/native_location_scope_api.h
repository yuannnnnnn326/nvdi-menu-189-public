/* Offline candidate API. The host must prepare exact native UI/movebg/af/actor lists
 * before arming. No native gameplay fields are changed by these helpers. */
typedef struct {unsigned state,id; P root,statics,partyp,partype; unsigned count,magic; int actors[8];} NativeLocationPermit;
_Static_assert(sizeof(NativeLocationPermit)==80,"location scope ABI");
_Static_assert(__builtin_offsetof(NativeLocationPermit,root)==8,"root ABI");
_Static_assert(__builtin_offsetof(NativeLocationPermit,statics)==16,"statics ABI");
_Static_assert(__builtin_offsetof(NativeLocationPermit,partyp)==24,"partyp ABI");
_Static_assert(__builtin_offsetof(NativeLocationPermit,partype)==32,"partype ABI");
_Static_assert(__builtin_offsetof(NativeLocationPermit,count)==40,"count ABI");
_Static_assert(__builtin_offsetof(NativeLocationPermit,actors)==48,"actors ABI");
static const unsigned char nativeLocationGuardBytes[]={NV189_VERIFY_032};
static unsigned char *nlNativeVerifiedBase(void){
 LibraryInfo d={0};P sym=dlsym(handle,"il2cpp_domain_get");if(!sym||!dladdr(sym,&d)||!d.base||(U)sym-(U)d.base!=0xc7e4b4)return 0;
 unsigned char *b=d.base;if(*(unsigned*)(b+0x100cdc0)!=0x14873b10u)return 0;
 for(U i=0;i<sizeof(nativeLocationGuardBytes);i++)if(b[0x31dba00+i]!=nativeLocationGuardBytes[i])return 0;return b;
}
static __attribute__((unused)) NativeLocationPermit *nlNativePermitSlot(void){unsigned char *b=nlNativeVerifiedBase();return b?(NativeLocationPermit*)(b+0x38f7900):0;}
static S nlScopeReason;
static BOOL nlNativeListExact(P list,NSArray *ids){
 if(!list||fault||strcmp(class_get_name(object_get_class(list)),"List`1")||val(list,"get_Count")!=(int)ids.count||fault)return NO;
 for(int j=0;j<(int)ids.count;j++){if(integer(invoke(list,"get_Item",1,(P[]){&j}))!=[ids[j]intValue]||fault)return NO;}return YES;
}
static __attribute__((unused)) BOOL nlNativePermitArm(P root,int id0,P mapExpected,P partyp,P partype,NSArray *actorRows){
 nlScopeReason=@"A01 root/world/permit input";
 if(!ready||!thread_current()||fault||slotLabLocked()||!inGame()||root!=field("root0")||id0<8||id0>98||(rootInt(root,"nowpos")!=id0&&rootInt(root,"nowpos")!=99&&(rootInt(root,"nowpos")<0||rootInt(root,"nowpos")>7))||saveTraceFlag(root,"onparty")||!storyArray(actorRows,0,8)||fault)return NO;
 nlScopeReason=@"A02 exact native image/empty permit";
 unsigned char *b=nlNativeVerifiedBase();NativeLocationPermit *s=b?(NativeLocationPermit*)(b+0x38f7900):0;if(!s||__atomic_load_n(&s->state,__ATOMIC_ACQUIRE)!=0)return NO;for(U j=0;j<sizeof(NativeLocationPermit);j++)if(((const unsigned char*)s)[j])return NO;
 P type=*(P*)(b+0x3415378);P statics=type?*(P*)((char*)type+0xb8):0;
 nlScopeReason=@"A03 original static actor list identities";
 if(!statics||!partyp||!partype||*(P*)((char*)statics+0x4a0)!=partyp||*(P*)((char*)statics+0x4b0)!=partype||field("partyp")!=partyp||field("partype")!=partype||fault)return NO;
 // The caller has already proved name and background lookup for the new ID, and prepared native lists.
 nlScopeReason=@"A04 scoped map/zero actors";
 // Native showmoveto resets partyevent at 100CA04/100CA08 before 100CDC0.
 // Only the original post-initialization ARM64 guard may require mode==-1.
 P bg=field("movebg");if(!mapExpected||bg!=mapExpected||fault)return NO;int *map=ints(mapExpected,id0+1);if(!nlRegAllowed(id0,-1)||actorRows.count||!map||array_length(bg)>99||fault)return NO;const int original[8]={20,21,24,24,24,24,22,23};for(int j=0;j<8;j++)if(map[j]!=original[j])return NO;if(map[id0]<20||map[id0]>24||!nlRegMap(bg))return NO;
 NSMutableArray *ids0=[NSMutableArray new];for(U j=0;j<actorRows.count;j++){
  NSArray *row=actorRows[j];int pid=0;if(!storyArray(row,2,2)||!storyInt(row[0],1,2147483647,&pid)||pid==king()||[ids0 containsObject:@(pid)]||!alive(pid)||![row[1]isEqual:speechKey(pid)]||fault)return NO;
  [ids0 addObject:@(pid)];}
 nlScopeReason=@"A05 exact empty native lists";
 if(!nlNativeListExact(partyp,ids0)||!nlNativeListExact(partype,@[])||fault)return NO;
 // Synchronous main-thread native entry: write immutable payload then publish state with release.
 s->id=(unsigned)id0;s->root=root;s->statics=statics;s->partyp=partyp;s->partype=partype;s->count=(unsigned)ids0.count;s->magic=0x4e4c5331u;
 for(U j=0;j<8;j++)s->actors[j]=j<ids0.count?[ids0[j]intValue]:0;
 nlScopeReason=@"A06 publish one permit";__atomic_store_n(&s->state,1,__ATOMIC_RELEASE);return __atomic_load_n(&s->state,__ATOMIC_ACQUIRE)==1;
}
static __attribute__((unused)) int nlNativePermitFinish(P root,int id0){
 NativeLocationPermit *s=nlNativePermitSlot();if(!s||!root||s->root!=root||s->id!=(unsigned)id0||s->magic!=0x4e4c5331u)return -1;
 // Caller has returned synchronously from showmoveto; it must still verify native scene receipt.
 unsigned state=__atomic_exchange_n(&s->state,0,__ATOMIC_ACQ_REL);s->id=s->count=s->magic=0;s->root=s->statics=s->partyp=s->partype=0;for(int j=0;j<8;j++)s->actors[j]=0;
 return state==2?1:0;
}

/* Actual 4B static reference setter receives raw managed object, not &object. */
typedef struct {P f,cls,statics;P *slot;} NLRefField;
typedef struct {void(*set)(P,P);void(*get)(P,P);P(*type)(P);P(*parent)(P);unsigned(*flags)(P);U(*off)(P);int(*code)(P);P(*from)(P);unsigned char(*isValue)(P);} NLRefABI;
static const unsigned char nlRefSig0[]={0xd2,0x75,0x1,0x14,0xfd,0x75,0x1,0x14};
static const unsigned char nlRefSig1[]={NV189_VERIFY_033};
static const unsigned char nlRefSig2[]={NV189_VERIFY_034};
static const unsigned char nlRefSig3[]={NV189_VERIFY_035};
static const unsigned char nlRefSig4[]={0x1,0x0,0x0,0xf9,0x0,0x89,0xf0,0x17};
static const unsigned char nlRefSig5[]={NV189_VERIFY_036};
static const unsigned char nlRefSig6[]={0x8,0x28,0x40,0xb9,0x0,0x7d,0x1f,0x53,0xc0,0x3,0x5f,0xd6};
static BOOL nlNativeRefABI(NLRefABI *a){
 if(!a)return NO;*a=(NLRefABI){0};unsigned char *b=nlNativeVerifiedBase();if(!b)return NO;
 for(U k=0;k<sizeof(nlRefSig0);k++)if(b[0xc7e700+k]!=nlRefSig0[k])return NO;
 for(U k=0;k<sizeof(nlRefSig1);k++)if(b[0xcdbe48+k]!=nlRefSig1[k])return NO;
 for(U k=0;k<sizeof(nlRefSig2);k++)if(b[0xcdbef8+k]!=nlRefSig2[k])return NO;
 for(U k=0;k<sizeof(nlRefSig3);k++)if(b[0xcdb654+k]!=nlRefSig3[k])return NO;
 for(U k=0;k<sizeof(nlRefSig4);k++)if(b[0xc82eec+k]!=nlRefSig4[k])return NO;
 for(U k=0;k<sizeof(nlRefSig5);k++)if(b[0x305809a+k]!=nlRefSig5[k])return NO;
 for(U k=0;k<sizeof(nlRefSig6);k++)if(b[0xc7dfcc+k]!=nlRefSig6[k])return NO;
#define NLREF_FN(field,sym,rva) do{P q=dlsym(handle,sym);if(!q||(U)q-(U)b!=(rva))return NO;a->field=(__typeof__(a->field))q;}while(0)
 NLREF_FN(set,"il2cpp_field_static_set_value",0xc7e704);
 NLREF_FN(get,"il2cpp_field_static_get_value",0xc7e700);
 NLREF_FN(type,"il2cpp_field_get_type",0xc7e6e8);
 NLREF_FN(parent,"il2cpp_field_get_parent",0xc7e6e0);
 NLREF_FN(flags,"il2cpp_field_get_flags",0xc7e6dc);
 NLREF_FN(off,"il2cpp_field_get_offset",0xc7e6e4);
 NLREF_FN(code,"il2cpp_type_get_type",0xc7e9e4);
 NLREF_FN(from,"il2cpp_class_from_type",0xc7e02c);
 NLREF_FN(isValue,"il2cpp_class_is_valuetype",0xc7dfcc);
#undef NLREF_FN
 return YES;
}
#define NL_OLD_LIST_MAX 256
typedef struct {unsigned oldRef[3],newRef[3];int id,templ;unsigned attempted,applied;BOOL nativeStarted;P ownerRoot,ownerDNS,ownerStatics,ownerBranch,classes[3];U ownerRun;int mapValues[99];int oldCount[2],oldItems[2][NL_OLD_LIST_MAX];} NLNativeObjects;
static const char *nlNativeObjectFields[3]={"movebg","partyp","partype"};
static const U nlNativeObjectOffsets[3]={0x3a0,0x4a0,0x4b0};
static const int nlNativeObjectCodes[3]={0x1d,0x15,0x15};
static const int nlOriginalMap[8]={20,21,24,24,24,24,22,23};
static BOOL nlNativeStaticOwner(NLNativeObjects *x,BOOL mapOnly){
 unsigned char *b=nlNativeVerifiedBase();P type=b?*(P*)(b+0x3415378):0,st=type?*(P*)((char*)type+0xb8):0;
 if(!x||!ready||!thread_current()||fault||!type||type!=dns||type!=x->ownerDNS||!st||st!=x->ownerStatics)return NO;
 return mapOnly||(!fault&&x->ownerRoot==field("root0")&&x->ownerRun==campaign&&x->ownerBranch==(__bridge P)privateGeneration&&!fault);
}
static BOOL nlNativeRefRead(NLNativeObjects *x,int j,BOOL mapOnly,NLRefField *f,P *out){
 if(!x||j<0||j>2||!f||!out||(mapOnly&&j!=0)||!nlNativeStaticOwner(x,mapOnly))return NO;
 *f=(NLRefField){0};*out=0;NLRefABI a={0};if(!nlNativeRefABI(&a))return NO;
 P fi=class_get_field_from_name(dns,nlNativeObjectFields[j]),t=fi?a.type(fi):0;
 // Exact original metadata types, attributes public static 0x16, and offsets.
 if(!fi||!t||a.parent(fi)!=dns||a.flags(fi)!=0x16||a.off(fi)!=nlNativeObjectOffsets[j]||a.code(t)!=nlNativeObjectCodes[j]||fault)return NO;
 P cls=a.from(t);if(!cls||a.isValue(cls)||(x->classes[j]&&x->classes[j]!=cls)||fault)return NO;
 P *slot=(P*)((char*)x->ownerStatics+nlNativeObjectOffsets[j]);P prior=*slot,readback=0;
 a.get(fi,&readback);
 if(fault||*slot!=prior||readback!=prior||!nlNativeStaticOwner(x,mapOnly))return NO;
 *f=(NLRefField){fi,cls,x->ownerStatics,slot};*out=prior;return YES;
}
static BOOL nlRegMap(P map){
 if(!nlRegReady())return NO;int *v=ints(map,99);if(!v||array_length(map)!=99||fault)return NO;
 int expected[99];for(int i=0;i<99;i++)expected[i]=i<8?nlOriginalMap[i]:-1;
 for(U j=0;j<nlRegRows.count;j++){NSArray *a=nlRegRows[j];expected[[a[0]intValue]]=nlOriginalMap[[a[4]intValue]];}
 for(int i=0;i<99;i++)if(v[i]!=expected[i])return NO;return !fault;
}
static BOOL nlNativeMapExact(P map,int size,int templ){
 int *v=ints(map,size);if(!v||array_length(map)!=(unsigned)size||fault)return NO;
 for(int i=0;i<size;i++)if(v[i]!=(i<8?nlOriginalMap[i]:nlOriginalMap[templ]))return NO;return !fault;
}
static BOOL nlNativeListSnapshot(P l,int *count,int *items,BOOL verify){
 if(!l||!count||!items||fault)return NO;
 int n=val(l,"get_Count");if(n<0||n>NL_OLD_LIST_MAX||fault||(verify&&n!=*count))return NO;if(!verify)*count=n;
 for(int j=0;j<n;j++){int v=integer(invoke(l,"get_Item",1,(P[]){&j}));if(fault||(verify&&items[j]!=v))return NO;if(!verify)items[j]=v;}
 return val(l,"get_Count")==n&&!fault;
}
static BOOL nlNativeKnown(P obj,P cls){return obj&&cls&&!fault&&object_get_class(obj)==cls&&!fault;}
static BOOL nlNativePreparedExact(NLNativeObjects *x){
 return x&&nlRegAllowed(x->id,x->templ)&&nlRegMap(managed(x->newRef[0]))&&nlNativeListExact(managed(x->newRef[1]),@[])&&nlNativeListExact(managed(x->newRef[2]),@[])&&!fault;
}
static BOOL nlNativeOwnedMapExact(NLNativeObjects *x,P map){int *v=ints(map,99);if(!x||!v||array_length(map)!=99||fault)return NO;for(int i=0;i<99;i++)if(v[i]!=x->mapValues[i])return NO;return !fault;}
static BOOL nlNativeOriginalObjectsExact(NLNativeObjects *x){
 if(!x||!nlNativeMapExact(managed(x->oldRef[0]),8,0))return NO;
 return nlNativeListSnapshot(managed(x->oldRef[1]),&x->oldCount[0],x->oldItems[0],YES)&&nlNativeListSnapshot(managed(x->oldRef[2]),&x->oldCount[1],x->oldItems[1],YES)&&!fault;
}
static BOOL nlNativeObjectsFree(NLNativeObjects *x){
 if(!x||x->attempted||x->applied)return NO;
 for(int j=0;j<3;j++){if(x->oldRef[j])gchandle_free(x->oldRef[j]);if(x->newRef[j])gchandle_free(x->newRef[j]);}*x=(NLNativeObjects){0};return YES;
}
static __attribute__((unused)) BOOL nlNativeObjectsPrepare(int id0,int template0,NSArray *rows,NLNativeObjects *x){
 nlScopeReason=@"P01 exact preparation input";
 if(!x||!ready||!thread_current()||fault||!nlRegAllowed(id0,template0)||template0<0||template0>7||!storyArray(rows,0,0)||x->oldRef[0]||x->newRef[0]||x->attempted||x->applied)return NO;
 unsigned char *b=nlNativeVerifiedBase();P type=b?*(P*)(b+0x3415378):0,st=type?*(P*)((char*)type+0xb8):0;
 x->ownerRoot=field("root0");x->ownerDNS=type;x->ownerStatics=st;x->ownerRun=campaign;x->ownerBranch=(__bridge P)privateGeneration;
 if(!x->ownerRoot||!x->ownerRun||!nlNativeStaticOwner(x,NO))goto fail;
 P old[3]={0};NLRefField f={0};
 for(int j=0;j<3;j++){nlScopeReason=fmt(@"P02-%d exact reference metadata/slot/getter",j);if(!nlNativeRefRead(x,j,NO,&f,&old[j])||!nlNativeKnown(old[j],f.cls))goto fail;x->classes[j]=f.cls;}
 nlScopeReason=@"P03 original map and exact actor lists";
 if(!nlNativeMapExact(old[0],8,0)||x->classes[1]!=x->classes[2]||!nlNativeListSnapshot(old[1],&x->oldCount[0],x->oldItems[0],NO)||!nlNativeListSnapshot(old[2],&x->oldCount[1],x->oldItems[1],NO))goto fail;
 nlScopeReason=@"P04 pin original objects";
 for(int j=0;j<3;j++){x->oldRef[j]=gchandle_new(old[j],0);if(!x->oldRef[j])goto fail;}
 nlScopeReason=@"P05 allocate exact extended map";
 P map=array_new(intClass,99);x->newRef[0]=map?gchandle_new(map,0):0;int *a=ints(map,99);
 if(!x->newRef[0]||!a||array_length(map)!=99||!nlNativeKnown(map,x->classes[0])||fault)goto fail;
 for(int j=0;j<99;j++)a[j]=j<8?nlOriginalMap[j]:-1;
 for(U j=0;j<nlRegRows.count;j++){NSArray *v=nlRegRows[j];a[[v[0]intValue]]=nlOriginalMap[[v[4]intValue]];}
 for(int j=1;j<3;j++){
  nlScopeReason=fmt(@"P06-%d allocate/pin list",j);P obj=object_new(x->classes[j]);x->newRef[j]=obj?gchandle_new(obj,0):0;
  if(!x->newRef[j]||!nlNativeKnown(obj,x->classes[j])||fault)goto fail;call(x->classes[j],obj,".ctor",0,0);
  nlScopeReason=fmt(@"P07-%d native constructor/count",j);if(fault||!nlNativeListExact(obj,@[]))goto fail;
 }
 x->id=id0;x->templ=template0;for(int j=0;j<99;j++)x->mapValues[j]=a[j];
 nlScopeReason=@"P08 complete temporary map/original snapshot and refs";
 if(!nlNativePreparedExact(x)||!nlNativeOriginalObjectsExact(x))goto fail;
 for(int j=0;j<3;j++){P current=0;if(!nlNativeRefRead(x,j,NO,&f,&current)||current!=managed(x->oldRef[j])||!nlNativeKnown(managed(x->newRef[j]),f.cls))goto fail;}
 nlScopeReason=@"P00 prepared";return YES;
fail:nlNativeObjectsFree(x);return NO;
}
/* Record every attempt before native GC setter. Never dereference unexpected raw pointer. */
static BOOL nlNativeStaticWrite(NLNativeObjects *x,int j,P expected,P wanted,BOOL mapOnly){
 NLRefField f={0};P current=0;NLRefABI a={0};
 if(!nlNativeRefRead(x,j,mapOnly,&f,&current)||current!=expected||!nlNativeKnown(wanted,f.cls)||!nlNativeRefABI(&a)||fault)return NO;
 x->attempted|=(1u<<j);
 a.set(f.f,wanted);
 NLRefField after={0};P now=0;
 return nlNativeRefRead(x,j,mapOnly,&after,&now)&&after.f==f.f&&after.slot==f.slot&&after.statics==f.statics&&now==wanted&&!fault;
}
/* Before dispatch, restore any attempted field of the same synchronous owner even
 * if the readback value is unexpected. After dispatch never overwrite unknown owner. */
static __attribute__((unused)) BOOL nlNativeObjectsRestore(NLNativeObjects *x){
 if(!x)return NO;BOOL ok=YES;S failure=nil;
 if(!nlNativeOriginalObjectsExact(x))return NO;
 for(int j=2;j>=0;j--){
  fault=0;NLRefField f={0};P cur=0,old=managed(x->oldRef[j]),fresh=managed(x->newRef[j]);unsigned bit=1u<<j;
  if(!nlNativeRefRead(x,j,NO,&f,&cur)||!nlNativeKnown(old,f.cls)||!nlNativeKnown(fresh,f.cls)){ok=NO;if(!failure)failure=fmt(@"W04-%d metadata/readback",j);continue;}
  if(cur==old){x->attempted&=~bit;x->applied&=~bit;continue;}
  if(!(x->attempted&bit)||(x->nativeStarted&&cur!=fresh)||!nlNativeStaticWrite(x,j,cur,old,NO)){
   ok=NO;if(!failure)failure=fmt(@"W04-%d restore ownership/readback",j);continue;}
  x->attempted&=~bit;x->applied&=~bit;
 }
 fault=0;
 for(int j=0;j<3;j++){NLRefField f={0};P cur=0;if(!nlNativeRefRead(x,j,NO,&f,&cur)||cur!=managed(x->oldRef[j])){ok=NO;if(!failure)failure=fmt(@"W05-%d final original identity",j);fault=0;}}
 if(!nlNativeOriginalObjectsExact(x))ok=NO;
 nlScopeReason=failure?:@"W00 all original fields verified";return ok&&!x->attempted&&!x->applied&&!fault;
}
static __attribute__((unused)) BOOL nlNativeObjectsPublish(NLNativeObjects *x){
 nlScopeReason=@"W01 exact static reference ABI";
 if(!x||x->attempted||x->applied||x->nativeStarted||!nlNativePreparedExact(x)||!nlNativeOriginalObjectsExact(x))return NO;
 for(int j=0;j<3;j++){NLRefField f={0};P cur=0;nlScopeReason=fmt(@"W02-%d exact prepublication reference",j);if(!nlNativeRefRead(x,j,NO,&f,&cur)||cur!=managed(x->oldRef[j])||!nlNativeKnown(managed(x->newRef[j]),f.cls))return NO;}
 for(int j=0;j<3;j++){
  nlScopeReason=fmt(@"W03-%d reference setter dual readback",j);
  if(!nlNativeStaticWrite(x,j,managed(x->oldRef[j]),managed(x->newRef[j]),NO)){
   S why=nlScopeReason;fault=0;BOOL restored=nlNativeObjectsRestore(x);nlScopeReason=fmt(@"%@ restore=%d %@",why,restored,nlScopeReason?:@"");return NO;}
  x->applied|=1u<<j;
 }
 if(!nlNativePreparedExact(x)){fault=0;BOOL restored=nlNativeObjectsRestore(x);nlScopeReason=fmt(@"W06 complete map/actor readback restore=%d %@",restored,nlScopeReason?:@"");return NO;}
 for(int j=0;j<3;j++){NLRefField f={0};P cur=0;if(!nlNativeRefRead(x,j,NO,&f,&cur)||cur!=managed(x->newRef[j])){
   fault=0;BOOL restored=nlNativeObjectsRestore(x);nlScopeReason=fmt(@"W07-%d final publication readback restore=%d %@",j,restored,nlScopeReason?:@"");return NO;}}
 return x->attempted==7&&x->applied==7&&!fault;
}
/* The host already confirmed a genuine original destination. Reclaim only
 * our exact immutable map; never overwrite original game's current actor lists. */
static BOOL nlNativeReleaseAfterOriginalMove(NLNativeObjects *x,BOOL mapOnly){
 if(!x||!x->nativeStarted)return NO;NLRefField f={0};P cur=0,old=managed(x->oldRef[0]),fresh=managed(x->newRef[0]);
 if(!nlNativeMapExact(old,8,0)||!nlNativeOwnedMapExact(x,fresh)||!nlNativeRefRead(x,0,mapOnly,&f,&cur))return NO;
 if(cur!=old){if(cur!=fresh||!(x->attempted&1)||!nlNativeStaticWrite(x,0,fresh,old,mapOnly))return NO;}
 if(!nlNativeRefRead(x,0,mapOnly,&f,&cur)||cur!=old||!nlNativeMapExact(cur,8,0))return NO;
 x->attempted&=~1u;x->applied&=~1u;
 if(!mapOnly){for(int j=1;j<3;j++){P val0=0;if(!nlNativeRefRead(x,j,NO,&f,&val0)||!val0)return NO;}}
 x->attempted=0;x->applied=0;return !fault;
}
