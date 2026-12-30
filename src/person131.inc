#include "raw131.h"
static S k131(int i){return o124fields()[i];}
static S list131(NSArray *values,int b){
 NSMutableArray *ss=[NSMutableArray new];
 for(U i=0;i<values.count;i++)[ss addObject:b?([values[i]boolValue]?@"true":@"false"):fmt(@"%d",[values[i]intValue])];
 return fmt(@"[%@]",[ss componentsJoinedByString:@","]);
}
static S text131(id obj,int edit,S value){
 NSMutableArray *pairs=[NSMutableArray new];
 for(int j=0;j<19;j++){
  S k=k131(j);if(!obj[k])return nil;
  [pairs addObject:fmt(@"\"%@\":%@",k,(j==edit||((edit==2||edit==14)&&(j==2||j==14)))?value:list131(obj[k],j==1))];
 }
 return fmt(@"{%@}",[pairs componentsJoinedByString:@",\n"]);
}
static BOOL rawClass131(P p,const char *t){
 if(!p||fault)return NO;
 P cls=object_get_class(p);const char *c=cls?class_get_name(cls):0;
 return c&&!strcmp(c,t);
}
static NSArray *set131(P bucket){
 if(!rawClass131(bucket,"HashSet`1")||!intClass)return nil;
 int n=val(bucket,"get_Count");if(fault||n<0||n>50000)return nil;
 if(!n)return @[];
 P arr=array_new(intClass,n);int *ptr=ints(arr,n);if(!ptr)return nil;
 invoke(bucket,"CopyTo",1,(P[]){arr});
 if(fault||val(bucket,"get_Count")!=n||fault)return nil;
 NSMutableArray *values=[NSMutableArray new];for(int j=0;j<n;j++)[values addObject:@(ptr[j])];
 return values;
}
static id read131(P q,int pid,int *at){
 NSMutableDictionary *obj=[NSMutableDictionary new];
 if(!rawClass131(q,"person")||array_object_header_size()!=32)return nil;
 for(int j=0;j<19;j++){
  *at=j;if(j==14){obj[k131(j)]=obj[k131(2)];continue;}
  P b=dataOf(q,live131[j]);if(!b||fault)return nil;
  NSMutableArray *items=[NSMutableArray new];
  if(j<2){
   if(!rawClass131(b,j?"Boolean[]":"Int32[]"))return nil;
   U n=array_length(b);if(n<(j?1:4)||n>(j?64:256))return nil;
   if(!j){int *p=ints(b,4);if(!p||p[3]!=pid)return nil;for(U i=0;i<n;i++)[items addObject:@(p[i])];}
   else{unsigned char *p=(unsigned char*)b+32;for(U i=0;i<n;i++){if(p[i]>1)return nil;[items addObject:p[i]?@YES:@NO];}}
  }else if(j==2){
   if(!rawClass131(b,"List`1"))return nil;
   int n=val(b,"get_Count");if(fault||n<0||n>50000)return nil;
   for(int i=0;i<n;i++){int x=rel(b,"get_Item",i);if(fault)return nil;[items addObject:@(x)];}
  }else if(dict131(j)){
   if(!rawClass131(b,"Dictionary`2"))return nil;
   NSArray *keys=revLabKeys(b,50000);if(!keys||fault)return nil;
   obj[k131(j)]=keys;j++;
   for(U i=0;i<keys.count;i++){int x=rel(b,"get_Item",[keys[i]intValue]);if(fault)return nil;[items addObject:@(x)];}
  }else{
   NSArray *values=set131(b);if(!values)return nil;
   obj[k131(j)]=values;continue;
  }
  obj[k131(j)]=items;
 }
 return fault?nil:obj;
}
static id map131(id d,int i){
 NSArray *k=d[k131(i)],*v=dict131(i)?d[k131(i+1)]:nil;
 NSMutableDictionary *m=[NSMutableDictionary new];
 if(!k||(dict131(i)&&k.count!=v.count))return nil;
 for(U n=0;n<k.count;n++){if(m[k[n]])return nil;m[k[n]]=v?v[n]:@1;}
 return m;
}
static BOOL diff131(id a,id b,int i){
 if(i<3)return ![a[k131(i)]isEqual:b[k131(i)]];
 return ![map131(a,i)isEqual:map131(b,i)];
}
static BOOL agree131(id a,id b){
 if(!a||!b)return NO;
 for(int i=0;i<19;i++)if(live131[i]&&diff131(a,b,i))return NO;
 return YES;
}
static id checked131(int pid,id before,S text){
 const char *s=text.UTF8String;
 for(U i=0;i<text.length;i++)if(![text characterAtIndex:i])return nil;
 if(!text.length||text.length>262144||!s||[text dataUsingEncoding:4].length!=text.length||
    !parse131(s,pid,(int)[before[@"ni"]count],(int)[before[@"nb"]count]))return nil;
 id d=v4json([text dataUsingEncoding:4]);if(!slotPrivateDictionary(d))return nil;
 int alias=alias131([d[@"didsave"]isEqual:d[@"_s"]],![before[@"didsave"]isEqual:d[@"didsave"]],![before[@"_s"]isEqual:d[@"_s"]]);
 if(alias<0)return nil;
 if(alias)d=v4json([text131(d,2,list131(d[alias==1?@"didsave":@"_s"],0))dataUsingEncoding:4]);
 if(!d)return nil;
 for(int j=3;j<19;j++)if(live131[j]&&!map131(d,j))return nil;
 return d;
}
// Only touch changed groups. Keep collection objects and unrelated members intact.
static BOOL put131(P q,int pid,id desired,int j){
 P b=dataOf(q,live131[j]);NSArray *v=desired[k131(j)];
 if(!b||!v||fault)return NO;
 if(j<2){
  if(!rawClass131(b,j?"Boolean[]":"Int32[]")||array_length(b)!=v.count||array_object_header_size()!=32)return NO;
  if(!j){
   int *p=ints(b,4);if(!p||p[3]!=pid||[v[3]intValue]!=pid)return NO;
   for(U i=0;i<v.count;i++)if(i!=3)p[i]=[v[i]intValue];
  }else{
   unsigned char *p=(unsigned char*)b+32;
   for(U i=0;i<v.count;i++)p[i]=[v[i]boolValue]?1:0;
  }
 }else if(j==2){
  if(!rawClass131(b,"List`1"))return NO;
  int n=val(b,"get_Count");if(fault||n<0||n>50000)return NO;
  for(int i=n-1;i>=(int)v.count&&!fault;i--)invoke(b,"RemoveAt",1,(P[]){&i});
  for(int i=0;i<(int)v.count&&!fault;i++){
   int x=[v[i]intValue];
   if(i<n)invoke(b,"set_Item",2,(P[]){&i,&x});else invoke(b,"Add",1,(P[]){&x});
  }
 }else{
  BOOL dict=dict131(j);if(!rawClass131(b,dict?"Dictionary`2":"HashSet`1"))return NO;
  NSArray *keys=dict?revLabKeys(b,50000):set131(b);id m=map131(desired,j);
  if(!keys||!m||fault)return NO;
  for(U i=0;i<keys.count&&!fault;i++)if(!m[keys[i]]){
   int x=[keys[i]intValue];invoke(b,"Remove",1,(P[]){&x});
  }
  for(U i=0;i<v.count&&!fault;i++){
   int x=[v[i]intValue],y=[m[v[i]]intValue];
   if(dict)invoke(b,"set_Item",2,(P[]){&x,&y});
   else if(!boolean(invoke(b,"Contains",1,(P[]){&x}))&&!fault)invoke(b,"Add",1,(P[]){&x});
  }
 }
 return !fault;
}
typedef struct {P root,who;U run;int pid;} Owner131;
static BOOL owner131(Owner131 o,S branch,S key){
 return !fault&&!privateFault&&!slotLabArm&&!slotLabLoading&&!slotLabLocked()&&o.run&&campaign==o.run&&storySameBranch(branch,privateGeneration)&&permit()==o.root&&person(o.pid)==o.who&&[key isEqual:speechKey(o.pid)]&&!fault;
}
static void commit131(Owner131 o,S branch,S key,id prior,id after){
 int at=0;
 if(!owner131(o,branch,key)||!agree131(prior,read131(o.who,o.pid,&at))||fault||privateFault){
  report(@"JSON-131A",@"存档、人物或原值变化，未提交。请重新打开。");return;
 }
 unsigned mask=0;int failed=-1;BOOL ok=NO;
 @try{
  for(int j=0;j<19;j++)if(live131[j]&&diff131(prior,after,j)){
   failed=j;mask|=1u<<j;
   if(!put131(o.who,o.pid,after,j)||fault)break;
   failed=-1;
  }
  ok=failed<0&&!fault&&agree131(after,read131(o.who,o.pid,&at))&&!fault;
 }@catch(id exc){ok=NO;}
 if(ok){note(@"已应用，尚未存档。",^{card(o.pid);});return;}
 BOOL restored=NO;
 @try{
  fault=0;
  if(!privateFault&&campaign==o.run&&storySameBranch(branch,privateGeneration)&&field("root0")==o.root&&person(o.pid)==o.who&&!fault&&dataOf(o.who,"ni")&&!fault){
   for(int j=18;j>=0;j--)if(mask&(1u<<j)){fault=0;put131(o.who,o.pid,prior,j);}
   fault=0;restored=agree131(prior,read131(o.who,o.pid,&at))&&!fault;
  }
 }@catch(id exc){restored=NO;}
 fault=0;
 report(@"JSON-131B",fmt(@"%@ 未通过。%@",failed<0?@"提交后核对":k131(failed),restored?@"本次变更已恢复。":@"恢复未确认，请勿保存，重新读档。"));
}
@interface UIView(ZZRaw131)
@property(copy) S text;
@property(strong) UIFont *font;
@property(strong) UIColor *textColor;
@property N autocorrectionType;
@property N smartQuotesType;
@property N smartDashesType;
@end
static void edit131(S name,S content,void(^done)(S),Action cancel){
 Box b=box(name,@"可直接修改或粘贴整份 JSON。高风险操作，应用后随游戏存档保存。");if(!b)return;
 id (*get)(const char*)=dlsym((P)(long)-2,"objc_getClass");
 id cls=get?get("UITextView"):nil;
 UIView *area=cls?[cls new]:nil;
 if(!area){ask(name,@"粘贴完整 JSON",content,NO,done);return;}
 area.frame=(Rect){0,y,span,160};area.font=[UIFont systemFontOfSize:14 weight:0];
 area.backgroundColor=ink(0xffeed3,1);area.textColor=ink(0x4f1b11,1);
 area.smartQuotesType=area.smartDashesType=area.autocorrectionType=1;area.text=content;
 line(area,0xd5a060,5);[rows addSubview:area];y+=166;
 pairRow(@"复制",^{UIPasteboard.generalPasteboard.string=area.text?:@"";},@"应用",^{[panel endEditing:YES];done(area.text?:@"");});
 item(b,@"取消",cancel);finish();
}
static void draft131(Owner131 o,S branch,S key,id prior,S text){
 if(!owner131(o,branch,key)){report(@"JSON-131C",@"人物或存档已变化。");return;}
 edit131(@"人物 JSON",text,^(S next){
  id d=checked131(o.pid,prior,next);
  Action back=^{draft131(o,branch,key,prior,next);};
  if(!d){note(@"格式或数据不匹配，未写入。",back);return;}
  if(agree131(prior,d)){o124data(o.pid);return;}
  if(!owner131(o,branch,key)||busy(o.root)||fault){report(@"JSON-131C",@"人物、存档或游戏状态变化，未提交。");return;}
  commit131(o,branch,key,prior,d);
 },^{o124data(o.pid);});
}
static void open131(int pid,P r,P q,S branch,U run,S key){
 Owner131 o={r,q,run,pid};int at=0;
 if(!owner131(o,branch,key)){report(@"JSON-131C",@"人物或存档已变化。");return;}
 id data=read131(q,pid,&at);
 if(!data||fault){fault=0;report(@"JSON-131D",fmt(@"%@ 无法完整读取，未写入。",k131(at)));return;}
 S text=text131(data,-1,nil);
 if(!checked131(pid,data,text)){report(@"JSON-131E",@"当前数据不满足完整回读条件，未写入。");return;}
 draft131(o,branch,key,data,text);
}
