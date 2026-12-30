/* Isolated exact menu-slot receipt verifier. NO native save/load invocation,
 * NO original or private state write, no marker, no slot index modification,
 * no timer/hook/registration. Receipt emission must be at the explicit
 * trusted original final success boundary, never user/authored data.
 */
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wunused-function"
#include "native_slot_receipt_contract.h"
#pragma clang diagnostic pop
#include "ds_identity_frame.h"
@interface NSMutableData:NSData
+(instancetype)dataWithCapacity:(U)cap;
-(void)appendBytes:(const void*)bytes length:(U)len;
@end
@interface NSArray(DSSort)
-(NSArray*)sortedArrayUsingComparator:(N(^)(id,id))cmp;
@end
@interface NSData(DSSlotReadOnly)
+(instancetype)dataWithContentsOfFile:(S)path options:(U)flags error:(P)err;
@end
@interface NSPropertyListSerialization:NSObject
+(id)propertyListWithData:(NSData*)data options:(U)opts format:(P)fmt error:(P)err;
@end
/* Optional Foundation class lookup via existing runtime resolver. No change to
 * selectors, memory limits, verification or loader import allowlist. Missing
 * class returns no optional receipt, original operation remains untouched. */
static Class dssFoundationClass(const char*name){
 Class(*lookup)(const char*)=dlsym((P)(long)-2,"objc_getClass");
 return lookup?lookup(name):(Class)0;
}
typedef unsigned char*(*DSSHA)(const void*,unsigned,unsigned char*);
static DSSHA dssSHAImpl;
static DSSHA dssSHA(void){
 if(dssSHAImpl)return dssSHAImpl;
 DSSHA f=dlsym((P)(long)-2,"CC_SHA256");if(!f){P lib=dlopen("/usr/lib/system/libcommonCrypto.dylib",1);if(lib)f=dlsym(lib,"CC_SHA256");}
 if(!f)return 0;
 static const unsigned char expected[]={0xba,0x78,0x16,0xbf,0x8f,0x01,0xcf,0xea,0x41,0x41,0x40,0xde,0x5d,0xae,0x22,0x23,0xb0,0x03,0x61,0xa3,0x96,0x17,0x7a,0x9c,0xb4,0x10,0xff,0x61,0xf2,0x00,0x15,0xad};
 DSHash h={{0}};if(f("abc",3,h.bytes)!=h.bytes)return 0;for(int i=0;i<32;i++)if(h.bytes[i]!=expected[i])return 0;
 return dssSHAImpl=f;
}
static BOOL dssHashBytes(const void *bytes,U len,DSHash*out){
 if(!out||len>134217728UL||(!bytes&&len))return NO;*out=(DSHash){{0}};DSSHA f=dssSHA();return f&&f(bytes?:"",(unsigned)len,out->bytes)==out->bytes&&dsHashValid(*out);
}
static U dssUTF8Len(S s,U cap){const char*p=s.UTF8String;if(!p)return 0;U n=0;while(n<=cap&&p[n])n++;return n<=cap?n:0;}
static BOOL dssFrameString(NSMutableData*d,S x,U cap){U n=dssUTF8Len(x,cap);if(!d||!n)return NO;unsigned char b[4];dssBE32(b,n);[d appendBytes:b length:4];[d appendBytes:x.UTF8String length:n];return YES;}
static BOOL dssNativeHash(NSMutableDictionary *native,DSHash*out){
  if(!native||!out||!slotLabManifest(native))return NO;NSArray *unsorted=native.allKeys;if(!unsorted||unsorted.count<1||unsorted.count>4096)return NO;
 for(U i=0;i<unsorted.count;i++)if(![unsorted[i]isKindOfClass:[NSString class]]||!dssAsciiName([unsorted[i]UTF8String]))return NO;
 NSArray *names=[unsorted sortedArrayUsingComparator:^N(id a,id b){int c=strcmp([a UTF8String],[b UTF8String]);return c<0?-1:c>0?1:0;}];if(!names||names.count!=unsorted.count)return NO;
 Class dataClass=dssFoundationClass("NSMutableData");if(!dataClass)return NO;NSMutableData*d=[(id)dataClass dataWithCapacity:sizeof(DSS_NATIVE_DOMAIN)+names.count*128];if(!d)return NO;
 [d appendBytes:DSS_NATIVE_DOMAIN length:sizeof(DSS_NATIVE_DOMAIN)];U total=0;const char *prior=0;
 for(U i=0;i<names.count;i++){
  S name=names[i];const char*raw=name.UTF8String;unsigned n=dssAsciiName(raw);if(!n||(prior&&strcmp(prior,raw)>=0)||saveTraceKind(name)!=0)return NO;prior=raw;
  NSData*b=native[name];if(![b isKindOfClass:[NSData class]]||b.length>33554432UL||total>33554432UL-b.length)return NO;total+=b.length;
  DSHash sha;if(!dssHashBytes(b.bytes,b.length,&sha))return NO;
  unsigned char frame[8];dssBE32(frame,n);[d appendBytes:frame length:4];[d appendBytes:raw length:n];dssBE64(frame,b.length);[d appendBytes:frame length:8];[d appendBytes:sha.bytes length:32];
 }
 return dssHashBytes(d.bytes,d.length,out);
}
static BOOL dssMemory(U bytes){
 // Reader-only capability must yield rather than threaten original game/save.
 // A bounded read may need its Foundation copy + parse buffer, plus 64MiB headroom.
 U(*avail)(void)=dlsym((P)(long)-2,"os_proc_available_memory");if(bytes>134217728UL)return NO;
 if(!avail)return bytes<=8388608UL;U free0=avail();return free0>67108864UL+bytes*2;
}
static NSData*dssReadRegular(S path,U cap){
 if(!path.length)return nil;id attr=[NSFileManager.defaultManager attributesOfItemAtPath:path error:0];
 if(!attr||![[attr fileType]isEqual:@"NSFileTypeRegular"]||![attr fileSize]||[attr fileSize]>cap||!dssMemory([attr fileSize]))return nil;
 // Foundation mapped-if-safe. No writes / file creation.
 NSData *raw=[NSData dataWithContentsOfFile:path options:1 error:0];if(!raw||raw.length!=[attr fileSize]||!raw.bytes)return nil;
 id next=[NSFileManager.defaultManager attributesOfItemAtPath:path error:0];
 return next&&[[next fileType]isEqual:@"NSFileTypeRegular"]&&[next fileSize]==raw.length&&[[attr fileModificationDate]isEqual:[next fileModificationDate]]?raw:nil;
}
static BOOL dssInstallNamespace(DSHash*out){
 if(!out||!nraBaseIdentity()||fault)return NO;S home=NSHomeDirectory(),bundle=NSBundle.mainBundle.bundleIdentifier,dir=NSBundle.mainBundle.privateFrameworksPath;
 if(!home.length||!bundle.length||!dir.length)return NO;S path=fmt(@"%@/UnityFramework.framework/UnityFramework",dir);
 LibraryInfo info0={0};P sym=dlsym(handle,"il2cpp_domain_get");if(!sym||!dladdr(sym,&info0)||!info0.file||info0.base!=nraBase()||![path isEqual:fmt(@"%s",info0.file)]||fault)return NO;
 // Strict install/build namespace: hash raw installed original framework, so
 // re-sign/reinstall/changed container may intentionally invalidate adoption.
 // Never persist or output the private path/UUID. No inferred cross-install migration.
 DSHash build;@autoreleasepool{NSData*raw=dssReadRegular(path,134217728UL);if(!raw||!dssHashBytes(raw.bytes,raw.length,&build))return NO;}
 Class dataClass=dssFoundationClass("NSMutableData");if(!dataClass)return NO;NSMutableData *fr=[(id)dataClass dataWithCapacity:512];if(!fr)return NO;const char domain[]="NV189-DLC-install-scope-v1";[fr appendBytes:domain length:sizeof(domain)];
 if(!dssFrameString(fr,bundle,256)||!dssFrameString(fr,home,1024))return NO;[fr appendBytes:build.bytes length:32];return dssHashBytes(fr.bytes,fr.length,out);
}
static BOOL dssExactRecord(NSArray *r){
 if(!r||r.count!=15||![r[0]isEqual:@"ZZSlot4"]||![r[1]isKindOfClass:[NSNumber class]]||![r[2]isKindOfClass:[NSNumber class]]||![r[4]isKindOfClass:[NSNumber class]]||![r[6]isKindOfClass:[NSNumber class]])return NO;
 return [r[4]unsignedLongValue]>0&&[r[1]intValue]>0&&[r[2]intValue]>=1&&[r[2]intValue]<=12&&[r[6]intValue]>0&&[r[1]isEqual:@([r[1]intValue])]&&[r[2]isEqual:@([r[2]intValue])]&&[r[4]isEqual:@([r[4]unsignedLongValue])]&&[r[6]isEqual:@([r[6]intValue])]&&slotLabKnownRecord(r,YES)&&slotReportRecord(r);
}
static BOOL dssArchiveKey(int slot,NSArray *exactIndex,NSArray *record,DSHash install,DSSlotKey*out,S *why){
 if(!out||!why)return NO;*out=(DSSlotKey){0};*why=@"DSR01 archive/index identity";
 if(!slotLabEnabled()||slot<1||slot>3||exactIndex.count!=1||!dssExactRecord(record)||!dsHashValid(install)||![exactIndex isEqual:slotLabReadArray(slotLabIndex(slot))])return NO;
 S name=exactIndex[0];char generation[25]={0};if(![name isKindOfClass:[NSString class]]||!slotLabLeaf(name)||!dssGenerationLeaf(name.UTF8String,slot,generation))return NO;
 S exact=fmt(@"slot-%d-gen-%s.plist",slot,generation);if(![name isEqual:exact])return NO;
 S path=fmt(@"%@/%@",slotLabRoot(),exact);DSHash arch0,arch1,native;
 *why=@"DSR02 exact raw archive digest/readback";
 @autoreleasepool{
  NSData *raw=dssReadRegular(path,67108864UL);if(!raw||!dssHashBytes(raw.bytes,raw.length,&arch0))return NO;
  Class plistClass=dssFoundationClass("NSPropertyListSerialization");if(!plistClass)return NO;id parsed=[(id)plistClass propertyListWithData:raw options:0 format:0 error:0];
  if(![parsed isKindOfClass:[NSArray class]]||![parsed isEqual:record]||!dssExactRecord(parsed))return NO;
 }
 @autoreleasepool{NSData *raw=dssReadRegular(path,67108864UL);if(!raw||!dssHashBytes(raw.bytes,raw.length,&arch1)||!dsHashEqual(arch0,arch1))return NO;}
 *why=@"DSR03 native content SHA";if(!dssNativeHash(record[8],&native)||![exactIndex isEqual:slotLabReadArray(slotLabIndex(slot))])return NO;
 DSSlotKey key={.campaign=[record[4]unsignedLongValue],.slot=slot,.install_namespace=install,.native_content=native,.archive_record=arch0,.king=[record[6]intValue],.year=[record[1]intValue],.month=[record[2]intValue]};
 for(int i=0;i<25;i++)key.generation[i]=generation[i];if(!dsKeyValid(key))return NO;*out=key;return YES;
}
static BOOL dssWorld(P r,NSArray*record){
 return ready&&thread_current()&&r&&r==field("root0")&&inGame()&&!privateFault&&!studio&&!artPick&&!UIApplication.sharedApplication.applicationState&&
 saveTraceFlag(r,"onskip")==0&&saveTraceFlag(r,"onsave")==0&&saveTraceFlag(r,"onConfigSave")==0&&saveTraceFlag(r,"onparty")==0&&
 !fault&&worldMatches(r,record)&&slotReportEquals(record)&&!fault;
}
static BOOL dssNativeCurrent(P r,NSArray *record,DSHash expected,S *why){
 *why=@"DSR04 current native full files not verified";if(!dssWorld(r,record))return NO;
 S dir=saveTracePath();NSArray *names=slotLabNames(dir);if(!dir.length||!names||![names isEqual:[[record[8] allKeys]sortedArrayUsingSelector:@selector(compare:)]])return NO;
  S before=slotLabStamp(dir,names);if(!before.length||fault)return NO;
 U total=0;for(U i=0;i<names.count;i++){NSData *d=record[8][names[i]];if(![d isKindOfClass:[NSData class]]||d.length>33554432UL||total>33554432UL-d.length)return NO;total+=d.length;}if(!dssMemory(total))return NO;
 DSHash first,second;U amount0=0,amount1=0;
 @autoreleasepool{NSMutableDictionary *a=slotLabReadFiles(dir,names,&amount0);if(!a||![a isEqual:record[8]]||!dssNativeHash(a,&first)||!dsHashEqual(first,expected))return NO;}
 @autoreleasepool{NSMutableDictionary *b=slotLabReadFiles(dir,names,&amount1);if(!b||![b isEqual:record[8]]||!dssNativeHash(b,&second)||!dsHashEqual(first,second))return NO;}
 return amount0==amount1&&[dir isEqual:saveTracePath()]&&[names isEqual:slotLabNames(dir)]&&[before isEqual:slotLabStamp(dir,names)]&&dssWorld(r,record)&&!fault;
}
/* Explicit read-only inspection of an ARCHIVE identity. NOT a successful
 * capture/restore receipt and never enough to authorize sidecar adoption. */
