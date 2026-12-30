#ifndef NATIVE_MONTH_PANEL_PAUSE_CONTRACT_H
#define NATIVE_MONTH_PANEL_PAUSE_CONTRACT_H
#include "native_month_observer_contract.h"
typedef enum {NMPP_NONE=0,NMPP_SENTINEL=1,NMPP_REPORT=2} NMPPMode;
typedef struct {unsigned long long epoch,nonce;long generation;int phase,year,month,mode;} NMPPStamp;
/* Pure contract: a pause never produces an event, counts a report or extends
 * the deadline. The host must prove exact native evidence before/after. */
static int nmppHold(NMPPStamp p,int owned,int exactPanel,long generation,unsigned long long epoch,unsigned long long nonce,int beforeDeadline){
 return p.mode&&owned&&exactPanel&&generation==p.generation&&epoch==p.epoch&&nonce==p.nonce&&beforeDeadline;
}
static int nmppResume(NMPPStamp p,int owned,int panelGone,long generation,unsigned long long epoch,unsigned long long nonce,int phase,int y,int m,int beforeDeadline,int sentinelSame,int reportSame){
 return p.mode&&owned&&panelGone&&p.generation>=0&&p.generation<0x7fffffffL&&generation==p.generation+1&&epoch==p.epoch&&nonce==p.nonce&&phase==p.phase&&y==p.year&&m==p.month&&beforeDeadline&&
  ((p.mode==NMPP_SENTINEL&&sentinelSame&&!reportSame)||(p.mode==NMPP_REPORT&&reportSame&&!sentinelSame));
}
#endif
