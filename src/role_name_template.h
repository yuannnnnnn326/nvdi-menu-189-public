#ifndef ROLE_NAME_TEMPLATE_H
#define ROLE_NAME_TEMPLATE_H
/* Pure data-only UTF-16 grammar. No IO, allocation, game identity or rendering.
 * The sole expression is {role:ASCII_ID}; everything else must be literal.
 * Original native text is limited to 120 UTF-16 units and lowercase n is a
 * native line separator. Name content follows identical literal guards. */
enum{RNT_MAX_ROLES=16,RNT_MAX_TEMPLATE=1024,RNT_MAX_OUTPUT=120,RNT_MAX_NAME=32,RNT_MAX_REFS=16};
enum{RNT_OK=0,RNT_SYNTAX=1,RNT_ROLE=2,RNT_LENGTH=3,RNT_NAME=4,RNT_GLYPH=5,RNT_CHANGED=6,RNT_BAD_INPUT=7};
typedef unsigned short RNTUnit;
typedef struct {char id[65];} RNTKey;
typedef int(*RNTReadName)(void*,int,RNTUnit*,int*);
typedef int(*RNTGlyph)(void*,unsigned);
static int rntIDChar(unsigned c){return (c>='a'&&c<='z')||(c>='A'&&c<='Z')||(c>='0'&&c<='9')||c=='_'||c=='-';}
static int rntKeyLen(const RNTKey*k){int i=0;for(;i<65&&k->id[i];i++)if(!rntIDChar((unsigned char)k->id[i]))return -1;return i>0&&i<=64?i:-1;}
static int rntKeys(const RNTKey*k,int count){if(count<0||count>RNT_MAX_ROLES||(count&&!k))return 0;for(int i=0;i<count;i++){int n=rntKeyLen(k+i);if(n<1)return 0;for(int j=0;j<i;j++){int m=rntKeyLen(k+j),q=0;while(q<n&&q<m&&k[i].id[q]==k[j].id[q])q++;if(q==n&&q==m)return 0;}}return 1;}
static int rntFind(const RNTKey*k,int count,const RNTUnit*s,int n){for(int i=0;i<count;i++){int j=0;while(j<n&&k[i].id[j]&&(unsigned char)k[i].id[j]==s[j])j++;if(j==n&&!k[i].id[j])return i;}return -1;}
static int rntCode(const RNTUnit*s,int len,int*at,unsigned*out){if(*at>=len)return 0;unsigned c=s[(*at)++];if(c>=0xd800&&c<=0xdbff){if(*at>=len)return 0;unsigned d=s[(*at)++];if(d<0xdc00||d>0xdfff)return 0;c=0x10000+((c-0xd800)<<10)+(d-0xdc00);}else if(c>=0xdc00&&c<=0xdfff)return 0;*out=c;return 1;}
static int rntLiteral(unsigned c){return c>=32&&c!=127&&!(c>=128&&c<=159)&&c!='n'&&c!='<'&&c!='>'&&c!='{'&&c!='}'&&c!='['&&c!='%'&&c!=0x2028&&c!=0x2029&&!(c>=0x200b&&c<=0x200f)&&!(c>=0x202a&&c<=0x202e)&&!(c>=0x2060&&c<=0x206f)&&c!=0xfeff&&!(c>=0xfe00&&c<=0xfe0f);}
static int rntVisible(unsigned c){return c>32&&c!=0xa0&&c!=0x3000&&!(c>=0x2000&&c<=0x200a)&&c!=0x202f&&c!=0x205f;}
static int rntAppend(const RNTUnit*s,int n,RNTUnit*out,int*len,int*visible,RNTGlyph glyph,void*ctx){for(int i=0;i<n;){int old=i;unsigned c=0;if(!rntCode(s,n,&i,&c)||!rntLiteral(c))return RNT_SYNTAX;if(glyph&&!glyph(ctx,c))return RNT_GLYPH;if(i-old>RNT_MAX_OUTPUT-*len)return RNT_LENGTH;for(int j=old;j<i;j++)out[(*len)++]=s[j];if(rntVisible(c))*visible=1;}return RNT_OK;}
/* parseOnly: references count as one minimum unit. Runtime resolves exact bound
 * names, reads each referenced name twice with byte equality, never recurses. Output
 * is published only after all syntax/length/name/glyph/readback gates pass. */
static int rntResolve(const RNTUnit*src,int len,const RNTKey*keys,int count,int parseOnly,RNTReadName read,RNTGlyph glyph,void*ctx,RNTUnit*out,int*outLen,int*refs){
 if(outLen)*outLen=0;if(refs)*refs=0;if(!src||len<1||len>RNT_MAX_TEMPLATE||!rntKeys(keys,count)||(!parseOnly&&(!read||!glyph||!out||!outLen)))return RNT_BAD_INPUT;
 RNTUnit stage[RNT_MAX_OUTPUT],names[RNT_MAX_ROLES][RNT_MAX_NAME];int namesLen[RNT_MAX_ROLES]={0},used=0,visible=0,refCount=0;
 for(int at=0;at<len;){if(src[at]=='{'){
   static const char prefix[]="{role:";if(len-at<8)return RNT_SYNTAX;for(int j=0;j<6;j++)if(src[at+j]!=(unsigned char)prefix[j])return RNT_SYNTAX;at+=6;int start=at;while(at<len&&rntIDChar(src[at])&&at-start<64)at++;
   if(at==start||at>=len||src[at]!='}')return RNT_SYNTAX;int role=rntFind(keys,count,src+start,at-start);at++;if(role<0)return RNT_ROLE;if(++refCount>RNT_MAX_REFS)return RNT_LENGTH;
   if(parseOnly){if(used>=RNT_MAX_OUTPUT)return RNT_LENGTH;stage[used++]=0x4e00;visible=1;continue;}
   if(!namesLen[role]){int n=RNT_MAX_NAME;if(!read(ctx,role,names[role],&n)||n<1||n>RNT_MAX_NAME)return RNT_NAME;namesLen[role]=n;int check=0,v=0;RNTUnit scratch[RNT_MAX_OUTPUT];int result=rntAppend(names[role],n,scratch,&check,&v,glyph,ctx);if(result!=RNT_OK)return result==RNT_GLYPH?result:RNT_NAME;if(!v)return RNT_NAME;}
   int result=rntAppend(names[role],namesLen[role],stage,&used,&visible,glyph,ctx);if(result!=RNT_OK)return result;
  }else{int start=at;unsigned cp=0;if(!rntCode(src,len,&at,&cp))return RNT_SYNTAX;int result=rntAppend(src+start,at-start,stage,&used,&visible,parseOnly?0:glyph,ctx);if(result!=RNT_OK)return result;}
 }
 if(!visible||!used)return RNT_SYNTAX;
 if(!parseOnly){for(int i=0;i<count;i++)if(namesLen[i]){RNTUnit again[RNT_MAX_NAME];int n=RNT_MAX_NAME;if(!read(ctx,i,again,&n)||n!=namesLen[i])return RNT_CHANGED;for(int j=0;j<n;j++)if(again[j]!=names[i][j])return RNT_CHANGED;}for(int i=0;i<used;i++)out[i]=stage[i];if(outLen)*outLen=used;}
 if(refs)*refs=refCount;return RNT_OK;
}
#endif
