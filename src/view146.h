#pragma once
static inline void window146(int count,float distance,float visible,int *lo,int *hi){
 int row=distance<=0?0:(int)(distance/264);
 int lines=visible>0?(int)(visible/264)+1:4;
 if(lines>16)lines=16;
 int first=(row>2?row-2:0)*5,end=(row+lines+3)*5;
 *lo=first<count?first:count;*hi=end<count?end:count;
}
