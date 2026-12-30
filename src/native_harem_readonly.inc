/* Generic native harem count, read only. Subject is the verified current ruler,
 * not the story role anchor. All membership from the original getallwife.
 * Never treat a fault, absent index or invalid list as an empty harem. */
static BOOL nraHarem(NRAContext a,int*out,S*why){
 if(!out||!why)return NO;*out=-1;*why=@"H01 scope";int saved=fault;fault=0;
 @try{
  if(!nraScope(a))return NO;
  *why=@"H02 original ruler";P ruler=person(a.king);if(!ruler||fault||val(ruler,"get_id")!=a.king||fault)return NO;
  *why=@"H03 native method";unsigned char*b=nraBase();P m=dns?class_get_method_from_name(dns,"getallwife",0):0;
  static const unsigned char prefix[]={NV189_VERIFY_029};
  if(!b||!m||*(P*)m!=b+0xd943b0||fault)return NO;for(int i=0;i<16;i++)if(b[0xd943b0+i]!=prefix[i])return NO;
  *why=@"H04 original rank table";P ranks=field("wifepjob");if(!ranks||array_length(ranks)!=7||fault)return NO;
  int*rp=ints(ranks,7);const int expected[]={1,2,3,4,5,19,6};if(!rp||fault)return NO;
  for(int i=0;i<7;i++)if(rp[i]!=expected[i])return NO;
  *why=@"H05 native list";P list=call(dns,0,"getallwife",0,0);
  if(!list||fault||strcmp(class_get_name(object_get_class(list)),"List`1"))return NO;
  int count=val(list,"get_Count");if(fault||count<0||count>5000)return NO;
  NSMutableDictionary*seen=[NSMutableDictionary new];
  for(int j=0;j<count;j++){
   *why=@"H06 canonical member";int pid=rel(list,"get_Item",j);if(pid<=0||pid==a.king||seen[@(pid)]||fault)return NO;
   P p=person(pid);if(!p||fault||!nraMethod(object_get_class(p),"person","get_job",0)||!nraMethod(object_get_class(p),"person","get_pjob",0))return NO;
   int job=val(p,"get_job"),rank=val(p,"get_pjob");if(job==2||job==3||fault)return NO;
   BOOL valid=NO;for(int k=0;k<7;k++)if(rank==expected[k])valid=YES;if(!valid)return NO;seen[@(pid)]=@1;
  }
  *why=@"H07 final count/scope";if(val(list,"get_Count")!=count||fault||!nraScope(a)||person(a.king)!=ruler||fault)return NO;
  *out=count;*why=@"H00 exact original getallwife";return YES;
 }@finally{fault=saved;}
}