static BOOL dssInspectArchiveImpl(int slot,NSArray *exactIndex,NSArray *record,DSSlotKey*out,S *why){
 if(!why||!out)return NO;*out=(DSSlotKey){0};*why=@"DSR05 exact install namespace";
 DSHash install;BOOL ok=dssInstallNamespace(&install)&&dssArchiveKey(slot,exactIndex,record,install,out,why);if(ok)*why=@"DSR11 archive identity verified; not capture/restore success";return ok;
}
/* PRE-RESTORE: only call from same explicit menu-slot confirmation, with the
 * immutable index actually shown/confirmed (not looked up later by slot).
 * Returns a plain exact identity token, NOT a successful restore receipt. */
static BOOL dssPrepareRestoreImpl(P r,int slot,NSArray*selectedIndex,NSArray*target,DSSlotKey*out,S *why){
 if(!why||!out)return NO;*out=(DSSlotKey){0};*why=@"DSR06 restore selection not stable";
 if(!dualStable(r)||!prodTrialStartAllowed()||slotLabArm||slotLabLoading||dualPhase||!dssExactRecord(target)||[target[4]unsignedLongValue]!=campaign||fault)return NO;
 DSSlotKey key={0};if(!dssInspectArchiveImpl(slot,selectedIndex,target,&key,why)||!dualStable(r)||![selectedIndex isEqual:slotLabReadArray(slotLabIndex(slot))]||fault)return NO;
 *out=key;*why=@"DSR10 exact selected generation token, not restore success";return YES;
}
/* FINAL CAPTURE anchor: place immediately after BOTH prodTrialRecord(path,record)
 * and prodTrialRecord(indexPath,index) returned true in slotLabCapture, BEFORE
 * resetting arm/phase. Existing native capture remains successful regardless
 * of this read-only check. No ordinary manual/auto save receipt. */
