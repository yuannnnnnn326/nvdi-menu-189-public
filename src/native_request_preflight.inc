/* Read-only native request deterministic eligibility only.
 * Source: original shownext2 RID1330, dns.addapply RID660, checklive RID523.
 * No request creation, RNG, UI, native/sidecar writes, month advance or hooks.
 * Caller supplies explicitly confirmed current-session NRAContext.
 * No raw pointer or NPC ID in public diagnostic text. */
typedef enum {NRQ_INVALID=0,NRQ_REJECTED=1,NRQ_ELIGIBLE_NO_ROW=2,NRQ_EXISTING_EXACT=3} NRQResult;
static P nrqMethod(P cls,const char*owner,const char*name,int argc){
 static const NRAEvidence e[]={
 {"person","get_birthm",0xf3ba20,0,{253,123,191,169,253,3,0,145,8,8,64,249,232,0,0,180}},
 {"person","ismarried",0xf49d6c,1,{246,87,189,169,244,79,1,169,253,123,2,169,253,131,0,145}},
 {"person","bahu",0xf4b418,0,{253,123,191,169,253,3,0,145,8,16,64,249,232,1,0,180}},
 {"person","isjian",0xf4bea0,0,{253,123,191,169,253,3,0,145,8,8,64,249,72,1,0,180}},
 {"person","isfori",0xf3c1b0,1,{248,95,188,169,246,87,1,169,244,79,2,169,253,123,3,169}},
 {"person","ishougong",0xf4f178,0,{244,79,190,169,253,123,1,169,253,67,0,145,243,3,0,170}},
 {"mydicint","get_Item",0xee42c8,1,{246,87,189,169,244,79,1,169,253,123,2,169,253,131,0,145}}
 };
 if(!cls||!owner||!name||strcmp(class_get_name(cls),owner)||fault)return 0;
 unsigned char*b=nraBase();if(!b)return 0;
 for(U i=0;i<sizeof(e)/sizeof(e[0]);i++){
  if(strcmp(owner,e[i].cls)||strcmp(name,e[i].method)||(unsigned)argc!=e[i].argc)continue;
  P m=class_get_method_from_name(cls,name,argc);
  if(!m||*(P*)m!=b+e[i].rva||fault)return 0;
  for(unsigned j=0;j<16;j++)if(b[e[i].rva+j]!=e[i].prefix[j])return 0;
  return m;
 }return nraMethod(cls,owner,name,argc);
}
static P nrqField(P p,const char*owner,const char*name,unsigned expected,BOOL isStatic){
 P cls=isStatic?dns:(p?object_get_class(p):0);
 if(!cls||strcmp(class_get_name(cls),owner)||fault)return 0;
 P f=class_get_field_from_name(cls,name),obj=0;U(*offset)(P)=dlsym(handle,"il2cpp_field_get_offset");unsigned char*b=nraBase();
 if(!b||!offset||(U)offset-(U)b!=0xc7e6e4||!f||offset(f)!=expected||fault)return 0;
 if(isStatic)field_static_get_value(f,&obj);else field_get_value(p,f,&obj);
 return fault?0:obj;
}
static BOOL nrqBoolValue(P value,BOOL*out){
 P raw=unbox(value,"Boolean");if(!raw||!out||fault||*(unsigned char*)raw>1)return NO;*out=(*(unsigned char*)raw)!=0;return YES;
}
static BOOL nrqIntValue(P value,int*out){
 P raw=unbox(value,"Int32");if(!raw||!out||fault)return NO;*out=*(int*)raw;return YES;
}
static BOOL nrqBool(P p,const char*name,int argc,BOOL*out){
 unsigned char no=0;if(!p||!nrqMethod(object_get_class(p),"person",name,argc))return NO;
 return nrqBoolValue(invoke(p,name,argc,argc?(P[]){&no}:0),out);
}
static BOOL nrqInt(P p,const char*name,int argc,int arg,int*out){
 if(!p||!nrqMethod(object_get_class(p),"person",name,argc))return NO;
 return nrqIntValue(invoke(p,name,argc,argc?(P[]){&arg}:0),out);
}
static P nrqList(void){
 P ar=nrqField(0,"dns","apply",0xd8,YES);if(!ar||fault||array_object_header_size()!=32||strcmp(class_get_name(object_get_class(ar)),"List`1[]")||array_length(ar)<5||array_length(ar)>10)return 0;
 P list=((P*)((char*)ar+32))[3];return list&&!fault&&!strcmp(class_get_name(object_get_class(list)),"List`1")&&feastGroup()==list?list:0;
}
/* Strict read-only full row snapshot (includes row object identity), one exact
 * [1,pid] maximum. Different subtype rows remain intact and irrelevant. */
static NSArray*nrqSnapshot(P list,int pid,int*matches,S*why){
 *matches=0;NSArray*rows=feastSnapshot(list);
 if(!rows||fault||nrqList()!=list)return nil;
 for(U i=0;i<rows.count;i++){NSArray*row=rows[i];
  if(![row isKindOfClass:NSArray.class]||row.count!=2||![row[1] isKindOfClass:NSArray.class])return nil;
  NSArray*v=row[1];if(!v.count)continue;
  if(v.count<2||v.count>64)return nil;
  if([v[0]intValue]==1&&[v[1]intValue]==pid){
   if(v.count!=2||++*matches>1){*why=@"RQ05 malformed/duplicate exact original request";return nil;}
  }
 }
 return !fault?rows:nil;
}
/* Return a stable reason for first failed deterministic original gate.
 * Extra conservative private restriction age>=18; native shownext2 asks >=5
 * and native addapply imposes >=10. Native birth-month branch and RNG excluded. */
