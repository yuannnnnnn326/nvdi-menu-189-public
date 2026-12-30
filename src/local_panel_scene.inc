/* Offline private candidate. Hooks into accepted VL00 click only when
 * explicitly called. UIKit's EXISTING closable panel, no fullscreen shield,
 * no Unity Canvas/RaycastAll, no native scene/location/save mutations.
 * The PNG must be explicitly supplied by this player (or their own IPA
 * export); no project-specific or preselected portrait/background data.
 * Does not claim native scene or native interaction. No automatic caller. */
@interface CALayer(ZZLocalPanelImage)
@property id contents;
@property(copy) S contentsGravity;
@end
static U ulEpoch,ulSerial;
static int ulWalkOrdinal;
static double ulDeadline;
static BOOL ulActive;
static Box ulBox;
static VLOC ulOrigin;
static S ulKey,ulTitle,ulResult;
static NSData *ulPNG;
static void ulFinish(S why){
 ++ulSerial;ulActive=NO;
 if(ulBox&&panel==ulBox)fold();
 ulBox=nil;ulOrigin=(VLOC){0};ulKey=ulTitle=nil;ulPNG=nil;
 ulResult=why;generalTraceNote(@"UL.result",why);
}
static BOOL ulValidOrigin(void){
 return ulActive&&!panel&&nraScope(ulOrigin.nra)&&vlNativeRows(&ulOrigin,NO,9)&&vlPrefab(&ulOrigin,NO)&&!fault;
}
static BOOL ulDraw(void);
static void ulAction(U epoch,BOOL walk){
 if(!ulActive||epoch!=ulEpoch||panel!=ulBox||!ulBox)return;
 int old=fault;fault=0;
 @try{
  fold();ulBox=nil;
  if([NSDate.date timeIntervalSinceReferenceDate]>=ulDeadline||!ulValidOrigin()){ulFinish(@"UL06 scope lost; no receipt");return;}
  if(!walk){ulFinish(fmt(@"UL00 returned; walk receipts=%d; local only",ulWalkOrdinal));return;}
  if(ulWalkOrdinal>=128||!ulDraw()){ulFinish(@"UL07 redraw failed; no receipt");return;}
  ++ulWalkOrdinal;ulResult=fmt(@"UL03 local walk receipt epoch=%llu ordinal=%d",(unsigned long long)epoch,ulWalkOrdinal);
  generalTraceNote(@"UL.walk",ulResult);
 }@catch(id ex){ulFinish(@"UL08 action exception; no receipt");}
 @finally{fault=old;}
}
static BOOL ulDraw(void){
 if(!ulActive||!ulPNG||panel)return NO;
 P cg=thumbnail(ulPNG,1536);if(!cg)return NO;
 @try{
  Box local=box(ulTitle,@"");if(!local||local!=panel)return NO;
  ulBox=local;
  double h=smaller(span*.57,larger(72,rows.bounds.h-116));
  UIView *image=[UIView new];image.frame=(Rect){0,y,span,h};image.userInteractionEnabled=NO;image.clipsToBounds=YES;
  image.layer.contents=(__bridge id)cg;image.layer.contentsGravity=@"resizeAspect";
  [rows addSubview:image];y+=h+7;
  U epoch=ulEpoch;
  item(local,@"漫步",^{ulAction(epoch,YES);});
  item(local,@"返回",^{ulAction(epoch,NO);});
  closeBox(local,@"关闭");
  return panel==ulBox&&image.superview==rows&&image.layer.contents!=nil;
 }@finally{CFRelease(cg);}
}
static void ulWatch(U serial){
 if(!ulActive||serial!=ulSerial)return;
 int old=fault;fault=0;BOOL next=NO;
 @try{
  // Never implicitly open/fold another view. If user closes/home/toggles,
  // dispose only this state; do not touch the unrelated UIKit panel.
  if(panel!=ulBox||!ulBox||ulBox.superview!=window()||UIApplication.sharedApplication.applicationState||[NSDate.date timeIntervalSinceReferenceDate]>=ulDeadline||!vsLeaseCore(ulOrigin.nra,ulOrigin.raw)){
   ulFinish(@"UL09 closed, timed out, or native scope changed; local lease cleared");return;
  }
  next=YES;
 }@catch(id ex){ulFinish(@"UL08 watcher exception");}
 @finally{fault=old;if(next&&ulActive&&serial==ulSerial)later(.75,^{ulWatch(serial);});}
}
/* Call only from an explicit lease owning the accepted native move row.
 * Revalidates the actual original-generation sentinel and exact nine rows
 * AFTER normal VL00 owned row cleanup, not a simulated click or location. */
