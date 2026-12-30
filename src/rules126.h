#pragma once
static inline int edit126(int i){return i==0||(i>=13&&i<=21);}
static inline int observed126(int oldhp,int hp,int before,int after,int changed,int truncated){
 return oldhp>0&&hp==oldhp-1&&before>0&&after==before-1&&changed>0&&!truncated;
}
