#ifndef PRIVATE_ROLE_ENVELOPE_H
#define PRIVATE_ROLE_ENVELOPE_H
/* Strict DATA ONLY outer envelope, original graph bytes inside. No actual IDs,
 * names, seed, executable native methods or automatic deployment. */
#include "pbridge_json.h"
#include "native_current_npc_filter.h"
#define PRE_MAX_BYTES 262144
#define PRE_MAX_ROLES 4
enum {PRE_MANUAL=0,PRE_RANDOM_ALL=1,PRE_RANDOM_CATEGORIES=2,PRE_CURRENT_RULER=3};
typedef struct {char role[65];int mode;unsigned categoryMask;NRCFilter filter;} PRERole;
typedef struct {int count;PRERole item[PRE_MAX_ROLES];} PREConfig;
static int preHex4(const unsigned char*s,int n,int*i){
 if(*i<0||*i>n-4)return -1;int v=0;for(int k=0;k<4;k++){int x=pjHex(s[(*i)++]);if(x<0)return -1;v=v*16+x;}return v;
}
static int preByte(unsigned char*out,int cap,int*used,unsigned x){if(*used>=cap)return 0;out[(*used)++]=(unsigned char)x;return 1;}
static int preString(const unsigned char*s,int n,unsigned char*out,int cap,int*used){
 int w=0;for(int i=0;i<n;){unsigned c=s[i++];
  if(c!='\\'){if(!preByte(out,cap,&w,c))return 0;continue;}
  if(i>=n)return 0;c=s[i++];
  if(c=='u'){
   int a=preHex4(s,n,&i);if(a<=0)return 0;unsigned x=(unsigned)a;
   if(x>=0xd800&&x<=0xdbff){if(i>n-2||s[i++]!='\\'||s[i++]!='u')return 0;int b=preHex4(s,n,&i);if(b<0xdc00||b>0xdfff)return 0;x=0x10000+((x-0xd800)<<10)+((unsigned)b-0xdc00);}
   else if(x>=0xdc00&&x<=0xdfff)return 0;
   if(x<128){if(!preByte(out,cap,&w,x))return 0;}
   else if(x<2048){if(!preByte(out,cap,&w,0xc0|(x>>6))||!preByte(out,cap,&w,0x80|(x&63)))return 0;}
   else if(x<65536){if(!preByte(out,cap,&w,0xe0|(x>>12))||!preByte(out,cap,&w,0x80|((x>>6)&63))||!preByte(out,cap,&w,0x80|(x&63)))return 0;}
   else if(!preByte(out,cap,&w,0xf0|(x>>18))||!preByte(out,cap,&w,0x80|((x>>12)&63))||!preByte(out,cap,&w,0x80|((x>>6)&63))||!preByte(out,cap,&w,0x80|(x&63)))return 0;
  }else{
   if(c=='n')c=10;else if(c=='r')c=13;else if(c=='t')c=9;else if(c=='b')c=8;else if(c=='f')c=12;
   else if(c!='"'&&c!='\\'&&c!='/')return 0;
   if(!preByte(out,cap,&w,c))return 0;
  }
 }
 *used=w;return w>0;
}
/* Optional strict constraint object on random_all only. Old three-key
 * bindings have an empty filter and retain their previous semantics. */
static int preNativeConstraints(PJParse*p,int c,NRCFilter*out){
 if(!out)return 0;*out=(NRCFilter){0};if(c<0)return 1;
 if(p->tok[c].kind!=PJ_OBJ||p->tok[c].count<1||p->tok[c].count>3)return 0;
 NRCFilter f={0};int n=0,i=pjField(p,c,"sex");
 if(i>=0){n++;f.flags|=NRC_SEX;if(pjEq(p,i,"male"))f.sex=3;else if(pjEq(p,i,"female"))f.sex=4;else return 0;}
 double age=0;i=pjField(p,c,"age_min");
 if(i>=0){n++;f.flags|=NRC_MIN;if(!pjValueNum(p,i,PB_INT,&age)||age<0||age>200)return 0;f.ageMin=(int)age;}
 i=pjField(p,c,"age_max");
 if(i>=0){n++;f.flags|=NRC_MAX;if(!pjValueNum(p,i,PB_INT,&age)||age<0||age>200)return 0;f.ageMax=(int)age;}
 if(n!=p->tok[c].count||!nrcFilterValid(f))return 0;*out=f;return 1;
}
/* Caller owns scratch, config, writable inner buffer and graph; graph sources
 * refer to decoded inner bytes until caller copies/reparses them. */
