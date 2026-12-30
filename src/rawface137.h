#pragma once
// Strict single-property integer array. The native array owns its size and ID.
static inline const char *rfSpace137(const char *s){
 while(*s==' '||*s=='\n'||*s=='\t'||*s=='\r')++s;
 return s;
}
static inline unsigned long rfCount137(const char *s){
 if(!s)return 0;
 s=rfSpace137(s);if(*s++!='{')return 0;
 s=rfSpace137(s);if(*s++!='"'||*s++!='r'||*s++!='e'||*s++!='"')return 0;
 s=rfSpace137(s);if(*s++!=':')return 0;
 s=rfSpace137(s);if(*s++!='[')return 0;
 unsigned long n=0;
 for(;;){
  s=rfSpace137(s);int neg=(*s=='-');if(neg)s++;
  if(*s<'0'||*s>'9'||(*s=='0'&&s[1]>='0'&&s[1]<='9'))return 0;
  unsigned long long v=0;
  do{v=v*10+(*s++-'0');if(v>2147483647ull+neg)return 0;}while(*s>='0'&&*s<='9');
  n++;s=rfSpace137(s);if(*s!=',')break;s++;
 }
 if(*s++!=']')return 0;
 s=rfSpace137(s);if(*s++!='}'||*rfSpace137(s))return 0;
 return n;
}
static inline int rfValue137(unsigned long i,int pid,int pasted){return i?pasted:pid;}