static __attribute__((used)) BOOL ulConsumeEntry(S key,S title,NSData*png){
 if(ulActive||panel||!vlRow||!vlSentinel||!storyString(key,1,64)||!nnLiteral(title)||title.length>24||!backgroundPNG(png.bytes,png.length))return NO;
 int old=fault;fault=0;BOOL ok=NO;
 @try{
  P row=managed(vlRow),sent=managed(vlSentinel);
  if(!existsUnity(row)||!existsUnity(sent)||!vlNativeRows(&vlScope,NO,10)||!vlPrefab(&vlScope,NO)||!vlOwnedRow(row)||!vlReceipt(row,sent)||!vlLabelMatches(row)||fault||boolean(invoke(sent,"get_activeSelf",0,0))||fault)return NO;
  VLOC from=vlScope;
  if(!vlClose())return NO;
  ulActive=YES;ulOrigin=from;ulKey=key;ulTitle=title;ulPNG=png;ulWalkOrdinal=0;++ulEpoch;
  ulDeadline=[NSDate.date timeIntervalSinceReferenceDate]+60;
  if(!ulValidOrigin()||!ulDraw())return NO;
  U serial=++ulSerial;ulResult=@"UL01 real native move row receipt; local scene entered, native position unchanged";
  generalTraceNote(@"UL.entry",ulResult);later(.75,^{ulWatch(serial);});ok=YES;return YES;
 }@catch(id ex){return NO;}
 @finally{if(!ok&&ulActive)ulFinish(@"UL05 local panel entry rejected");fault=old;}
}

/* Private explicit PNG + movement row diagnostic. The clipboard is read
 * only from a button labelled PNG; no automatic read or bundled default. */
