
/* Fixed-game capability adapter: read only. No hooks, no registration, no
 * private/native save writes, no new UI. Caller passes explicit confirmed
 * current-session numeric NPC and object identity; never persists a raw pointer. */
#include "native_readonly_evidence.h"
typedef struct {P root,actor;U run;int king,year,month,pid;} NRAContext;
static unsigned char*nraBase(void){
 LibraryInfo d={0};P sym=dlsym(handle,"il2cpp_domain_get");
 if(!sym||!dladdr(sym,&d)||!d.base||(U)sym-(U)d.base!=0xc7e4b4)return 0;return d.base;
}
static P nraMethod(P cls,const char*owner,const char*name,int argc){
 if(!cls||!owner||!name||strcmp(class_get_name(cls),owner)||fault)return 0;
 unsigned char*b=nraBase();if(!b)return 0;
 for(U i=0;i<sizeof(nraEvidence)/sizeof(nraEvidence[0]);i++){const NRAEvidence*e=&nraEvidence[i];
  if(strcmp(owner,e->cls)||strcmp(name,e->method)||(unsigned)argc!=e->argc)continue;
  P m=class_get_method_from_name(cls,name,argc);if(!m||*(P*)m!=b+e->rva||fault)return 0;for(unsigned j=0;j<16;j++)if(b[e->rva+j]!=e->prefix[j])return 0;return m;
 }return 0;
}
static BOOL nraBaseIdentity(void){return nraMethod(dns,"dns","get_kingid",0)&&nraMethod(dns,"dns","checklive",1)&&nraMethod(game,"root","get_year",0)&&nraMethod(game,"root","get_month",0)&&!fault;}
static BOOL nraScope(NRAContext a){
 P r=0;if(!a.root||!a.actor||!a.run||!ready||!thread_current()||panel||studio||artPick||UIApplication.sharedApplication.applicationState||!nraBaseIdentity()||stateNow(&r)!=3||r!=a.root||campaign!=a.run||king()!=a.king||val(r,"get_year")!=a.year||val(r,"get_month")!=a.month||fault)return NO;
 P current=person(a.pid);if(!current||current!=a.actor||fault)return NO;
 return nraMethod(object_get_class(current),"person","get_id",0)&&nraMethod(object_get_class(current),"person","get_live",0)&&!fault;
}
static __attribute__((used)) BOOL nraCapture(int confirmedPID,NRAContext*out){
 if(!out||confirmedPID<=0)return NO;*out=(NRAContext){0};int saved=fault;fault=0;BOOL ok=NO;
 @try{
  P r=0;if(!nraBaseIdentity()||stateNow(&r)!=3||!r||fault)return NO;
  P p=person(confirmedPID);if(!p||fault)return NO;NRAContext a={r,p,campaign,king(),val(r,"get_year"),val(r,"get_month"),confirmedPID};
  if(a.year<1||a.month<1||a.month>12||!nraScope(a))return NO;*out=a;ok=YES;return YES;
 }@finally{fault=saved;if(!ok)*out=(NRAContext){0};}
}
/* root.nowpos is a last-selected destination, not an exhaustive scene
 * identity. Original showmain activates sysbt/bgimage/top/helpbt, hides
 * sysbt0/sysbt3 and loads bg/bg0. leaveparty calls showmain without setting
 * nowpos. Derive bookroom from the exact original UI only; never write it. */
