static NSMutableArray *dtRows;
static BOOL dtOn;
static U dtSeq,dtLost;
static double dtStart;
static void dtLog(S tag,S detail){
 if(!dtOn)return;
 @try{
  double t=[NSDate.date timeIntervalSinceReferenceDate]-dtStart;
  if(t<0||t>=1800){dtOn=NO;tag=@"stop";detail=@"clock/timeout";}
  if(dtRows.count>=640){[dtRows removeObjectAtIndex:0];dtLost++;}
  [dtRows addObject:fmt(@"%lu +%.3f %@ %@",++dtSeq,t,tag,detail)];
 }@catch(id ex){dtOn=NO;}
}
#define DT(tag,...) do{if(dtOn)dtLog(@tag,fmt(__VA_ARGS__));}while(0)
