/* Existing canonical live NPC selection only. No generation, native RNG,
 * mutation, persistence, registration, or UI. Include after native_readonly_adapter.inc.
 * Choice seed is caller-owned and deterministic; numeric result is session-only. */
typedef enum {NRAS_ALL=0,NRAS_HOUGONG=1,NRAS_CIVIL_CENTRAL=2,NRAS_MILITARY_CENTRAL=3,NRAS_PLAIN_COMMONER=4,NRAS_ZONGSHI=5} NRASCategory;
typedef struct {NRAContext context; P liveList,persons; int category,poolCount,pid; BOOL valid;} NRASResult;
static P nrasExtraMethod(P cls,const char*owner,const char*name,int argc){
 static const NRAEvidence e[]={
  {"person","ishougong",0xf4f178,0,{244,79,190,169,253,123,1,169,253,67,0,145,243,3,0,170}},
  {"dns","getjobt",0xda9ffc,1,{250,103,187,169,248,95,1,169,246,87,2,169,244,79,3,169}},
  {"person","get_jobl",0xf3c3b4,0,{253,123,191,169,253,3,0,145,8,8,64,249,232,0,0,180}}
 };
 if(!cls||strcmp(class_get_name(cls),owner)||fault)return 0;unsigned char*b=nraBase();if(!b)return 0;
 for(U i=0;i<sizeof(e)/sizeof(e[0]);i++){if(strcmp(owner,e[i].cls)||strcmp(name,e[i].method)||(unsigned)argc!=e[i].argc)continue;
  P m=class_get_method_from_name(cls,name,argc);if(!m||*(P*)m!=b+e[i].rva||fault)return 0;
  for(unsigned j=0;j<16;j++)if(b[e[i].rva+j]!=e[i].prefix[j])return 0;return m;
 }return 0;
}
static BOOL nrasInt(P p,const char*name,BOOL extra,int *out){
 P cls=p?object_get_class(p):0;
 if(!(extra?nrasExtraMethod(cls,"person",name,0):nraMethod(cls,"person",name,0))||!out||fault)return NO;
 P v=unbox(invoke(p,name,0,0),"Int32");if(!v||fault)return NO;*out=*(int*)v;return YES;
}
static BOOL nrasBool(P p,const char*name,BOOL extra,BOOL *out){
 P cls=p?object_get_class(p):0;
 if(!(extra?nrasExtraMethod(cls,"person",name,0):nraMethod(cls,"person",name,0))||!out||fault)return NO;
 P v=unbox(invoke(p,name,0,0),"Boolean");if(!v||fault||*(unsigned char*)v>1)return NO;*out=(*(unsigned char*)v)!=0;return YES;
}
/* returns NO on evidence failure; eligible is independent. */
static BOOL nrasMatches(P p,int pid,int kind,BOOL *eligible){
 if(!p||!eligible||fault)return NO;*eligible=NO;
 int actual=0;BOOL live=NO,leave=NO;
 if(!nrasInt(p,"get_id",NO,&actual)||actual!=pid||!nrasBool(p,"get_live",NO,&live)||!nrasBool(p,"get_leave",NO,&leave))return NO;
 if(!live||leave)return YES;
 if(kind==NRAS_ALL){*eligible=YES;return YES;}
 if(kind==NRAS_HOUGONG)return nrasBool(p,"ishougong",YES,eligible);
 int job0=0,pjob0=0,jl=0;
 if(kind==NRAS_ZONGSHI){
  if(!nrasInt(p,"get_pjob",NO,&pjob0))return NO;
  P ar=field("zongshipjob");if(!ar||array_length(ar)!=10||fault)return NO;int*v=ints(ar,10);if(!v||fault)return NO;
  for(int i=0;i<10;i++)if(v[i]==pjob0)*eligible=YES;return !fault;
 }
 if(!nrasInt(p,"get_job",NO,&job0))return NO;
 if(kind==NRAS_PLAIN_COMMONER){
  if(!nrasInt(p,"get_pjob",NO,&pjob0)||!nrasInt(p,"get_jobl",YES,&jl))return NO;
  *eligible=job0==0&&pjob0==0&&jl==0;return YES;
 }
 if(kind!=NRAS_CIVIL_CENTRAL&&kind!=NRAS_MILITARY_CENTRAL)return NO;
 if(job0<11||job0>165)return YES;
 P ar=field("jobc");if(!ar||array_length(ar)!=12||fault||!nrasExtraMethod(dns,"dns","getjobt",1))return NO;
 P v=unbox(call(dns,0,"getjobt",1,(P[]){&job0}),"Int32");if(!v||fault)return NO;
 int group=*(int*)v;*eligible=kind==NRAS_CIVIL_CENTRAL?(group>=0&&group<=10):group==11;
 return YES;
}
/* Caller-provided seed, local splitmix64. Rejection sampler removes modulo bias. */
static BOOL nrasRandomIndex(unsigned long long seed,unsigned n,unsigned *out){
 if(!n||!out)return NO;unsigned long long lim=(0ULL-(unsigned long long)n)%n;
 for(unsigned i=0;i<16;i++){seed+=0x9e3779b97f4a7c15ULL;unsigned long long x=seed;x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;x=(x^(x>>27))*0x94d049bb133111ebULL;x^=x>>31;if(x>=lim){*out=(unsigned)(x%n);return YES;}}
 return NO;
}
/* Explicit ID (>0) or locally seeded selection (0). Result is an ephemeral
 * pointer + ID, root/run/ruler/year/month ticket; no raw pointer persistence.
 * Strictly reject changed or malformed source list; cap to existing 5000 bound. */
