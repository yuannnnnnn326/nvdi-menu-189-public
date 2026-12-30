/* Native recognition and observed roster diff. 3R isolated, unregistered.
 * Never claims prior physical meeting or forced NPC creation. No writes, native RNG,
 * save reads, persistence, hooks, actual profile data logging or selection side effects. */
typedef struct { BOOL npcKnowsRuler,rulerKnowsNPC,eligible; } NAKnowResult;
static P nakMethod(P cls,const char *owner,const char *name,int argc,unsigned rva,const unsigned char *prefix){
 unsigned char*b=nraBase();if(!cls||!b||fault||strcmp(class_get_name(cls),owner))return 0;
 P m=class_get_method_from_name(cls,name,argc);
 if(!m||*(P*)m!=b+rva||fault)return 0;
 for(int i=0;i<16;i++)if(b[rva+i]!=prefix[i])return 0;return m;
}
static BOOL nakEvidence(P actor){
 static const unsigned char k[]={NV189_VERIFY_046};
 static const unsigned char f[]={NV189_VERIFY_047};
 return actor&&nakMethod(object_get_class(actor),"person","checkknow",1,0xf5c5a8,k)&&
 nakMethod(dns,"dns","getfami",3,0xd9a510,f)&&
 nakMethod(dns,"dns","checken",2,0xda2768,k)&&
 nraMethod(object_get_class(actor),"person","getloyalty",1)&&!fault;
}
static BOOL nakOne(P actor,int other,BOOL*out){
 if(!out||!actor||other<=0||!nakEvidence(actor))return NO;
 P b=unbox(invoke(actor,"checkknow",1,(P[]){&other}),"Boolean");
 if(!b||fault||*(unsigned char*)b>1)return NO;
 *out=*(unsigned char*)b!=0;return YES;
}
/* Both directions false => original thinks no family/affinity/loyalty key.
 * A zero relationship value does NOT qualify if the original key exists. */
static __attribute__((used)) BOOL nakRead(NRASResult selected,NAKnowResult*out){
 if(!out)return NO;*out=(NAKnowResult){0};int saved=fault;fault=0;
 @try{
 if(!nrasRevalidate(selected)||!nraScope(selected.context))return NO;
 NRAContext c=selected.context;P ruler=person(c.king);int actual=0;
 BOOL eligible=NO,nk=NO,rk=NO;
 if(!ruler||ruler==c.actor||!nrasInt(ruler,"get_id",NO,&actual)||actual!=c.king||
 !nrasMatches(c.actor,c.pid,selected.category,&eligible)||!eligible||
 !nakOne(c.actor,c.king,&nk)||!nakOne(ruler,c.pid,&rk)||
 !nrasRevalidate(selected)||person(c.king)!=ruler||fault)return NO;
 *out=(NAKnowResult){nk,rk,!nk&&!rk};return YES;
 }@finally{fault=saved;}
}
/* Captures only numeric canonical/deceased/live membership in the current
 * memory session. The caller owns temporary arrays (no persistence).
 * A full previous persons and deadpersonstring key union avoids merely
 * interpreting a revived known ID as an unprecedented NPC. */
typedef struct {P root,ruler;U run;int king,year,month;} NAObservedRoster;
static NSArray*nakSortedPositiveUnique(NSArray *raw){
 if(!raw)return nil;NSArray *sorted=[raw sortedArrayUsingSelector:@selector(compare:)];
 int prev=0;for(U i=0;i<sorted.count;i++){int p=[sorted[i]intValue];if(p<=prev)return nil;prev=p;}return sorted;
}
static __attribute__((used)) BOOL nakCaptureRoster(NRAContext anchor,NAObservedRoster*out, NSArray **knownIDs,NSArray **liveIDs){
 if(!out||!knownIDs||!liveIDs)return NO;*out=(NAObservedRoster){0};*knownIDs=nil;*liveIDs=nil;int saved=fault;fault=0;
 @try{
 if(anchor.pid!=anchor.king||!nraScope(anchor)||!storyStable(anchor.root)||fault)return NO;
 P persons=field("persons"),dead=field("deadpersonstring"),live=field("liveperson");
 if(!persons||!dead||!live||fault||strcmp(class_get_name(object_get_class(persons)),"Dictionary`2")||
 strcmp(class_get_name(object_get_class(dead)),"Dictionary`2")||strcmp(class_get_name(object_get_class(live)),"List`1"))return NO;
 int hits=0;NSArray *p=nakSortedPositiveUnique(revLabKeys(persons,5000));
 NSArray *d=nakSortedPositiveUnique(revLabKeys(dead,20000));
 NSArray *l=nakSortedPositiveUnique(revLabList(live,-1,&hits));
 if(!p||!d||!l||!p.count||!l.count||fault)return NO;
 NSMutableDictionary*seen=[NSMutableDictionary new];
 for(U i=0;i<p.count;i++)seen[p[i]]=@1;
 for(U i=0;i<l.count;i++){
 int pid=[l[i]intValue];if(!seen[l[i]])return NO;P actor=person(pid);int realID=0;
 BOOL living=NO,leave=NO;if(!actor||!nrasInt(actor,"get_id",NO,&realID)||realID!=pid||
 !nrasBool(actor,"get_live",NO,&living)||!living||!nrasBool(actor,"get_leave",NO,&leave)||fault)return NO;
 }
 for(U i=0;i<d.count;i++)seen[d[i]]=@1;
 if(field("persons")!=persons||field("deadpersonstring")!=dead||field("liveperson")!=live||
 ![p isEqual:nakSortedPositiveUnique(revLabKeys(persons,5000))]||
 ![d isEqual:nakSortedPositiveUnique(revLabKeys(dead,20000))]||
 ![l isEqual:nakSortedPositiveUnique(revLabList(live,-1,&hits))]||!nraScope(anchor)||!storyStable(anchor.root)||fault)return NO;
 *knownIDs=[[seen allKeys] sortedArrayUsingSelector:@selector(compare:)];*liveIDs=l;
 *out=(NAObservedRoster){anchor.root,anchor.actor,anchor.run,anchor.king,anchor.year,anchor.month};return YES;
 }@finally{fault=saved;}
}
/* Call only after independently confirmed original month settlement.
 * Cross-campaign, skipped-month, backward-date or unknown receipt rejects.
 * Result is observed new canonical IDs, not evidence of previous history.
 * Never invoke generation, mutate roster, or consume original RNG. */
static __attribute__((used)) NSArray *nakObservedNew(NAObservedRoster prior,NSArray *knownBefore,NRAContext anchor, BOOL nativeMonthVerified){
 if(!nativeMonthVerified||!knownBefore||!knownBefore.count||prior.month<1||prior.month>12||prior.year<1)return nil;
 if(anchor.root!=prior.root||anchor.actor!=prior.ruler||anchor.run!=prior.run||anchor.king!=prior.king||
 anchor.year!=prior.year+(prior.month==12)||anchor.month!=(prior.month==12?1:prior.month+1))return nil;
 NAObservedRoster now;NSArray *knownAfter=nil,*liveAfter=nil;
 if(!nakCaptureRoster(anchor,&now,&knownAfter,&liveAfter))return nil;
 NSMutableDictionary *known=[NSMutableDictionary new];for(U i=0;i<knownBefore.count;i++)known[knownBefore[i]]=@1;
 NSMutableArray *added=[NSMutableArray new];
 for(U i=0;i<liveAfter.count;i++)if(!known[liveAfter[i]])[added addObject:liveAfter[i]];
 return added;
}
