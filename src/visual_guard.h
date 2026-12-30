// Mode2 actual age fixed, visual 18 lookup; native RCU AgingTable stride24.
static const unsigned char visualAgeGuardCode[]={NV189_VERIFY_060};
static BOOL visualAgeHooksVerified(unsigned char *base){
 if(!base)return NO;
 if(*(unsigned*)(base+0xd949a8)!=0x94911756u)return NO;
 if(*(unsigned*)(base+0xed8b78)!=0x948c06e2u)return NO;
 if(*(unsigned*)(base+0xedb1a8)!=0x948bfd56u)return NO;
 if(*(unsigned*)(base+0xedd3b0)!=0x948bf4d4u)return NO;
 for(U i=0;i<sizeof(visualAgeGuardCode);i++)if(base[0x31da700+i]!=visualAgeGuardCode[i])return NO;
 return YES;
}
