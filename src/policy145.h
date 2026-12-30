#pragma once
static inline int weddingAllowed145(int x,int z,int waiting,int value){
 return x>0&&z>0&&!waiting&&value>0;
}
static inline int source145(int index,int n){
 return index<5?1:index<n?2:0;
}
static inline int postMatch145(int to,int post,int branch,int record,int reports){
 return to&&post&&branch&&record&&reports;
}
