#ifndef DSS_IDENTITY_FRAME_H
#define DSS_IDENTITY_FRAME_H
/* Canonical exact file identity framing (ASCII verified native names).
 * SHA256 of domain NUL + ordered file name len(4BE), name bytes,
 * file size(8BE), SHA256 of complete file bytes. No file I/O. */
#define DSS_NATIVE_DOMAIN "NV189-native-content-v1"
static void dssBE32(unsigned char out[4],unsigned long v){for(int i=0;i<4;i++)out[i]=(unsigned char)(v>>(8*(3-i)));}
static void dssBE64(unsigned char out[8],unsigned long long v){for(int i=0;i<8;i++)out[i]=(unsigned char)(v>>(8*(7-i)));}
static unsigned dssAsciiName(const char*s){if(!s)return 0;unsigned n=0;for(;n<=180&&s[n];n++){char c=s[n];if(!((c>='a'&&c<='z')||(c>='A'&&c<='Z')||(c>='0'&&c<='9')||c=='_'||c=='.'||c=='-'))return 0;}return n&&n<=180?n:0;}
static int dssGenerationLeaf(const char*name,int slot,char out[25]){
 if(!name||!out||slot<1||slot>3)return 0;for(int i=0;i<25;i++)out[i]=0;
 const char p[]="slot-0-gen-";for(int i=0;i<11;i++)if(name[i]!=(i==5?'0'+slot:p[i])||!name[i])return 0;
 unsigned n=0;while(n<25&&name[11+n]>='0'&&name[11+n]<='9')n++;
 if(n<1||n>24)return 0;const char tail[]=".plist";for(int i=0;i<7;i++)if(name[11+n+i]!=tail[i])return 0;
 for(unsigned i=0;i<n;i++)out[i]=name[11+i];return 1;
}
#endif