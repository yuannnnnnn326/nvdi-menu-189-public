#include "scene_gate.h"
static S jmReadReason;
static int jmNarratingAt=-1;
static int jmObservePlace(P r){
 jmReadReason=@"P01 游戏事务尚未结束";
 if(!r||fault||!inGame()||!campaign||privateFault||trialUIBlocked()||slotLabLocked()||studio||artPick||!ready||!thread_current()||UIApplication.sharedApplication.applicationState)return -1;
 if(val(r,"get_year")<1||king()<1||fault||saveTraceFlag(r,"onskip")!=0||saveTraceFlag(r,"onsave")!=0||saveTraceFlag(r,"onConfigSave")!=0||saveTraceFlag(r,"onparty")!=0||fault)return -1;
 jmReadReason=@"P02 教程、记录页或读取未就绪";
 if(logList()||fault||tutor()!=0||fault)return -1;
 const char *blocked[]={"Canvas1/config","Canvas1/info","Canvas/infotoface","Canvas1/punish","Canvas1/startgame","Canvas1/chooseking","Canvas1/gameend","Canvas1/yesorno","Canvas1/yesornowithrect","Canvas1/yesornowithbt","Canvas1/enterwithrect","Canvas1/enterwithbt","Canvas1/enterwithchild","Canvas/eventwithbt","Canvas1/blackevent","Canvas1/map","Canvas1/movelist","Canvas/applydetail","Canvas1/enter","Canvas1/helps","Canvas/helps","Canvas/gov","Canvas/gov1","Canvas/apply",0};
 for(int j=0;blocked[j];j++){
  if(find(blocked[j])||fault){jmReadReason=fmt(@"P03 暂停 · %s",blocked[j]);return -1;}
 }
 jmReadReason=@"P04 地点或场景背景未确认";
 if(!class_get_field_from_name(game,"nowpos")||fault)return -1;
 int actual=rootInt(r,"nowpos"),pal=saveTraceFlag(r,"onpal");
 BOOL moving=bdMailActive(find("Canvas/move")),top=bdMailActive(find("Canvas/top"));
 if(fault)return -1;
 P image=0;int loc=palaceNow(r,&image);
 if(!jmPositionValid(!fault,0,pal,moving,top,loc,actual,image!=0)){
  jmReadReason=fmt(@"P04 地点=%d 背景=%d 宫殿=%d 移动=%d 主页=%d",actual,loc,pal,moving,top);return -1;
 }
 jmReadReason=fmt(@"P00 %@",palaceName(loc));return loc;
}
static BOOL jmNarrationStable(P r){
 if(jmNarratingAt<0)return storyStable(r);
 return (jmNarratingAt<8||jmNarratingAt==99)&&jmObservePlace(r)==jmNarratingAt&&!fault;
}