static BOOL nraLocate(NRAContext a,int *raw,int *effective,S *why){
 if(!raw||!effective||!why)return NO;*raw=-1;*effective=-1;*why=@"L01 scope";
 if(!nraScope(a))return NO;
 *why=@"L02 native field accessor";
 P f=class_get_field_from_name(game,"nowpos");U(*offset)(P)=dlsym(handle,"il2cpp_field_get_offset");unsigned char*b=nraBase();
 if(!b||!offset||(U)offset-(U)b!=0xc7e6e4||!f||offset(f)!=0x170||fault)return NO;
 field_get_value(a.root,f,raw);*why=@"L03 nowpos read";if(fault)return NO;
 const char*blocked[]={"Canvas1/movelist","Canvas1/config","Canvas1/info","Canvas/infotoface","Canvas/gov","Canvas/gov1","Canvas/apply","Canvas/applydetail","Canvas1/yesorno","Canvas1/yesornowithbt","Canvas/eventwithbt","Canvas1/startgame","Canvas1/blackevent",0};
 for(int i=0;blocked[i];i++){P q=find(blocked[i]);if(fault){*why=fmt(@"L04 lookup %d",i);return NO;}BOOL active=bdMailActive(q);if(fault||active){*why=fmt(@"L05 blocked %d %s",i,blocked[i]);return NO;}}
 *why=@"L06 native root transform";P tr=invoke(a.root,"get_transform",0,0);if(!tr||fault)return NO;
 *why=@"L07 original bgimage";P imageObj=childObj(tr,"bgimage");if(!imageObj||fault||!bdMailActive(imageObj)||fault)return NO;
 *why=@"L08 original Image component";P image=component(imageObj,"Image");if(!image||fault)return NO;
 *why=@"L09 original sprite";P sprite=invoke(image,"get_sprite",0,0);if(!sprite||fault)return NO;
 *why=@"L10 sprite name";S bg=asText(invoke(sprite,"get_name",0,0));if(!bg||fault)return NO;
 *why=@"L11 original move object";P move=childObj(tr,"move");if(!move||fault)return NO;
 BOOL visible=bdMailActive(move);if(fault)return NO;
 if(!visible){
  *why=@"L12 bookroom sprite";if(![bg isEqual:@"bg0"])return NO;
  const char*names[]={"sysbt","sysbt0","sysbt3","top/helpbt"};
  const BOOL want[]={YES,NO,NO,YES};
  for(int i=0;i<4;i++){P obj=childObj(tr,names[i]);if(!obj||fault){*why=fmt(@"L13 bookroom marker object %d",i);return NO;}
   BOOL active=bdMailActive(obj);if(fault||active!=want[i]){*why=fmt(@"L14 bookroom marker state %d",i);return NO;}}
  *effective=99;
 }else{
  *why=@"L15 native destination range";if(*raw<0||*raw>7)return NO;
  *why=@"L16 native move map";P ar=field("movebg");const int want[8]={20,21,24,24,24,24,22,23};int*map=ints(ar,8);
  if(!map||array_length(ar)!=8||fault)return NO;for(int i=0;i<8;i++)if(map[i]!=want[i])return NO;
  *why=@"L17 native destination sprite";if(![bg isEqual:fmt(@"bg%d",map[*raw])]||fault)return NO;
  *effective=*raw;
 }
 *why=@"L18 final scope";if(!nraScope(a)||fault){*effective=-1;return NO;}
 *why=@"L00 verified";return YES;
}
/* Reads actual values only: no synthetic default result, no guessed keys. */
static __attribute__((used)) NSArray*nraRead(NRAContext a,S key){
 NSArray*result=nil;int saved=fault;fault=0;
 @try{
  if(!storyString(key,1,32)||!nraScope(a))return nil;
  if([key hasPrefix:@"pal:"]){
   int raw=-1,pos=-1;S why=nil;if(!nraLocate(a,&raw,&pos,&why))return nil;
   const int places[]={0,1,2,3,4,5,6,7,99};BOOL allowed=NO;for(int i=0;i<9;i++)if([key isEqual:fmt(@"pal:%d",places[i])])allowed=YES;if(!allowed)return nil;
   result=@[key,@"location_match",@(pos),@([key isEqual:fmt(@"pal:%d",pos)]?1:0)];
  }else if([key isEqual:@"attribute:date"]){result=@[key,@"calendar",@(a.year),@(a.month)];}
  else{
   struct {const char*key,*method;int kind,argc;} static const map[]={
    {"attribute:age","get_age",0,0},{"attribute:sex","get_sex",0,0},{"attribute:personality","get_cha",0,0},{"attribute:job","get_job",0,0},{"attribute:pjob","get_pjob",0,0},{"attribute:position","get_pos",0,0},{"attribute:partner","get_par",0,0},{"attribute:love","getlove",0,1},{"attribute:loyalty","getloyalty",0,1},{"attribute:politics","get_skill0",1,0},{"attribute:military","get_skill1",1,0},{"attribute:alive","get_live",2,0},{"attribute:leave","get_leave",2,0}
   };
   for(U i=0;i<sizeof(map)/sizeof(map[0]);i++){if(![key isEqual:fmt(@"%s",map[i].key)])continue;
    if(!nraMethod(object_get_class(a.actor),"person",map[i].method,map[i].argc))return nil;int k=a.king;
    P value=invoke(a.actor,map[i].method,map[i].argc,map[i].argc?(P[]){&k}:0);if(!value||fault)return nil;
    P raw=unbox(value,map[i].kind==1?"Single":map[i].kind==2?"Boolean":"Int32");if(!raw||fault)return nil;
    if(map[i].kind==1){float v=*(float*)raw;if(!(v>=-1000000.0f&&v<=1000000.0f))return nil;result=@[key,@"float",@((double)v)];}
    else if(map[i].kind==2){unsigned char v=*(unsigned char*)raw;if(v>1)return nil;result=@[key,@"bool",@((int)v)];}
    else result=@[key,@"int",@(*(int*)raw)];break;
   }
  }
  return result&&nraScope(a)&&!fault?result:nil;
 }@finally{fault=saved;}
}