static BOOL dssCaptureFinalImpl(P r,int slot,NSArray*index,NSArray*record,DSSlotReceipt*out,S*why){
 if(!why||!out)return NO;*out=(DSSlotReceipt){0};*why=@"DSR07 not explicit successful menu-slot capture context";
 if(slot<1||slot>3||slotLabArm!=slot||!slotLabPhase||!slotLabAuto||!slotLabClickSent||campaign!=slotLabCampaign||!dssExactRecord(record)||
 [record[1]intValue]!=slotLabYear||[record[2]intValue]!=slotLabMonth||[record[6]intValue]!=slotLabKing||!find("Canvas1/config")||fault)return NO;
 DSSlotKey key={0},again={0};if(!dssInspectArchiveImpl(slot,index,record,&key,why)||!dssNativeCurrent(r,record,key.native_content,why)||
 !dssArchiveKey(slot,index,record,key.install_namespace,&again,why)||!dsKeyEqual(key,again)||!dssWorld(r,record)||fault)return NO;
 DSVerifiedBoundary b={DS_SLOT_CAPTURE,DS_SOURCE_SLOT_CAPTURE_FINAL,DS_COMMON,key};if(!dsReceipt(b,out))return NO;
 *why=@"DSR20 actual exact immutable menu capture receipt";return YES;
}
/* FINAL RESTORE anchor: only after original dualAfterSave(mode5) all success
 * guards, private branch commit/readback/global line verification and
 * prodTrialResolve returned true, BEFORE clearing dualTarget/dualCapture/
 * dualGen/dualPhase. Caller retained exact chosen key from dssPrepareRestore
 * through original transaction. NO recovery/rollback/latest/current lookup. */
