// Read-only. Keep just array lengths, not row contents or addresses.
static void audit126(P root,int y,int m,BOOL open,BOOL detail){
 static U session,run;static int year,month,previous[10][64],count[10],priorHP[10],priorLive[10];static BOOL wasOpen;
 if(!root||!open||panel){wasOpen=NO;return;}
 int fresh=!wasOpen||session!=generalTraceSessionID||run!=campaign||year!=y||month!=m;
 if(fresh){for(int g=0;g<10;g++)count[g]=-1;session=generalTraceSessionID;run=campaign;year=y;month=m;}
 wasOpen=YES;
 int hp=val(root,"get_hp");P groups=field("apply");
 if(!groups||fault||array_object_header_size()!=32||strcmp(class_get_name(object_get_class(groups)),"List`1[]")||array_length(groups)<5||array_length(groups)>10){
  generalTraceNote(@"audit126.error",@"group layout or hp unavailable");wasOpen=NO;fault=0;return;
 }
 P tr=invoke(root,"get_transform",0,0),dialog=tr?childObj(tr,"applydetail"):0;
 BOOL visible=bdMailActive(dialog);P dt=visible?invoke(dialog,"get_transform",0,0):0;
 int mask=0;if(dt)for(int k=0;k<3&&!fault;k++)if(bdMailActive(childObj(dt,fmt(@"bt%d",k).UTF8String)))mask|=1<<k;
 generalTraceNote(@"audit126.page",fmt(@"open=1 detail=%d visible=%d controls=%d hp=%d valid=%d",detail,visible,mask,hp,!fault));fault=0;
 for(int g=0;g<(int)array_length(groups);g++){
  P list=((P*)((char*)groups+32))[g];S channel=fmt(@"audit126.g%d",g);
  if(!list||strcmp(class_get_name(object_get_class(list)),"List`1")){count[g]=-1;generalTraceNote(channel,@"no-list");continue;}
  int n=val(list,"get_Count"),live=0,changed=0,first=-1,shape[64]={0};
  if(n<0||n>20000||fault){fault=0;count[g]=-1;generalTraceNote(channel,@"count-failed");continue;}
  int cap=n<64?n:64;
  for(int i=0;i<cap;i++){
   P row=bdMailContent(list,i);if(fault)break;
   shape[i]=row?(int)array_length(row):0;if(shape[i]>0)live++;
  }
  if(fault){count[g]=-1;fault=0;generalTraceNote(channel,@"read-failed");continue;}
  int old=count[g];
  for(int i=0;i<64;i++){
   if(old>=0&&previous[g][i]!=shape[i]){changed++;if(first<0)first=i;}
   previous[g][i]=shape[i];
  }
  if(old<0||old!=n||changed||hp!=priorHP[g]){
   int hint=old>=0&&observed126(priorHP[g],hp,priorLive[g],live,changed,n>64||old>64);
   generalTraceNote(channel,fmt(@"rows=%d live=%d capped=%d firstChange=%d changed=%d hp=%d delta=%d oneLessAndCost=%d",n,live,n>64,first,changed,hp,old<0?0:hp-priorHP[g],hint));
  }
  count[g]=n;priorHP[g]=hp;priorLive[g]=live;
 }
}