static int preEnvelope(PJParse*p,PJGraph*g,const unsigned char*outer,int size,unsigned char*inner,int cap,int*innerSize,PREConfig*out){
 if(!p||!g||!outer||!inner||!innerSize||!out||size<1||size>PRE_MAX_BYTES||cap<1||cap>PRE_MAX_BYTES)return 0;
 *out=(PREConfig){0};*innerSize=0;p->s=outer;p->n=size;p->p=p->nt=0;int root=pjValue(p,0);pjWs(p);
 const char*const fields[]={"format","status","phone_export","graph","bindings"};
 if(root!=0||p->p!=size||!pjExact(p,root,fields,5)||!pjEq(p,pjField(p,root,"format"),"NV189_PRIVATE_ROLE_ENVELOPE1")||
 !pjEq(p,pjField(p,root,"status"),"NOT_PHONE_EXPORT")||p->tok[pjField(p,root,"phone_export")].kind!=PJ_FALSE)return 0;
 int graph=pjField(p,root,"graph"),arr=pjField(p,root,"bindings");
 if(p->tok[graph].kind!=PJ_STR||p->tok[arr].kind!=PJ_ARR||p->tok[arr].count>PRE_MAX_ROLES)return 0;
 PREConfig cfg={0};
 const char*const modes[]={"manual_id","random_all","random_categories","current_ruler"};
 const char*const cats[]={"hougong","civil_central","military_central","plain_commoner","zongshi"};
 for(int i=arr+1;i<p->tok[arr].end;i=p->tok[i].end){
  int cn=pjField(p,i,"constraints");
  if(cn<0?!pjExact(p,i,(const char*[]){"role","mode","categories"},3):
           !pjExact(p,i,(const char*[]){"role","mode","categories","constraints"},4))return 0;
  int r=pjField(p,i,"role"),m=pjEnum(p,pjField(p,i,"mode"),modes,4),ca=pjField(p,i,"categories");
  if(!pjID(p,r)||pjEq(p,r,"@end")||m<0||p->tok[ca].kind!=PJ_ARR||p->tok[ca].count>5)return 0;
  if((m==PRE_RANDOM_CATEGORIES)!=(p->tok[ca].count>0)||(m==PRE_CURRENT_RULER)!=pjEq(p,r,"emperor"))return 0;
  PRERole*q=&cfg.item[cfg.count++];q->mode=m;
  if((cn>=0&&m!=PRE_RANDOM_ALL)||!preNativeConstraints(p,cn,&q->filter))return 0;
  for(int j=0;j<p->tok[r].len;j++)q->role[j]=(char)p->s[p->tok[r].start+j];
  for(int j=ca+1;j<p->tok[ca].end;j=p->tok[j].end){int k=pjEnum(p,j,cats,5);if(k<0||(q->categoryMask&(1u<<(k+1))))return 0;q->categoryMask|=1u<<(k+1);}
 }
 int len=0;if(!preString(p->s+p->tok[graph].start,p->tok[graph].len,inner,cap,&len)||!pjGraph(p,g,inner,len)||g->plan.count>128||g->plan.roles!=cfg.count)return 0;
 for(int i=0;i<cfg.count;i++){
  PJSlice sl=g->roles[i];int j=0;while(j<sl.len&&cfg.item[i].role[j]&&(unsigned char)cfg.item[i].role[j]==inner[sl.at+j])j++;
  if(j!=sl.len||cfg.item[i].role[j])return 0;
 }
 *out=cfg;*innerSize=len;return 1;
}
#endif
