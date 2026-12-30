#pragma once
static inline int o123ill(int tagID){return (tagID>=13&&tagID<=17)||tagID==20;}
static inline int o123valid(int i,double value){
 return i>=0&&i<5&&value>=0&&value<=(i==4?3:100)&&(i<3||value==(int)value);
}
static inline int o123due(int active,int start,int period,int month,int y,int m,int done){
 return active&&start>0&&period>0&&y>=start&&month>=1&&month<=12&&m==month&&(y-start)%period==0&&done!=y;
}
static inline int o123accept(int white,int black,int anyWhite){return !black&&(!anyWhite||white);}

static inline int o124adult(int cat){return cat==3||cat==4;}
static inline int o124eligible(int cat,int ruler,int personal,int locked,int verified){
 return o124adult(cat)&&!ruler&&!personal&&(!locked||verified);
}
