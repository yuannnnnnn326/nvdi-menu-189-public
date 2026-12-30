#pragma once
static inline int same132(U p,U l,U run,U page,U list,U now){
 return page&&list&&now&&p==page&&l==list&&run==now;
}
static inline int hanlinFrame132(Rect b,Insets sa,Rect sealRect,Rect *out){
 double left=sa.left+7,right=b.w-sa.right-7,top=sa.top+6;
 if(right-left<238||b.h-sa.bottom-top<100)return 0;
 double width=(right-left>620?124:108),height=34;
 Rect f={left,top,width,height};
 if(sealRect.x<left+width+4&&sealRect.x+sealRect.w>left-4&&sealRect.y<top+height+4&&sealRect.y+sealRect.h>top-4)f.x=right-width;
 *out=f;return 1;
}
