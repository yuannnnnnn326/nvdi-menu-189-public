#pragma once
// Deterministic per-season random draws: stable across UI redraws and independent per NPC.
static inline unsigned mix137(unsigned x){
 x^=x>>16;x*=0x7feb352du;x^=x>>15;x*=0x846ca68bu;return x^(x>>16);
}
static inline unsigned seed137(unsigned run,unsigned king,unsigned year,unsigned month){
 return mix137(run^mix137(king)^mix137(year*12u+month)^0x9e3779b9u);
}
static inline unsigned rank137(unsigned run,unsigned king,unsigned year,unsigned month,unsigned pid){
 unsigned seed=seed137(run,king,year,month);
 return mix137(seed^mix137(pid)^0x51ed270bu);
}
// Exact 50% threshold, not a season-dependent threshold.
static inline int joins137(unsigned run,unsigned king,unsigned year,unsigned month,unsigned pid){
 unsigned seed=seed137(run,king,year,month);
 return mix137(seed^mix137(pid)^0xb471feadu)<0x80000000u;
}
static inline unsigned existingCap137(unsigned target){return target/2u;}
