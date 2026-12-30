#include "rawface137.h"
// No sidecar. This session guard never replays, serializes or owns game objects.
static NSMutableDictionary *rfHolds137;
static U rfRun137;
static S rfBranch137;
static BOOL rawHeld137(int pid){
 if(!rfHolds137||rfRun137!=campaign||!storySameBranch(rfBranch137,privateGeneration))return NO;
 NSArray *row=rfHolds137[@(pid)];
 return row&&[row[0]unsignedLongValue]==(U)person(pid)&&[row[1]unsignedLongValue]==(U)rawFace137(pid)&&!fault;
}
static NSData *bytes137(P a,int pid){
 int *v=ints(a,1);if(!v||v[0]!=pid||fault)return nil;
 U n=array_length(a);if(n>((U)-1)/sizeof(int))return nil;
 return [NSData dataWithBytes:v length:n*sizeof(int)];
}
static BOOL writeFace137(P a,int pid,NSData *before,NSArray *src){
 int *v=ints(a,1);U n=before.length/sizeof(int);
 if(!v||!n||array_length(a)!=n||v[0]!=pid||fault||(src&&src.count!=n))return NO;
 if(src){for(U i=1;i<n;i++)v[i]=rfValue137(i,pid,[src[i]intValue]);}
 else memcpy(v,before.bytes,before.length);
 // Same in-memory face record update as the game. No slot save here.
 call(dns,0,"savenewface",1,(P[]){a});
 if(fault||rawFace137(pid)!=a||fault)return NO;
 P saved=field("saveface");if(!saved||fault||!asText(invoke(saved,"get_Item",1,(P[]){&pid})).length||fault)return NO;
 v=ints(a,1);if(!v||array_length(a)!=n||v[0]!=pid)return NO;
 if(!src)return [before isEqual:bytes137(a,pid)];
 for(U i=1;i<n;i++)if(v[i]!=[src[i]intValue])return NO;
 return !fault;
}
static void draftFace137(Owner131 o,S branch,S key,U token,NSData *before,S text){
 if(!owner131(o,branch,key)){report(@"JSON-F01",@"人物或存档已变化，请重新打开。");return;}
 edit131(@"外貌 JSON",text,^(S next){
  Action back=^{draftFace137(o,branch,key,token,before,next);};
  const char *raw=next.UTF8String;
  U n=before.length/sizeof(int),count=rfCount137(raw);
  U length=0;if(raw)while(raw[length])length++;
  if(!count||!raw||length!=next.length||[next dataUsingEncoding:4].length!=next.length){note(@"需要完整的 re 整数数组，未应用。",back);return;}
  if(count!=n){note(fmt(@"当前人物有 %lu 项，粘贴内容有 %lu 项。长度不一致，未应用。",n,count),back);return;}
  id (*get)(const char*)=dlsym((P)(long)-2,"objc_getClass");
  id cls=get?get("NSJSONSerialization"):nil;
  id doc=cls?[cls JSONObjectWithData:[next dataUsingEncoding:4] options:0 error:0]:nil;NSArray *src=doc[@"re"];
  if(!src||src.count!=n){note(@"无法完整读取数组，未应用。",back);return;}
  if(!owner131(o,branch,key)||busy(o.root)||fault){report(@"JSON-F02",@"人物或游戏状态变化，未应用。");return;}
  P a=rawFace137(o.pid);
  if(!a||(U)a!=token||![before isEqual:bytes137(a,o.pid)]||fault){report(@"JSON-F03",@"原外貌已变化，未应用。请重新打开。");return;}
  BOOL changed=NO;const int *old=before.bytes;
  for(U i=1;i<n;i++)if([src[i]intValue]!=old[i]){changed=YES;break;}
  if(!changed){o124data(o.pid);return;}
  BOOL ok=NO;
  @try{ok=writeFace137(a,o.pid,before,src);}@catch(id e){ok=NO;}
  if(!ok){
   fault=0;BOOL restored=NO;
   @try{if(owner131(o,branch,key)&&!busy(o.root)&&rawFace137(o.pid)==a&&!fault)restored=writeFace137(a,o.pid,before,nil);}@catch(id e){restored=NO;}
   fault=0;report(@"JSON-F04",restored?@"应用失败，原外貌已恢复。":@"未能确认恢复，请勿保存，重新读档。");return;
  }
  if(!rfHolds137||rfRun137!=campaign||!storySameBranch(rfBranch137,privateGeneration)){
   rfHolds137=[NSMutableDictionary new];rfRun137=campaign;rfBranch137=privateGeneration;
  }
  rfHolds137[@(o.pid)]=@[@((U)o.who),@(token)];
  invalidatePortrait137(o.pid);BOOL refreshFailed=fault!=0;fault=0;
  note(refreshFailed?@"数据已应用，头像刷新未确认。尚未存档。":@"已应用，尚未存档。",^{card(o.pid);});
 },^{o124data(o.pid);});
}
static void openFace137(Owner131 o,S branch,S key){
 if(!owner131(o,branch,key))return;
 P a=rawFace137(o.pid);NSData *before=bytes137(a,o.pid);
 if(!before||fault){fault=0;report(@"JSON-F05",@"没有可核对的外貌数组。");return;}
 NSMutableArray *values=[NSMutableArray new];const int *v=before.bytes;
 for(U i=0;i<before.length/sizeof(int);i++)[values addObject:@(v[i])];
 draftFace137(o,branch,key,(U)a,before,fmt(@"{\"re\":%@}",list131(values,0)));
}
