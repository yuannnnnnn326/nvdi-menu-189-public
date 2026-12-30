// Normalize a copy only. On disk every slot retains its original run and payload.
static NSArray *archive147(NSArray *a){
 if(!campaign||![a isKindOfClass:[NSArray class]]||!slotLabModern(a))return nil;
 for(int i=1;i<=6;i++)if(i!=3&&i!=5&&![a[i]isKindOfClass:[NSNumber class]])return nil;
 U src=[a[4]unsignedLongValue],dst=campaign;
 if(!src||src>2147483647||[a[1]intValue]<1||[a[2]intValue]<1||[a[2]intValue]>12||[a[6]intValue]<1||
 ![a[3]isKindOfClass:[NSString class]]||[a[3]length]>128||![a[5]isKindOfClass:[NSString class]]||[a[5]length]>80||
 ![a[7]isKindOfClass:[NSString class]]||![a[11]isKindOfClass:[NSArray class]]||![a[11]count]||[a[11]count]>100000||!slotPrivateDictionary(a[8]))return nil;
 NSArray *names=[a[8]allKeys];if(names.count>4096)return nil;
 for(U i=0;i<names.count;i++)if(![names[i]isKindOfClass:[NSString class]]||![a[8][names[i]]isKindOfClass:[NSData class]])return nil;
 for(U i=0;i<[a[11]count];i++)if(![a[11][i]isKindOfClass:[NSNumber class]])return nil;
 // Validation is synchronous on the menu thread. Only the namespace validators use this scope.
 @try{campaign=src;if(slotCheck143(a))return nil;}@finally{campaign=dst;}
 NSMutableDictionary *prefs=[NSMutableDictionary new],*arts=[NSMutableDictionary new];
 NSArray *keys=[a[9]allKeys];S prefix=fmt(@"ZZRun%lu/",src);
 for(U i=0;i<keys.count;i++){
  S key=keys[i];if(![key hasPrefix:prefix])return nil;
  prefs[setting([key substringFromIndex:prefix.length])]=a[9][key];
 }
 keys=[a[10]allKeys];
 NSArray *patterns=@[@"ZZRun%lu-Art-",@"ZZNativeWear-%lu-",@"ZZRun%lu-Palace-",@"ZouFacePlan-%lu-"];
 for(U i=0;i<keys.count;i++){
  S key=keys[i],out=nil;
  for(U j=0;j<patterns.count;j++){S p=fmt(patterns[j],src);if([key hasPrefix:p]){out=fmt(@"%@%@",fmt(patterns[j],dst),[key substringFromIndex:p.length]);break;}}
  if(!out||arts[out])return nil;arts[out]=a[10][key];
 }
 // Retain every target value, including an absent or disabled season.
 if(src==dst)return a;
 if(prefs.allKeys.count!=[a[9]allKeys].count||arts.allKeys.count!=[a[10]allKeys].count)return nil;
 NSMutableDictionary *digest=dualPrivateManifest(prefs,arts);if(!digest)return nil;
 NSMutableArray *out=[NSMutableArray arrayWithArray:a];
 [out removeObjectAtIndex:4];[out insertObject:@(dst) atIndex:4];
 [out removeObjectAtIndex:9];[out insertObject:prefs atIndex:9];
 [out removeObjectAtIndex:10];[out insertObject:arts atIndex:10];
 [out removeObjectAtIndex:13];[out insertObject:digest atIndex:13];
 return slotCheck143(out)?nil:[out copy];
}
static Class dssFoundationClass(const char*name);
@interface NSURL:NSObject
+(instancetype)fileURLWithPath:(S)path;
-(S)path;
@end
@interface UIDocumentPickerViewController(Transfer145)
#include "transfer148.inc"
