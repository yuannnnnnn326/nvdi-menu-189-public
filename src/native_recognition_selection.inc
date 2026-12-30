/* Category union + original acquaintance predicate. Selection occurs after the
 * entire canonical pool has been verified. No native RNG or state changes.
 * categoryMask uses 1u << NRASCategory (ALL must stand alone).
 * Empty pool is a successful scan returning NAKS_EMPTY, not a failure/default. */
typedef enum {NAKS_REJECT=0,NAKS_EMPTY=1,NAKS_SELECTED=2} NAKSelectStatus;
typedef struct {NRASResult selected;unsigned categoryMask;NAKnowResult recognition;} NAKSelectResult;
static BOOL nakUnionMatch(P actor,int pid,unsigned mask,BOOL*eligible){
 if(!eligible)return NO;*eligible=NO;BOOL liveEligible=NO;
 if(!nrasMatches(actor,pid,NRAS_ALL,&liveEligible))return NO;
 if(!liveEligible)return YES;
 if(mask==1u){*eligible=YES;return YES;}
 for(int category=1;category<=NRAS_ZONGSHI;category++){
  if(!(mask&(1u<<category)))continue;
  BOOL match=NO;if(!nrasMatches(actor,pid,category,&match))return NO;
  if(match){*eligible=YES;return YES;}
 }
 return !fault;
}
static BOOL nakInvokeVerified(P method,P cls,P actor,int otherID,BOOL*out){
 if(!method||!cls||!actor||object_get_class(actor)!=cls||!out||otherID<=0||fault)return NO;
 P arg[]={&otherID},exc=0;P b=runtime_invoke(method,actor,arg,&exc);
 if(exc){fault=3;return NO;}P raw=unbox(b,"Boolean");
 if(!raw||fault||*(unsigned char*)raw>1)return NO;*out=*(unsigned char*)raw!=0;return YES;
}
static __attribute__((used)) NAKSelectStatus nakSelectUnknown(NRAContext a,unsigned mask,unsigned long long seed,NAKSelectResult*out,S*why){
 if(!out||!why)return NAKS_REJECT;*out=(NAKSelectResult){0};*why=@"KS01 scope";int saved=fault;fault=0;
 @try{
  if(!nraScope(a))return NAKS_REJECT;
  *why=@"KS02 category mask";if(!mask||(mask&~63u)||((mask&1u)&&mask!=1u))return NAKS_REJECT;
  P ruler=person(a.king);int actual=0;BOOL living=NO;
  *why=@"KS03 ruler/evidence";
  if(!ruler||!nrasInt(ruler,"get_id",NO,&actual)||actual!=a.king||
  !nrasBool(ruler,"get_live",NO,&living)||!living||!nakEvidence(ruler)||fault)return NAKS_REJECT;
  P cls=object_get_class(ruler);
  static const unsigned char k[]={NV189_VERIFY_048};
  P knownMethod=nakMethod(cls,"person","checkknow",1,0xf5c5a8,k);if(!knownMethod)return NAKS_REJECT;
  P lives=field("liveperson"),persons=field("persons");*why=@"KS04 native pool";
  if(!lives||!persons||fault||strcmp(class_get_name(object_get_class(lives)),"List`1")||
  strcmp(class_get_name(object_get_class(persons)),"Dictionary`2"))return NAKS_REJECT;
  int hits=0,pc=val(persons,"get_Count");
  NSArray*before=revLabList(lives,-1,&hits);
  if(!before||fault||pc<1||before.count>(U)pc)return NAKS_REJECT;
  NSMutableDictionary*seen=[NSMutableDictionary new];NSMutableArray*pool=[NSMutableArray new];
  *why=@"KS05 invalid canonical member or original recognition";
  for(U i=0;i<before.count;i++){
   NSNumber*num=before[i];int pid=num.intValue;
   if(pid<=0||seen[num])return NAKS_REJECT;seen[num]=@1;
   if(pid==a.king)continue;
   P actor=person(pid);BOOL eligible=NO,rk=NO,nk=NO;
   if(!actor||object_get_class(actor)!=cls||!nakUnionMatch(actor,pid,mask,&eligible)||fault)return NAKS_REJECT;
   if(!eligible)continue;
   if(!nakInvokeVerified(knownMethod,cls,ruler,pid,&rk))return NAKS_REJECT;
   if(rk)continue;
   if(!nakInvokeVerified(knownMethod,cls,actor,a.king,&nk))return NAKS_REJECT;
   if(!nk)[pool addObject:num];
  }
  *why=@"KS06 pool/world changed";
  NSArray*again=revLabList(lives,-1,&hits);
  if(!again||![before isEqual:again]||field("liveperson")!=lives||field("persons")!=persons||
  val(persons,"get_Count")!=pc||!nraScope(a)||person(a.king)!=ruler||fault)return NAKS_REJECT;
  if(!pool.count){*why=@"KS00 EMPTY";return NAKS_EMPTY;}
  NSArray*ordered=[pool sortedArrayUsingSelector:@selector(compare:)];unsigned ix=0;
  if(!nrasRandomIndex(seed,(unsigned)ordered.count,&ix))return NAKS_REJECT;
  int id0=[ordered[ix]intValue];P actor=person(id0);BOOL matches=NO;
  if(!actor||!nakUnionMatch(actor,id0,mask,&matches)||!matches||fault)return NAKS_REJECT;
  NRAContext selected=a;selected.actor=actor;selected.pid=id0;
  NRASResult pick={selected,lives,persons,NRAS_ALL,(int)ordered.count,id0,YES};
  NAKnowResult rec;
  if(!nakRead(pick,&rec)||!rec.eligible||!nraScope(a)||fault)return NAKS_REJECT;
  *out=(NAKSelectResult){pick,mask,rec};
  *why=@"KS00 verified original unknown NPC";return NAKS_SELECTED;
 }@finally{fault=saved;}
}
/* Caller revalidates after each choice receipt, never reselects silently. */
static __attribute__((used)) BOOL nakRevalidateUnknown(NAKSelectResult s){
 int saved=fault;fault=0;BOOL match=NO;NAKnowResult now;
 @try{return s.selected.valid&&s.recognition.eligible&&s.categoryMask&&!(s.categoryMask&~63u)&&(!(s.categoryMask&1u)||s.categoryMask==1u)&&nrasRevalidate(s.selected)&&
 nakUnionMatch(s.selected.context.actor,s.selected.pid,s.categoryMask,&match)&&match&&
 nakRead(s.selected,&now)&&now.eligible&&!fault;}
 @finally{fault=saved;}
}
