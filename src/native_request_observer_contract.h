
#ifndef NQO_READONLY_CONTRACT_H
#define NQO_READONLY_CONTRACT_H
/* Pure classifiers only. Inputs are verified by a separate live observer.
 * Never accepts a user/imported receipt; never calls any native method. */
typedef enum {NQO_INVALID=0,NQO_ABSENT=1,NQO_PRESENT=2,NQO_NEW_OBSERVED=3,NQO_WAIT=4,NQO_SCOPE_LOST=5} NQOResult;
typedef struct {int year,month,count,version,matches,targetIndex;} NQOListFacts;
static inline int nqoFactsOK(NQOListFacts a){
 return a.year>0&&a.month>=1&&a.month<=12&&a.count>=0&&a.count<=512&&a.version>=0&&a.version<2147483647&&
 ((a.matches==0&&a.targetIndex==-1)||(a.matches==1&&a.targetIndex>=0&&a.targetIndex<a.count));
}
static inline int nqoExactNext(NQOListFacts a,NQOListFacts b){
 if(!nqoFactsOK(a)||!nqoFactsOK(b))return 0;
 return a.month==12?(a.year<2147483647&&b.year==a.year+1&&b.month==1):(b.year==a.year&&b.month==a.month+1);
}
static inline NQOResult nqoCurrentClass(NQOListFacts b){
 return !nqoFactsOK(b)?NQO_INVALID:b.matches?NQO_PRESENT:NQO_ABSENT;
}
static inline NQOResult nqoMonthClass(NQOListFacts a,NQOListFacts b,int exactScopeAndReceipt,int sameList,int oldPrefix){
 if(!exactScopeAndReceipt||!nqoExactNext(a,b))return NQO_SCOPE_LOST;
 if(!b.matches)return NQO_ABSENT;
 if(a.matches||!sameList||!oldPrefix||b.count<=a.count||b.version<a.version||
 b.version-a.version!=b.count-a.count||b.targetIndex<a.count)return NQO_PRESENT;
 return NQO_NEW_OBSERVED;
}
/* Native history57 row only. This is neither a callback nor an approval receipt.
 * Positive only with both native record owners and exact full layout. */
static inline int nqoHistory57(const int*v,unsigned n,int owner,int pid,int y,int m){
 if(!v||n!=12||owner<=0||pid<=0||y<=0||m<1||m>12)return 0;
 if(v[0]!=owner||v[1]!=y||v[2]!=m||v[3]!=57||v[4]!=1||v[6]!=pid)return 0;
 for(unsigned i=7;i<=10;i++)if(v[i])return 0;
 return v[11]==1||v[11]==2?v[11]:0;
}
#endif