static BOOL ulEntryArmed;
static U ulEntrySerial;
static double ulEntryUntil;
static NSData *ulEntryPNG;
static S ulEntryTitle;
static BOOL ulEntryStop(S why){
 ++ulEntrySerial;ulEntryArmed=NO;
 int old=fault;fault=0;BOOL exact=NO,clean=NO;
 @try{
  VLOC from=vlScope;
  // Keep ordinary user panel alone. vlClose can discard only the owned
  // row without exact original layout proof when original context changed.
  BOOL before=!panel&&vlRow&&vlSentinel&&vlNativeRows(&from,NO,10)&&vlPrefab(&from,NO)&&!fault;
  fault=0;clean=vlClose();
  if(clean&&before){fault=0;exact=vlNativeRows(&from,NO,9)&&vlPrefab(&from,NO)&&!fault;}
  return clean&&exact;
 }@finally{
  ulEntryPNG=nil;ulEntryTitle=nil;fault=old;
  ulResult=fmt(@"%@; owned cleanup=%d exact layout=%d",why,clean,exact);generalTraceNote(@"UL.result",ulResult);
 }
}
static void ulEntryTick(U serial){
 if(!ulEntryArmed||serial!=ulEntrySerial)return;
 int old=fault;fault=0;BOOL next=NO;
 @try{
  if(!vsLeaseCore(vlScope.nra,vlScope.raw)||UIApplication.sharedApplication.applicationState||[NSDate.date timeIntervalSinceReferenceDate]>=ulEntryUntil){ulEntryStop(@"UL10 entry deadline/scope lost; no scene");return;}
  if(panel){next=YES;return;}
  P row=managed(vlRow),sent=managed(vlSentinel);
  if(!existsUnity(row)||!existsUnity(sent)||!vlNativeRows(&vlScope,NO,10)||!vlPrefab(&vlScope,NO)||!vlOwnedRow(row)||!vlReceipt(row,sent)||!vlLabelMatches(row)||fault){ulEntryStop(@"UL11 real row scope lost; no scene");return;}
  BOOL clicked=!boolean(invoke(sent,"get_activeSelf",0,0));if(fault){ulEntryStop(@"UL12 button receipt unreadable");return;}
  if(!clicked){next=YES;return;}
  NSData *png=ulEntryPNG;S title=ulEntryTitle;
  // Only this lease owns the row. Disable lease before handoff so no
  // other timer can consume same sentinel. ulConsumeEntry rechecks it.
  ++ulEntrySerial;ulEntryArmed=NO;ulEntryPNG=nil;ulEntryTitle=nil;
  if(!ulConsumeEntry(@"private:local-panel-test",title,png)){
   if(vlRow||vlSentinel)ulEntryStop(@"UL13 local panel handoff rejected");
   else if(!ulResult)ulResult=@"UL13 local panel handoff rejected";
  }
 }@catch(id ex){ulEntryStop(@"UL14 entry exception");}
 @finally{fault=old;if(next&&ulEntryArmed&&serial==ulEntrySerial)later(.30,^{ulEntryTick(serial);});}
}
/* Explicit file picker with separate exact delegate branch. Existing
 * document imports and scenery changes are untouched. The file picker
 * stages bytes only: no row until original generation/layout and decode
 * both revalidate after dismissal. */
