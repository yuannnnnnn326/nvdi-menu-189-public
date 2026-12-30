#pragma once
#include "ordinary123.h"
typedef struct {unsigned char mode[4097]; unsigned short values[4097]; int max,white,used,count;} Pool130;
static inline int add130(Pool130 *p,int id,int mode){
 if(id<0||id>p->max||id>4096||(mode!=1&&mode!=2)||p->mode[id])return 0;
 p->mode[id]=(unsigned char)mode;p->used=1;if(mode==1)p->white=1;return 1;
}
static inline int allowed130(const Pool130 *p,int id){
 return id>=0&&id<=p->max&&id<=4096&&o123accept(p->mode[id]==1,p->mode[id]==2,p->white);
}
static inline int seal130(Pool130 *p){
 if(p->max<0||p->max>4096)return 0;
 p->count=0;for(int j=0;j<=p->max;j++)if(allowed130(p,j))p->values[p->count++]=(unsigned short)j;
 return p->count>0;
}
static inline int preset130(const Pool130 *p,unsigned pid,int sex,int slot){
 if(!p->used||!p->count)return -1;
 unsigned x=pid*2654435761u+(unsigned)slot*2246822519u+(unsigned)sex;
 x^=x>>16;x*=0x7feb352du;x^=x>>15;
 return p->values[x%(unsigned)p->count];
}
static inline int choose130(const Pool130 *p,int current,int preset){
 if(!p->used||allowed130(p,current))return current;
 return allowed130(p,preset)?preset:-1;
}
static inline int stage130(int cat,int live,int ruler,int waiting,int personal){
 if(!live||ruler||personal)return 0;
 if(waiting)return 3;
 if(o124adult(cat))return 2;
 return (cat==1||cat==2||cat==5||cat==6)?1:0;
}
