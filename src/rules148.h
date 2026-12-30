#pragma once
// Accept only the exact action, optionally followed by a one-point cost.
static inline int auditLabel148(const char *p){
 if(!p)return 0;
 char b[64];int n=0,tag=0;
 for(int i=0;p[i];i++){
  if(i>=512)return 0;
  unsigned char c=(unsigned char)p[i];
  if(c=='<'){if(tag)return 0;tag=1;continue;}
  if(c=='>'){if(!tag)return 0;tag=0;continue;}
  if(tag||c==' '||c=='\n'||c=='\r'||c=='\t')continue;
  if(n>=63)return 0;
  b[n++]=c;
 }
 if(tag||n<6)return 0;
 b[n]=0;
 char end=b[6];b[6]=0;
 if(strcmp(b,"彻查")&&strcmp(b,"徹查"))return 0;
 b[6]=end;
 const char *rest=b+6;
 return !*rest||!strcmp(rest,"-1")||!strcmp(rest,"精力-1")||!strcmp(rest,"(-1)")||!strcmp(rest,"（-1）");
}
static inline int sameSpeech148(int actor,int node,int source,int output,int replaced){
 return actor&&node&&(output||(source&&!replaced));
}
static inline int chooseBefore148(int confirmed,int before){return confirmed&&before?6:7;}

static inline int direct148(int mask,int scene,int scoped,int conflict,int edited){
 return (mask==1||mask==16||(mask==9&&!scene))&&!scoped&&!conflict&&!edited;
}
