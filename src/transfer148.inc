-(instancetype)initForExportingURLs:(NSArray*)urls asCopy:(BOOL)copy;
@end
@interface NSFileManager(Temp146)
-(BOOL)removeItemAtPath:(S)path error:(P)err;
@end
static UIDocumentPickerViewController *picker146;
static S temp146;
static BOOL importing146;
static void slotLabRestore(NSArray *a,int slot,NSArray *source);
static void beginRead148(int,NSArray*,NSArray*,U,S);
static BOOL transferIdle146(void){return !slotLabArm&&!slotLabLoading&&!privateFault&&!dualBlocked&&!slotLabStageBlocked&&prodTrialStartAllowed()&&!revLabFailed()&&!artPick&&!picker146;}
static void discardTemp146(void){
 if(temp146&&[temp146 hasPrefix:fmt(@"%@/tmp/Nvdi189-",NSHomeDirectory())]&&[temp146 hasSuffix:@".plist"])[NSFileManager.defaultManager removeItemAtPath:temp146 error:0];
 temp146=nil;
}
static void fileError146(S msg){picker146=nil;discardTemp146();slotLabStatus=msg;slotLabPage();}
static void pick146(BOOL importing){
 int stage=1;
 @try{
 UIViewController *vc=window().rootViewController;
 if(!transferIdle146()||!vc||vc.presentedViewController){fileError146(@"文件窗口暂不可用，请先回到主界面。");return;}
 UIDocumentPickerViewController *p=nil;
 if(importing)p=[[UIDocumentPickerViewController alloc]initWithDocumentTypes:@[@"public.data"] inMode:0];
 else{
  stage=2;NSArray *rec=slotLabReadArray(temp146);
  if(!rec||!archive147(rec)){fileError146(@"EX02 导出快照读回失败。");return;}
  stage=3;NSURL *url=[(id)dssFoundationClass("NSURL") fileURLWithPath:temp146];
  if(!url){fileError146(@"EX03 无法生成文件地址。");return;}
  stage=4;p=[[UIDocumentPickerViewController alloc]initForExportingURLs:@[url] asCopy:YES];
 }
 if(!p){fileError146(@"EX04 无法建立文件窗口。");return;}
 stage=5;picker146=p;importing146=importing;p.delegate=controller;
 [vc presentViewController:p animated:YES completion:nil];
 }@catch(id e){fileError146(fmt(@"文件窗口打开失败 · F%d",stage));}
}
static void startExport146(void){
 if(!transferIdle146())return;
 Box c=box(@"导出当前进度",@"将执行一次游戏原版手动保存，把当前进度和奏折设置导出到文件。不读取或覆盖任何槽位。");
 item(c,@"取消",^{slotLabPage();});
 item(c,@"保存并导出",^{if(transferIdle146())slotLabStart(6,@"文件备份");});finish();
}
static BOOL received146(id p,NSArray *urls){
 if(!picker146||p!=picker146)return NO;
 BOOL importing=importing146;picker146=nil;importing146=NO;
 @try{
 if(!importing){fileError146(urls.count?@"已导出当前进度。":@"已取消导出，槽位未改变。");return YES;}
 if(urls.count!=1){slotLabStatus=@"已取消导入。";slotLabPage();return YES;}
 NSArray *source=slotLabReadArray([urls[0]path]);
 if(!transferIdle146()||!archive147(source)){fileError146(@"文件校验未通过，请使用完整的奏折备份。");return YES;}
 U run=campaign;S branch=privateGeneration?:@"";
 Box c=box(@"导入并读取",fmt(@"%@年%@月 · %@\n仅使用可信个人备份。将先保存当前进度并保留回退副本，再直接读入文件。三个槽位不变。选秀与奏折设置随目标档自动恢复。",source[1],source[2],source[5]));
 item(c,@"取消",^{slotLabPage();});
 item(c,@"确认导入并应用",^{
  beginRead148(0,nil,source,run,branch);
 });finish();
 }@catch(id e){fileError146(@"文件读取异常，请检查备份。");}
 return YES;
}
