// Per-image native owner certificate. addface/tryusecachedface record this before the native TryUseCurrentCachedSprite entry.
static int portraitRendering;
static P visibleReport(void);
// Report detail may be visible while renderStyles is deliberately held.
// Do not hide that original Image while a replacement is not eligible.
static BOOL portraitReportDetail(P img){
 if(!img||!ready||!thread_current())return NO;
 int saved=fault;fault=0;
 P exact=component(find("Canvas1/info/bg/content/face"),"Image");
 BOOL same=exact==img&&!fault;
 if(same){
  P report=visibleReport();BOOL reportActive=report&&boolean(invoke(report,"get_activeInHierarchy",0,0))&&!fault;
  if(!reportActive){P root=field("root0");same=nativeReadOnlyPresentation(root)==2&&!fault;}
 }
 fault=saved;return same;
}
static BOOL thumbOwner(P root,int pid,P img,S key){
 if(!root||root!=looksRoot||looksRun!=campaign||!pid||!img||!key.length||!existsUnity(img)||fault)return NO;
 if(![key isEqual:speechKey(pid)]||fault)return NO;
 return nativeRequestCamera(root,pid,img)!=0&&!fault;
}
static int userIndex(P img){for(int j=0;j<160;j++)if(users[j]&&managed(users[j])==img)return j;return -1;}
static int boundThumb(unsigned handle0){if(handle0)for(int j=0;j<48;j++)if(thumbs[j].pid&&thumbs[j].sprite==handle0)return j;return -1;}
static P thumbCache(P dict,int pid){P e=dict&&boolean(invoke(dict,"ContainsKey",1,(P[]){&pid}))?invoke(dict,"get_Item",1,(P[]){&pid}):0;return e&&!fault?dataOf(e,"Sprite"):0;}
static BOOL thumbStyle(int pid,S key){return key.length&&(layersOf(key).count||hasNativeLook(pid,key))&&!fault;}
// First appearance only: hold a known custom portrait transparent until a complete override is present. Never touch unrelated UI or a non-1 native alpha.
typedef struct {unsigned img,renderer;int pid;P root;U run;double until;} ThumbMask;
static ThumbMask masks[160];static S maskKeys[160];
typedef struct {P image,root;int pid;U run;double until;} MaskCooldown;
static MaskCooldown maskCooldown[160];static int maskCooldownNext;
static void maskRelease(int j){
 ThumbMask *m=masks+j;if(!m->img)return;
 int saved=fault;fault=0;P img=managed(m->img),r=managed(m->renderer);
 if(existsUnity(img)&&existsUnity(r)&&!fault&&invoke(img,"get_canvasRenderer",0,0)==r&&!fault){
  float a=real(invoke(r,"GetAlpha",0,0));if(!fault&&a==0){float one=1;invoke(r,"SetAlpha",1,(P[]){&one});if(fault||real(invoke(r,"GetAlpha",0,0))!=1||fault){fault=saved;return;}}
 }
 if(fault){fault=saved;return;}
 if(m->img)gchandle_free(m->img);if(m->renderer)gchandle_free(m->renderer);*m=(ThumbMask){0};maskKeys[j]=nil;fault=saved;
}
static void maskForImage(P img){for(int j=0;j<160;j++)if(masks[j].img&&managed(masks[j].img)==img)maskRelease(j);}
static void clearPortraitMasks(void){for(int j=0;j<160;j++)maskRelease(j);}
static void maskPump(void){
 int saved=fault;double now=[NSDate.date timeIntervalSinceReferenceDate];P root=0;fault=0;if(ready)root=field("root0");fault=0;
 for(int j=0;j<160;j++)if(masks[j].img){ThumbMask *m=masks+j;P img=managed(m->img);fault=0;
  BOOL same=m->root==root&&m->run==campaign&&thumbOwner(root,m->pid,img,maskKeys[j]);
  P src=same?invoke(img,"get_sprite",0,0):0,active=same?invoke(img,"get_overrideSprite",0,0):0;
  if(now>=m->until&&same&&(!active||active==src)){maskCooldown[(maskCooldownNext=(maskCooldownNext+1)%160)]=(MaskCooldown){img,root,m->pid,campaign,now+5.0};}
  if(!same||fault||now>=m->until||(active&&active!=src)||portraitReportDetail(img))maskRelease(j);
 }
 fault=saved;
}
static void maskTrack(P root,int pid,P img,S key){
 if(!thumbOwner(root,pid,img,key)||fault)return;
 if(portraitReportDetail(img)){maskForImage(img);if(generalTraceArmed)generalTraceNote(@"portrait.report.mask",@"native profile not hidden by deferred custom renderer");return;}
 P src=invoke(img,"get_sprite",0,0),active=invoke(img,"get_overrideSprite",0,0);if(fault||(active&&active!=src))return;
 double now=[NSDate.date timeIntervalSinceReferenceDate];int freeSlot=-1;
 for(int j=0;j<160;j++)if(maskCooldown[j].image==img&&maskCooldown[j].root==root&&maskCooldown[j].pid==pid&&maskCooldown[j].run==campaign&&now<maskCooldown[j].until)return;
 for(int j=0;j<160;j++){
  if(!masks[j].img){if(freeSlot<0)freeSlot=j;continue;}
  if(managed(masks[j].img)==img){if(masks[j].pid==pid&&masks[j].root==root&&masks[j].run==campaign&&[maskKeys[j]isEqual:key]){
   // The native assignment may reset alpha. Reapply only known alpha=1 before the frame, without extending the original timeout.
   P r=managed(masks[j].renderer);if(now<masks[j].until&&existsUnity(r)&&invoke(img,"get_canvasRenderer",0,0)==r&&!fault&&real(invoke(r,"GetAlpha",0,0))==1&&!fault){float zero=0;invoke(r,"SetAlpha",1,(P[]){&zero});if(fault){fault=0;maskRelease(j);}}
   return;}
   maskRelease(j);if(masks[j].img)return;freeSlot=j;break;}
 }
 if(freeSlot<0)return;
 P r=invoke(img,"get_canvasRenderer",0,0);if(!existsUnity(r)||fault||real(invoke(r,"GetAlpha",0,0))!=1||fault)return;
 unsigned ih=gchandle_new(img,0),rh=gchandle_new(r,0);if(!ih||!rh){if(ih)gchandle_free(ih);if(rh)gchandle_free(rh);return;}
 masks[freeSlot]=(ThumbMask){ih,rh,pid,root,campaign,now+5.0};maskKeys[freeSlot]=key;
 float zero=0;invoke(r,"SetAlpha",1,(P[]){&zero});if(fault||real(invoke(r,"GetAlpha",0,0))!=0||fault){fault=0;maskRelease(freeSlot);}
}
// A failed swap may leave either image assigned; retain both resources rather than free an unverified live Sprite.
static FaceThumb thumbQuarantine[48];static unsigned quarantineOf[48];
static P quarantineSprite(unsigned old){for(int i=0;i<48;i++)if(quarantineOf[i]==old)return managed(thumbQuarantine[i].sprite);return 0;}
static void releaseUser(int j);
static BOOL bindThumb(int k,P root,P img){
 FaceThumb *t=thumbs+k;if(!t->pid||!thumbOwner(root,t->pid,img,thumbKeys[k])||fault)return NO;
 P sprite=managed(t->sprite),src=invoke(img,"get_sprite",0,0),active=invoke(img,"get_overrideSprite",0,0);
 if(!existsUnity(sprite)||fault)return NO;
 int j=userIndex(img);if(j>=0&&bound[j]!=t->sprite){releaseUser(j);if(users[j])return NO;j=-1;}
 if(active&&active!=src&&active!=sprite)return NO;
 if(j<0){for(int i=0;i<160;i++)if(!users[i]){j=i;break;}if(j<0)return NO;unsigned ih=gchandle_new(img,0);if(!ih)return NO;users[j]=ih;bound[j]=t->sprite;}
 if(active!=sprite){invoke(img,"set_overrideSprite",1,(P[]){sprite});if(fault)return NO;}
 if(invoke(img,"get_overrideSprite",0,0)!=sprite||fault)return NO;
 maskForImage(img);t->seen=YES;return YES;
}