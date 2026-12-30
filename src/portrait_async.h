static const unsigned char portraitAsyncCode[]={NV189_VERIFY_053};
static BOOL portraitAsyncVerified(unsigned char *b){if(!b)return NO;
if(*(unsigned*)(b+0xed89fc)!=0x148c0b01u)return NO;
if(*(unsigned*)(b+0xedb4e4)!=0x148c0087u)return NO;
for(U i=0;i<sizeof(portraitAsyncCode);i++)if(b[0x31db600+i]!=portraitAsyncCode[i])return NO;return YES;}