#include "ul_image_header.h"
@interface NSDictionary(ZZULMeta)
-(id)objectForKey:(id)key;
@end
@interface NSObject(ZZULReadFile)
-(BOOL)isFileURL;
-(S)path;
+(id)fileHandleForReadingAtPath:(S)path;
-(NSData*)readDataOfLength:(U)n;
-(void)closeFile;
@end
@interface UIViewController(ZZULPickerDismiss)
-(void)dismissViewControllerAnimated:(BOOL)animated completion:(Action)done;
@end
static UIDocumentPickerViewController *ulPicker;
static NSMutableArray *ulRetiredPickers;
static UIViewController *ulPickerHost;
static void (^ulPickGuard)(NSData*);
static BOOL ulPicking,ulPickReturning;
static U ulPickSerial,ulPickRun;
static N ulPickGeneration;
static double ulPickStarted,ulPickDeadline,ulPickDismissDeadline;
static VLOC ulPickOrigin;
static Frame4 ulPickRects[10];static XY ulPickOffsets[9];
static NSData *ulPickBytes;
static S ulPickReadError;
static BOOL ulLayoutSame(BOOL capture){
 if(!vlNativeRows(&ulPickOrigin,NO,9)||!vlPrefab(&ulPickOrigin,NO)||fault)return NO;
 for(int i=0;i<10;i++){
  P tr=i==9?ulPickOrigin.transform:v4nTr(ulPickOrigin.original[i]);Frame4 rect={0};
  if(!tr||!candidateRect(tr,&rect)||fault)return NO;
  XY off=i==9?(XY){0,0}:swVec2(tr,"get_anchoredPosition");if(fault)return NO;
  if(capture){ulPickRects[i]=rect;if(i<9)ulPickOffsets[i]=off;}
  else {Frame4 before=ulPickRects[i];if(!swNear(before.x,rect.x)||!swNear(before.y,rect.y)||!swNear(before.w,rect.w)||!swNear(before.h,rect.h)||(i<9&&!swXY(ulPickOffsets[i],off)))return NO;}
 }
 return YES;
}
static BOOL ulOtherDiagnostic(void){return vlRow||vlSentinel||vsLeaseMode||vsRootH||vsSentinelH||nnHandle||nbeArmed||nmObservationActive()||pmObservationActive()||pbgNarrationOwns()||npaObservationRank();}
static void ulPickClear(S why){
 if(artPick==ulPickGuard)artPick=nil;
 if(ulPicker){ulPicker.delegate=nil;if(!ulRetiredPickers)ulRetiredPickers=[NSMutableArray new];[ulRetiredPickers addObject:ulPicker];while(ulRetiredPickers.count>2)[ulRetiredPickers removeObjectAtIndex:0];}
 ++ulPickSerial;ulPicking=ulPickReturning=NO;ulPicker=nil;ulPickerHost=nil;ulPickGuard=nil;
 ulPickBytes=nil;ulPickReadError=nil;ulPickOrigin=(VLOC){0};
 if(why){ulResult=why;generalTraceNote(@"UL.file.result",why);}
}
static BOOL ulPickTicket(void){
 return ulPicking&&ulPickGuard&&artPick==ulPickGuard&&generation==ulPickGeneration&&campaign==ulPickRun&&window().rootViewController==ulPickerHost;
}
static BOOL ulOldPicker(id picker){
 if(!picker)return NO;for(U i=0;i<ulRetiredPickers.count;i++)if(ulRetiredPickers[i]==picker)return YES;return NO;
}
static void ulPickWatch(U serial){
 if(!ulPicking||ulPickReturning||serial!=ulPickSerial)return;
 BOOL next=NO;
 @try{
  double now=[NSDate.date timeIntervalSinceReferenceDate];
  UIViewController *shown=ulPickerHost.presentedViewController;
  if(!ulPickTicket()||now>=ulPickDeadline){
   // End only our exact standard system picker. Never dismiss a different
   // UI controller or call a native game UI action. On expired return no row.
   UIDocumentPickerViewController *owned=ulPicker;
   BOOL exact=owned&&shown==owned&&window().rootViewController==ulPickerHost;
   ulPickClear(@"UL02-H 图片选择已过期或操作上下文变化；未创建地点");
   if(exact)[owned dismissViewControllerAnimated:YES completion:nil];return;
  }
  if(!shown&&now>=ulPickStarted+1.5){ulPickClear(@"UL02-J 文件选择器已退出；未创建地点");return;}
  next=YES;
 }@catch(id ex){ulPickClear(@"UL02-A 文件选择器状态异常；未创建地点");}
 @finally{if(next&&ulPicking&&serial==ulPickSerial)later(.50,^{ulPickWatch(serial);});}
}
static NSData*ulBoundedFile(id url,S*why){
 if(!why)return nil;*why=@"UL02-A 无文件或文件为空";
 if(!url||![url isFileURL])return nil;
 S path=[url path];if(!path.length)return nil;
 id attr=[NSFileManager.defaultManager attributesOfItemAtPath:path error:0];
 if(!attr||![[attr fileType]isEqual:@"NSFileTypeRegular"]){*why=@"UL02-A 文件尚未下载或不是普通文件";return nil;}
 U len=(U)[attr fileSize];if(!len)return nil;
 if(len>UL_IMAGE_MAX_BYTES){*why=@"UL02-B 文件超过12MiB";return nil;}
 // No unbounded generic NSData read. Resolve Foundation's existing file
 // handle class dynamically; read at most inspected length+1 (<=12MiB+1).
 Class(*lookup)(const char*)=dlsym((P)(long)-2,"objc_getClass");Class cls=lookup?lookup("NSFileHandle"):(Class)0;
 if(!cls){*why=@"UL02-A 系统文件读取接口不可用";return nil;}
 id fh=[(id)cls fileHandleForReadingAtPath:path];if(!fh){*why=@"UL02-A 无法打开已选文件";return nil;}
 @try{
  NSData *d=[fh readDataOfLength:len+1];
  if(d.length!=len){*why=d.length>UL_IMAGE_MAX_BYTES?@"UL02-B 文件超过12MiB":@"UL02-A 文件大小变化或读取不完整";return nil;}
  *why=nil;return d;
 }@finally{[fh closeFile];}
}
static S ulImageReason(ULIStatus code){
 switch(code){case ULI_NO_DATA:return @"UL02-A 图片内容为空";case ULI_SIZE:return @"UL02-B 文件超过12MiB";case ULI_TYPE:return @"UL02-C 仅支持实际PNG或JPEG格式";case ULI_HEADER:return @"UL02-D 图片文件头不完整或无效";case ULI_DIM:return @"UL02-E 原图尺寸超限（边长8192、总像素16777216）";case ULI_COLOR:return @"UL02-F 图片色彩格式或位深无效";default:return @"UL02-D 图片头检查失败";}
}
static NSData *ulNormalize(NSData *input,S*why){
 if(!why)return nil;ULIInfo meta={0};ULIStatus rc=uliInspect(input.bytes,input.length,&meta);
 if(rc!=ULI_OK){*why=ulImageReason(rc);return nil;}
 // ImageIO must identify the same actual format and dimensions before
 // decoding. All metadata APIs resolved dynamically to avoid new link refs.
 P (*copy)(P,U,P)=dlsym((P)(long)-2,"CGImageSourceCopyPropertiesAtIndex");P (*getType)(P)=dlsym((P)(long)-2,"CGImageSourceGetType");
 P *wk=dlsym((P)(long)-2,"kCGImagePropertyPixelWidth"),*hk=dlsym((P)(long)-2,"kCGImagePropertyPixelHeight");
 if(!copy||!getType||!wk||!hk||!*wk||!*hk){*why=@"UL02-G 系统图片检测接口不可用";return nil;}
 P src=CGImageSourceCreateWithData((__bridge P)input,0);if(!src){*why=@"UL02-G 图片无法解码";return nil;}
 @try{
  S type=(__bridge S)getType(src);
  if(![type isEqual:meta.kind==1?@"public.png":@"public.jpeg"]){*why=@"UL02-C 文件声明与真实图片格式不一致";return nil;}
  P prop=copy(src,0,0);if(!prop){*why=@"UL02-G 图片元数据无法读取";return nil;}
  @try{
   NSDictionary *dict=(__bridge NSDictionary*)prop;NSNumber *w=[dict objectForKey:(__bridge id)*wk],*h=[dict objectForKey:(__bridge id)*hk];
   if(!w||!h||w.unsignedLongValue!=meta.width||h.unsignedLongValue!=meta.height){*why=@"UL02-E 图片解码尺寸与文件头不一致";return nil;}
  }@finally{CFRelease(prop);}
 }@finally{CFRelease(src);}
 NSData *png=photoPNG(input);
 if(!png||!backgroundPNG(png.bytes,png.length)){*why=@"UL02-G 系统未能转换为有效RGB/RGBA PNG";return nil;}
 P image=thumbnail(png,1536);if(!image){*why=@"UL02-G 规范化图片无法真实解码";return nil;}
 U w=CGImageGetWidth(image),h=CGImageGetHeight(image);CFRelease(image);
 if(!w||!h||w>1536||h>1536||w*h>1536UL*1536UL){*why=@"UL02-E 规范化图片解码尺寸超限";return nil;}
 *why=nil;return png;
}
static void ulPickFinish(U serial){
 if(!ulPicking||!ulPickReturning||serial!=ulPickSerial)return;
 int old=fault;fault=0;BOOL next=NO,attemptingRow=NO;UIViewController *host=ulPickerHost;N ticket=ulPickGeneration;
 @try{
  double now=[NSDate.date timeIntervalSinceReferenceDate];
  if(!ulPickTicket()||now>=ulPickDeadline||now>=ulPickDismissDeadline){ulPickClear(@"UL02-H 图片选择已过期或操作上下文变化；未创建地点");return;}
  if(ulPickerHost.presentedViewController){next=YES;return;}
  // Existing artPick protects the original tick during picker dismissal;
  // nraScope explicitly requires it to be nil before native queries.
  artPick=nil;
  if(ulPickReadError){S why=ulPickReadError;ulPickClear(why);return;}
  if(panel||UIApplication.sharedApplication.applicationState||ulOtherDiagnostic()||!ulLayoutSame(NO)){ulPickClear(@"UL02-I 选择前后原版移动列表、身份或布局变化；未创建地点");return;}
  S why=nil;NSData *png=ulNormalize(ulPickBytes,&why);
  if(!png){ulPickClear(why?:@"UL02-G 图片规范化失败");return;}
  if([NSDate.date timeIntervalSinceReferenceDate]>=ulPickDeadline||generation!=ulPickGeneration||campaign!=ulPickRun||panel||UIApplication.sharedApplication.applicationState||ulOtherDiagnostic()||!ulLayoutSame(NO)){ulPickClear(@"UL02-H 图片处理期间环境变化；未创建地点");return;}
  VLOC prior=ulPickOrigin;ulPickClear(nil);
  // After pure image processing and exact scope recheck, create only the
  // verified original movement-list owned row. No synthetic place ID.
  attemptingRow=YES;
  if(!vlPresent(@"局部新地点试演")){if(vlRow||vlSentinel)ulEntryStop(vlStage?:@"UL02-I 原版移动列表未就绪");else ulResult=vlStage?:@"UL02-I 原版移动列表未就绪";return;}
  ulEntryArmed=YES;
  if(!vlNativeRows(&prior,NO,10)||!vlPrefab(&prior,NO)||fault){ulEntryStop(@"UL02-I 原始移动列表身份再次变化");return;}
  ulEntryPNG=png;ulEntryTitle=@"局部新地点试演";
  ulEntryUntil=[NSDate.date timeIntervalSinceReferenceDate]+45;
  U entry=++ulEntrySerial;ulResult=@"UL02 READY 已选择并解码图片，请点击原版移动列表新增行";
  generalTraceNote(@"UL.entry.arm",ulResult);later(.30,^{ulEntryTick(entry);});
 }@catch(id ex){if(ulPicking)ulPickClear(@"UL02-G 图片读取/解码异常；未创建地点");else if(ulEntryArmed||(attemptingRow&&(vlRow||vlSentinel)))ulEntryStop(@"UL14 entry exception");else ulResult=@"UL14 entry exception";}
 @finally{
  fault=old;
  if(next&&ulPicking&&serial==ulPickSerial)later(.15,^{ulPickFinish(serial);});
  else if(!ulPicking&&!ulEntryArmed&&!ulActive&&!panel&&ulResult&&host&&window().rootViewController==host&&!host.presentedViewController&&generation==ticket&&!UIApplication.sharedApplication.applicationState){
   S result=ulResult;Box local=box(@"局部新地点验收",result);item(local,@"复制验收结果",^{UIPasteboard.generalPasteboard.string=result;});closeBox(local,@"关闭");
  }
 }
}
/* Exact delegate ownership branch; return NO for all existing pickers. */
static BOOL ulPickerCancelled(id picker){
 if(!ulPicker||picker!=ulPicker)return ulOldPicker(picker);
 ulPickClear(@"UL02-J 已取消选择，未创建地点");return YES;
}
static BOOL ulPickerChosen(id picker,NSArray*urls){
 if(!ulPicker||picker!=ulPicker)return ulOldPicker(picker);
 if(ulPickReturning)return YES; // consume duplicate callbacks, no second read
 int old=fault;fault=0;
 @try{
  if(!ulPickTicket()||[NSDate.date timeIntervalSinceReferenceDate]>=ulPickDeadline){ulPickClear(@"UL02-H 图片选择已过期或操作上下文变化；未创建地点");return YES;}
  S why=nil;NSData *d=urls.count==1?ulBoundedFile(urls[0],&why):nil;
  ulPickBytes=d;ulPickReadError=why?:(!d?@"UL02-A 未收到所选文件":nil);
  ulPickReturning=YES;ulPickDismissDeadline=[NSDate.date timeIntervalSinceReferenceDate]+4;
  U serial=ulPickSerial;later(.36,^{ulPickFinish(serial);});return YES;
 }@catch(id ex){ulPickClear(@"UL02-A 文件读取失败，未创建地点");return YES;}
 @finally{fault=old;}
}
static BOOL ulDiagnosticActive(void){return ulPicking||ulEntryArmed||ulActive;}
static S ulDiagnosticResult(void){return ulResult;}
static void ulManualDiagnostic(void){
 int old=fault;fault=0;
 @try{
  if(ulPicking){ulResult=@"UL02-H 文件选择尚未结束，请关闭系统选择器";return;}
  if(ulEntryArmed){fold();ulEntryStop(@"UL15 entry manually cancelled");return;}
  if(ulActive){ulFinish(@"UL16 local panel manually cancelled");return;}
  if(artPick||ulOtherDiagnostic()){ulResult=@"UL02-I 其他原生验收尚未结束";return;}
  UIViewController *host=window().rootViewController;
  if(!host||host.presentedViewController){ulResult=@"UL02-I 请先关闭其他系统窗口";return;}
  fold();VLOC origin={0};
  if(!nraCapture(king(),&origin.nra)||!candidateInt(origin.nra.root,"nowpos",&origin.raw)||!vlNativeRows(&origin,YES,9)||!vlPrefab(&origin,YES)||fault){ulResult=@"UL02-I 请先打开原版移动列表（9项原始地点）";return;}
  ulPickOrigin=origin;if(!ulLayoutSame(YES)){ulPickOrigin=(VLOC){0};ulResult=@"UL02-I 原版移动列表布局未核实";return;}
  UIDocumentPickerViewController *picker=[[UIDocumentPickerViewController alloc]initWithDocumentTypes:@[@"public.image"] inMode:0];
  if(!picker){ulResult=@"UL02-A 无法打开系统文件选择器";return;}
  ulPicker=picker;ulPickerHost=host;ulPickGeneration=generation;ulPickRun=campaign;ulPickStarted=[NSDate.date timeIntervalSinceReferenceDate];ulPickDeadline=ulPickStarted+120;
  ++ulPickSerial;ulPicking=YES;ulPickReturning=NO;
  // Touch original controller's known file picker facility. Own no existing
  // import task. This token only keeps the existing tick modal-safe; all
  // data is handled by the bounded exact-picker delegate branch.
  U guardSerial=ulPickSerial;ulPickGuard=^(NSData *ignored){(void)ignored;generalTraceNote(@"UL.file.unexpected",fmt(@"unexpected generic callback lease=%llu; ignored",(unsigned long long)guardSerial));};artPick=ulPickGuard;
  picker.delegate=controller;ulResult=@"UL02 FILE 请选择自己拥有的PNG/JPEG文件";
  [host presentViewController:picker animated:YES completion:nil];U serial=ulPickSerial;later(.50,^{ulPickWatch(serial);});
 }@catch(id ex){if(ulPicking)ulPickClear(@"UL02-A 文件选择器异常");else if(ulEntryArmed)ulEntryStop(@"UL14 entry exception");else ulResult=@"UL14 entry exception";}
 @finally{
  fault=old;
  if(!ulPicking&&!ulEntryArmed&&!ulActive){S result=ulResult?:@"UL02 FAIL";Box local=box(@"局部新地点验收",result);item(local,@"复制验收结果",^{UIPasteboard.generalPasteboard.string=result;});closeBox(local,@"关闭");}
 }
}
