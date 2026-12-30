#ifndef NATIVE_CURRENT_NPC_FILTER_H
#define NATIVE_CURRENT_NPC_FILTER_H
/* Data only: canonical existing NPC selection constraints. No player IDs,
 * category filters, native actions, random calls or data mutation. */
enum {NRC_SEX=1,NRC_MIN=2,NRC_MAX=4};
typedef struct {unsigned flags;int sex,ageMin,ageMax;} NRCFilter;
static int nrcFilterValid(NRCFilter f){
 if(f.flags&~7u)return 0;
 if((f.flags&NRC_SEX)?(f.sex!=3&&f.sex!=4):f.sex!=0)return 0;
 if((f.flags&NRC_MIN)?(f.ageMin<0||f.ageMin>200):f.ageMin!=0)return 0;
 if((f.flags&NRC_MAX)?(f.ageMax<0||f.ageMax>200):f.ageMax!=0)return 0;
 return (f.flags&(NRC_MIN|NRC_MAX))!=(NRC_MIN|NRC_MAX)||f.ageMin<=f.ageMax;
}
static int nrcFilterValues(NRCFilter f,int sex,int age){
 if(!nrcFilterValid(f))return 0;
 if((f.flags&NRC_SEX)&&sex!=f.sex)return 0;
 if((f.flags&(NRC_MIN|NRC_MAX))&&age<0)return 0;
 if((f.flags&NRC_MIN)&&age<f.ageMin)return 0;
 if((f.flags&NRC_MAX)&&age>f.ageMax)return 0;
 return 1;
}
#endif