/* Shared native Unity UI helpers used by ordinary menu modules. */
static BOOL swEventFresh(P,BOOL),swAdd(P,P,int),swText(P,S);
static S swSelfReason;
static P v4nTr(P obj){return obj?invoke(obj,"get_transform",0,0):0;}
static BOOL v4nActive(P obj,BOOL yes){if(!obj||fault)return NO;unsigned char b=yes;invoke(obj,"SetActive",1,(P[]){&b});return !fault&&boolean(invoke(obj,"get_activeSelf",0,0))==yes&&!fault;}
static P v4nClone(P source,P parent,const char *name){
 if(!source||!parent||fault)return 0;P o=call(unityObj,0,"Internal_CloneSingle",1,(P[]){source});if(!o||o==source||fault)return 0;
 if(!v4nActive(o,NO)){fault=0;call(unityObj,0,"Destroy",1,(P[]){o});return 0;}
 P t=v4nTr(o);unsigned char no=0;CandidateVec scale={1,1,1};invoke(o,"set_name",1,(P[]){string_new(name)});invoke(t,"SetParent",2,(P[]){parent,&no});invoke(t,"set_localScale",1,(P[]){&scale});
 if(fault||invoke(t,"get_parent",0,0)!=parent||fault){fault=0;call(unityObj,0,"Destroy",1,(P[]){o});return 0;}return o;
}
static BOOL v4nRect(P obj,XY pos,XY size,float scale){P tr=v4nTr(obj);if(!tr||fault)return NO;XY center={.5,.5},pivot={0,1};CandidateVec s={scale,scale,1};invoke(tr,"set_anchorMin",1,(P[]){&center});invoke(tr,"set_anchorMax",1,(P[]){&center});invoke(tr,"set_pivot",1,(P[]){&pivot});invoke(tr,"set_sizeDelta",1,(P[]){&size});invoke(tr,"set_anchoredPosition",1,(P[]){&pos});invoke(tr,"set_localScale",1,(P[]){&s});return !fault;}
static BOOL v4nText(P parent,const char *path,S value){P obj=childObj(v4nTr(parent),path);return obj&&swText(obj,value?:@"")&&!fault;}
static BOOL v4nBind(P obj,NSMutableArray *list,Action action){
 P b=component(obj,"Button"),tr=v4nTr(obj);if(!b||!tr||fault){generalTraceNote(@"DLC.bind",@"B01 Button/Transform inaccessible");return NO;}if(!swEventFresh(b,NO)){generalTraceNote(@"DLC.bind",fmt(@"B02 fresh event fault=%d",fault));return NO;}P ev=invoke(b,"get_onClick",0,0);if(!ev||fault||!swAdd(ev,tr,0)){generalTraceNote(@"DLC.bind",fmt(@"B03 %@ fault=%d",swSelfReason?:@"event unavailable",fault));return NO;}
 unsigned h=gchandle_new(tr,0);if(!h)return NO;[list addObject:@[@((U)h),[action copy]]];return YES;
}

/* Shared native UI visibility and handle lifecycle helpers. */
static BOOL v4nHide(P parent,const char *path){P obj=childObj(v4nTr(parent),path);return obj&&v4nActive(obj,NO);}
static void v4nFree(NSMutableArray *buttons){for(U i=0;i<buttons.count;i++){unsigned h=[buttons[i][0]unsignedLongValue];if(h)gchandle_free(h);}while(buttons.count)[buttons removeObjectAtIndex:buttons.count-1];}
static void v4nDestroy(unsigned h,BOOL unparent){if(!h)return;fault=0;P o=managed(h);if(existsUnity(o)){fault=0;v4nActive(o,NO);fault=0;if(unparent){P tr=v4nTr(o);unsigned char no=0;if(tr)invoke(tr,"SetParent",2,(P[]){0,&no});fault=0;}call(unityObj,0,"Destroy",1,(P[]){o});}gchandle_free(h);fault=0;}
