#ifndef JMCHECK_H
#define JMCHECK_H
/* Scene-only eligibility. Never an authority to manage a game save. */
static int jmPositionValid(int safe,int overlay,int palette,int moving,int top,int loc,int actual,int image){
 if(!safe||overlay||!image)return 0;
 if(loc==99)return palette==0&&!moving&&top;
 return loc>=0&&loc<=7&&palette==1&&moving&&loc==actual;
}
#endif
