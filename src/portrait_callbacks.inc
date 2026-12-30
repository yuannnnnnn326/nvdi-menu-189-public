static BOOL clearBoundView(int j);
static void movementNativeReady(P root,P fc,int pid,P img,P src,S key);
static int specialPortrait(P img){
 P a=component(find("Canvas1/info/bg/content/face"),"Image");fault=0;if(img==a)return 1;
 P b=component(find("Canvas/infotoface/face/Image"),"Image");fault=0;if(img==b)return 2;
 P c=component(find("Canvas/top/face/Image"),"Image");fault=0;return img==c?3:0;
}
static BOOL realFaceCamera(P root,P fc,int pid,P img){return fc&&fc==nativeRequestCamera(root,pid,img)&&!fault;}
static void onPortraitRequest(P fc,int pid,P img){
 crownTraceCallback("REQ.enter",img,0,pid);
 if(!ready||!thread_current()||!img||!pid||studio||fastFaceBusy||portraitRendering)return;
 int existing=userIndex(img);BOOL interesting=existing>=0||[styledIDs containsObject:@(pid)]||img==managed(crownImage)||img==managed(viewSlots[0].img)||img==managed(viewSlots[1].img);
 if(!interesting)for(int n=0;n<160;n++)if(masks[n].img&&managed(masks[n].img)==img){interesting=YES;break;}
 if(!interesting){crownTraceCallback("REQ.not_interesting",img,0,pid);return;}
 int saved=fault;fault=0;fastFaceBusy=1;
 @try{
 P root=field("root0");S key=speechKey(pid);if(!root||!realFaceCamera(root,fc,pid,img)||!thumbOwner(root,pid,img,key))return;
 int j=userIndex(img);if(j>=0){int k=boundThumb(bound[j]);if(k>=0&&thumbs[k].pid==pid&&[thumbKeys[k]isEqual:key]){bindThumb(k,root,img);lastSwap=0;return;}releaseUser(j);if(users[j])return;}
 for(int k=0;k<160;k++)if(masks[k].img&&managed(masks[k].img)==img&&(masks[k].pid!=pid||masks[k].root!=root||masks[k].run!=campaign||![maskKeys[k]isEqual:key]))maskRelease(k);
 int special=specialPortrait(img);
 if(special==1||special==2){int k=special-1;if(viewSlots[k].pid&&viewSlots[k].pid!=pid&&managed(viewSlots[k].img)==img)clearBoundView(k);}
 if(special==3&&crownPID&&crownPID!=pid&&managed(crownImage)==img)clearCrown();
 if(![styledIDs containsObject:@(pid)]||!thumbStyle(pid,key)||fault){maskForImage(img);return;}
 if(!special)for(int k=0;k<48;k++)if(thumbs[k].pid==pid&&[thumbKeys[k]isEqual:key]&&bindThumb(k,root,img)){lastSwap=0;return;}
 maskTrack(root,pid,img,key);lastSwap=0;
 }@finally{fault=saved;fastFaceBusy=0;}
}
static void onFace(P img,P src){
 crownTraceCallback("FACE.native_set",img,src,0);
 if(!img||!src||fastFaceBusy||studio||portraitRendering)return;
 if(img==managed(crownImage))crownOnFace(img,src);
 if(!styledIDs.count){crownTraceCallback("FACE.no_style",img,src,0);return;}
 int saved=fault;fault=0;fastFaceBusy=1;
 @try{
 P root=field("root0");int j=userIndex(img);
 if(j>=0){int k=boundThumb(bound[j]);if(k>=0&&thumbOwner(root,thumbs[k].pid,img,thumbKeys[k])){bindThumb(k,root,img);lastSwap=0;return;}releaseUser(j);}
 int special=specialPortrait(img);
 P cache=field("faceCache");if(!cache||fault)return;
 if(!special)for(int k=0;k<48;k++)if(thumbs[k].pid&&thumbKeys[k]){
  int pid=thumbs[k].pid;fault=0;
  if(!thumbOwner(root,pid,img,thumbKeys[k])||fault)continue;
  P got=thumbCache(cache,pid);if(fault||(got!=src&&managed(thumbs[k].src)!=src))continue;
  if(bindThumb(k,root,img)){lastSwap=0;return;}
 }
 // First cached appearance can also reset alpha inside Image.set_sprite. Match the true latest NPC and cached sprite, never the text or scene name.
 for(U i=0;i<styledIDs.count;i++){int pid=[styledIDs[i]intValue];fault=0;S key=speechKey(pid);if(thumbOwner(root,pid,img,key)&&!fault&&thumbCache(cache,pid)==src&&!fault&&thumbStyle(pid,key)){maskTrack(root,pid,img,key);break;}}
 lastSwap=0;
 }@finally{fault=saved;fastFaceBusy=0;}
}
static void onAsyncPortrait(P fc,int pid,P img,P src,P actor){
 crownTraceCallback("ASYNC.enter",img,src,pid);
 if(!ready||!thread_current()||!img||!src||!pid||!actor||fastFaceBusy||studio||portraitRendering)return;
 int saved=fault;fault=0;
 @try{P root=field("root0");S key=speechKey(pid);
  if(!root||person(pid)!=actor||!realFaceCamera(root,fc,pid,img)||!thumbOwner(root,pid,img,key)||fault||invoke(img,"get_sprite",0,0)!=src||fault||thumbCache(field("faceCache"),pid)!=src||fault)return;
  // Cache is now populated and raw sprite belongs to the latest request. No render call from the native coroutine.
  crownTraceCallback("ASYNC.validated",img,src,pid);onFace(img,src);fault=0;
  movementNativeReady(root,fc,pid,img,src,key);fault=0;
  if([styledIDs containsObject:@(pid)]&&thumbStyle(pid,key)&&!fault)maskTrack(root,pid,img,key);
  lastSwap=0;
 }@finally{fault=saved;}
}