static BOOL dssRestoreFinalImpl(P r,DSSlotKey chosen,DSSlotReceipt*out,S*why){
 if(!why||!out)return NO;*out=(DSSlotReceipt){0};*why=@"DSR08 not final verified exact target restore context";
 if(!dsKeyValid(chosen)||dualPhase!=3||!slotLabLoading||!slotLabObserved||slotLabArm||dualBlocked||privateFault||prodTrialWriteFault||prodTrialToken||prodTrialPending()||
 !dssExactRecord(dualTarget)||!dssExactRecord(dualCapture)||!slotPrivateGenValid(dualGen)||![privateGeneration isEqual:dualGen]||fault)return NO;
 if(![dualCapture[8]isEqual:dualTarget[8]]||![dualCapture[14]isEqual:dualTarget[14]]||!slotReportEquals(dualTarget)||
 ![dualCapture[1]isEqual:dualTarget[1]]||![dualCapture[2]isEqual:dualTarget[2]]||![dualCapture[4]isEqual:dualTarget[4]]||![dualCapture[6]isEqual:dualTarget[6]]||![dualCapture[7]isEqual:dualTarget[7]]||![dualCapture[11]isEqual:dualTarget[11]]||
 !dualVerifyBranch(dualGen,dualTarget)||![slotLabPrefs()isEqual:dualTarget[9]]||!dualStable(r)||!dssWorld(r,dualTarget)||fault)return NO;
 NSArray *pending=slotLabReadArray(prodTrialPendingPath()),*resolved=slotLabReadArray(prodTrialResolvedPath());
 if(!prodTrialTokenValid(pending)||![pending[1]isEqual:@"slot-read"]||![pending isEqual:resolved]){*why=@"DSR09 original transaction resolution not verified";return NO;}
 S name=fmt(@"slot-%d-gen-%s.plist",chosen.slot,chosen.generation);NSArray *exact=@[name];DSSlotKey key={0},again={0};
 if(!dssInspectArchiveImpl(chosen.slot,exact,dualTarget,&key,why)||!dsKeyEqual(chosen,key)||!dssNativeCurrent(r,dualTarget,key.native_content,why)||
 !dssArchiveKey(chosen.slot,exact,dualTarget,key.install_namespace,&again,why)||!dsKeyEqual(chosen,again)||!dssWorld(r,dualTarget)||!dualStable(r)||prodTrialPending()||fault)return NO;
 DSVerifiedBoundary b={DS_SLOT_RESTORE,DS_SOURCE_DUAL_RESTORE_FINAL,DS_RESTORE_REQUIRED,key};if(!dsReceipt(b,out))return NO;
 *why=@"DSR21 actual exact selected generation restored receipt";return YES;
}
/* Preserve original menu operation even if separate read validation fails.
 * Never change the original operation's return/state or leave global fault or
 * original slot reason changed. The caller must not gate native success on us. */
