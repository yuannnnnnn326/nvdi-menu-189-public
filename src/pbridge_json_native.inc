
#include "pbridge_json.h"
@interface NSString(PBJSONString)
 -(instancetype)initWithData:(NSData*)data encoding:(U)encoding;
@end
/* Data-only input; caller must own bytes and scratch for duration. No auto
 * registration. Native caller must provide previously player-confirmed IDs. */
static __attribute__((used)) BOOL pbNativeStartJSON(PBState*s,PBNativeHost*h,PJParse*scratch,PJGraph*graph,NSData*bytes,PB64 session,const int*ids,int n){
 if(!s)return NO;*s=(PBState){.blocked=1};
 if(!bytes||bytes.length>PJ_MAX_BYTES||!bytes.bytes||!pjGraph(scratch,graph,bytes.bytes,(int)bytes.length))return NO;
 NSMutableArray*keys=[NSMutableArray new];for(int i=0;i<graph->plan.keys;i++){PJSlice k=graph->keys[i];NSData*d=[NSData dataWithBytes:graph->source+k.at length:k.len];S key=[[NSString alloc]initWithData:d encoding:4];if(!key||!pbNativeKind(key))return NO;[keys addObject:key];}
 if(!pbNativeStart(s,&graph->plan,h,session,keys,ids,n))return NO;
 for(int i=0;i<n;i++){PJSlice sl=graph->roles[i];if(sl.len!=7)continue;BOOL ruler=YES;for(int j=0;j<7;j++)if(graph->source[sl.at+j]!=(unsigned char)"emperor"[j])ruler=NO;if(!ruler)continue;NRAContext a=h->roles[i];if(a.pid!=a.king||a.pid!=king()||!nraScope(a)||fault){s->blocked=1;return NO;}h->rulerRole=i;}return YES;
}