static __attribute__((used)) BOOL nrasSelect(NRAContext a,int kind,int explicitID,unsigned long long seed,NRASResult*out,S*why){
 if(!out||!why)return NO;*out=(NRASResult){0};*why=@"S01 scope";int saved=fault;fault=0;
 @try{
  if(!nraScope(a))return NO;
  *why=@"S02 category/id";if(kind<NRAS_ALL||kind>NRAS_ZONGSHI||explicitID<0||explicitID==a.king)return NO;
  *why=@"S03 native pool";P lives=field("liveperson"),persons=field("persons");
  if(!lives||!persons||fault||strcmp(class_get_name(object_get_class(lives)),"List`1")||strcmp(class_get_name(object_get_class(persons)),"Dictionary`2"))return NO;
  int hits=0;NSArray *snapshot=revLabList(lives,-1,&hits);int pc=val(persons,"get_Count");
  if(!snapshot||fault||pc<1||snapshot.count>(U)pc)return NO;
  NSMutableDictionary *seen=[NSMutableDictionary new];NSMutableArray *pool=[NSMutableArray new];
  *why=@"S04 invalid/duplicate canonical member";
  for(U row=0;row<snapshot.count;row++){NSNumber *id0=snapshot[row];
   int pid=id0.intValue;if(pid<=0||seen[id0]!=nil)return NO;seen[id0]=@1;
   if(pid==a.king||(explicitID&&pid!=explicitID))continue;
   P p=person(pid);if(!p||fault)return NO;
   BOOL eligible=NO;if(!nrasMatches(p,pid,kind,&eligible)||fault)return NO;
   if(eligible)[pool addObject:id0];
  }
  *why=@"S05 pool/world changed";
  NSArray *stable=revLabList(lives,-1,&hits);
  if(!stable||![stable isEqual:snapshot]||field("liveperson")!=lives||field("persons")!=persons||val(persons,"get_Count")!=pc||!nraScope(a)||fault)return NO;
  *why=explicitID?@"S05 explicit ID/category mismatch":@"S05 EMPTY";
  if(!pool.count||(explicitID&&pool.count!=1))return NO;
  NSArray *ordered=[pool sortedArrayUsingSelector:@selector(compare:)];unsigned choice=0;
  if(!explicitID&&!nrasRandomIndex(seed,(unsigned)ordered.count,&choice))return NO;
  int pid=[ordered[choice]intValue];P p=person(pid);BOOL eligible=NO;
  *why=@"S06 pool/world changed";
  NSArray *again=revLabList(lives,-1,&hits);
  if(!again||![again isEqual:snapshot]||field("liveperson")!=lives||field("persons")!=persons||val(persons,"get_Count")!=pc||!p||!nrasMatches(p,pid,kind,&eligible)||!eligible||!nraScope(a)||fault)return NO;
  NRAContext picked=a;picked.actor=p;picked.pid=pid;
  if(!nraScope(picked)||fault)return NO;
  *out=(NRASResult){picked,lives,persons,kind,(int)ordered.count,pid,YES};*why=@"S00 verified existing NPC";return YES;
 }@finally{fault=saved;}
}
static __attribute__((used)) BOOL nrasRevalidate(NRASResult s){
 if(!s.valid)return NO;int saved=fault;fault=0;BOOL eligible=NO,ok=NO;
 @try{
  if(!nraScope(s.context)||field("liveperson")!=s.liveList||field("persons")!=s.persons||s.pid!=s.context.pid||s.pid==s.context.king||fault)return NO;
  int hits=0;NSArray *rows=revLabList(s.liveList,s.pid,&hits);
  ok=rows&&hits==1&&nrasMatches(s.context.actor,s.pid,s.category,&eligible)&&eligible&&nraScope(s.context)&&!fault;return ok;
 }@finally{fault=saved;}
}
