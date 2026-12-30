#ifndef ZZ_UL_IMAGE_HEADER_H
#define ZZ_UL_IMAGE_HEADER_H
typedef __SIZE_TYPE__ ULISize;
/* Pure bounded header parser, no decoding. Decode/normalization must still
 * succeed independently. Limit encoded bytes and declared source dimensions. */
#define UL_IMAGE_MAX_BYTES (12582912UL)
#define UL_IMAGE_MAX_SIDE 8192U
#define UL_IMAGE_MAX_PIXELS (16777216ULL)
typedef enum {ULI_OK=0,ULI_NO_DATA,ULI_SIZE,ULI_TYPE,ULI_HEADER,ULI_DIM,ULI_COLOR} ULIStatus;
typedef struct{unsigned kind,width,height,depth,color;} ULIInfo;
static unsigned uli32(const unsigned char*p){return ((unsigned)p[0]<<24)|((unsigned)p[1]<<16)|((unsigned)p[2]<<8)|(unsigned)p[3];}
static unsigned uli16(const unsigned char*p){return ((unsigned)p[0]<<8)|(unsigned)p[1];}
static ULIStatus uliDimensions(ULIInfo*a){return !a->width||!a->height||a->width>UL_IMAGE_MAX_SIDE||a->height>UL_IMAGE_MAX_SIDE||(unsigned long long)a->width*a->height>UL_IMAGE_MAX_PIXELS?ULI_DIM:ULI_OK;}
static ULIStatus uliInspect(const unsigned char*p,ULISize n,ULIInfo*out){
 if(!out)return ULI_HEADER;
 *out=(ULIInfo){0};
 if(!p||!n)return ULI_NO_DATA;
 if(n>UL_IMAGE_MAX_BYTES)return ULI_SIZE;
 const unsigned char sig[]={137,80,78,71,13,10,26,10};
 int png=n>=8;
 if(png)for(unsigned i=0;i<8;i++)if(sig[i]!=p[i])png=0;
 if(png){
  out->kind=1;
  if(n<33||uli32(p+8)!=13||p[12]!='I'||p[13]!='H'||p[14]!='D'||p[15]!='R'||p[26]||p[27]||p[28]>1)return ULI_HEADER;
  out->width=uli32(p+16);out->height=uli32(p+20);out->depth=p[24];out->color=p[25];
  ULIStatus d=uliDimensions(out);if(d)return d;
  unsigned depth=out->depth,c=out->color;
  int legal=(c==0&&(depth==1||depth==2||depth==4||depth==8||depth==16))||(c==3&&(depth==1||depth==2||depth==4||depth==8))||((c==2||c==4||c==6)&&(depth==8||depth==16));
  return legal?ULI_OK:ULI_COLOR;
 }
 if(n<2||p[0]!=255||p[1]!=216)return ULI_TYPE;
 out->kind=2;
 ULISize at=2;
 for(unsigned step=0;step<16384&&at<n;step++){
  if(p[at++]!=255)return ULI_HEADER;
  while(at<n&&p[at]==255)at++;
  if(at>=n)return ULI_HEADER;
  unsigned marker=p[at++];
  if(marker==0||marker==216||marker==217||marker==218||marker==1||(marker>=208&&marker<=215))return ULI_HEADER;
  if(n-at<2)return ULI_HEADER;
  unsigned len=uli16(p+at);if(len<2||len>n-at)return ULI_HEADER;
  int sof=marker>=192&&marker<=207&&marker!=196&&marker!=200&&marker!=204;
  if(sof){
   if(len<8)return ULI_HEADER;
   out->depth=p[at+2];out->height=uli16(p+at+3);out->width=uli16(p+at+5);out->color=p[at+7];
   if(len!=8U+3U*out->color)return ULI_HEADER;
   ULIStatus d=uliDimensions(out);if(d)return d;
   return (out->depth>=2&&out->depth<=16&&out->color>=1&&out->color<=4)?ULI_OK:ULI_COLOR;
  }
  at+=len;
 }
 return ULI_HEADER;
}
#endif
