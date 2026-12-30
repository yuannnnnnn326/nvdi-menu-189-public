/* Shared data-validation and native-page helpers.
 * These routines were originally colocated with the DLC runtime but are also used by ordinary menu modules.
 */
static BOOL storyArray(id a,U lo,U hi){return [a isKindOfClass:[NSArray class]]&&[a count]>=lo&&[a count]<=hi;}
static BOOL storyString(id s,U lo,U hi){
 if(![s isKindOfClass:[NSString class]]||[s length]<lo||[s length]>hi)return NO;
 for(U j=0;j<[s length];j++){ch c=[s characterAtIndex:j];if(c==0)return NO;
  if(c>=0xd800&&c<=0xdbff){if(++j>=[s length])return NO;ch d=[s characterAtIndex:j];if(d<0xdc00||d>0xdfff)return NO;}
  else if(c>=0xdc00&&c<=0xdfff)return NO;
 }return YES;
}
static BOOL storyInt(id x,int lo,int hi,int *out){
 if(![x isKindOfClass:[NSNumber class]])return NO;
 static U (*getType)(P);static U (*booleanType)(void);if(!getType)getType=dlsym((P)(long)-2,"CFGetTypeID");if(!booleanType)booleanType=dlsym((P)(long)-2,"CFBooleanGetTypeID");
 if(!getType||!booleanType||getType((__bridge P)x)==booleanType())return NO;
 double d=[x doubleValue];if(!(d>=lo&&d<=hi))return NO;int v=(int)d;if(d!=(double)v)return NO;if(out)*out=v;return YES;
}
static BOOL storyKeys(id d,NSArray *expected){
 if(!slotPrivateDictionary(d))return NO;NSArray *keys=[d allKeys];if(keys.count!=expected.count)return NO;
 for(U j=0;j<keys.count;j++)if(![expected containsObject:keys[j]])return NO;return YES;
}
static P storyNativePage(P root,const char *canvas,const char *path){
 if(!root||!canvas||!path||fault)return 0;P tr=0;if(!strcmp(canvas,"Canvas"))tr=invoke(root,"get_transform",0,0);else if(!strcmp(canvas,"Canvas1")||!strcmp(canvas,"Canvas5")){P obj=find(canvas);if(obj)tr=invoke(obj,"get_transform",0,0);}return tr&&!fault?childObj(tr,path):0;
}
static BOOL storyStable(P r){
 if(!r||!dualStable(r)||fault)return NO;
 const char *no[]={"Canvas1/punish","Canvas1/startgame","Canvas1/chooseking","Canvas1/gameend","Canvas1/yesorno","Canvas1/yesornowithrect","Canvas1/yesornowithbt","Canvas1/enterwithrect","Canvas1/enterwithbt","Canvas1/enterwithchild","Canvas/eventwithbt","Canvas1/blackevent","Canvas1/map","Canvas1/movelist","Canvas/applydetail",0};
 for(int i=0;no[i]&&!fault;i++)if(find(no[i]))return NO;return !fault;
}
static BOOL storySameBranch(S a,S b){return (!a&&!b)||[a isEqual:b];}
