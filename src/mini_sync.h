static const unsigned char miniSyncCode[]={NV189_VERIFY_008};
static BOOL miniSyncVerified(unsigned char *b){if(!b||*(unsigned*)(b+0xedcfbc)!=0x948bfa51u)return NO;for(U i=0;i<sizeof(miniSyncCode);i++)if(b[0x31db900+i]!=miniSyncCode[i])return NO;return YES;}
