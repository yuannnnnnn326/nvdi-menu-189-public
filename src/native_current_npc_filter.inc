/* Existing real NPC only. Caller separately verifies live native dictionary,
 * current save/run/ruler and excludes already-bound roles before selection. */
static BOOL nrcMatchesCurrentNative(P actor,int pid,NRCFilter filter,BOOL*out){
 if(!out)return NO;*out=NO;if(!actor||!nrcFilterValid(filter)||fault)return NO;
 BOOL valid=NO;if(!nrasMatches(actor,pid,NRAS_ALL,&valid)||fault)return NO;
 if(!valid)return YES;
 int sex=0,age=0;
 // Only query attributes explicitly constrained by the creator.
 if((filter.flags&NRC_SEX)&&!nrasInt(actor,"get_sex",NO,&sex))return NO;
 if((filter.flags&(NRC_MIN|NRC_MAX))&&!nrasInt(actor,"get_age",NO,&age))return NO;
 if(fault)return NO;
 *out=nrcFilterValues(filter,sex,age)!=0;return YES;
}