static void maintainBoundLooks(P root,P dict){
 if(!root||!dict)return;
 for(int j=0;j<160;j++)if(users[j]){
  fault=0;P img=managed(users[j]);int k=boundThumb(bound[j]);
  if(k<0||!thumbOwner(root,thumbs[k].pid,img,thumbKeys[k])||fault){releaseUser(j);continue;}
  // The native latest-request dictionary proves the SAME NPC owns this Image even if its cache entry is absent/in flight.
  // A changed face/rule stamp is not an ownership change. Keep the entire old composite until new render is complete.
  bindThumb(k,root,img);fault=0;
 }
 fault=0;
}
static BOOL thumbCurrent(int j){
 FaceThumb *t=thumbs+j;if(!t->pid||!thumbKeys[j])return NO;
 S key=speechKey(t->pid);if(![key isEqual:thumbKeys[j]]||fault||t->stamp!=lookStamp(t->pid)||fault)return NO;
 NSArray *layers=layersOf(key),*wear=wearFor(t->pid,key);S ear=earFor(t->pid,key);
 return !fault&&[layers isEqual:thumbLayers[j]]&&[wear isEqual:thumbWears[j]]&&((!ear&&!thumbEars[j])||[ear isEqual:thumbEars[j]]);
}
static BOOL makeThumb(int j,P root,P img,int pid,S key){
 if(thumbQuarantine[j].sprite||!thumbOwner(root,pid,img,key)||fault)return NO;
 U run=campaign,stamp=lookStamp(pid);NSArray *layers=layersOf(key),*wear=wearFor(pid,key);S ear=earFor(pid,key);
 if(!stamp||fault||(!layers.count&&!wear.count&&!ear.length))return NO;
 P dict=field("faceCache"),src=thumbCache(dict,pid);if(!existsUnity(src)||fault||invoke(img,"get_sprite",0,0)!=src||fault)return NO;
 if(mini.cutSprite||mini.cutTex||mini.img)clearSurface(&mini);
 P sprite=0;portraitRendering++;
 @try{sprite=nativeCut(&mini,img,pid,partsFor(layers));}@finally{portraitRendering--;}
 if(!sprite||!mini.cutSprite||!mini.cutTex||fault||(wear.count&&!mini.wearApplied)||(ear.length&&!mini.earApplied)){fault=0;clearSurface(&mini);return NO;}
 // The native transaction can change caches; use the current native entry and verify all ownership and rule snapshots again.
 dict=field("faceCache");src=thumbCache(dict,pid);
 if(run!=campaign||!thumbOwner(root,pid,img,key)||fault||lookStamp(pid)!=stamp||fault||![layers isEqual:layersOf(key)]||![wear isEqual:wearFor(pid,key)]||fault||!((!ear&&!earFor(pid,key))||[ear isEqual:earFor(pid,key)])||fault||!existsUnity(src)||invoke(img,"get_sprite",0,0)!=src||fault){fault=0;clearSurface(&mini);return NO;}
 if(mini.wearSrc&&managed(mini.wearSrc)!=src){clearSurface(&mini);return NO;}
 BOOL nw=mini.wearSrc!=0;unsigned ref=nw?mini.wearSrc:gchandle_new(src,0);if(!ref){clearSurface(&mini);return NO;}
 FaceThumb next=(FaceThumb){pid,ref,mini.cutTex,mini.cutSprite,YES,nw,stamp},old=thumbs[j];mini=(Portrait){0};
 // Swap all visible images for this exact identity before disposing anything. Preflight, apply, read back; if one fails preserve old.
 int slots0[160],count=0,attempts=0;BOOL ok=YES;
 if(old.pid)for(int i=0;i<160;i++)if(users[i]&&bound[i]==old.sprite){
  P u=managed(users[i]);fault=0;
  if(!thumbOwner(root,pid,u,key)||fault){releaseUser(i);if(users[i]&&bound[i]==old.sprite){ok=NO;break;}continue;}
  P base=invoke(u,"get_sprite",0,0),active=invoke(u,"get_overrideSprite",0,0);
  if(fault){ok=NO;break;}
  if(active&&active!=base&&active!=managed(old.sprite)){releaseUser(i);if(users[i]&&bound[i]==old.sprite){ok=NO;break;}continue;}
  slots0[count++]=i;
 }
 if(ok)for(int x=0;x<count;x++){
  int i=slots0[x];P u=managed(users[i]);attempts=x+1;fault=0;
  if(!thumbOwner(root,pid,u,key)||fault){ok=NO;break;}
  invoke(u,"set_overrideSprite",1,(P[]){sprite});if(fault||invoke(u,"get_overrideSprite",0,0)!=sprite||fault){ok=NO;break;}
 }
 if(!ok){BOOL restored=YES;
  for(int x=0;x<attempts;x++){
   int i=slots0[x];P u=managed(users[i]);fault=0;if(!thumbOwner(root,pid,u,key)||fault){restored=NO;continue;}
   P active=invoke(u,"get_overrideSprite",0,0);if(fault){restored=NO;continue;}
   if(active==sprite){invoke(u,"set_overrideSprite",1,(P[]){managed(old.sprite)});if(fault||invoke(u,"get_overrideSprite",0,0)==sprite||fault)restored=NO;}
  }
  if(restored){if(next.src)gchandle_free(next.src);disposeArt(next.sprite);disposeArt(next.tex);}else{thumbQuarantine[j]=next;quarantineOf[j]=old.sprite;}
  fault=0;return NO;
 }
 for(int x=0;x<count;x++){int i=slots0[x];bound[i]=next.sprite;maskForImage(managed(users[i]));}
 thumbs[j]=next;thumbKeys[j]=key;thumbLayers[j]=[layers copy];thumbWears[j]=[wear copy];thumbEars[j]=[ear copy];
 if(old.src)gchandle_free(old.src);if(old.sprite)disposeArt(old.sprite);if(old.tex)disposeArt(old.tex);fault=0;
 return bindThumb(j,root,img);
}
static void sweepThumbs(BOOL dirty){
 static double next;double now=[NSDate.date timeIntervalSinceReferenceDate];
 if(dirty)styledIDs=nil;else if(now<next&&lastSwap>0)return;lastSwap=now;next=now+.28;
 static int rescans;static double checkAgain;
 if(dirty){rescans=0;checkAgain=now+2;}
 if(!styledIDs)styledIDs=indexedFaces();else if((rescans<2||uniformRules().count)&&now>=checkAgain){styledIDs=indexedFaces();rescans++;checkAgain=now+5;}
 for(int i=0;i<48;i++)if(thumbs[i].pid){fault=0;S key=speechKey(thumbs[i].pid);if(![styledIDs containsObject:@(thumbs[i].pid)]||![key isEqual:thumbKeys[i]]||fault)dropThumb(i);}
 if(!styledIDs.count||!uiImage||!unityObj)return;
 P root=field("root0"),dict=field("faceCache");if(!root||!dict||fault)return;
 for(int j=0;j<48;j++)thumbs[j].seen=NO;
 maintainBoundLooks(root,dict);
 P cls=class_from_name(uiImage,"UnityEngine.UI","Image");if(!cls)return;
 P type=type_get_object(class_get_type(cls));unsigned char no=0;P list=call(unityObj,0,"FindObjectsOfType",2,(P[]){type,&no});
 if(!list||fault||array_length(list)>12000||array_object_header_size()!=32)return;
 U n=array_length(list);P *images=(P*)((char*)list+32);
 P detailImage=component(find("Canvas1/info/bg/content/face"),"Image");P meetImage=component(find("Canvas/infotoface/face/Image"),"Image");P topImage=component(find("Canvas/top/face/Image"),"Image");
 static P originals[12000];fault=0;
 for(U i=0;i<n;i++){P img=images[i];originals[i]=img&&img!=topImage&&img!=detailImage&&img!=meetImage?invoke(img,"get_sprite",0,0):0;fault=0;}
 int quota=4;
 for(U h=0;h<styledIDs.count;h++){
  fault=0;int pid=[styledIDs[h]intValue];S key=speechKey(pid);P src=thumbCache(dict,pid);if(!existsUnity(src)||fault||!key.length)continue;
  int slot=-1;for(int j=0;j<48;j++)if(thumbs[j].pid==pid&&[thumbKeys[j]isEqual:key]){slot=j;break;}
  BOOL stale=slot>=0&&!thumbCurrent(slot);fault=0;
  for(U i=0;i<n;i++){
   P img=images[i];fault=0;if(originals[i]!=src||!thumbOwner(root,pid,img,key)||fault)continue;
   if(slot<0)for(int j=0;j<48;j++)if(!thumbs[j].pid&&!thumbQuarantine[j].sprite){slot=j;break;}
   if(slot<0)for(int j=0;j<48;j++)if(!thumbs[j].seen&&!thumbQuarantine[j].sprite){BOOL busy0=NO;for(int x=0;x<160;x++)if(users[x]&&bound[x]==thumbs[j].sprite){busy0=YES;break;}if(!busy0){dropThumb(j);if(!thumbs[j].pid){slot=j;break;}}}
   if(slot<0)break;
   if(thumbs[slot].pid)bindThumb(slot,root,img);
   if((!thumbs[slot].pid||stale)&&!thumbQuarantine[slot].sprite&&quota>0){quota--;if(makeThumb(slot,root,img,pid,key))stale=NO;fault=0;}
   if(thumbs[slot].pid)bindThumb(slot,root,img);fault=0;
  }
 }
 for(int j=0;j<48;j++)if(!thumbs[j].seen&&thumbs[j].pid&&!existsUnity(managed(thumbs[j].sprite)))dropThumb(j);
 fault=0;
}