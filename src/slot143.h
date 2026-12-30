#pragma once
// NSNumber can use different widths before/after Foundation property-list I/O.
// Preserve decimal text, booleans, real numbers and all nonnumeric type tags.
static int slotInteger143(int t){
 return t=='i'||t=='I'||t=='l'||t=='L'||t=='q'||t=='Q'||t=='s'||t=='S';
}
static int slotType143(int t,int mode,long long v,int negative){
 if(!slotInteger143(t)||!mode)return t;
 if(mode=='i'&&(v<-2147483648LL||v>2147483647LL))return t;
 if(mode=='I'&&(negative||v>4294967295LL))return t;
 if(mode=='Q'&&negative)return t;
 return mode;
}
