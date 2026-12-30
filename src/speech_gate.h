#pragma once
static int spExtraIndex(int seq,int count){
 return count>0&&seq>=0&&!(seq%2)?(seq/2)%count:-1;
}
static inline int spConsumed(int sameActor,int sameNode,int sameSource,int sameOutput){
 return sameActor&&sameNode&&(sameSource||sameOutput);
}
static inline int spArea121(int area,int scene){
 if(area<1||area>3)return 0;
 if(area!=3&&scene==3)return 0;
 if(area==3&&scene==4)return 0;
 return area==1||scene<5||scene>10;
}
