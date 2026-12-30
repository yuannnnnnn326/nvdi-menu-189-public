/* Optional in-memory crown trace. No save writes, new hooks, Unity setter, native render or new imports. */
static P childObj(P tr,const char *path);
typedef struct {double t;const char *tag;U a,b;int v,err;} CrownTraceEvent;
static CrownTraceEvent crownTraceEvents[1024];
static int crownTraceWrite,crownTraceCount,crownTraceDropped,crownTraceLock;
static BOOL crownTraceArmed;
static double crownTraceStart,crownTraceUntil,crownTraceNext,crownTraceHeartbeat,crownTraceRulesNext;
static U crownTraceSalt;
static P crownTraceTop;
static S crownTraceLast;
static NSMutableArray *crownTraceStates;
static int crownTracePNG=-1,crownTraceWear=-1,crownTraceEar=-1;
static void (*crownTraceLogger)(S,...);
static CrownTraceEvent crownTracePeriodic[12];
static U crownTraceToken(P p){U x=(U)p;if(!x)return 0;x^=crownTraceSalt;x^=x>>19;x*=1099511628211UL;x^=x>>23;return x;}
static void crownTraceEvent(const char *tag,P a,P b,int v){
 if(!crownTraceArmed)return;
 if(__atomic_exchange_n(&crownTraceLock,1,__ATOMIC_ACQUIRE))return;
 double now=[NSDate.date timeIntervalSinceReferenceDate];
 if(now>crownTraceUntil){crownTraceArmed=NO;__atomic_store_n(&crownTraceLock,0,__ATOMIC_RELEASE);return;}
 U x=crownTraceToken(a),y=crownTraceToken(b);
 const char *periodic[]={"HOLD.report","HOLD.same_owner","HOLD.hidden_same_owner","TICK.report","TICK.settlement","CROWN.callback","FOLLOW.12","FOLLOW.37","HOLD.crown_owner_mismatch","TICK.exit","HOLD.context",0};
 for(int i=0;periodic[i];i++)if(!strcmp(tag,periodic[i])){CrownTraceEvent *last=crownTracePeriodic+i;if(last->tag&&last->a==x&&last->b==y&&last->v==v&&last->err==fault&&now-last->t<5){__atomic_store_n(&crownTraceLock,0,__ATOMIC_RELEASE);return;}*last=(CrownTraceEvent){now,tag,x,y,v,fault};break;}
 if(crownTraceCount){CrownTraceEvent *last=&crownTraceEvents[(crownTraceWrite+1023)%1024];if(last->tag==tag&&last->a==x&&last->b==y&&last->v==v&&last->err==fault&&now-last->t<.28){__atomic_store_n(&crownTraceLock,0,__ATOMIC_RELEASE);return;}}
 crownTraceEvents[crownTraceWrite]=(CrownTraceEvent){now,tag,x,y,v,fault};crownTraceWrite=(crownTraceWrite+1)%1024;
 if(crownTraceCount<1024)crownTraceCount++;else crownTraceDropped++;
 __atomic_store_n(&crownTraceLock,0,__ATOMIC_RELEASE);
 if(crownTraceLogger)crownTraceLogger(@"ZZ-CROWN-TRACE t=%.3f %s a=%llx b=%llx v=%d err=%d",now,tag,(unsigned long long)x,(unsigned long long)y,v,fault);
}
static void crownTraceCallback(const char *tag,P img,P src,int pid){
 if(crownTraceArmed&&img&&(img==crownTraceTop||img==managed(crownImage)))crownTraceEvent(tag,img,src,pid);
}
static void crownTraceSample(void){
 if(!crownTraceArmed||UIApplication.sharedApplication.applicationState)return;double now=[NSDate.date timeIntervalSinceReferenceDate];
 if(now>crownTraceUntil){crownTraceArmed=NO;return;}
 if(now<crownTraceNext||!ready||!thread_current())return;crownTraceNext=now+.24;
 int saved=fault;fault=0;
 @try{
 P r=field("root0");int k=king();BOOL game0=inGame();int yy=-1,mm=-1,bs=-1,shown=-1;
 if(r&&!fault){yy=val(r,"get_year");mm=val(r,"get_month");bs=busy(r);P tr=invoke(r,"get_transform",0,0),report0=tr?childObj(tr,"alllog"):0;shown=report0?boolean(invoke(report0,"get_activeInHierarchy",0,0)):0;}int e0=fault;fault=0;
 P img=component(find("Canvas/top/face/Image"),"Image");crownTraceTop=img;P base=img?invoke(img,"get_sprite",0,0):0,active=img?invoke(img,"get_overrideSprite",0,0):0;
 P own=managed(crownImage),want=managed(crownSprite);int e1=fault;fault=0;
 P cache=field("faceCache"),entry=cache&&k>0&&boolean(invoke(cache,"ContainsKey",1,(P[]){&k}))?invoke(cache,"get_Item",1,(P[]){&k}):0;P source=entry?dataOf(entry,"Sprite"):0;
 int e2=fault;fault=0;U stamp=k>0?lookStamp(k):0;P face=k>0?faceOf(k):0;int *f=ints(face,19);U raw=0;if(f&&!fault){raw=1;for(U j=0;j<array_length(face)&&j<46;j++)raw=(raw^(unsigned)f[j])*1099511628211UL;}
 int e3=fault;fault=0;
 if(now>=crownTraceRulesNext&&k>0&&r){crownTraceRulesNext=now+.9;S key=speechKey(k);if(key&&!fault){NSArray *layers=layersOf(key),*wear=wearFor(k,key);S ear=earFor(k,key);if(!fault){crownTracePNG=(int)layers.count;crownTraceWear=(int)wear.count;crownTraceEar=ear.length?1:0;}}if(fault){crownTracePNG=crownTraceWear=crownTraceEar=-1;fault=0;}}
 S state=fmt(@"date=%d/%d game=%d busy=%d allLog=%d root=%llx campaign=%lu king=%d owner=%d/%d/%d looks=%d/%d/%d img=%llx bound=%llx base=%llx override=%llx want=%llx cacheEntry=%llx cacheBase=%llx match=%d/%d/%d face=%llx rawStamp=%llx look=%llx priorLook=%llx png=%d wear=%d ear=%d borrowed=%d blocked=%d tries=%d faults=%d/%d/%d/%d",yy,mm,game0,bs,shown,(unsigned long long)crownTraceToken(r),campaign,k,crownRoot==r,crownRun==campaign,crownPID==k,looksRoot==r,looksRun==campaign,looksKing==k,(unsigned long long)crownTraceToken(img),(unsigned long long)crownTraceToken(own),(unsigned long long)crownTraceToken(base),(unsigned long long)crownTraceToken(active),(unsigned long long)crownTraceToken(want),(unsigned long long)crownTraceToken(entry),(unsigned long long)crownTraceToken(source),img&&img==own,active&&active==want,base&&base==source,(unsigned long long)crownTraceToken(face),(unsigned long long)raw,(unsigned long long)stamp,(unsigned long long)crownStamp,crownTracePNG,crownTraceWear,crownTraceEar,crownBorrowed,crownBlocked,crownTries,e0,e1,e2,e3);
 if(![state isEqual:crownTraceLast]||now>=crownTraceHeartbeat){crownTraceLast=state;crownTraceHeartbeat=now+5;[crownTraceStates addObject:fmt(@"t=%.3f %@",now,state)];if(crownTraceLogger)crownTraceLogger(@"ZZ-CROWN-TRACE t=%.3f %@",now,state);if(crownTraceStates.count>512)[crownTraceStates removeObjectAtIndex:0];}
 }@catch(id e){}@finally{fault=saved;}
}
static void crownTraceBegin(void){
 crownTraceArmed=NO;crownTraceLogger=(void(*)(S,...))dlsym((P)-2,"NSLog");crownTraceWrite=crownTraceCount=crownTraceDropped=0;for(int i=0;i<12;i++)crownTracePeriodic[i]=(CrownTraceEvent){0};crownTraceStart=[NSDate.date timeIntervalSinceReferenceDate];crownTraceUntil=crownTraceStart+600;crownTraceSalt=(U)(crownTraceStart*1000000.0);crownTraceNext=crownTraceHeartbeat=crownTraceRulesNext=0;crownTraceLast=nil;crownTraceTop=0;crownTracePNG=crownTraceWear=crownTraceEar=-1;crownTraceStates=[NSMutableArray new];crownTraceArmed=YES;crownTraceEvent("BEGIN",0,0,0);crownTraceSample();
}
static S crownTraceCopy(void){
 crownTraceEvent("STOP",0,0,0);crownTraceArmed=NO;
 if(__atomic_exchange_n(&crownTraceLock,1,__ATOMIC_ACQUIRE))return @"采样正在收尾，请稍后再次复制。";
 NSMutableArray *out=[NSMutableArray new];[out addObject:fmt(@"ZZ-CROWN-TRACE-2S | absolute NSDate reference seconds (2001-01-01 UTC); started %.3f; report %@; event ring dropped=%d. Object IDs session-tokenized; no names, no saved data.",crownTraceStart,NSDate.date,crownTraceDropped)];
 for(U i=0;i<crownTraceStates.count;i++)[out addObject:crownTraceStates[i]];[out addObject:@"BRANCH EVENTS (oldest to newest)"];
 for(int j=0;j<crownTraceCount;j++){CrownTraceEvent e=crownTraceEvents[(crownTraceWrite+1024-crownTraceCount+j)%1024];[out addObject:fmt(@"t=%.3f %s a=%llx b=%llx arg=%d fault=%d",e.t,e.tag,(unsigned long long)e.a,(unsigned long long)e.b,e.v,e.err)];}
 S result=[out componentsJoinedByString:@"\n"];__atomic_store_n(&crownTraceLock,0,__ATOMIC_RELEASE);return result;
}
