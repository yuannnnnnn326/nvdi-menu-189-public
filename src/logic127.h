#pragma once
static inline int lock127(int mode,int black,int hasWhite,int white,int idx){return mode==3&&(black||(hasWhite&&!white)||idx>512);}
static inline int keep127(int mode,int samePart,int sameNumber){return !samePart||(mode!=3&&!sameNumber);}
static inline int ready127(int total,int hp,int same,int busy){return total>0&&total<=512&&hp>0&&same&&!busy;}
