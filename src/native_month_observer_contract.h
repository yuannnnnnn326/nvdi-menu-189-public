#ifndef NATIVE_MONTH_OBSERVER_CONTRACT_H
#define NATIVE_MONTH_OBSERVER_CONTRACT_H
/* Read-only receipt sequencing. No native operation or storage. */
enum {NM_YES=1,NM_YEAR1,NM_YEAR2,NM_SAVE,NM_REPORT,NM_DONE,NM_BLOCK};
typedef struct {int oldYear,oldMonth,year,month,phase;} NMPlan;
static int nmInit(NMPlan *s,int y,int m){if(!s||y<1||y>=2147483647||m<1||m>12)return 0;*s=(NMPlan){y,m,y+(m==12),m==12?1:m+1,NM_YES};return 1;}
static int nmDate(NMPlan s,int y,int m){return s.phase==NM_YES?((y==s.oldYear&&m==s.oldMonth)||(y==s.year&&m==s.month)):(y==s.year&&m==s.month);}
static int nmAdvance(NMPlan*s,int exactEvent,int y,int m){if(!s||!exactEvent||s->phase<NM_YES||s->phase>NM_REPORT||!nmDate(*s,y,m)||y!=s->year||m!=s->month){if(s)s->phase=NM_BLOCK;return 0;}switch(s->phase){case NM_YES:s->phase=s->oldMonth==12?NM_YEAR1:NM_SAVE;break;case NM_YEAR1:s->phase=NM_YEAR2;break;case NM_YEAR2:s->phase=NM_SAVE;break;case NM_SAVE:s->phase=NM_REPORT;break;case NM_REPORT:s->phase=NM_DONE;break;default:return 0;}return 1;}
#endif
