// Exact native 2M old-death + mode2 adult-age guards.
static const unsigned char lifeGuardCode0[]={NV189_VERIFY_001};
static const unsigned char lifeGuardCode1[]={NV189_VERIFY_002};
static const unsigned char lifeGuardCode2[]={NV189_VERIFY_003};
static const unsigned char lifeGuardCode3[]={NV189_VERIFY_004};
static const unsigned char lifeGuardCode4[]={NV189_VERIFY_005};
static const unsigned char lifeGuardCode5[]={NV189_VERIFY_006};
static const unsigned char lifeGuardCode6[]={NV189_VERIFY_007};
static BOOL lifeAgeHooksVerified(unsigned char *b){
 if(*(unsigned*)(b+0xef2694)!=0x148b9edbu)return NO;
 for(U i=0;i<sizeof(lifeGuardCode0);i++)if(b[0x31da200+i]!=lifeGuardCode0[i])return NO;
 if(*(unsigned*)(b+0xf4b4dc)!=0x148a3e49u)return NO;
 for(U i=0;i<sizeof(lifeGuardCode1);i++)if(b[0x31dae00+i]!=lifeGuardCode1[i])return NO;
 if(*(unsigned*)(b+0xeea66c)!=0x148bc24au)return NO;
 for(U i=0;i<sizeof(lifeGuardCode2);i++)if(b[0x31daf94+i]!=lifeGuardCode2[i])return NO;
 if(*(unsigned*)(b+0xeea750)!=0x148bc276u)return NO;
 for(U i=0;i<sizeof(lifeGuardCode3);i++)if(b[0x31db128+i]!=lifeGuardCode3[i])return NO;
 if(*(unsigned*)(b+0xef07a4)!=0x148baac6u)return NO;
 for(U i=0;i<sizeof(lifeGuardCode4);i++)if(b[0x31db2bc+i]!=lifeGuardCode4[i])return NO;
 if(*(unsigned*)(b+0xf6f030)!=0x1489b10au)return NO;
 for(U i=0;i<sizeof(lifeGuardCode5);i++)if(b[0x31db458+i]!=lifeGuardCode5[i])return NO;
 for(U i=0;i<sizeof(lifeGuardCode6);i++)if(b[0x31db49c+i]!=lifeGuardCode6[i])return NO;
 return YES;
}
