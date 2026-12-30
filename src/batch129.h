#pragma once
static int receipt129(int exam,int before,int after,int same,int disabled,int cleared){
 return same && (exam ? before!=199 && after==199 && disabled : before>0 && after==before-1 && cleared);
}
static int valid129(int index,int total,int exam){
 return index>=0&&index<total&&total>0&&total<=(exam?30:512);
}
