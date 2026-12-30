#pragma once
// The exam is an active settlement page even when the general play screen is inactive.
static int examReady133(P *out){
 *out=0;
 if(fault||!ready||!thread_current()||trialUIBlocked()||slotLabLocked()||!campaign||
    privateFault||slotLabArm||slotLabLoading||dualBlocked||panel||studio||artPick||nativeMenuDialogActive())return 1;
 P r=field("root0");
 if(!r||fault||busy(r)||fault||!clear129()||fault)return 2;
 if(king()<1||fault||tutor()!=0||fault)return 3;
 int year=val(r,"get_year"),month=val(r,"get_month");
 if(fault||year<=0||month<1||month>12)return 4;
 if(find("Canvas1/startgame")||find("Canvas1/chooseking")||find("Canvas1/gameend")||fault)return 5;
 P page=examPage129(r);if(!page||fault)return 6;
 P tr=invoke(page,"get_transform",0,0);
 if(!tr||!bdMailActive(childObj(tr,"mask/content"))||fault)return 7;
 P list=list129(r,1);
 if(!list||fault||!valid129(0,val(list,"get_Count"),1)||fault)return 8;
 if(field("root0")!=r||examPage129(r)!=page||list129(r,1)!=list||fault)return 9;
 *out=r;return 0;
}
static int batchReady133(P *r,int exam){
 if(exam)return examReady133(r);
 return stateNow(r)==3&&clear129()&&!fault?0:10;
}
