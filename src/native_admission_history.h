#ifndef NPA_HISTORY_RECEIPT_H
#define NPA_HISTORY_RECEIPT_H
/* Pure strict original admission event layout, not a dispatcher. Event codes
 * proven from actual root.takewife ARM64 addhistory call sites. Native
 * person.addhistory prepends [actorId,year,month]. */
static int npaAdmissionRecord(const int *v,unsigned n,int pid,int year,int month,int rank,int king){
 if(!v||n<7||pid<=0||king<=0||king==pid||year<=0||month<1||month>12||(rank!=6&&rank!=19))return 0;
 if(v[0]!=pid||v[1]!=year||v[2]!=month||v[5]!=pid)return 0;
 switch(v[3]){
  case 247:return n==9&&v[8]==rank;  /* 1062cdc..1062d4c; return0 */
  case 250:return n==8&&v[6]==king&&v[7]==rank;  /* 1062194..1062204; return2. */
  case 251:return n==7&&v[6]==rank;  /* 10628e8..1062940 and 1062e3c..1062e94; return11/6 */
  case 252:return n==7&&v[6]==rank;  /* 1063448..10634a0; return8 */
  case 818:return n==7&&v[6]==rank;  /* 1063568..10635c0; return13 */
 }
 return 0;
}
#endif