static __attribute__((used)) BOOL dssInspectArchive(int slot,NSArray*index,NSArray*r,DSSlotKey*out,S*why){
 if(!out||!why)return NO;*out=(DSSlotKey){0};int old=fault;S reason=slotLabReason;
 @try{if(old)return NO;BOOL ok=dssInspectArchiveImpl(slot,index,r,out,why);if(!ok||fault)*out=(DSSlotKey){0};return ok&&!fault;}
 @catch(id ex){*out=(DSSlotKey){0};*why=@"DSR99 read-only inspection failed; no original change";return NO;}@finally{fault=old;slotLabReason=reason;}
}
static __attribute__((used)) BOOL dssPrepareRestore(P r,int slot,NSArray*index,NSArray*target,DSSlotKey*out,S*why){
 if(!out||!why)return NO;*out=(DSSlotKey){0};int old=fault;S reason=slotLabReason;
 @try{if(old)return NO;BOOL ok=dssPrepareRestoreImpl(r,slot,index,target,out,why);if(!ok||fault)*out=(DSSlotKey){0};return ok&&!fault;}
 @catch(id ex){*out=(DSSlotKey){0};*why=@"DSR99 selection verification failed; no original change";return NO;}@finally{fault=old;slotLabReason=reason;}
}
static __attribute__((used)) BOOL dssCaptureFinal(P r,int slot,NSArray*index,NSArray*record,DSSlotReceipt*out,S*why){
 if(!out||!why)return NO;*out=(DSSlotReceipt){0};int old=fault;S reason=slotLabReason;
 @try{if(old)return NO;BOOL ok=dssCaptureFinalImpl(r,slot,index,record,out,why);if(!ok||fault)*out=(DSSlotReceipt){0};return ok&&!fault;}
 @catch(id ex){*out=(DSSlotReceipt){0};*why=@"DSR99 capture receipt verification failed; original slot not affected";return NO;}@finally{fault=old;slotLabReason=reason;}
}
static __attribute__((used)) BOOL dssRestoreFinal(P r,DSSlotKey chosen,DSSlotReceipt*out,S*why){
 if(!out||!why)return NO;*out=(DSSlotReceipt){0};int old=fault;S reason=slotLabReason;
 @try{if(old)return NO;BOOL ok=dssRestoreFinalImpl(r,chosen,out,why);if(!ok||fault)*out=(DSSlotReceipt){0};return ok&&!fault;}
 @catch(id ex){*out=(DSSlotReceipt){0};*why=@"DSR99 restore receipt verification failed; original restore not affected";return NO;}@finally{fault=old;slotLabReason=reason;}
}