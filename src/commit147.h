#pragma once
static inline int canFinish147(int mode,int phase,int sameRoot,int world,int owned,int reading,int pending,int error){
 return mode==5 && phase==3 && sameRoot && world && owned && reading && pending && !error;
}
