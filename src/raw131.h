#pragma once
// Only flat, unescaped ASCII field names and integer/boolean arrays.
static const char *const keys131[]={"ni","nb","didsave","_f","_t","_l1k","_l1v","_l2k","_l2v","_r1k","_r1v","_r2k","_r2v","_w","_s","c0","c1","c2","c3"};
static const char *const live131[]={"ni","nb","didsave","flags","tags","loyalty",0,"love",0,"reloyalty",0,"relove",0,"didwife",0,"cds","cds0","apps","employee"};
static inline int dict131(int i){return i>=5&&i<=11&&(i&1);}
static inline const char *ws131(const char *s){
 while(*s==' '||*s=='\n'||*s=='\r'||*s=='\t')s++;
 return s;
}
static inline int parse131(const char *s,int pid,int ni,int nb){
 unsigned seen=0;int count[19]={0};
 if(!s||pid<=0||ni<4||ni>256||nb<1||nb>64)return 0;
 s=ws131(s);if(*s++!='{')return 0;
 for(;;){
  s=ws131(s);if(*s++!='"')return 0;
  int k=0;
  for(;k<19;k++){
   const char *p=keys131[k],*r=s;
   while(*p&&*p==*r){p++;r++;}
   if(!*p&&*r=='"'){s=r+1;break;}
  }
  if(k==19||(seen&(1u<<k)))return 0;
  seen|=1u<<k;
  s=ws131(s);if(*s++!=':')return 0;
  s=ws131(s);if(*s++!='[')return 0;
  s=ws131(s);
  if(*s!=']')for(;;){
   s=ws131(s);
   if(k==1){
    const char *word=*s=='t'?"true":"false";
    while(*word)if(*s++!=*word++)return 0;
   }else{
    int neg=*s=='-';if(neg)s++;
    if(*s<'0'||*s>'9'||(*s=='0'&&s[1]>='0'&&s[1]<='9'))return 0;
    unsigned long long n=0;
    do{n=n*10+(*s++-'0');if(n>2147483647ull+neg)return 0;}while(*s>='0'&&*s<='9');
    if(!k&&count[k]==3&&(neg||n!=(unsigned)pid))return 0;
    if(dict131(k)&&(neg||!n))return 0;
   }
   if(++count[k]>50000)return 0;
   s=ws131(s);if(*s!=',')break;s++;
  }
  if(*s++!=']')return 0;
  s=ws131(s);if(*s!=',')break;s++;
 }
 if(*s!='}'||*ws131(s+1)||seen!=0x7ffff||count[0]!=ni||count[1]!=nb)return 0;
 for(int j=5;j<=11;j+=2)if(count[j]!=count[j+1])return 0;
 return 1;
}
static inline int alias131(int same,int leftChanged,int rightChanged){
 return same?0:leftChanged&&rightChanged?-1:leftChanged?1:2;
}