static int nrqGates(NRAContext a,S*why){
 int pid=a.pid,k=a.king,v=0,m=0;BOOL b=NO;P target=a.actor,actor=person(k);*why=@"RQ06 ruler/identity";
 if(pid<=0||pid==k||!target||!actor||person(pid)!=target||fault||!nrqInt(actor,"get_id",0,0,&v)||v!=k||!nrqInt(target,"get_id",0,0,&v)||v!=pid)return -1;
 *why=@"RQ07 original checklive read";
 if(!nrqMethod(dns,"dns","checklive",1)||!nrqBoolValue(call(dns,0,"checklive",1,(P[]){&pid}),&b))return -1;
 if(!b){*why=@"RQ08 original checklive false";return 0;}
 *why=@"RQ09 age read";if(!nrqInt(target,"get_age",0,0,&v))return -1;
 if(v<18){*why=@"RQ10 outside conservative adult scope";return 0;}
 *why=@"RQ11 original ruler relove read";
 P rl=nrqField(actor,"person","relove",0x88,NO);
 if(!rl||strcmp(class_get_name(object_get_class(rl)),"Dictionary`2")||!nrqBoolValue(invoke(rl,"ContainsKey",1,(P[]){&pid}),&b))return -1;
 if(!b){*why=@"RQ12 no native relove entry";return 0;}
 if(!nrqIntValue(invoke(rl,"get_Item",1,(P[]){&pid}),&v))return -1;
 if(v<70){*why=@"RQ13 native relove below threshold";return 0;}
 *why=@"RQ14 loyalty read";if(!nrqInt(target,"getloyalty",1,k,&v))return -1;
 if(v<1){*why=@"RQ15 original loyalty below threshold";return 0;}
 *why=@"RQ16 calendar/birthday read";
 P d=nrqField(0,"dns","ints",0x110,YES),key=string_new("month");
 if(!d||!key||!nrqMethod(object_get_class(d),"mydicint","get_Item",1)||!nrqIntValue(invoke(d,"get_Item",1,(P[]){key}),&m)||m!=a.month||!nrqInt(actor,"get_birthm",0,0,&v)||v<1||v>12)return -1;
 if(m==v){*why=@"RQ17 original birthday branch excluded";return 0;}
 *why=@"RQ18 original flags read";int flag5=5;P f=nrqField(target,"person","flags",0x58,NO);
 if(!f||!nrqBoolValue(invoke(f,"Contains",1,(P[]){&flag5}),&b))return -1;
 if(!b){*why=@"RQ19 original flag 5 absent";return 0;}
 struct {const char*name;int argc;S read,denied;} checks[]={
 {"ismarried",1,@"RQ20 married read",@"RQ21 already married"},
 {"bahu",0,@"RQ22 bahu read",@"RQ23 native bahu gate"},
 {"isjian",0,@"RQ24 isjian read",@"RQ25 native isjian gate"},
 {"isfori",1,@"RQ26 foreign read",@"RQ27 native foreign gate"},
 {"ishougong",0,@"RQ28 harem read",@"RQ29 already harem"}
 };
 for(unsigned i=0;i<sizeof(checks)/sizeof(checks[0]);i++){
  *why=checks[i].read;if(!nrqBool(target,checks[i].name,checks[i].argc,&b))return -1;
  if(b){*why=checks[i].denied;return 0;}
 }
 *why=@"RQ30 job read";if(!nrqInt(target,"get_job",0,0,&v))return -1;
 if(v==9){*why=@"RQ31 original job gate";return 0;}
 *why=@"RQ32 pjob read";if(!nrqInt(target,"get_pjob",0,0,&v))return -1;
 if(v<0){*why=@"RQ33 original pjob gate";return 0;}
 *why=@"RQ34 partner read";if(!nrqInt(target,"get_par",0,0,&v))return -1;
 if(v==k){*why=@"RQ35 already ruler partner";return 0;}
 *why=@"RQ00 deterministic eligibility only; native RNG not executed";return !fault?1:-1;
}
static __attribute__((used)) NRQResult nrqPreflight(NRAContext a,S*why){
 if(!why)return NRQ_INVALID;*why=@"RQ01 invalid scope";int saved=fault;fault=0;
 @try{
  if(!nraScope(a)||a.pid==a.king||!nraMethod(dns,"dns","checklive",1))return NRQ_INVALID;
  *why=@"RQ02 original request list";P list=nrqList();if(!list)return NRQ_INVALID;
  int count=0,count2=0;*why=@"RQ03 malformed original request list";NSArray*first=nrqSnapshot(list,a.pid,&count,why);if(!first)return NRQ_INVALID;
  S reason=nil,reason2=nil;int eligible=nrqGates(a,&reason);if(eligible<0||fault){*why=reason;return NRQ_INVALID;}
  *why=@"RQ04 original scope/list changed";
  NSArray*second=nrqSnapshot(list,a.pid,&count2,why);
  if(!second||![first isEqual:second]||count!=count2||nrqList()!=list||!nraScope(a)||fault)return NRQ_INVALID;
  int again=nrqGates(a,&reason2);if(again!=eligible||![reason2 isEqual:reason]||!nraScope(a)||nrqList()!=list||fault)return NRQ_INVALID;
  int count3=0;NSArray*third=nrqSnapshot(list,a.pid,&count3,why);if(!third||![first isEqual:third]||count3!=count||!nraScope(a)||nrqList()!=list||fault)return NRQ_INVALID;
  if(count==1){*why=eligible?@"RQ36 exact existing native row; deterministic gates pass":reason;return NRQ_EXISTING_EXACT;}
  *why=reason;return eligible?NRQ_ELIGIBLE_NO_ROW:NRQ_REJECTED;
 }@finally{fault=saved;}
}
