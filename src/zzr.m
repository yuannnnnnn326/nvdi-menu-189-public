typedef signed char BOOL;
typedef unsigned long U;
typedef long N;
typedef unsigned short ch;
typedef void (^Action)(void);
typedef struct {double x,y,w,h;} Rect;
typedef struct {U location,length;} Range;
#define nil ((id)0)
#define YES 1
#define NO 0
@class NSString,NSArray,UIViewController,UITextField,UIAlertAction,UIColor,UIWindow,UIView;
__attribute__((objc_root_class)) @interface NSObject
+ (id)new;
+ (id)alloc;
- (id)init;
- (id)copy;
- (BOOL)isEqual:(id)o;
- (NSString*)description;
@end
@interface NSString:NSObject
- (BOOL)localizedCaseInsensitiveContainsString:(NSString *)s;
+ (instancetype)stringWithFormat:(NSString*)f,... __attribute__((format(__NSString__,1,2)));
+ (instancetype)stringWithCharacters:(const ch*)chars length:(U)n;
@property(readonly) U length;
@property(readonly) const char *UTF8String;
@property(readonly) long long longLongValue;
-(BOOL)containsString:(NSString*)s;
-(BOOL)hasPrefix:(NSString*)s;
-(NSString*)stringByAppendingString:(NSString*)s;
-(NSString*)substringFromIndex:(U)n;
-(NSString*)substringToIndex:(U)n;
-(ch)characterAtIndex:(U)n;
@end
@interface NSNumber:NSObject
+ (instancetype)numberWithBool:(BOOL)b;
- (BOOL)boolValue;
+ (instancetype)numberWithUnsignedLong:(U)v;
+ (instancetype)numberWithDouble:(double)v;
- (U)unsignedLongValue;
- (const char*)objCType;
+ (instancetype)numberWithInt:(int)v;
@property(readonly) int intValue;
@end
@interface NSArray:NSObject
@property(readonly) U count;
@property(readonly) id firstObject;
+ (instancetype)arrayWithObjects:(const id*)objects count:(U)n;
- (id)objectAtIndexedSubscript:(U)i;
- (BOOL)containsObject:(id)o;
- (NSString*)componentsJoinedByString:(NSString*)s;
@end
@interface NSMutableArray:NSArray
- (void)addObject:(id)o;
- (void)removeObject:(id)o;
- (void)removeObjectAtIndex:(U)i;
- (void)insertObject:(id)o atIndex:(U)i;
+ (instancetype)arrayWithArray:(NSArray*)a;
@end
@interface NSMutableDictionary:NSObject
-(void)removeObjectForKey:(id)key;
- (id)objectForKeyedSubscript:(id)k;
- (void)setObject:(id)o forKeyedSubscript:(id)k;
@property(readonly) NSArray *allKeys;
@end
@interface NSUserDefaults:NSObject
+ (instancetype)standardUserDefaults;
- (void)setObject:(id)o forKey:(NSString*)k;
- (NSArray*)arrayForKey:(NSString*)k;
@end
@interface NSDate:NSObject
+(instancetype)date;
-(double)timeIntervalSinceReferenceDate;
@end
@interface NSBundle:NSObject
+(instancetype)mainBundle;
@property(readonly) NSString *bundleIdentifier,*privateFrameworksPath;
@end
@interface NSTimer:NSObject
-(void)invalidate;
+(instancetype)scheduledTimerWithTimeInterval:(double)t repeats:(BOOL)r block:(void(^)(NSTimer*))block;
@end
@interface UIDevice:NSObject
+(instancetype)currentDevice;
@property(readonly) NSString *model,*systemVersion;
@end
@interface UIPasteboard:NSObject
+(instancetype)generalPasteboard;
@property(copy) NSString *string;
@end
@interface UIColor:NSObject
+(instancetype)colorWithRed:(double)r green:(double)g blue:(double)b alpha:(double)a;
@end
@interface UIView:NSObject
@property UIColor *tintColor;
@property(readonly) Rect bounds;
-(void)addGestureRecognizer:(id)g;
-(void)removeGestureRecognizer:(id)g;
@end
@interface UIViewController:NSObject
@property(readonly) UIViewController *presentedViewController;
@property(readonly) UIView *view;
@property(readonly) BOOL isBeingDismissed;
-(void)presentViewController:(UIViewController*)c animated:(BOOL)a completion:(Action)b;
@end
@interface UIWindow:UIView
@property(readonly) UIViewController *rootViewController;
@property(readonly) BOOL isKeyWindow;
@end
@interface UIApplication:NSObject
+(instancetype)sharedApplication;
@property(readonly) NSArray *windows;
@property(readonly) N applicationState;
@end
@interface UITextField:UIView
@property(copy) NSString *placeholder,*text;
@property N keyboardType;
@end
@interface UIAlertAction:NSObject
+(instancetype)actionWithTitle:(NSString*)t style:(N)s handler:(void(^)(UIAlertAction*))b;
@end
@interface UIAlertController:UIViewController
+(instancetype)alertControllerWithTitle:(NSString*)t message:(NSString*)m preferredStyle:(N)s;
-(void)addAction:(UIAlertAction*)a;
-(void)addTextFieldWithConfigurationHandler:(void(^)(UITextField*))h;
@property(readonly) NSArray *textFields;
@end
@interface UILongPressGestureRecognizer:NSObject
-(instancetype)initWithTarget:(id)t action:(SEL)s;
@property BOOL cancelsTouchesInView,delaysTouchesBegan,delaysTouchesEnded;
@property U numberOfTouchesRequired;
@property double minimumPressDuration;
@property(readonly) N state;
@end
extern void *dlopen(const char*,int),*dlsym(void*,const char*);
extern int strcmp(const char*,const char*);
extern void dispatch_async(void*,Action);
extern char _dispatch_main_q;
#define fmt(...) [NSString stringWithFormat:__VA_ARGS__]
typedef NSString *S;
typedef void *P;
static UIWindow *window(void){
 NSArray *a=UIApplication.sharedApplication.windows;
 for(U i=0;i<a.count;i++){UIWindow *w=a[i];if(w.isKeyWindow && w.rootViewController)return w;}
 return nil;
}
// Open-source ordinary-menu profile: remove DLC-facing UI entry points.

#include "trial_fence_policy.h"
static BOOL trialHoldLatched;
static S trialHoldReason;
static ZZFenceMode trialFenceMode(void);
static BOOL trialUIBlocked(void);
static void showTrialProtection(void);
static BOOL generalTraceArmed;
static void generalTraceNote(S stage,S detail),generalTraceMenu(S title,long tag),generalTraceCodes(S result),generalTraceBegin(void),generalTraceTick(void);
static S generalTraceCopy(void);
static void report(S code,S reason);
static void later(double t,Action b){if(trialUIBlocked())return;[NSTimer scheduledTimerWithTimeInterval:t repeats:NO block:^(NSTimer *tm){if(trialUIBlocked())return;@try{b();}@catch(id err){report(@"ZZ-UI-004",@"操作未能完成，请重新打开奏折");}}];}
typedef struct {double x,y;} Point;
typedef struct {double w,h;} Size;
typedef struct {double top,left,bottom,right;} Insets;
@interface CALayer:NSObject
@property double cornerRadius,borderWidth;
@property void *borderColor;
@end
@interface UIColor(ZZColor)
@property(readonly) void *CGColor;
@end
@interface UIView(ZZLayout)
@property Rect frame;
@property BOOL hidden,clipsToBounds,userInteractionEnabled;
@property N tag;
@property UIColor *backgroundColor;
@property(readonly) Insets safeAreaInsets;
@property(readonly) UIView *superview;
@property(readonly) CALayer *layer;
-(void)addSubview:(UIView*)v;
-(void)removeFromSuperview;
-(void)bringSubviewToFront:(UIView*)v;
-(BOOL)endEditing:(BOOL)force;
@end
@interface NSUserDefaults(ZZPref)
-(double)doubleForKey:(S)key;
-(void)setDouble:(double)v forKey:(S)key;
@end
@interface UIFont:NSObject
+(instancetype)systemFontOfSize:(double)size weight:(double)weight;
@end
@interface UILabel:UIView
@property(copy) S text;
@property UIColor *textColor;
@property UIFont *font;
@property N numberOfLines,textAlignment;
@property BOOL adjustsFontSizeToFitWidth;
@property double minimumScaleFactor;
-(Size)sizeThatFits:(Size)s;
@end
@interface UITextField(ZZInput)
@property(copy) S placeholder;
@property UIColor *textColor;
@property UIFont *font;
@property N textAlignment,clearButtonMode;
-(BOOL)becomeFirstResponder;
@end
@interface UIScrollView:UIView
@property Size contentSize;
@property Point contentOffset;
@property BOOL alwaysBounceVertical;
@end
@interface UIButton:UIView
+(instancetype)buttonWithType:(N)n;
-(void)setTitle:(S)t forState:(U)state;
-(void)setTitleColor:(UIColor*)c forState:(U)state;
-(void)addTarget:(id)obj action:(SEL)s forControlEvents:(U)mask;
@property(readonly) UILabel *titleLabel;
@property BOOL enabled;
@end
@interface UIPanGestureRecognizer:NSObject
-(instancetype)initWithTarget:(id)obj action:(SEL)s;
-(Point)translationInView:(UIView*)v;
-(void)setTranslation:(Point)p inView:(UIView*)v;
@property(readonly) N state;
@end
@interface UISlider:UIView
@property float minimumValue,maximumValue,value;
@property BOOL continuous;
@property(strong) UIColor *minimumTrackTintColor,*maximumTrackTintColor,*thumbTintColor;
-(void)addTarget:(id)obj action:(SEL)s forControlEvents:(U)mask;
@end
@interface ZDController:NSObject
-(void)apply145:(UIButton*)sender;
-(void)inlineLog:(UIButton*)sender;
-(void)openFilter:(id)sender;
-(void)replyBirthMail:(id)sender;
-(void)investigateAll129:(id)sender;
-(void)hanlin132:(id)sender;
-(void)acceptAnnualFeast:(id)sender;
-(void)toggle:(id)sender;
-(void)drag:(UIPanGestureRecognizer*)g;
-(void)moveStudio:(UIPanGestureRecognizer*)g;
-(void)selectRow:(UIButton*)b;
-(void)slideEnd:(UIButton*)b;
@end
static ZDController *controller;
static UIView *panel;
static UIButton *seal;
static UIWindow *menuHoldWindow;
static UILongPressGestureRecognizer *menuHoldGesture;
static NSTimer *menuTickTimer;
static void releaseMenuHold(void){if(menuHoldWindow&&menuHoldGesture)[menuHoldWindow removeGestureRecognizer:menuHoldGesture];menuHoldGesture=nil;menuHoldWindow=nil;}
static UIScrollView *rows;
static UITextField *input;
static UILabel *heading,*summaryLabel;
static BOOL showingHome;static BOOL rosterVisible;
static NSMutableArray *actions;
static double y,span,lastWidth,lastHeight,fx=.98,fy=.56;
static long generation;static BOOL slideEnded;
static BOOL faceLayout,nextFaceLayout;
static Action resumePage;
static int pageOwner;
static Point rememberedOffset;
static int editorPID;static S editorKey;
static void remember(Action page,int who){editorPID=0;editorKey=nil;resumePage=[page copy];pageOwner=who;rememberedOffset=(Point){0,0};}
static void saveScroll(void){if(resumePage&&rows)rememberedOffset=rows.contentOffset;}
static BOOL paused;
static int mode127,sex127;
static void home(void),diagnose(void),renderLayout(void);
static void report(S code,S reason);
static UIColor *ink(unsigned n,double alpha){return [UIColor colorWithRed:(n>>16)/255. green:((n>>8)&255)/255. blue:(n&255)/255. alpha:alpha];}
static double smaller(double a,double b){return a<b?a:b;}
static double larger(double a,double b){return a>b?a:b;}
static double clamp(double x,double lo,double hi){return smaller(hi,larger(lo,x));}
static void line(UIView *v,unsigned color,double radius){
 v.layer.cornerRadius=radius;v.layer.borderWidth=1;v.layer.borderColor=ink(color,.8).CGColor;v.clipsToBounds=YES;
}
static UILabel *caption(UIView *v,S txt,Rect frame,int size,unsigned color){
 UILabel *l=[UILabel new];l.frame=frame;l.font=[UIFont systemFontOfSize:size weight:.15];l.text=txt;l.textColor=ink(color,1);l.textAlignment=1;l.adjustsFontSizeToFitWidth=YES;l.minimumScaleFactor=.72;[v addSubview:l];return l;
}
static int studio,baseFace[46],draftFace[46],studioSlotCount=14,wearMenu=-1;
static S studioKey;
static NSArray *draftLayers,*savedLayers;
static BOOL rebuilding,painted;
static void leaveStudio(void),layoutStudio(void),applyStudio(void),cancelStudio(void);
static BOOL drawStudio(void);
static BOOL wearPageVisible;
static void fold(void){
 wearPageVisible=NO;
 if(studio&&!rebuilding)leaveStudio();
 rosterVisible=NO;showingHome=NO;summaryLabel=nil;generation++;[panel endEditing:YES];[panel removeFromSuperview];input=nil;panel=nil;rows=nil;actions=nil;heading=nil;
}
static UIButton *button(UIView *v,S name,Rect frame,SEL sel){
 UIButton *b=[UIButton buttonWithType:0];b.frame=frame;b.backgroundColor=ink(0x742d22,1);
 [b setTitle:name forState:0];[b setTitleColor:ink(0xffe5b6,1) forState:0];[b setTitleColor:ink(0xc89d7e,1) forState:1];
 b.titleLabel.font=[UIFont systemFontOfSize:16 weight:.24];b.titleLabel.adjustsFontSizeToFitWidth=YES;b.titleLabel.minimumScaleFactor=.65;
 line(b,0xb77a53,6);[b addTarget:controller action:sel forControlEvents:64];[v addSubview:b];return b;
}
static Point editorOffset;
static Rect editorHome;
static __attribute__((noinline)) double studioAxis(double start,double delta,double minimum,double maximum){
 return clamp(start+delta,minimum,larger(minimum,maximum));
}
static Rect moveEditor(Rect home,Point delta,Rect bounds,Insets safe){
 double x0=safe.left+3,y0=safe.top+3;
 home.x=studioAxis(home.x,delta.x,x0,bounds.w-safe.right-home.w-3);
 home.y=studioAxis(home.y,delta.y,y0,bounds.h-safe.bottom-home.h-3);
 return home;
}
static void renderLayout(void){
 UIWindow *w=window();if(!w||!seal)return;
 Rect b=w.bounds;Insets s=w.safeAreaInsets;
 double aw=b.w-s.left-s.right,ah=b.h-s.top-s.bottom;
 if(aw<130||ah<130)return;
 double x=s.left+5+fx*(aw-64),top=s.top+5+fy*(ah-56);
 seal.frame=(Rect){x,top,54,46};
 if(panel){
 double width=smaller(398,aw-16),height=smaller(514,ah-12);
 if(aw<width+82){if(ah>430)height=smaller(height,ah-77);else width=aw-82;}
 double px=fx>.5?larger(s.left+8,x-width-9):smaller(b.w-s.right-width-8,x+63);
 double py=input?s.top+6:clamp(top+23-height*.5,s.top+6,b.h-s.bottom-height-6);
 if(aw<width+82&&ah>430){
 py=(fy<.5?b.h-s.bottom-height-6:s.top+6);
 if(top<py+height+2&&top+46>py-2){top=(fy<.5?s.top+6:b.h-s.bottom-52);seal.frame=(Rect){x,top,54,46};}
 }else if(x<px+width&&x+54>px){
 x=(fx>.5?b.w-s.right-59:s.left+5);seal.frame=(Rect){x,top,54,46};
 }
 if(faceLayout){
 if(aw>ah){width=smaller(width,aw*.53);px=b.w-s.right-width-6;}
 else {height=smaller(height,larger(200,ah*.47));py=b.h-s.bottom-height-6;px=(b.w-width)*.5;}
 if(x+54>px&&x<px+width&&top+46>py&&top<py+height)seal.frame=(Rect){s.left+5,s.top+5,54,46};
 }
 panel.frame=(Rect){px,py,width,height};
 if(studio){
 editorHome=panel.frame;layoutStudio();
 panel.frame=moveEditor(editorHome,editorOffset,b,s);
 }
 }
 [w bringSubviewToFront:seal];
}
typedef UIView *Box;
static void push(UIButton *b,Action a){
 b.tag=actions.count;[actions addObject:[a copy]];
}
static void item(Box b,S t,Action a){
 if(!b||b!=panel)return;
 UIButton *btn=button(rows,t,(Rect){0,y,span,43},@selector(selectRow:));push(btn,a);y+=50;
}
static void disabled(Box b,S t){
 if(!b)return;
 UIButton *btn=button(rows,t,(Rect){0,y,span,43},@selector(selectRow:));
 btn.enabled=NO;btn.backgroundColor=ink(0x47221d,1);[btn setTitleColor:ink(0xb29a86,1) forState:2];y+=50;
}
static Box box(S title,S text){
 rebuilding=YES;fold();rebuilding=NO;faceLayout=nextFaceLayout||studio;nextFaceLayout=NO;UIWindow *w=window();if(!w||!seal)return nil;
 panel=[UIView new];panel.backgroundColor=ink(0x421913,.98);line(panel,0xd5a060,12);
 [w addSubview:panel];renderLayout();actions=[NSMutableArray new];
 double width=panel.bounds.w;span=width-28;
 heading=caption(panel,studio?fmt(@"↕ %@",title):title,(Rect){67,5,width-134,40},19,0xffdb91);
 if(studio){heading.userInteractionEnabled=YES;
 [heading addGestureRecognizer:[[UIPanGestureRecognizer alloc]initWithTarget:controller action:@selector(moveStudio:)]];
 }
 UIButton *left=button(panel,mode127?@"首页":studio?@"取消":@"首页",(Rect){9,7,54,36},@selector(selectRow:));push(left,^{if(mode127){leaveStudio();home();}else if(studio)cancelStudio();else home();});
 if(studio&&!mode127){UIButton *ok=button(panel,@"应用",(Rect){width-63,7,54,36},@selector(selectRow:));push(ok,^{applyStudio();});}
 else button(panel,@"收起",(Rect){width-63,7,54,36},@selector(toggle:));
 rows=[UIScrollView new];rows.frame=(Rect){14,52,span,panel.bounds.h-60};rows.clipsToBounds=YES;[panel addSubview:rows];y=0;
 if(text.length){
 UILabel *detail=caption(rows,text,(Rect){0,0,span,40},14,0xffc6b6);
 summaryLabel=detail;detail.numberOfLines=0;detail.adjustsFontSizeToFitWidth=NO;
 Size size=[detail sizeThatFits:(Size){span-6,3000}];double h=larger(size.h+14,35);
 detail.frame=(Rect){3,0,span-6,h};y=h+6;
 }
 return panel;
}
static void finish(void){rows.contentSize=(Size){span,y+2};renderLayout();}
static void closeBox(Box b,S t){
 if(!b)return;
 if([t isEqual:@"取消"])item(b,studio?@"返回编辑":@"取消并返回首页",^{if(studio)resumePage();else home();});
 finish();
}
static S info(S code){
 Rect r=window().bounds;UIDevice *d=UIDevice.currentDevice;
 return fmt(@"奏折内置菜单 · build154 · 1.89\n%@\n%@ · iOS %@ · %.0f × %.0f pt\n%@",code,d.model,d.systemVersion,r.w,r.h,NSDate.date);
}
static void applyMenu145(BOOL confirm);static UIButton *applyButton145,*beforeButton148;
static BOOL before148;
static void showTrialProtection(void){
 if(trialHoldLatched){if(panel)fold();else applyMenu145(NO);}

}
static void report(S code,S reason){
 if(trialHoldLatched){showTrialProtection();return;}
 generalTraceNote(@"error.code",code);S text=info(fmt(@"%@\n%@",code,reason));
 __attribute__((unused)) NSUserDefaults *u=NSUserDefaults.standardUserDefaults;
 NSMutableArray *list=[NSMutableArray arrayWithArray:[u arrayForKey:@"ZZErrors"]?:@[]];
 [list insertObject:text atIndex:0];while(list.count>8)[list removeObjectAtIndex:list.count-1];[u setObject:list forKey:@"ZZErrors"];
 UIViewController *c=window().rootViewController;
 if(!c||c.presentedViewController)return;
 UIAlertController *b=[UIAlertController alertControllerWithTitle:code message:text preferredStyle:1];
 [b addAction:[UIAlertAction actionWithTitle:@"复制报错" style:0 handler:^(UIAlertAction *a){UIPasteboard.generalPasteboard.string=text;}]];
 [b addAction:[UIAlertAction actionWithTitle:@"关闭" style:1 handler:nil]];
 [c presentViewController:b animated:YES completion:nil];
}
static void note(S text,Action back){Box b=box(@"奏折",text);if(back)item(b,@"返回",back);closeBox(b,@"完成");}
static void ask(S title,S desc,S def,BOOL number,void(^done)(S)){
 Box b=box(title,@"");if(!b)return;
 input=[UITextField new];input.frame=(Rect){0,1,span-85,43};input.backgroundColor=ink(0xffeed3,1);
 input.textColor=ink(0x4f1b11,1);input.textAlignment=1;input.clearButtonMode=1;input.font=[UIFont systemFontOfSize:17 weight:0];input.text=def;
 input.keyboardType=number?4:0;line(input,0xd5a060,5);[rows addSubview:input];
 UIButton *ok=button(rows,@"确定",(Rect){span-78,1,78,43},@selector(selectRow:));push(ok,^{S s=input.text?:@"";[panel endEditing:YES];done(s);});
 UILabel *descLabel=caption(rows,desc,(Rect){0,49,span,64},14,0xffc6b6);descLabel.numberOfLines=3;
 y=122;closeBox(b,@"取消");
}
static int number(S s,int low,int high){
 if(!s.length||s.length>10)return -1;
 for(U j=0;j<s.length;j++){ch c=[s characterAtIndex:j];if(c<'0'||c>'9')return -1;}
 long long v=s.longLongValue;return v<low||v>high?-1:(int)v;
}
#define API(X) \
 X(P,object_new,(P)) X(unsigned,gchandle_new,(P,unsigned char)) X(P,gchandle_get_target,(unsigned)) X(void,gchandle_free,(unsigned)) X(P,domain_get,(void)) X(P,thread_current,(void)) X(P*,domain_get_assemblies,(P,U*)) X(P,assembly_get_image,(P)) X(const char*,image_get_name,(P)) \
 X(P,class_from_name,(P,const char*,const char*)) X(P,class_get_method_from_name,(P,const char*,int)) X(P,class_get_field_from_name,(P,const char*)) \
 X(void,field_get_value,(P,P,P)) X(void,field_static_get_value,(P,P)) X(P,object_get_class,(P)) X(P,object_unbox,(P)) X(P,runtime_invoke,(P,P,P*,P*)) \
 X(unsigned,array_length,(P)) X(unsigned,array_object_header_size,(void)) X(P,class_get_type,(P)) X(P,type_get_object,(P)) X(void,field_set_value,(P,P,P)) X(P,array_new,(P,U)) X(void,gc_wbarrier_set_field,(P,P*,P)) X(P,string_new,(const char*)) X(int,string_length,(P)) X(ch*,string_chars,(P)) X(const char*,class_get_name,(P))
#define DEF(t,n,args) static t (*n)args;
API(DEF)
static P unitySpriteRenderer,rtClass,intClass,byteClass,convertClass,texClass,unityObj,rectClass,spriteClass;
static P loveClass,tmpImage,faceClass,unityTime,uiImage,dns,go,game,handle,camera,screen;
static int fault,ready;
static BOOL bindAPI(void){
 if(ready)return YES;
 if(!handle)handle=dlopen([NSBundle.mainBundle.privateFrameworksPath stringByAppendingString:@"/UnityFramework.framework/UnityFramework"].UTF8String,0x10|1);
 if(!handle)return NO;
#define BIND(t,n,args) n=dlsym(handle,"il2cpp_" #n);if(!n)return NO;
 API(BIND)
 P dom=domain_get();if(!dom||!thread_current())return NO;
 U count=0;P *a=domain_get_assemblies(dom,&count);if(!a||count>1024)return NO;
 for(U i=0;i<count;i++){
 P im=assembly_get_image(a[i]);if(!im)continue;const char *n=image_get_name(im);if(!n)continue;
 if(!strcmp(n,"mscorlib.dll")){byteClass=class_from_name(im,"System","Byte");intClass=class_from_name(im,"System","Int32");}
 if(!strcmp(n,"UnityEngine.ImageConversionModule.dll"))convertClass=class_from_name(im,"UnityEngine","ImageConversion");
 if(!strcmp(n,"UnityEngine.CoreModule.dll")){
 unitySpriteRenderer=class_from_name(im,"UnityEngine","SpriteRenderer");rtClass=class_from_name(im,"UnityEngine","RenderTexture");unityObj=class_from_name(im,"UnityEngine","Object");rectClass=class_from_name(im,"UnityEngine","RectTransform");texClass=class_from_name(im,"UnityEngine","Texture2D");spriteClass=class_from_name(im,"UnityEngine","Sprite");}
 if(!strcmp(n,"Unity.TextMeshPro.dll"))tmpImage=im;
 if(!strcmp(n,"UnityEngine.UI.dll"))uiImage=im;
 if(!strcmp(n,"Assembly-CSharp.dll")){loveClass=class_from_name(im,"","showlove");faceClass=class_from_name(im,"","faceCamera");dns=class_from_name(im,"","dns");game=class_from_name(im,"","root");}
 if(!strcmp(n,"UnityEngine.CoreModule.dll")){unityTime=class_from_name(im,"UnityEngine","Time");go=class_from_name(im,"UnityEngine","GameObject");camera=class_from_name(im,"UnityEngine","Camera");screen=class_from_name(im,"UnityEngine","Screen");}
 }
 ready=dns&&game&&go;return ready;
}
static P call(P cls,P obj,const char *name,int n,P *args){
 if(trialHoldLatched){fault=6;return 0;}
 if(fault||!cls){fault=1;return 0;}
 P m=class_get_method_from_name(cls,name,n);if(!m){fault=2;return 0;}
 P exc=0,v=runtime_invoke(m,obj,args,&exc);if(exc){fault=3;return 0;}return v;
}
static __attribute__((noinline)) P invoke(P obj,const char *name,int n,P *args){if(trialHoldLatched){fault=6;return 0;}if(!obj){fault=1;return 0;}return call(object_get_class(obj),obj,name,n,args);}
static P field(const char *s){
 if(trialHoldLatched){fault=6;return 0;}
 P f=class_get_field_from_name(dns,s),obj=0;
 if(!f){fault=2;return 0;}field_static_get_value(f,&obj);return obj;
}
static P unbox(P o,const char *t){
 if(!o||strcmp(class_get_name(object_get_class(o)),t)){fault=4;return 0;}
 return object_unbox(o);
}
#define GET(t,n,k) static t n(P o){t *v=unbox(o,k);return v?*v:0;}
GET(int,integer,"Int32")
GET(long long,amount,"Int64")
GET(float,real,"Single")
GET(unsigned char,boolean,"Boolean")
static __attribute__((noinline)) int val(P p,const char *s){return integer(invoke(p,s,0,0));}
static int rel(P p,const char *s,int id0){return integer(invoke(p,s,1,(P[]){&id0}));}
static __attribute__((noinline)) P find(const char *s){return call(go,0,"Find",1,(P[]){string_new(s)});}

static int king(void){return integer(call(dns,0,"get_kingid",0,0));}
static BOOL flag(P obj,const char *key){return boolean(invoke(obj,"get_Item",1,(P[]){string_new(key)}));}
static int tutorialReason;
static __attribute__((noinline)) int tutor(void){
 tutorialReason=-1;
 P flags=field("flags");if(!flags)return -1;
 BOOL on=flag(flags,"ontutor");if(fault)return -1;
 if(!on){tutorialReason=0;return 0;}
 BOOL completed=flag(flags,"tutor31");if(fault)return -1;
 if(completed){tutorialReason=1;return 0;}
 static const char *scenes[]={
#include "tutors.h"
 0};
 for(int i=0;scenes[i];i++){
 P layer=find(scenes[i]);if(fault)return -1;
 if(layer&&boolean(invoke(layer,"get_activeInHierarchy",0,0))){tutorialReason=3;return 1;}
 if(fault)return -1;
 }
 tutorialReason=2;return 0;
}
static BOOL energy;
static int owner;
static BOOL inGame(void){
 unsigned char on=0;P f=class_get_field_from_name(dns,"ongame");
 if(f)field_static_get_value(f,&on);
 return on==1;
}
static BOOL busy(P r){
 const char *fields[]={"onskip","onsave","onConfigSave",0};
 for(int i=0;fields[i];i++){
 P f=class_get_field_from_name(game,fields[i]);unsigned char flag=0;
 if(!f)return YES;field_get_value(r,f,&flag);if(flag)return YES;
 }
 return NO;
}
static BOOL slotLabLocked(void);
static BOOL startWearInFlight(void);
static U campaign;
static int infoID(P r);
// The native game temporarily clears dns.ongame on report/punishment and
// selected native profile presentation screens. State 2 is presentation-only:
// guard() can expose read-only pages, while permit() remains closed.
static P logList(void);
static int nativeReadOnlyPresentation(P root){
 if(slotLabLocked()||!root||root!=field("root0")||fault||!dns||!class_get_field_from_name(dns,"ongame")||inGame()||busy(root)||fault)return 0;
 if(king()<1||fault||!campaign)return 0;
 int year=val(root,"get_year"),month=val(root,"get_month");
 if(fault||year<1||month<1||month>12)return 0;
 int tutorial=tutor();if(fault||tutorial!=0)return 0;
 const char *excluded[]={"Canvas1/startgame","Canvas1/chooseking","Canvas1/gameend","Canvas1/config",0};
 for(int i=0;excluded[i];i++){if(find(excluded[i])||fault)return 0;}
 P list=logList();if(fault)return 0;
 P punish=find("Canvas1/punish");BOOL punishment=punish&&boolean(invoke(punish,"get_activeInHierarchy",0,0))&&!fault;
 P info=find("Canvas1/info");BOOL profile=info&&boolean(invoke(info,"get_activeInHierarchy",0,0))&&!fault&&infoID(root)>0&&!fault;
 if(fault||(!list&&!punishment&&!profile))return 0;
 return 2;
}
static int stateNow(P *r){
 fault=0;*r=0;
 if(trialUIBlocked()||slotLabLocked())return 0;
 if(!ready||!thread_current())return 0;
 *r=field("root0");if(!*r||fault){*r=0;return 0;}
 if(!inGame()){
  int presentation=nativeReadOnlyPresentation(*r);
  if(presentation==2)return 2;
  *r=0;return 0;
 }
 if(busy(*r))return 1;
 if(king()<1||fault)return 1;
 int state=tutor();if(fault||state<0)return 1;
 return state?2:3;
}
static P guard(void){
 P r;int st=stateNow(&r);paused=st!=3;
 if(st<2){home();return 0;}return r;
}
static P permit(void){
 P r;int st=stateNow(&r);paused=st!=3;
 if(paused){home();return 0;}return r;
}
#include "names.h"
static NSMutableDictionary *groups;
static BOOL alive(int pid){return pid>0&&boolean(call(dns,0,"checklive",1,(P[]){&pid}));}
static P person(int pid){
 if(!alive(pid))return 0;
 P p=invoke(field("persons"),"get_Item",1,(P[]){&pid});
 if(!p||val(p,"get_id")!=pid||!boolean(invoke(p,"get_live",0,0)))return 0;
 return p;
}
static S nameOf(int pid){
 P s=call(dns,0,"rename",1,(P[]){&pid});
 if(!s||strcmp(class_get_name(object_get_class(s)),"String")){fault=4;return @"";}
 int n=string_length(s);if(n<0||n>128){fault=4;return @"";}
 return [NSString stringWithCharacters:string_chars(s) length:n];
}
static S jobOf(P p){
 int a=val(p,"get_job"),b=val(p,"get_pjob");
 S j=job(a),k=b==13?@"皇嗣":(b?pjob(b):@"");
 if(!j.length)j=fmt(@"官职 %d",a);
 return k.length?fmt(@"%@ · %@",k,j):j;
}
static float attr(P p,int k){return real(invoke(p,k==0?"get_skill0":k==1?"get_skill1":"get_pre",0,0));}
static P dataOf(P p,const char *key);
static BOOL has(P p,int t);
static void loyal(P p,int id0,int value){
 unsigned char initial=1,heat=0;
 int before=rel(p,"getloyalty",id0);
 invoke(p,"setloyalty",4,(P[]){&id0,&value,&initial,&heat});
 int actual=rel(p,"getloyalty",id0);
 if(fault||actual>=value||actual<before||value>130||id0!=king()||!has(p,6))return;
 // Only compensate the original proud trait reduction when both mirrored
 // entries and the effective +30 king offset are positively confirmed.
 int pid=val(p,"get_id");
 P k=person(id0);if(!k||fault||pid==id0)return;
 P a=dataOf(p,"loyalty"),b=dataOf(k,"reloyalty");
 if(fault||!a||!b)return;
 int x=rel(a,"get_Item",id0),y=rel(b,"get_Item",pid);
 if(fault||x!=y||x+30!=actual)return;
 int target=value-30;
 invoke(a,"set_Item",2,(P[]){&id0,&target});
 invoke(b,"set_Item",2,(P[]){&pid,&target});
 if(fault||rel(p,"getloyalty",id0)!=value||rel(b,"get_Item",pid)!=target||fault){
 fault=0;invoke(a,"set_Item",2,(P[]){&id0,&x});fault=0;invoke(b,"set_Item",2,(P[]){&pid,&y});fault=6;
 }
}
static NSArray *ids(void){
 P list=field("liveperson");int n=val(list,"get_Count");
 if(n<1||n>50000||fault){fault=5;return nil;}
 NSMutableArray *a=[NSMutableArray new];int emperor=king();NSMutableDictionary *seen=[NSMutableDictionary new];
 for(int i=0;i<n&&!fault;i++){
 int pid=rel(list,"get_Item",i);if(fault)return nil;
 if(pid>0&&pid!=emperor&&!seen[@(pid)]){seen[@(pid)]=@(pid);[a addObject:@(pid)];}
 }
 return fault?nil:a;
}
static void browse(S filter,S group,int page,int children);
static void card(int pid);
static P dataOf(P p,const char *key){
 if(!p){fault=1;return 0;}
 P f=class_get_field_from_name(object_get_class(p),key),d=0;
 if(f)field_get_value(p,f,&d);if(!d)fault=1;return d;
}
static BOOL has(P p,int t){return boolean(invoke(dataOf(p,"tags"),"Contains",1,(P[]){&t}));}
#include "rules126.h"
static S privateGeneration;
static void traits(int pid);
static void modify127(int pid,int blood){
 P world=permit();if(!world)return;
 P q=person(pid);S nm=nameOf(pid);if(!q||fault)return;
 #include "traits126.inc"
 item(info,@"返回人物",^{card(pid);});finish();
}
static void traits(int pid){
 if(!guard())return;remember(^{traits(pid);},king());
 P p=person(pid);if(!p){report(@"ZZ-NPC-002",@"人物状态已变化");return;}
 S nm=nameOf(pid);NSMutableArray *current=[NSMutableArray new];
 for(int i=0;i<=21;i++)if(has(p,i))[current addObject:tag(i)];
 if(fault){report(@"ZZ-NPC-005",@"无法读取特质库");return;}
 Box b=box(fmt(@"%@ · 特质",nm),current.count?[current componentsJoinedByString:@"、"]:@"未见已知特质");
 item(b,@"查看原版特质与状态",^{
 if(!guard())return;P q=person(pid);if(!q||fault)return;
 Box info=box(@"原版特质与状态",@"此页只读。修改请返回人物名册。");
 for(int k=0;k<22;k++){
 if(k==0)disabled(info,@"血脉 · 只读");
 if(k==1)disabled(info,@"普通特质");
 if(k==13)disabled(info,@"伤病与身份状态 · 只读");
 disabled(info,fmt(@"%@　%@",has(q,k)?@"已有":@"未持有",tag(k)));
 }
 item(info,@"返回特质",^{traits(pid);});finish();
 });
 for(int i=1;i<=12;i++){
 int swap=(i==9||i==10)?0:((i%2)?i+1:i-1);
 BOOL existing=has(p,i);int drop=(!existing&&swap&&has(p,swap))?swap:0;
 S desc=drop?fmt(@"%@ → %@",tag(drop),tag(i)):fmt(@"%@%@",existing?@"移除":@"新增",tag(i));
 if(paused){disabled(b,desc);continue;}item(b,desc,^{
 Box c=box(fmt(@"%@  #%d",nm,pid),desc);
 item(c,@"确认",^{
 if(!permit())return;
 P q=person(pid);if(!q||![nameOf(pid)isEqual:nm]||has(q,i)!=existing||(!existing&&swap&&has(q,swap)!=(drop!=0))||fault){report(@"ZZ-NPC-002",@"人物或特质有变化，未执行");return;}
 int t=i,x=drop;
 if(x)invoke(q,"removetag",1,(P[]){&x});
 if(!x||!has(q,x))invoke(q,existing?"removetag":"addtag",1,(P[]){&t});
 if(fault||has(q,t)==existing||(x&&has(q,x))){
 if(x){fault=0;if(!has(q,x)&&!has(q,t)&&!fault)invoke(q,"addtag",1,(P[]){&x});}
 report(@"ZZ-NPC-006",@"原版特质变更未通过核对，请检查该人物");return;
 }
 traits(pid);
 });closeBox(c,@"取消");
 });
 }
 item(b,@"返回人物",^{card(pid);});closeBox(b,@"关闭");
}

static void saveGroups(void);
static __attribute__((unused)) void manage(int pid){
 if(!guard())return;remember(^{manage(pid);},king());
 if(!groups)groups=[NSMutableDictionary new];
 Box b=box(pid?@"调整关注组":@"自建关注组",@"自建分组随本局保留，重新开局清空。");
 NSArray *keys=groups.allKeys;
 for(U i=0;i<keys.count;i++){
 S k=keys[i];NSMutableArray *a=groups[k];BOOL yes=[a containsObject:@(pid)];
 item(b,pid?fmt(@"%@ · %@",yes?@"移出":@"加入",k):fmt(@"%@  ·  %lu 人",k,a.count),^{
 if(!pid){browse(@"",k,0,0);return;}
 if(!guard())return;if(!person(pid)){report(@"ZZ-NPC-002",@"人物状态已变化");return;}
 if(yes)[a removeObject:@(pid)];else [a addObject:@(pid)];saveGroups();card(pid);
 });
 }
 if(keys.count<12)item(b,@"新建关注组",^{ask(@"新建关注组",pid?@"确定后将此人加入新组":@"输入组名，最多十二字",@"",NO,^(S k){
 if(!k.length||k.length>12||groups[k]){note(@"名称为空、重复或过长",^{manage(pid);});return;}
 NSMutableArray *a=[NSMutableArray new];if(pid)[a addObject:@(pid)];groups[k]=a;saveGroups();manage(pid);
 });});
 item(b,@"返回",^{if(pid)card(pid);else home();});closeBox(b,@"关闭");
}
static void edit(int pid,int k,S label){
 if(!guard())return;
 P p=person(pid);int emperor=king();S nm=nameOf(pid);
 if(!p||!nm.length||fault){report(@"ZZ-NPC-002",@"人物已变化");return;}
 int max=k==3?130:100;
 double old=k<3?attr(p,k):rel(p,k==3?"getloyalty":"getlove",emperor);
 if(fault){report(@"ZZ-NPC-003",@"读取属性失败");return;}
 ask(fmt(@"%@ · %@",nm,label),fmt(@"原值 %.2f　输入 0 至 %d 的整数",old,max),@"",YES,^(S s){
 int v=number(s,0,max);if(v<0){note(@"数值超出范围",^{card(pid);});return;}
 Box b=box(@"确认修改",fmt(@"%@  #%d\n%@    %.2f → %d",nm,pid,label,old,v));
 item(b,@"确认",^{
 if(!permit())return;
 P q=person(pid);if(!q||king()!=emperor||![nameOf(pid) isEqual:nm]||fault){report(@"ZZ-NPC-002",@"人物已变化，未修改");return;}
 double before=k<3?attr(q,k):rel(q,k==3?"getloyalty":"getlove",emperor);
 if(before!=old||fault){report(@"ZZ-NPC-002",@"原值发生变化，请重新选择");return;}
 if(k<3){float x=v;invoke(q,k==0?"set_skill0":k==1?"set_skill1":"set_pre",1,(P[]){&x});}
 else if(k==3)loyal(q,emperor,v);
 else {int other=emperor,lv=v;invoke(q,"setlove",2,(P[]){&other,&lv});}
 double after=k<3?attr(q,k):rel(q,k==3?"getloyalty":"getlove",emperor);
 if(fault||after!=v){report(@"ZZ-NPC-004",@"原版未返回目标值，请重新核对该人物。");return;}card(pid);
 });
 closeBox(b,@"取消");
 });
}
static U campaign;
static S privateGeneration;
static BOOL privateFault,dualBlocked;
static NSMutableDictionary *privateCache;
static S privateRoot(void);
static NSArray *privateArray(S key);
static double privateDouble(S key);
static void privateSet(S key,id value);
static void privateSelect(void);
static NSMutableDictionary *privateRead(S gen);
static __attribute__((unused)) BOOL privatePending(void);
static S setting(S key){return campaign?fmt(@"ZZRun%lu/%@",campaign,key):key;}
static S imagePrefix(void){return campaign?fmt(@"ZZRun%lu-Art-",campaign):@"ZZ-";}
static BOOL resumedPower;
static void powerChoice(BOOL on){resumedPower=YES;privateSet(setting(@"ZZPower1M"),@(on?1:0));}
static int energyFloor,energyYear,energyMonth,energyCount;
static BOOL replenishing;
static __attribute__((noinline)) int energyGoal(int hp,int cap,int year,int month){
 if(cap<1||cap>100000||hp<0||hp>100000||month<1||month>13)return -1;
 if(year!=energyYear||month!=energyMonth){energyFloor=0;energyYear=year;energyMonth=month;}
 if(energyFloor<cap)energyFloor=cap;
 if(energyFloor<hp)energyFloor=hp;
 return energyFloor;
}
static int sampledHP=-1,sampledFrame=-1;
static float sampledTime;
static __attribute__((noinline)) BOOL settled(int current,float now,int frame){
 if(current!=sampledHP||now<sampledTime||frame<sampledFrame){
 sampledHP=current;sampledTime=now;sampledFrame=frame;return NO;
 }
 return now-sampledTime>=.55f&&frame-sampledFrame>=4;
}
static void refill(P r){
 if(!energy||replenishing||!r)return;
 int hp=val(r,"get_hp"),cap=val(r,"getmaxhp"),yr=val(r,"get_year"),mo=val(r,"get_month");
 int goal=fault?-1:energyGoal(hp,cap,yr,mo);
 if(goal<0){energy=NO;report(@"ZZ-HP-001",fmt(@"读数异常，精力 %d，上限 %d，状态 %d",hp,cap,fault));return;}
 float now=real(call(unityTime,0,"get_time",0,0));
 int frame=integer(call(unityTime,0,"get_frameCount",0,0));
 if(fault){energy=NO;report(@"ZZ-HP-003",@"无法确认游戏结算时间，已停止补充");return;}
 if(goal>17)goal=17;
 if(!settled(hp,now,frame)||hp>=goal)return;
 replenishing=YES;
 @try{
 invoke(r,"set_hp",1,(P[]){&goal});
 int after=val(r,"get_hp");
 if(fault||after!=goal){energy=NO;report(@"ZZ-HP-002",fmt(@"已停止补充，原值 %d，目标 %d，回读 %d，状态 %d",hp,goal,after,fault));}
 else {energyCount++;sampledHP=-1;}
 }@finally{replenishing=NO;}
}
static BOOL energyBusy(P r){
 const char *fields[]={"onskip","onsave","onConfigSave",0};
 for(int i=0;fields[i];i++){
 P f=class_get_field_from_name(game,fields[i]);unsigned char v=0;
 if(!f)return YES;field_get_value(r,f,&v);if(v)return YES;
 }
 return NO;
}
static S lastFilter,lastGroup;
static int lastPage,lastChildren,selectedID;
static int pinID;
// Only the currently active original profile can pin a roster row.
static int renderedRosterID,renderedRosterKing;
static P renderedRosterRoot;
static U renderedRosterRun;
static S renderedRosterBranch;
static P deceased(int pid);
static void recentRosterClear(void){renderedRosterID=renderedRosterKing=0;renderedRosterRoot=0;renderedRosterRun=0;renderedRosterBranch=nil;}
static BOOL rosterScopeCurrent(P root){
 return panel&&rosterVisible&&root&&root==renderedRosterRoot&&campaign==renderedRosterRun&&
 [(privateGeneration?:@"")isEqual:renderedRosterBranch]&&king()==renderedRosterKing&&root==field("root0")&&!fault;
}
static NSArray *lastFace;
static int faceID;
static S faceName;
static Point listOffset146;
static void backList(void){int page=lastPage;browse(lastFilter?:@"",lastGroup,page,lastChildren);if(rosterVisible&&rows&&lastPage==page)rows.contentOffset=listOffset146;}
static int infoID(P r){
 int i=-1;P f=class_get_field_from_name(game,"infoid");if(f)field_get_value(r,f,&i);return i;
}
static S asText(P s){
 if(!s||strcmp(class_get_name(object_get_class(s)),"String"))return nil;
 int n=string_length(s);if(n<0||n>8192)return nil;
 return [NSString stringWithCharacters:string_chars(s) length:n];
}
static int rootInt(P r,const char *key){
 int v=0;P f=class_get_field_from_name(game,key);if(r&&f)field_get_value(r,f,&v);return v;
}
static int openProfile(P r){
 if(!r||!find("Canvas1/info"))return 0;
 int pid=infoID(r);return pid>0&&pid!=king()&&alive(pid)?pid:0;
}
static int currentRosterProfile(P r){
 int saved=fault;fault=0;int result=0;
 @try{
  if(!r||r!=field("root0")||fault)return 0;
  P visible=find("Canvas1/info");
  if(!visible||fault||!boolean(invoke(visible,"get_activeInHierarchy",0,0))||fault)return 0;
  int emperor=king(),pid=infoID(r);if(emperor<=0||pid<=0||pid==emperor||fault)return 0;
  P actor=person(pid);BOOL living=actor&&!fault;if(!actor&&!fault)actor=deceased(pid);
  if(actor&&!fault&&r==field("root0")&&infoID(r)==pid&&!fault)result=living?pid:-pid;
 }@catch(id ex){result=0;}@finally{fault=saved;}
 return result;
}
static P typed(P obj,P cls){
 if(!obj||!cls)return 0;
 P t=type_get_object(class_get_type(cls));if(!t)return 0;
 return invoke(obj,"GetComponent",1,(P[]){t});
}
static P component(P obj,const char *type){
 if(!obj||!uiImage)return 0;
 P cls=class_from_name(uiImage,"UnityEngine.UI",type);
 if(!cls)return 0;
 P t=type_get_object(class_get_type(cls));if(!t)return 0;
 return invoke(obj,"GetComponent",1,(P[]){t});
}
static void nativeInfo(int pid,S wanted){
 P r=permit();if(!r)return;
 if(!person(pid)||fault){report(@"ZZ-NPC-005",@"人物已变化");return;}
 saveScroll();fold();
 if(!wanted||infoID(r)!=pid||!find("Canvas1/info"))invoke(r,"showinfo",1,(P[]){&pid});
 if(fault||infoID(r)!=pid){report(@"ZZ-NPC-006",@"原版没有打开指定人物");return;}
 later(.18,^{
 P root=permit();if(!root||panel||infoID(root)!=pid||!find("Canvas1/info"))return;
 P scroll=component(find("Canvas1/info"),"ScrollRect");
 if(scroll&&!fault){float top=1;invoke(scroll,"StopMovement",0,0);invoke(scroll,"set_verticalNormalizedPosition",1,(P[]){&top});}
 if(!wanted){if(fault||!scroll)report(@"ZZ-NPC-007",@"人物已打开，但未能定位详情页顶部");return;}
 fault=0;
 NSArray *labels=@[@"单独召见",@"赏赐",@"斥责",@"升职",@"贬职",@"任命职位",@"婚约"];
 NSArray *keys=@[@"bt0",@"bt1",@"bt2",@"bt3",@"bt4",@"bt7",@"bt11"];
 for(U i=0;i<labels.count;i++)if([wanted isEqual:labels[i]]){
 S path=fmt(@"Canvas1/info/bg/content/bts/%@",keys[i]);P obj=find(path.UTF8String);
 if(!obj&&!fault){note(fmt(@"原版未向此人开放「%@」。收起奏折可查看人物页。",wanted),^{card(pid);});return;}
 P btn=component(obj,"Button");
 if(!btn||fault){report(@"ZZ-ACT-001",fmt(@"%@ · %@ 找不到按钮组件，状态 %d",wanted,keys[i],fault));return;}
 BOOL active=boolean(invoke(btn,"IsInteractable",0,0));
 if(fault){report(@"ZZ-ACT-003",@"未能读取原版按钮状态");return;}
 if(!active||infoID(root)!=pid){note(@"原版按钮当前不可用或已切换人物",^{card(pid);});return;}
 invoke(btn,"Press",0,0);
 if(fault)report(@"ZZ-ACT-002",fmt(@"%@ · %@ 执行失败，状态 %d",wanted,keys[i],fault));
 return;
 }
 });
}
static void orders(int pid);
static S identity(int id0){return fmt(@"%@ #%d",nameOf(id0),id0);}
static int partner(int a){
 P p=person(a);if(!p){fault=1;return -1;}
 int other=val(p,"get_par");if(fault||other<=0||!alive(other))return 0;
 P q=person(other);
 if(other==a||!q||val(q,"get_par")!=a||((val(q,"get_waitm")>0)!=(val(p,"get_waitm")>0))){fault=6;return -1;}
 return other;
}
static S unionState(int a){
 int b=partner(a);if(fault)return nil;
 if(!b)return fmt(@"%@ · 无在世配偶或婚约",identity(a));
 return fmt(@"%@ · %@ %@",identity(a),val(person(a),"get_waitm")>0?@"婚约":@"已婚",identity(b));
}
static BOOL releaseUnion(int a,int b){
 if(!b)return YES;
 P pa=person(a);if(!pa||partner(a)!=b||fault)return NO;
 unsigned char can=1;
 BOOL engaged=val(pa,"get_waitm")>0;
 invoke(pa,engaged?"breakpremarry":"breakmarry",1,(P[]){&can});
 if(fault)return NO;
 P pb=person(b);return pb&&val(pa,"get_par")!=b&&val(pb,"get_par")!=a&&!fault;
}
static __attribute__((noinline)) BOOL validPairSex(int x,int y){
 return (x==3&&y==4)||(x==4&&y==3);
}
static BOOL grantPair(int a,int b){
 P p=person(a),q=person(b);
 if(!p||!q||fault)return NO;
 int x=val(p,"get_sex"),y=val(q,"get_sex");
 return !fault&&validPairSex(x,y);
}
static void matchReview(int a,int b,BOOL divorce,BOOL final){
 P r=permit();if(!r)return;
 int e=king(),yr=val(r,"get_year"),mo=val(r,"get_month");
 if(a==b||a==e||b==e||!person(a)||!person(b)||fault){report(@"ZZ-MAR-001",@"请选择两位不同的在世 NPC");return;}
 if(!divorce&&!grantPair(a,b)){report(@"ZZ-MAR-007",@"只可为两位异性 NPC 赐婚。性别无法核实或不符合条件，未解除原关系。");return;}
 int x=partner(a),z=partner(b);S ax=unionState(a),bz=unionState(b);
 if(!ax||!bz||fault){report(@"ZZ-MAR-002",@"现有关系记录不一致，未下令");return;}
 if(!divorce&&x==b){note(@"双方已有婚姻或婚约。",^{orders(a);});return;}
 if(divorce&&(x!=b||z!=a||val(person(a),"get_waitm")>0)){note(@"仅能对已婚双方下和离令。",^{orders(a);});return;}
 S title=divorce?@"奉旨和离":@"点名赐婚";
 Box box0=box(final?@"最终确认":title,fmt(@"%@\n%@\n%@",ax,bz,divorce?@"解除双方现有婚姻，沿用原版关系结算。":@"先解除各自原有关系，再订立婚约。到期后由原版判定婚事，可能需批复。原关系无法自动恢复。"));
 item(box0,@"取消",^{orders(a);});
 item(box0,final?fmt(@"确认%@",title):@"核对双方并继续",^{
 P current=permit();if(!current)return;
 if(king()!=e||yr!=val(current,"get_year")||mo!=val(current,"get_month")||![ax isEqual:unionState(a)]||![bz isEqual:unionState(b)]||x!=partner(a)||z!=partner(b)||fault){
 report(@"ZZ-MAR-003",@"年月或婚姻状态已变化，请重选");return;}
 if(!divorce&&!grantPair(a,b)){report(@"ZZ-MAR-007",@"只可为两位异性 NPC 赐婚。性别无法核实或不符合条件，未解除原关系。");return;}
 if(!final){matchReview(a,b,divorce,YES);return;}
 fold();
 if(!releaseUnion(a,x)||(!divorce&&!releaseUnion(b,z))){report(@"ZZ-MAR-004",@"原有关系未完全解除，已停止。部分操作可能已生效，请核对双方。");return;}
 if(!divorce){
 if(partner(a)||partner(b)||fault){report(@"ZZ-MAR-005",@"仍有原关系，未订婚。请核对双方。");return;}
 int left=a,right=b;unsigned char log=1;
 call(dns,0,"premarry",3,(P[]){&left,&right,&log});
 if(fault||partner(a)!=b||partner(b)!=a||val(person(a),"get_waitm")<=0||fault){report(@"ZZ-MAR-006",@"新婚约回读未通过，原关系可能已解除，请勿重复下令");return;}
 }
 if(infoID(current)==a&&find("Canvas1/info")){int id0=a;invoke(current,"showinfo",1,(P[]){&id0});}
 fault=0;
 note(fmt(@"%@ 与 %@ %@",identity(a),identity(b),divorce?@"已和离":fmt(@"已订立婚约，余 %d 月。可在首页「婚约与婚姻」查看。",val(person(a),"get_waitm"))),^{card(a);});
 });finish();
}
static void matchPick(int a,S filter,int page){
 if(!permit()||!person(a))return;
 remember(^{matchPick(a,filter,page);},king());
 NSArray *all=ids();int n=0;
 Box b=box(@"赐婚 · 选另一人",fmt(@"已选 %@。仅列在世异性 NPC，含已有婚姻者。",identity(a)));
 item(b,@"按姓名或编号查找",^{ask(@"查找赐婚对象",@"留空查看全部",@"",NO,^(S s){matchPick(a,s,0);});});
 for(U i=0;i<all.count&&!fault;i++){
 int id0=[all[i]intValue];if(a==id0||!grantPair(a,id0))continue;
 S nm=identity(id0);if(filter.length&&![nm containsString:filter])continue;
 if(n++<page*8)continue;if(n>page*8+8)break;
 item(b,nm,^{matchReview(a,id0,NO,NO);});
 }
 if(fault){report(@"ZZ-MAR-008",@"未能核实赐婚候选人，请重新选择");return;}
 if(!n)disabled(b,@"没有匹配的异性人物");
 if(page)item(b,@"上一页",^{matchPick(a,filter,page-1);});
 if(n>page*8+8)item(b,@"下一页",^{matchPick(a,filter,page+1);});
 item(b,@"返回诏令",^{orders(a);});finish();
}
static S penalty(int n){return n==8?@"单人斩首":n==9?@"斩首 · 三族流放":@"斩首 · 三族充官奴";}
static void sentence(int pid,int phase,int e,S nm,int yr,int mo,int jobID,int spouse,int mode){
 P r=permit();if(!r)return;
 P p=person(pid);
 if(!p||mode<8||mode>10||pid==e||king()!=e||![nameOf(pid)isEqual:nm]||val(r,"get_year")!=yr||val(r,"get_month")!=mo||val(p,"get_job")!=jobID||val(p,"get_par")!=spouse||fault){
 report(@"ZZ-EDICT-001",@"人物或年月变化，已停止");return;}
 if(phase==2){
 int num=mode,issuer=-1,pos=-1;
 fold();invoke(p,"punish",3,(P[]){&num,&issuer,&pos});
 if(fault||alive(pid)||fault){report(@"ZZ-EDICT-002",@"未能确认死亡结算，请先核对游戏，勿重复下令");return;}
 note(fmt(@"%@ #%d 已执行%@。请核对人物与亲属状态。",nm,pid,penalty(mode)),^{backList();});return;
 }
 Box b=box(phase?@"最终确认 · 赐死":@"核对诏令",fmt(@"%@ #%d　%@\n%@\n%@\n沿用原版死亡、官位和关系结算，无法撤销。",nm,pid,jobOf(p),penalty(mode),mode==8?@"仅对本人下令，不连坐。":@"会连坐三族！涉及多人，范围由原版判定。"));
 item(b,@"取消，返回人物",^{card(pid);});
 item(b,phase?fmt(@"确认%@",penalty(mode)):@"继续核对诏令",^{sentence(pid,phase+1,e,nm,yr,mo,jobID,spouse,mode);});finish();
}
static BOOL expecting(P p){int include=1;return boolean(invoke(p,"checkpreg",1,(P[]){&include}));}
static __attribute__((noinline)) BOOL mayUse(int a,int e,int sex,int age,int years){
 return a>0&&e>0&&a!=e&&sex==3&&age>=18&&years>=18;
}
static S speechKey(int pid);
#include "gate.h"
typedef struct {const char *file;P base;const char *sym;P address;} LibraryInfo;
extern int dladdr(P,LibraryInfo*);
typedef struct {unsigned count,pad;P people[256];} BirthTable;
static BirthTable *birthTable(void){
 static BirthTable *t;
 if(t)return t;
 LibraryInfo d={0};P sym=dlsym(handle,"il2cpp_domain_get");
 if(!sym||!dladdr(sym,&d)||!d.base||(U)sym-(U)d.base!=0xc7e4b4)return 0;
 unsigned char *b=d.base;
 if(*(unsigned*)(b+ZZ_GATE)!=ZZ_GUARD||*(unsigned*)(b+ZZ_GATE+40)!=0xa9bd57f6)return 0;
 return t=(BirthTable*)(b+ZZ_TABLE);
}
static unsigned pinned[256],pins;
static P lastRoot;
static double nextProtection;
static void clearProtection(void){
 if(!lastRoot&&!pins)return;
 BirthTable *t=birthTable();if(t)__atomic_store_n(&t->count,0,__ATOMIC_RELEASE);
 while(pins)gchandle_free(pinned[--pins]);lastRoot=0;nextProtection=0;
}
static NSArray *pillList(void){return privateArray(setting(@"ZZPrevent"))?:@[];}
static BOOL hasPill(int pid){
 S k=speechKey(pid);return k&&[pillList() containsObject:@[@(pid),k]];
}
static BOOL syncPills(P root,BOOL force){
 double now=[NSDate.date timeIntervalSinceReferenceDate];
 if(root==lastRoot&&!force&&now<nextProtection)return YES;
 if(!root)return NO;
 NSArray *a=pillList();BirthTable *t=birthTable();if(!t||a.count>256)return NO;
 unsigned refs[256]={0},n=0;P objects[256];
 for(U j=0;j<a.count;j++){
 NSArray *r=a[j];if(r.count!=2)continue;
 int pid=[r[0]intValue];fault=0;P p=person(pid);
 if(!p||val(p,"get_age")<18||![r[1]isEqual:speechKey(pid)]||fault)continue;
 unsigned g=gchandle_new(p,0);if(!g)continue;
 refs[n]=g;objects[n++]=p;
 }
 fault=0;clearProtection();
 for(unsigned j=0;j<n;j++){t->people[j]=objects[j];pinned[j]=refs[j];}
 pins=n;lastRoot=root;nextProtection=now+2;
 __atomic_store_n(&t->count,n,__ATOMIC_RELEASE);return YES;
}
static void pillPage(int pid){
 P r=permit();if(!r)return;P p=person(pid);S key=speechKey(pid);
 BOOL on=hasPill(pid);
 if(!key||!p||(!on&&val(p,"get_age")<18)||fault){report(@"ZZ-PILL-001",@"只能为存活的成年人物启用");return;}
 Box b=box(@"避孕丹",fmt(@"%@　%@\n只阻止此人新怀孕。已有身孕照常结算，另一方不受影响。持续至手动解除。",identity(pid),on?@"已生效":@"未启用"));
 item(b,on?@"确认解除":@"确认使用",^{
 P curr=permit();if(!curr)return;
 if(curr!=r||person(pid)!=p||![key isEqual:speechKey(pid)]||hasPill(pid)!=on||(!on&&val(p,"get_age")<18)||fault){report(@"ZZ-PILL-002",@"人物或状态已变动，请重新选择");return;}
 if(!birthTable()){report(@"ZZ-PILL-003",@"当前安装包无法核实孕期入口，未更改");return;}
 NSArray *before=pillList(),*row=@[@(pid),key];NSMutableArray *next=[NSMutableArray arrayWithArray:before];
 if(on)[next removeObject:row];else [next addObject:row];
 if(next.count>256){report(@"ZZ-PILL-004",@"当前已达 256 人");return;}
 __attribute__((unused)) NSUserDefaults *ud=NSUserDefaults.standardUserDefaults;
 privateSet(setting(@"ZZPrevent"),next);
 BOOL success=syncPills(curr,YES),found=NO;
 for(unsigned j=0;j<pins;j++)if(gchandle_get_target(pinned[j])==p)found=YES;
 if(!success||found==on){privateSet(setting(@"ZZPrevent"),before);syncPills(curr,YES);report(@"ZZ-PILL-005",@"未能确认效果，已尝试恢复");return;}
 card(pid);
 });
 item(b,@"返回人物",^{card(pid);});finish();
}
static void pillRoster(void){
 if(!permit())return;NSArray *a=pillList();
 Box b=box(@"避孕丹名册",@"在人物页点「避孕丹」启用。点下方姓名可单独解除。");
 int count=0;
 for(U i=0;i<a.count;i++){
 NSArray *x=a[i];int pid=[x[0]intValue];fault=0;
 if(person(pid)&&[x[1]isEqual:speechKey(pid)]&&!fault){
 count++;item(b,identity(pid),^{pillPage(pid);});
 }}
 fault=0;if(!count)disabled(b,@"暂无使用者");
 item(b,@"返回奏折",^{home();});finish();
}

static void family(int pid){
 P r=permit();if(!r)return;int e=king();P p=person(pid),emp=person(e);
 if(!p||!emp||!mayUse(pid,e,val(p,"get_sex"),val(p,"get_age"),val(emp,"get_age"))||fault){report(@"ZZ-FAM-001",@"只对在世成年男性使用，女帝也须成年");return;}
 if(hasPill(pid)){note(@"此人已使用避孕丹，请先手动解除。",^{pillPage(pid);});return;}
 if(expecting(p)||fault){report(@"ZZ-FAM-002",@"已有身孕或状态无法确认，未使用");return;}
 int par=val(p,"get_par"),yr=val(r,"get_year"),mo=val(r,"get_month");S who=nameOf(pid);
 if(fault)return;
 Box b=box(@"生子丹",fmt(@"%@ 将立即怀上女帝的孩子，后续沿用原版孕期与生产结算。%@不会改变婚姻。",identity(pid),par==e?@"":@"原版会按非配偶关系记录。"));
 item(b,@"取消",^{card(pid);});
 item(b,@"确认使用",^{
 P now=permit();if(!now)return;
 if(r!=now||e!=king()||p!=person(pid)||emp!=person(e)||![nameOf(pid)isEqual:who]||yr!=val(now,"get_year")||mo!=val(now,"get_month")||par!=val(p,"get_par")||!mayUse(pid,e,val(p,"get_sex"),val(p,"get_age"),val(emp,"get_age"))||expecting(p)||fault){report(@"ZZ-FAM-003",@"人物、孕期或年月变化，请重新选择");return;}
 int parent=e;unsigned char other=par!=e;
 BOOL started=boolean(invoke(p,"startPregnancy",2,(P[]){&parent,&other}));
 if(fault||!started||val(p,"get_pregnancyOtherParentId")!=e||!expecting(p)||fault){report(@"ZZ-FAM-004",@"原版未确认怀孕或亲子记录，请核对，勿重复使用");return;}
 note(fmt(@"%@ 已怀孕，另一位家长为女帝。",who),^{card(pid);});
 });finish();
}

static BOOL treated(P p){
 int marker=7;return boolean(invoke(dataOf(p,"flags"),"Contains",1,(P[]){&marker}));
}
static void carePage(int pid){
 P r=permit();if(!r)return;P p=person(pid);if(!p||pid==king()||!has(p,17)||fault){note(@"此人当前没有原版「生病」特质。",^{card(pid);});return;}
 BOOL done=treated(p);S key=speechKey(pid);
 long long gold=amount(invoke(r,"get_money",0,0));if(!key||fault)return;
 Box b=box(@"赐药与病愈",fmt(@"%@　国库 %lld 金\n%@\n原版按月判定，药材有额外 30%% 的病愈判定，不保证痊愈。",identity(pid),gold,done?@"已有赏赐标记，等待原版结算。":@"普通赏赐消耗 1,000 金，原版同时结算关系、声望等效果。"));
 if(!done&&gold>=1000)item(b,@"确认普通赏赐 · 1,000 金",^{
 P now=permit();if(!now)return;
 if(now!=r||p!=person(pid)||![key isEqual:speechKey(pid)]||!has(p,17)||treated(p)||amount(invoke(r,"get_money",0,0))<1000||fault){report(@"ZZ-CARE-001",@"状态已变化，请重新查看");return;}
 nativeInfo(pid,@"赏赐");
 });
 else if(!done)disabled(b,@"国库不足 1,000 金");
 item(b,@"查看人物",^{card(pid);});item(b,@"返回奏折",^{home();});finish();
}
static void batchGift(NSArray *people,int mo,int day,BOOL illness,Action back);
static void careList(int page,BOOL only){
 if(!permit())return;NSArray *all=ids();NSMutableArray *list=[NSMutableArray new],*labels=[NSMutableArray new];
 for(U j=0;j<all.count&&!fault;j++){
 int pid=[all[j]intValue];P p=person(pid);if(!p||!has(p,17))continue;
 BOOL done=treated(p);if(only&&done)continue;
 [labels addObject:fmt(@"%@　%@",identity(pid),done?@"已赏赐":@"可查看赏赐")];[list addObject:@(pid)];
 }
 if(fault){report(@"ZZ-CARE-002",@"未能完整读取生病名单");return;}
 int index=page*8<list.count?page:0;
 remember(^{careList(index,only);},king());
 Box b=box(@"患病名册",fmt(@"原版「生病」特质 · %lu 人，仅列在世 NPC。",list.count));
 item(b,only?@"显示全部":@"只看未赏赐",^{careList(0,!only);});
 if(list.count)item(b,fmt(@"一键赏赐 · 全部 %lu 人（含其他页）",list.count),^{batchGift(list,0,0,YES,^{careList(index,only);});});
 else disabled(b,@"暂无患病人物");
 for(U i=index*8;i<list.count&&i<index*8+8;i++){int pid=[list[i]intValue];item(b,labels[i],^{carePage(pid);});}
 if(index)item(b,@"上一页",^{careList(index-1,only);});
 if((index+1)*8<list.count)item(b,@"下一页",^{careList(index+1,only);});
 item(b,@"返回奏折",^{home();});finish();
}

static int *ints(P a,int min);
static P actionChild(P tr,const char *path){
 P child=invoke(tr,"Find",1,(P[]){string_new(path)});
 return child?invoke(child,"get_gameObject",0,0):0;
}
static P usable(P obj){
 if(!obj||fault||!boolean(invoke(obj,"get_activeInHierarchy",0,0)))return 0;
 P b=component(obj,"Button");return b&&boolean(invoke(b,"IsInteractable",0,0))&&!fault?b:0;
}
static S rowTitle(P tr){
 P t=component(actionChild(tr,"Text"),"Text");
 return t?asText(invoke(t,"get_text",0,0)):nil;
}
static P confiscateButton(P root,int pid){
 P view=find("Canvas1/punish/list/content");if(!view||fault)return 0;
 int *event=ints(dataOf(root,"punishcontent"),4);
 if(!event||event[3]!=pid||fault)return 0;
 P tr=invoke(view,"get_transform",0,0);int n=val(tr,"get_childCount");
 if(n<1||n>64||fault)return 0;
 for(int i=0;i<n;i++){
 int k=i;P c=invoke(tr,"GetChild",1,(P[]){&k});S label=rowTitle(c);
 if(fault)return 0;
 if([label isEqual:@"查抄家产"]||[label isEqual:@"查抄家產"])return usable(invoke(c,"get_gameObject",0,0));
 }
 return 0;
}

// Same live-NPC and game-state checks as sentence(); no case or identity-class qualification.
typedef struct{P r,p;U run;int pid,e,yr,mo,j,spouse;} ConfiscateState;
static S confiscateSnapshot(P r,int pid,ConfiscateState *s,S __strong *nm){
 P p=person(pid);if(fault)return @"人物对象读取失败，未执行";
 int e=king();if(fault)return @"主控身份读取失败，未执行";
 if(!p||pid==e)return @"请选与赐死功能相同的有效在世NPC，不能对主控下令";
 *nm=nameOf(pid);if(fault)return @"人物姓名读取失败，未执行";
 int yr=val(r,"get_year"),mo=val(r,"get_month");if(fault)return @"游戏年月读取失败，未执行";
 int j=val(p,"get_job"),spouse=val(p,"get_par");if(fault)return @"人物身份读取失败，未执行";
 *s=(ConfiscateState){r,p,campaign,pid,e,yr,mo,j,spouse};return nil;
}
static BOOL sameConfiscate(ConfiscateState a,ConfiscateState b){
 return a.r==b.r&&a.p==b.p&&a.run==b.run&&a.pid==b.pid&&a.e==b.e&&a.yr==b.yr&&a.mo==b.mo&&a.j==b.j&&a.spouse==b.spouse;
}
static void activeConfiscate(ConfiscateState before,S nm,int phase){
 P r=permit();if(!r)return;
 ConfiscateState now;S current=nil;S reason=confiscateSnapshot(r,before.pid,&now,&current);
 if(reason||!sameConfiscate(before,now)||![nm isEqual:current]){
 report(@"ZZ-EDICT-005",reason?:@"人物、身份、存档或年月已经变化，未执行");return;}
 int pid=before.pid;
 if(phase==0){
 Box b=box(@"最终确认 · 主动查抄",fmt(@"%@ #%d\n与赐死一样直接对指定在世NPC下令，无需案件，不受身份和职业限制。\n按原版结算：入库、免职、声望及关系变化；受罚后可能自尽或产生其他原版后续影响。\n不主动株连，不处理当前原版案件。操作不可撤销。",nm,pid));
 if(!b)return;long ticket=generation;__block BOOL submitted=NO;
 item(b,@"取消",^{card(pid);});item(b,@"确认主动查抄",^{if(ticket!=generation||submitted)return;submitted=YES;activeConfiscate(before,nm,1);});finish();return;
 }
 // The optional history probe is never an eligibility requirement. Its failure
 // disables only the post-operation history check, not the actual decree.
 P hist=dataOf(now.p,"history");int previousCount=hist?val(hist,"get_Count"):-1;
 if(fault||previousCount<0){hist=0;previousCount=-1;fault=0;}
 long long goldBefore=amount(invoke(r,"get_money",0,0));
 if(fault){report(@"ZZ-EDICT-007",@"国库读取失败，未执行；请重新进入人物页");return;}
 int mode=5,issuer=-1,pos=-1;
 fold();invoke(now.p,"punish",3,(P[]){&mode,&issuer,&pos});
 if(fault){report(@"ZZ-EDICT-008",@"原版查抄调用出现异常，可能已部分结算，请查看人物和国库，勿重复下令");return;}
 long long goldAfter=amount(invoke(r,"get_money",0,0));
 if(fault){report(@"ZZ-EDICT-009",@"原版查抄调用已返回，但国库读回失败；请查看游戏，勿重复下令");return;}
 int job=val(now.p,"get_job"),jl=val(now.p,"get_jobl");BOOL live=boolean(invoke(now.p,"get_live",0,0));
 if(fault){report(@"ZZ-EDICT-010",@"原版查抄调用已返回，但人物状态读回失败；请查看游戏，勿重复下令");return;}
 // Native mode5 adds event 92 before lostjob. The native treasury setter caps at 2e9.
 int reward=0;BOOL checkedHistory=NO;
 if(hist&&previousCount>=0){
 int n=val(hist,"get_Count");
 P row=n>previousCount?invoke(hist,"get_Item",1,(P[]){&previousCount}):0;
 int *a=ints(row,7);
 if(!fault&&a&&array_length(row)==7&&a[0]==pid&&a[1]==now.yr&&a[2]==now.mo&&a[3]==92&&a[5]==pid&&a[6]>=10){
 reward=a[6];long long expected=goldBefore+(long long)reward;
 if(expected>2000000000LL)expected=2000000000LL;
 checkedHistory=expected==goldAfter;
 }
 fault=0;
 }
 if(job!=0||jl!=0){report(@"ZZ-EDICT-011",@"原版调用已返回，但免职结果未确认，请核对人物，勿重复下令");return;}
 if(checkedHistory)note(fmt(@"%@ #%d 已按原版查抄：结算 %d 金，实际入库 %lld 金。%@请按原版或奏折存档保存。",nm,pid,reward,goldAfter-goldBefore,live?@"":@"人物已按原版处罚后续死亡。"),^{backList();});
 else if(goldAfter>goldBefore)note(fmt(@"%@ #%d 原版查抄已返回，核对国库增加 %lld 金，官职已清；历史记录未能读回核对。%@请查看原版记录后存档。",nm,pid,goldAfter-goldBefore,live?@"":@"人物已死亡。"),^{backList();});
 else report(@"ZZ-EDICT-012",@"原版查抄已返回，但未确认入库记录（国库封顶也可能不增加）；请查看原版历史和人物，勿重复下令");
}
static void confiscate(int pid){
 P r=permit();if(!r)return;ConfiscateState state;S nm=nil;
 S reason=confiscateSnapshot(r,pid,&state,&nm);if(reason){report(@"ZZ-EDICT-005",reason);return;}
 Box b=box(@"查抄家产",fmt(@"%@ #%d\n直接查抄不受原版案件、后宫、宗室或其他身份资格限制。使用原版查抄结算，不执行贬为庶人并抄家。",nm,pid));
 if(!b)return;long ticket=generation;
 item(b,@"主动查抄 · 继续核对",^{if(ticket==generation)activeConfiscate(state,nm,0);});
 // An existing original case can still be resolved explicitly. The direct path never
 // invokes Press, changes punishcontent/punishnum, or calls gopunish.
 P button0=confiscateButton(r,pid);fault=0;
 if(button0)item(b,@"另选原版案件中的查抄",^{
 P now=permit();if(!now)return;ConfiscateState next;S current=nil;S err=confiscateSnapshot(now,pid,&next,&current);
 if(err||!sameConfiscate(state,next)||![nm isEqual:current]||confiscateButton(now,pid)!=button0||fault){report(@"ZZ-EDICT-003",@"原版处罚选项已变动");return;}
 fold();invoke(button0,"Press",0,0);if(fault)report(@"ZZ-EDICT-004",@"请核对原版处罚窗口，勿重复下令");
 });
 item(b,@"返回人物",^{card(pid);});finish();
}
static void caseEntry(Box b,P root){
 if(!find("Canvas1/punish/list/content"))return;
 int *a=ints(dataOf(root,"punishcontent"),4);int id0=a?a[3]:0;
 if(id0>0&&id0!=king()&&person(id0)&&confiscateButton(root,id0)&&!fault)item(b,fmt(@"抄家预览 · %@",identity(id0)),^{confiscate(id0);});fault=0;
}

static void orders(int pid){
 P r=permit();if(!r)return;P p=person(pid);int e=king();S nm=nameOf(pid);
 if(!p||pid==e||fault)return;
 remember(^{orders(pid);},e);
 Box b=box(@"人物操作",fmt(@"%@ #%d　·　诏令需核对后执行",nm,pid));
 if(val(p,"get_age")>=18||hasPill(pid))item(b,hasPill(pid)?@"避孕丹 · 已生效":@"避孕丹",^{pillPage(pid);});
 if(val(p,"get_sex")==3&&val(p,"get_age")>=18)item(b,@"生子丹",^{family(pid);});
 item(b,@"查抄家产 · 预览",^{confiscate(pid);});
 if(has(p,17))item(b,@"赐药 · 普通赏赐",^{carePage(pid);});
 item(b,@"赐婚 · 选择异性",^{matchPick(pid,@"",0);});
 int yr=val(r,"get_year"),mo=val(r,"get_month"),jobID=val(p,"get_job"),spouse=val(p,"get_par");
 if(spouse>0&&val(p,"get_waitm")<=0&&alive(spouse))item(b,@"奉旨和离",^{matchReview(pid,spouse,YES,NO);});
 if(!fault)item(b,@"赐死 · 选择处罚",^{
 Box d=box(@"赐死",fmt(@"%@ #%d　请选择处罚。后两项将连坐三族。",nm,pid));
 item(d,@"取消",^{orders(pid);});
 for(int mode=8;mode<=10;mode++)item(d,penalty(mode),^{sentence(pid,0,e,nm,yr,mo,jobID,spouse,mode);});
 finish();});
 NSArray *options=@[@"单独召见",@"赏赐",@"斥责",@"升职",@"贬职",@"任命职位"];
 for(U idx=0;idx<options.count;idx++){S label=options[idx];item(b,label,^{nativeInfo(pid,label);});}
 item(b,@"返回人物",^{card(pid);});finish();
}

static int *ints(P a,int min){
 if(!a||array_object_header_size()!=32||strcmp(class_get_name(object_get_class(a)),"Int32[]")||array_length(a)<(unsigned)min)return 0;
 return (int*)((char*)a+32);
}
static P rawFace137(int pid){
 P list=field("personsface");
 if(!list||!boolean(invoke(list,"ContainsKey",1,(P[]){&pid})))return 0;
 P a=invoke(list,"get_Item",1,(P[]){&pid});
 int *v=ints(a,1);return v&&v[0]==pid&&!fault?a:0;
}
static BOOL rawHeld137(int pid);
static P faceOf(int pid){
 P a=rawFace137(pid);
 int *f=ints(a,19);
 if(!f||f[0]!=pid||(f[1]!=3&&f[1]!=4))return 0;
 return a;
}
// Native dns.creatface allocates 46 ints; only the listed appearance fields are editable.
static const int slots[]={2,4,5,6,8,7,11,12,13,14,15,16,17,18,
 9,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,42,43,44,45,
 34,35,36,37,38,39,40,41};
static const int wearStart[]={14,18,22,26,30,34,36,38,40,42};
static const char *wearLimits[]={"c_cloth1n","c_cloth2n","c_cloth3n","c_cloth4n","c_cloth5n","c_hacc1n","c_hacc2n","c_hacc3n","c_hacc4n"};
static int wearGroup(int i){for(int j=0;j<9;j++)if(i>=wearStart[j]&&i<wearStart[j+1])return j;return -1;}
static BOOL faceChoice(int i){int g=wearGroup(i);return i<6||(g>=0&&i==wearStart[g]);}
static int studioFaceLength(void){return studioSlotCount==42?46:19;}
static const char *limits[]={"c_bodyn","c_brown","c_eyen","c_moun","c_fhairn","c_bhairn"};
static int faceMax(int i,int sex){
 int group=wearGroup(i);
 if(group>=0){int part=i-wearStart[group];
 if(part==1)return 359;
 if(part==2)return 119;
 if(part==3)return 159;
 int *n=ints(field(wearLimits[group]),2);
 return n&&sex>=3&&sex<=4?n[sex-3]:-1;
 }
 if(i>=6)return i==8||i==11?359:i==6||i==9||i==12?360:200;
 int *a=ints(field(limits[i]),2);
 return a&&sex>=3&&sex<=4?a[sex-3]:-1;
}
static int expanded=-1,firstChoice;
static BOOL styleDirty=YES;
static void invalidatePortrait137(int pid){
 P r=field("root0");if(!r||fault)return;
 P cache=field("faceCache");
 if(cache&&boolean(invoke(cache,"ContainsKey",1,(P[]){&pid}))){
 P entry=invoke(cache,"get_Item",1,(P[]){&pid});
 if(entry&&!strcmp(class_get_name(object_get_class(entry)),"FaceCacheEntry")){
 P f=class_get_field_from_name(object_get_class(entry),"Job");
 if(f){int stale=-2147483647;field_set_value(entry,f,&stale);}
 else fault=2;
 }else fault=4;
 }
}
static void refreshPortrait(int pid){
 P r=field("root0");if(!r||fault)return;
 invalidatePortrait137(pid);
 if(fault){report(@"ZZ-FACE-005",@"已写入，未能更新该人物的旧头像");return;}
 if(!find("Canvas1/info")||infoID(r)!=pid)invoke(r,"showinfo",1,(P[]){&pid});
 if(fault||infoID(r)!=pid){report(@"ZZ-FACE-006",@"已写入，无法打开对应立绘");return;}
 P cameraObj=dataOf(r,"facecamera0");
 P renderer=cameraObj&&object_get_class(cameraObj)==faceClass?cameraObj:typed(cameraObj,faceClass);
 P img=component(find("Canvas1/info/bg/content/face"),"Image");
 if(renderer&&img&&!fault){
 invoke(renderer,"cancelface",1,(P[]){img});
 invoke(renderer,"addface",2,(P[]){&pid,img});
 if(pid==king())invoke(r,"refreshface",0,0);
 if(rootInt(r,"tofaceid")==pid&&find("Canvas/infotoface")){
 P other=component(find("Canvas/infotoface/face/Image"),"Image");
 if(other)invoke(renderer,"addface",2,(P[]){&pid,other});
 }
 }else fault=1;

 if(fault)report(@"ZZ-FACE-007",@"外貌已写入，原版头像重绘未完成");
}
static void rowButton(S label,double x0,double w,Action act){
 UIButton *b=button(rows,label,(Rect){x0,y,w,42},@selector(selectRow:));push(b,act);
}
static void pairRow(S left,Action a,S right,Action b){
 double w=(span-6)*.5;rowButton(left,0,w,a);rowButton(right,w+6,w,b);y+=49;
}
static void sectionName(S title){caption(rows,title,(Rect){2,y,span-4,29},15,0xffdb91);y+=32;}
static __attribute__((noinline)) int rotateChoice(int old,int delta,int max){
 if(max<0||max>5000||old<0||old>max)return -1;
 return (old+delta+max+1)%(max+1);
}

static void appearance(int pid,NSArray *original,S who);
static BOOL colorWrite(int pid,NSArray *base,S who,int i,int old,int target,BOOL live){
 if(!permit())return NO;
 P a=faceOf(pid);int *f=ints(a,studioFaceLength());
 if(!f||!person(pid)||![nameOf(pid)isEqual:who]||f[1]!=[base[0]intValue]||fault){report(@"ZZ-FACE-002",@"人物外貌已变化，请重新选择");return NO;}
 if(!studio||studio!=pid||i>=studioSlotCount||(i>=0&&(draftFace[slots[i]]!=old||target<0||target>faceMax(i,f[1])||fault))){report(@"ZZ-FACE-003",@"编号越界或原值已变化");return NO;}
 int before[42];
 for(int j=0;j<studioSlotCount;j++){before[j]=draftFace[slots[j]];if(i<0||i==j)draftFace[slots[j]]=i<0?baseFace[slots[j]]:target;}
 if(!drawStudio()){
 for(int j=0;j<studioSlotCount;j++)draftFace[slots[j]]=before[j];
 fault=0;report(@"ZZ-FACE-008",@"预览未就绪，请等头像载入后重试");return NO;
 }
 Point offset=rows.contentOffset;
 if(live)return YES;
 fault=0;
 appearance(pid,base,who);if(rows)rows.contentOffset=offset;return YES;
}
static void faceChange(int pid,NSArray *base,S who,int i,int old,int target){colorWrite(pid,base,who,i,old,target,NO);}
static S speechKey(int pid);
@interface NSData:NSObject
+(instancetype)dataWithContentsOfURL:(id)url options:(U)flags error:(P)err;
@property(readonly) U length;
@property(readonly) const void *bytes;
@end
@interface UIPasteboard(ZZImport)
-(NSData*)dataForPasteboardType:(S)t;
@end
@interface NSArray(ZZStorage)
+(instancetype)arrayWithContentsOfFile:(S)f;
-(BOOL)writeToFile:(S)f atomically:(BOOL)b;
@end
extern S NSHomeDirectory(void);
extern void *memcpy(void*,const void*,U);
typedef struct {float x,y;} XY;
typedef struct {float x,y,w,h;} Frame4;
typedef struct {float r,g,b,a;} Tint;
typedef struct {unsigned clip,img,cutSprite,cutTex,wearSrc,nodes[16],textures[16],bands[16],planes[16];int order[16],count;int pid;BOOL override,earApplied,wearApplied;U stamp;} Portrait;
static Portrait viewSlots[3],preview;
static NSMutableDictionary *stills,*styles;
static void unlockModel(int pid);
static NSMutableDictionary *locks;
/* Ordinary six-column locks retain their 2L semantics. Seven-column @2 = younger presentation and adult high-age exceptions.
 Active [real locked age,key,actor,lastMonth,sex,face14,optional mode]; disk [pid,real locked age,key,lastMonth,sex,face14,optional mode]. */
@interface NSObject(ZZYoungModeType)
+(id)class;
-(BOOL)isKindOfClass:(id)cls;
@end
static BOOL rejuvenationOwner(int pid,P p);
static int lockMode(NSArray *row){
 if(!row||![row isKindOfClass:[NSArray class]])return 0;
 if(row.count==4||row.count==6)return 1;
 return row.count==7&&[row[6]isEqual:@2]?2:0;
}
static BOOL hasRejuvenationLocks(void){
 NSArray *keys=locks.allKeys;for(U i=0;i<keys.count;i++)if(lockMode(locks[keys[i]])==2)return YES;return NO;
}
static NSArray *lockedWithFace(NSArray *row,int sex,NSArray *face){
 NSArray *v=@[row[0],row[1],row[2],row[3],@(sex),face];
 return lockMode(row)==2?@[v[0],v[1],v[2],v[3],v[4],v[5],@2]:v;
}
static NSArray *lockedWithMonth(NSArray *row,int month){
 NSArray *v=@[row[0],row[1],row[2],@(month),row[4],row[5]];
 return lockMode(row)==2?@[v[0],v[1],v[2],v[3],v[4],v[5],@2]:v;
}
static NSArray *lockDiskRow(int pid,NSArray *v){
 NSArray *disk=@[@(pid),v[0],v[1],v[3],v[4],v[5]];
 return lockMode(v)==2?@[disk[0],disk[1],disk[2],disk[3],disk[4],disk[5],@2]:disk;
}
static NSArray *manualLock(int pid,S key,int sex);
static BOOL commitManualLock(int pid,S key,NSArray *old);
static void lockModel(int pid,S key);
static S stylePath(S key){
 U h=5381;for(U i=0;i<key.length;i++)h=h*33+[key characterAtIndex:i];
 return fmt(@"%@/%@%lu.plist",privateRoot(),imagePrefix(),h);
}
static NSArray *layersOf(S key){
 if(studio&&[studioKey isEqual:key])return draftLayers;
 if(!key)return @[];
 if(!styles||styles.allKeys.count>6)styles=[NSMutableDictionary new];
 if(!styles[key]){
 NSArray *a=[NSArray arrayWithContentsOfFile:stylePath(key)];
 styles[key]=(a.count==2&&[a[0]isEqual:key]&&[a[1]count]<=16)?a[1]:@[];
 }
 return styles[key];
}
static BOOL persistStyle(S key,NSArray *layers){
 if(!key||layers.count>16||![@[key,layers]writeToFile:stylePath(key) atomically:YES]){report(@"ZZ-ART-006",@"图层未能保存，请检查设备空间");return NO;}
 if(!styles)styles=[NSMutableDictionary new];styles[key]=layers;styleDirty=YES;return YES;
}
static BOOL storeStyle(S key,NSArray *layers){
 if(studio&&[studioKey isEqual:key]){draftLayers=[layers copy];return YES;}
 return persistStyle(key,layers);
}
#include "wear_catalog.h"
// Separate visual-only choices; original job and 46-element face save are not used as a disguise.
static NSMutableDictionary *wears;
static NSArray *savedWear,*baseWear,*draftWear;
static BOOL wearDisabled;static S wearStatus;
static int wearExpanded=-1,wearFirst;
static S wearPrefix(void){return fmt(@"ZZNativeWear-%lu-",campaign);}
static S wearPath(S key){U h=5381;for(U i=0;i<key.length;i++)h=h*33+[key characterAtIndex:i];return fmt(@"%@/%@%lu.plist",privateRoot(),wearPrefix(),h);}
#include "ordinary123.h"
static int wearCat(int pid){
 P p=person(pid);if(!p||fault)return 0;int sex=val(p,"get_sex"),age=val(p,"get_age");
 if(fault||(sex!=3&&sex!=4)||age<0)return 0;
 if(age<=3)return sex+2;
 if(age<16||has(p,23))return sex-2;
 return fault?0:sex;
}
static BOOL dyeLayer(int j,unsigned cm,unsigned hm,BOOL clothChanged,BOOL headChanged){
 if(j<2)return j==1||(!(cm&2)&&clothChanged);
 return j>=5||(!(hm&56)&&headChanged);
}
static unsigned wearMask(int cat,int kind,int id0){
 if(cat<1||cat>6||kind<0||kind>1||id0<0)return 0;
 const WearStyle *a=wearChoices[cat-1][kind];for(int j=0;j<52&&a[j].id>=0;j++)if(a[j].id==id0)return a[j].mask;
 return 0;
}
@interface NSObject(ZZWearType)
+(id)class;
-(BOOL)isKindOfClass:(id)cls;
@end
static NSArray *wearUpgrade(NSArray *a){
 if(![a isKindOfClass:[NSArray class]])return nil;
 if(a.count!=7)return a;
 return @[a[0],a[1],a[2],a[3],a[4],a[5],a[6],@100,@100];
}
static BOOL wearValid(NSArray *a){
 if(a.count!=9)return NO;int cat=[a[0]intValue],cl=[a[1]intValue],head=[a[5]intValue];
 if(cat<1||cat>6||cl< -1||head< -1)return NO;
 for(int j=0;j<9;j++)if(![a[j]isEqual:@([a[j]intValue])])return NO;
 if((cl>=0&&!wearMask(cat,0,cl))||(head>=0&&!wearMask(cat,1,head)))return NO;
 int h=[a[2]intValue],s=[a[3]intValue],v=[a[4]intValue],hh=[a[6]intValue];
 return h>=0&&h<=359&&s>=0&&s<=119&&v>=0&&v<=159&&hh>=0&&hh<=359&&[a[7]intValue]>=0&&[a[7]intValue]<=119&&[a[8]intValue]>=0&&[a[8]intValue]<=159;
}
static NSArray *wearDefault(int cat){return @[@(cat),@(-1),@0,@100,@100,@(-1),@0,@100,@100];}
static BOOL wearSelected(NSArray *a){return wearValid(a)&&([a[1]intValue]>=0||[a[5]intValue]>=0);}
// [key,look,@1] explicitly records a personal choice; old two-field files
// had been written by Apply or completed creation, retain their historical choices.
static NSArray *wearRecord(NSArray *a,S key){
 if((a.count!=2&&!(a.count==3&&[a[2]isEqual:@1]))||![a[0]isEqual:key])return nil;
 NSArray *v=wearUpgrade(a[1]);return wearValid(v)?v:nil;
}
static NSArray *wearSaved(S key){
 if(!key)return @[];
 if(!wears||wears.allKeys.count>256)wears=[NSMutableDictionary new];
 if(!wears[key]){NSArray *a=[NSArray arrayWithContentsOfFile:wearPath(key)];NSArray *v=wearRecord(a,key);wears[key]=wearValid(v)?v:@[];}
 return wears[key];
}

static NSArray *uniformRules(void){return privateArray(setting(@"ZZUniform"))?:@[];}
static int outfitGroup(int job0,int secondary){
 if(secondary)return secondary;
 return job0==0?-100:job0==1?-101:0;
}
// Original dns.setjobstate -> jobc has 12 groups. Group 11 starts with
// 140/153 (left/right generals). dns.getjobt scans the same groups.
static int officerKind(int j){
 if(fault)return 0;
 if(j>=11&&j<=165&&job(j).length){
  int group=integer(call(dns,0,"getjobt",1,(P[]){&j}));
  if(fault){fault=0;return 0;} // No native evidence: let identity apply instead.
  return group>=0&&group<=10?1:group==11?2:0;
 }
 // dns.getjobl/getjobe native branch normalizes province IDs j%100+200,
 // and military ID j%100+2000. names.h is the original job name table.
 if(j==199)return job(j).length?1:0;
 if(j>=200&&j<2000){int base=j%100+200;return base>=200&&base<=222&&job(base).length?1:0;}
 if(j>=2000){int base=j%100+2000;return base>=2000&&base<=2003&&job(base).length?2:0;}
 return 0;
}
static NSArray *uniformMatch(int pid,NSArray *all){
 if(!all.count)return nil;
 P p=person(pid);if(!p)return nil;int j=val(p,"get_job"),g=val(p,"get_pjob"),cat=wearCat(pid);if(fault)return nil;
 NSArray *fallback=nil,*broad=nil;int officer=-1;
 for(U i=0;i<all.count;i++){
 NSArray *v=all[i];if(v.count!=3||!wearSelected(v[2])||[v[2][0]intValue]!=cat)continue;
 int mode=[v[0]intValue],target=[v[1]intValue];
 if(mode==1){if(j>0&&target==j)return v[2];}
 else if(mode==2){if(officer<0)officer=officerKind(j);if(officer&&target==officer)broad=v[2];}
 else if(mode==0&&target==outfitGroup(j,g))fallback=v[2];
 }return broad?:fallback;
}
static NSArray *uniformFor(int pid){return uniformMatch(pid,uniformRules());}
static NSArray *personalWear(int cat,S key){
 NSArray *a=wearSaved(key);return wearSelected(a)&&[a[0]intValue]==cat?a:nil;
}
static NSArray *effectiveWear(int pid,int cat,S key){
 return personalWear(cat,key)?:uniformFor(pid);
}
static int activeStyle(P renderer,int cat,int kind){
 if(!renderer||cat<1||cat>6)return -1;
 P sp=invoke(renderer,"get_sprite",0,0);S name=sp?asText(invoke(sp,"get_name",0,0)):nil;
 if(!name||fault)return -1;
 const WearStyle *a=wearChoices[cat-1][kind];
 for(int i=0;i<52&&a[i].id>=0;i++){
 S token=cat>4?(kind?fmt(@"c%d_babyacch_b",cat-4):fmt(@"c%d_babycloth",cat-4)):fmt(@"c%d_%s%d",cat,kind?"acch":"cloth",a[i].id);
 if([name isEqual:token]||[name hasPrefix:fmt(@"%@(",token)]||[name hasPrefix:fmt(@"%@_",token)])return a[i].id;
 }return -1;
}
static void readOutfit(P *rs){
 if(!wearValid(draftWear)||![draftWear isEqual:baseWear])return;
 int cat=[draftWear[0]intValue],c=[draftWear[1]intValue],h=[draftWear[5]intValue];
 if(c<0)for(int i=7;i<=8&&c<0;i++)c=activeStyle(rs[i],cat,0);
 if(h<0)for(int i=10;i<=15&&h<0;i++)h=activeStyle(rs[i],cat,1);
 if(!fault)baseWear=draftWear=@[@(cat),@(c),draftWear[2],draftWear[3],draftWear[4],@(h),draftWear[6],draftWear[7],draftWear[8]];
}

static NSArray *wearFor(int pid,S key){
 if(wearDisabled||!key)return @[];int effectiveCat=wearCat(pid);if(fault){fault=0;return @[];}
 NSArray *a=studio==pid&&[studioKey isEqual:key]?draftWear:effectiveWear(pid,effectiveCat,key);
 if(fault||!wearSelected(a))return @[];int cat=wearCat(pid);if(fault){fault=0;return @[];}return cat==[a[0]intValue]?a:@[];
}
static BOOL persistWear(S key,NSArray *a){
 if(!key||(a.count&&!wearValid(a)))return NO;
 NSArray *record=@[key,a?:@[],@1];S path=wearPath(key);
 if(![record writeToFile:path atomically:YES]||![record isEqual:[NSArray arrayWithContentsOfFile:path]])return NO;
 if(!wears)wears=[NSMutableDictionary new];wears[key]=a?:@[];styleDirty=YES;return YES;
}
static BOOL wearDraftChanged(void){return draftWear&&![draftWear isEqual:baseWear];}
static S savedEar,baseEar,draftEar;
static BOOL earExpanded;
static int earFirst;
static NSArray *earCatalog(int cat);
static BOOL earNameValid(int cat,S name);
static NSArray *earRecords(void){return privateArray(setting(@"ZZNativeEars"))?:@[];}
static S earSaved(S key,int cat){
 NSArray *a=earRecords();if(!key||a.count>4096)return @"";
 for(U i=0;i<a.count;i++){NSArray *r=a[i];if([r isKindOfClass:[NSArray class]]&&r.count==3&&[r[0]isEqual:key]&&[r[1]isEqual:@(cat)]&&[r[2]isKindOfClass:[NSString class]]&&earNameValid(cat,r[2]))return r[2];}
 return @"";
}
static BOOL persistEar(S key,int cat,S name){
 if(!key||cat<1||cat>6||![name isKindOfClass:[NSString class]]||(name.length&&(!earNameValid(cat,name)||![earCatalog(cat)containsObject:name])))return NO;
 NSArray *a=earRecords();if(a.count>4096)return NO;NSMutableArray *next=[NSMutableArray new];
 for(U i=0;i<a.count;i++){NSArray *r=a[i];if(![r isKindOfClass:[NSArray class]]||r.count!=3)return NO;if([r[0]isEqual:key]&&[r[1]isEqual:@(cat)])continue;[next addObject:r];}
 if(name.length){if(next.count>=4096)return NO;[next addObject:@[key,@(cat),name]];}
 privateSet(setting(@"ZZNativeEars"),next);if(fault||![earRecords()isEqual:next])return NO;styleDirty=YES;return YES;
}
static BOOL earDraftChanged(void){return draftEar&&![draftEar isEqual:baseEar];}
static S earFor(int pid,S key){
 if(wearDisabled||!key)return nil;int cat=wearCat(pid);if(fault||cat<1||cat>6)return nil;
 S name=studio==pid&&[studioKey isEqual:key]?draftEar:earSaved(key,cat);
 if(!name.length||!earNameValid(cat,name))return nil;
 int old=fault;BOOL found=NO;@try{found=[earCatalog(cat)containsObject:name];}@finally{fault=old;}
 return found?name:nil;
}
static BOOL hasNativeLook(int pid,S key){return wearFor(pid,key).count!=0||earFor(pid,key).length!=0;}


static P managed(unsigned h){return h?gchandle_get_target(h):0;}
static BOOL existsUnity(P v){return v&&boolean(call(unityObj,0,"op_Inequality",2,(P[]){v,0}));}
static void disposeArt(unsigned h){
 if(!h)return;fault=0;P v=managed(h);if(existsUnity(v))call(unityObj,0,"Destroy",1,(P[]){v});gchandle_free(h);
}
static void clearSurface(Portrait *v){
 P img=managed(v->img);
 if(v->override&&existsUnity(img))invoke(img,"set_overrideSprite",1,(P[]){0});
 if(v->img)gchandle_free(v->img);if(v->wearSrc)gchandle_free(v->wearSrc);disposeArt(v->clip);disposeArt(v->cutSprite);disposeArt(v->cutTex);
 for(int j=0;j<16;j++){
 P node=managed(v->nodes[j]);if(existsUnity(node)){unsigned char no=0;invoke(node,"SetActive",1,(P[]){&no});}
 disposeArt(v->planes[j]);disposeArt(v->bands[j]);disposeArt(v->nodes[j]);disposeArt(v->textures[j]);
 }
 *v=(Portrait){0};
}
static void forgetStill(S key){
 NSArray *a=stills[key];if(!a)return;
 disposeArt((unsigned)[a[0]intValue]);disposeArt((unsigned)[a[1]intValue]);[stills removeObjectForKey:key];
}
static void resetThumbs(void);static void clearCrown(void);static void clearLooksOwner(void);static void clearBoundViews(void);
static void leaveLooks(void){
 clearCrown();clearLooksOwner();resetThumbs();
 fault=0;
 clearBoundViews();
 NSArray *keys=stills.allKeys;for(U j=0;j<keys.count;j++)forgetStill(keys[j]);
 stills=nil;styles=nil;wears=nil;styleDirty=YES;
}
static __attribute__((noinline)) BOOL validPNG(const unsigned char *p,U n){
 if(!p||n<45||n>4194304)return NO;
 const unsigned char magic[]={137,80,78,71,13,10,26,10,0,0,0,13,73,72,68,82};
 for(int j=0;j<16;j++)if(p[j]!=magic[j])return NO;
 if(p[16]||p[17]||p[20]||p[21])return NO;
 int w=p[18]*256+p[19],h=p[22]*256+p[23];
 return w&&h&&w<=2048&&h<=2048&&w*h<=2097152&&p[24]==8&&(p[25]==6||p[25]==4);
}
static __attribute__((noinline)) BOOL backgroundPNG(const unsigned char *p,U n){
 if(!p||n<45||n>12582912)return NO;
 const unsigned char magic[]={137,80,78,71,13,10,26,10,0,0,0,13,73,72,68,82};
 for(int j=0;j<16;j++)if(p[j]!=magic[j])return NO;
 if(p[16]||p[17]||p[20]||p[21])return NO;
 int w=p[18]*256+p[19],h=p[22]*256+p[23];
 return w&&h&&w<=4096&&h<=4096&&w*h<=8400000&&p[24]==8&&(p[25]==2||p[25]==6);
}
@interface UIImage:NSObject
+(instancetype)imageWithCGImage:(P)cg;
@end
@interface UIPasteboard(ZZPhoto)
@property(readonly) UIImage *image;
@end
extern NSData *UIImagePNGRepresentation(UIImage *);
extern P CGImageSourceCreateWithData(P,P),CGImageSourceCreateThumbnailAtIndex(P,U,P);
extern P const kCGImageSourceCreateThumbnailFromImageAlways,kCGImageSourceCreateThumbnailWithTransform,kCGImageSourceThumbnailMaxPixelSize;
extern P const kCFBooleanTrue;
extern void CFRelease(P);
extern U CGImageGetWidth(P),CGImageGetHeight(P);
extern P CGColorSpaceCreateDeviceRGB(void),CGBitmapContextCreate(P,U,U,U,U,P,unsigned),CGBitmapContextGetData(P),CGBitmapContextCreateImage(P);
extern void CGContextDrawImage(P,Rect,P);
static NSData *pastePhoto(void){
 UIImage *pic=UIPasteboard.generalPasteboard.image;
 return pic?UIImagePNGRepresentation(pic):[UIPasteboard.generalPasteboard dataForPasteboardType:@"public.png"];
}
static P thumbnail(NSData *d,int size){
 if(!d.length)return 0;
 P src=CGImageSourceCreateWithData((__bridge P)d,0);if(!src)return 0;
 NSMutableDictionary *opt=[NSMutableDictionary new];
 opt[(__bridge id)kCGImageSourceCreateThumbnailFromImageAlways]=(__bridge id)kCFBooleanTrue;
 opt[(__bridge id)kCGImageSourceCreateThumbnailWithTransform]=(__bridge id)kCFBooleanTrue;
 opt[(__bridge id)kCGImageSourceThumbnailMaxPixelSize]=@(size);
 P image=CGImageSourceCreateThumbnailAtIndex(src,0,(__bridge P)opt);CFRelease(src);return image;
}
static NSData *photoPNG(NSData *d){
 P image=thumbnail(d,2048);if(!image)return nil;
 U w=CGImageGetWidth(image),h=CGImageGetHeight(image);
 P space=CGColorSpaceCreateDeviceRGB(),ctx=CGBitmapContextCreate(0,w,h,8,w*4,space,0x4005);
 CFRelease(space);if(!ctx){CFRelease(image);return nil;}
 CGContextDrawImage(ctx,(Rect){0,0,w,h},image);CFRelease(image);
 P out=CGBitmapContextCreateImage(ctx);CFRelease(ctx);if(!out)return nil;
 NSData *bytes=UIImagePNGRepresentation([UIImage imageWithCGImage:out]);CFRelease(out);
 return backgroundPNG(bytes.bytes,bytes.length)?bytes:nil;
}
static __attribute__((noinline)) void adjustPixels(unsigned char *p,int n,int hue,int sat,int light){
 for(int i=0;i<n;i++,p+=4){
 int a=p[3];if(!a)continue;
 if(hue<0){p[0]=p[0]*(-1-hue)/255;p[1]=p[1]*sat/255;p[2]=p[2]*light/255;continue;}
 float r=p[0],g=p[1],b=p[2],hi=r>g?r:g,lo=r<g?r:g;
 if(b>hi)hi=b;if(b<lo)lo=b;
 float delta=hi-lo,v=hi*light*.01f,s0=hi?delta/hi*sat*.01f:0;
 if(v>a)v=a;if(s0>1)s0=1;
 float h0=delta?(hi==r?(g-b)/delta:hi==g?2+(b-r)/delta:4+(r-g)/delta):0;
 if(hue>=720){h0=(hue-720)/60.f;s0=sat>=100?1:sat*.01f;}else h0+=(hue-180)/60.f;if(h0<0)h0+=6;if(h0>=6)h0-=6;
 int k=h0;float f=h0-k,x=v*(1-s0),y0=v*(1-s0*f),z=v*(1-s0*(1-f));
 float rgb[6][3]={{v,z,x},{y0,v,x},{x,v,z},{x,y0,v},{z,x,v},{v,x,y0}};
 for(int c=0;c<3;c++)p[c]=(unsigned char)(rgb[k][c]+.5f);
 }
}
static NSData *tonePNG(NSArray *row,int limit){
 NSData *d=row[1];int h=[row[5]intValue],s=[row[6]intValue],v=[row[7]intValue];
 if(h>=2000){h=h-2000+720;if(h>1080||s<0||s>360||v<0||v>200)return nil;}else if(h>=1000){h-=1000;if(h>360||s<0||v<0||s>360||v>200)return nil;if(h==180&&s==100&&v==100)return d;}
 else{if(h==255&&s==255&&v==255)return d;h=-1-h;}
 P img=thumbnail(d,limit);if(!img)return nil;
 U w=CGImageGetWidth(img),ht=CGImageGetHeight(img);
 P space=CGColorSpaceCreateDeviceRGB(),ctx=CGBitmapContextCreate(0,w,ht,8,w*4,space,0x4001);CFRelease(space);
 if(!ctx){CFRelease(img);return nil;}
 CGContextDrawImage(ctx,(Rect){0,0,w,ht},img);CFRelease(img);
 adjustPixels(CGBitmapContextGetData(ctx),(int)(w*ht),h,s,v);
 P out=CGBitmapContextCreateImage(ctx);CFRelease(ctx);if(!out)return nil;
 NSData *result=UIImagePNGRepresentation([UIImage imageWithCGImage:out]);CFRelease(out);return result;
}

static P decodePNG(NSData *png,BOOL bg){
 if(!byteClass||!convertClass||!texClass||!(bg?backgroundPNG(png.bytes,png.length):validPNG(png.bytes,png.length))||array_object_header_size()!=32)return 0;
 P data=array_new(byteClass,png.length);if(!data||array_length(data)!=png.length)return 0;
 memcpy((char*)data+32,png.bytes,png.length);
 P texture=object_new(texClass);int w=2,h=2;
 if(!texture)return 0;call(texClass,texture,".ctor",2,(P[]){&w,&h});
 unsigned char release=1;
 if(!fault&&boolean(call(convertClass,0,"LoadImage",3,(P[]){texture,data,&release}))&&!fault)return texture;
 if(existsUnity(texture))call(unityObj,0,"Destroy",1,(P[]){texture});return 0;
}
static P addUI(P node,P cls){
 if(!node||!cls)return 0;
 P type=type_get_object(class_get_type(cls));
 return type?invoke(node,"AddComponent",1,(P[]){type}):0;
}
static BOOL visibleLayer(NSArray *row){
 return row.count==8||(row.count==10&&![row[8]intValue]);
}
static int planeOf(NSArray *row){
 int p=row.count==10?[row[9]intValue]:0;
 return p>=0&&p<=13?p:0;
}
static NSArray *onPlane(NSArray *row,int plane,BOOL hide){
 return @[row[0],row[1],row[2],row[3],row[4],row[5],row[6],row[7],@(hide?1:0),@(plane)];
}
static NSArray *planeNames(void){
 return @[@"最前方",@"头饰下 · 前发前",@"前发后",@"面饰后 · 五官前",@"嘴唇后",@"眼睛后",@"眉毛后",@"耳后 · 衣服前",@"衣领下",@"衣服后 · 后发前",@"后发后 · 脸型前",@"脸型后",@"后饰下",@"最后方"];
}
static BOOL placeArt(Portrait *v,int j,NSArray *a){
 if(!visibleLayer(a)||j<0||j>=16)return NO;
 P img=managed(v->img),node=managed(v->nodes[j]),tex=managed(v->textures[j]);
 if(!existsUnity(img)||!existsUnity(node)||!existsUnity(tex))return NO;
 P tr=invoke(node,"get_transform",0,0),parent=invoke(img,"get_transform",0,0);
 P rt=unbox(invoke(parent,"get_rect",0,0),"Rect");
 if(!rt||!tr)return NO;
 Frame4 rect=*(Frame4*)rt;
 float w=val(tex,"get_width"),h=val(tex,"get_height");
 if(w<=0||h<=0||rect.w<=0||rect.h<=0||fault)return NO;
 float scale=rect.w*[a[2]intValue]/100.f;
 XY size={scale,scale*h/w},pos={rect.w*([a[3]intValue]-100)/100.f,rect.h*([a[4]intValue]-100)/100.f};
 invoke(tr,"set_sizeDelta",1,(P[]){&size});invoke(tr,"set_anchoredPosition",1,(P[]){&pos});
 P raw=component(node,"RawImage");if(!raw)return NO;
 Tint c={1,1,1,1};
 invoke(raw,"set_color",1,(P[]){&c});return !fault;
}
static BOOL makeClip(Portrait *v,P img){
 P cls=class_from_name(uiImage,"UnityEngine.UI","RectMask2D");
 if(!cls||!rectClass||!img||!go)return NO;
 P node=object_new(go);if(!node)return NO;
 call(go,node,".ctor",1,(P[]){string_new("ZouzheClip")});if(fault)return NO;
 v->clip=gchandle_new(node,0);
 P tr=addUI(node,rectClass),parent=invoke(img,"get_transform",0,0);
 int layer=val(invoke(img,"get_gameObject",0,0),"get_layer");
 if(!tr||!parent||fault)return NO;
 invoke(node,"set_layer",1,(P[]){&layer});
 unsigned char no=0;invoke(tr,"SetParent",2,(P[]){parent,&no});
 XY lo={0,0},hi={1,1},mid={.5,.5};
 invoke(tr,"set_anchorMin",1,(P[]){&lo});invoke(tr,"set_anchorMax",1,(P[]){&hi});
 invoke(tr,"set_pivot",1,(P[]){&mid});invoke(tr,"set_sizeDelta",1,(P[]){&lo});
 invoke(tr,"set_anchoredPosition",1,(P[]){&lo});invoke(tr,"SetAsLastSibling",0,0);
 return !fault&&addUI(node,cls)&&!fault;
}
static BOOL buildArt(Portrait *v,int j,NSArray *a){
 if(!go||!rectClass||!uiImage||!visibleLayer(a))return NO;
 P img=managed(v->img);P tex=decodePNG(tonePNG(a,768),NO);if(!tex)return NO;
 v->textures[j]=gchandle_new(tex,0);
 P node=object_new(go);if(!node)return NO;
 call(go,node,".ctor",1,(P[]){string_new("ZouzheArt")});if(fault)return NO;
 v->nodes[j]=gchandle_new(node,0);
 P tr=addUI(node,rectClass),parent=invoke(managed(v->clip),"get_transform",0,0);if(!tr||!parent||fault)return NO;
 int layer=val(invoke(img,"get_gameObject",0,0),"get_layer");
 invoke(node,"set_layer",1,(P[]){&layer});
 unsigned char no=0;invoke(tr,"SetParent",2,(P[]){parent,&no});
 XY mid={.5f,.5f};invoke(tr,"set_anchorMin",1,(P[]){&mid});invoke(tr,"set_anchorMax",1,(P[]){&mid});
 invoke(tr,"set_pivot",1,(P[]){&mid});
 P raw=addUI(node,class_from_name(uiImage,"UnityEngine.UI","RawImage"));if(!raw||fault)return NO;
 invoke(raw,"set_raycastTarget",1,(P[]){&no});invoke(raw,"set_texture",1,(P[]){tex});
 invoke(tr,"SetAsLastSibling",0,0);return !fault&&placeArt(v,j,a);
}
enum {Body=1,Brow=2,Eye=4,Mouth=8,Front=16,Back=32,Cloth=64,Ear=128,Head=256,Earring=512,Mark=1024};
static int nativePart(S s){
 NSArray *items=@[@"脸型",@"眉毛",@"眼睛",@"嘴巴",@"前发",@"后发",@"衣服",@"耳朵",@"头饰",@"耳饰",@"面饰"];
 for(U i=0;i<items.count;i++)if([items[i]isEqual:s])return 1<<i;
 return 0;
}
static int partsFor(NSArray *a){
 int mask=0;for(U i=0;i<a.count;i++){NSArray *r=a[i];if(visibleLayer(r))mask|=nativePart(r[0]);}
 return mask;
}
static __attribute__((noinline)) int maskSlot(int mask,int idx){
 const int parts[]={Body,Brow,Eye,Eye,Mouth,Front,Back,Cloth,Cloth,Ear,Head,Head,Head,Head,Head,Head,Earring,Mark};
 return idx>=0&&idx<18?(mask&parts[idx]):0;
}
// Back to front, measured local Z of faceCamera0 in level0.
static const int z10[]={90,65,60,55,50,15,85,75,80,70,20,95,5,25,100,10,30,35,40,45,4};
static int slotPart(int i){return i==18?Eye:i==19?Mouth:maskSlot(2047,i);}
static int layerZ(int kind){
 for(int i=0;i<18;i++)if(slotPart(i)==kind)return z10[i];
 return 0;
}
static __attribute__((noinline)) int depthAt(int plane){
 static const int positions[]={3,12,17,37,52,62,67,72,77,82,87,92,97,102};
 return positions[plane>=0&&plane<14?plane:0];
}
static int artZ(NSArray *r){int kind=nativePart(r[0]);return kind?layerZ(kind):depthAt(planeOf(r));}
static BOOL showBand(Portrait *v,int j){
 P img=managed(v->img),tex=managed(v->bands[j]);
 P node=object_new(go);if(!node||!tex||!img)return NO;
 call(go,node,".ctor",1,(P[]){string_new("ZouzheBand")});if(fault)return NO;
 v->planes[j]=gchandle_new(node,0);
 P tr=addUI(node,rectClass),parent=invoke(managed(v->clip),"get_transform",0,0);
 int layer=val(invoke(img,"get_gameObject",0,0),"get_layer");
 if(!tr||!parent||fault)return NO;
 invoke(node,"set_layer",1,(P[]){&layer});
 unsigned char no=0;invoke(tr,"SetParent",2,(P[]){parent,&no});
 XY lo={0,0},hi={1,1};
 invoke(tr,"set_anchorMin",1,(P[]){&lo});invoke(tr,"set_anchorMax",1,(P[]){&hi});
 invoke(tr,"set_sizeDelta",1,(P[]){&lo});invoke(tr,"set_anchoredPosition",1,(P[]){&lo});
 P raw=addUI(node,class_from_name(uiImage,"UnityEngine.UI","RawImage"));if(!raw||fault)return NO;
 invoke(raw,"set_raycastTarget",1,(P[]){&no});invoke(raw,"set_texture",1,(P[]){tex});
 invoke(tr,"SetAsLastSibling",0,0);return !fault;
}
typedef struct {unsigned node,tex,sprite;} Stamp;
static BOOL stampArt(Stamp *s0,P tr,NSArray *row,int j,int kind,float ratio){
 P tex=decodePNG(tonePNG(row,768),NO);if(!tex||fault)return NO;
 s0->tex=gchandle_new(tex,0);
 int w=val(tex,"get_width"),h=val(tex,"get_height");
 if(w<1||h<1||fault)return NO;
 Frame4 rect={0,0,w,h};XY mid={.5f,.5f};
 float ppu=w/(1.92f*ratio*[row[2]intValue]*.01f);if(!(ppu>0))return NO;
 P sprite=call(spriteClass,0,"Create",4,(P[]){tex,&rect,&mid,&ppu});
 if(!sprite||fault)return NO;s0->sprite=gchandle_new(sprite,0);
 P node=object_new(go);if(!node)return NO;
 call(go,node,".ctor",1,(P[]){string_new("ZouzheThumb")});if(fault)return NO;
 s0->node=gchandle_new(node,0);
 P child=invoke(node,"get_transform",0,0);
 unsigned char no=0;invoke(child,"SetParent",2,(P[]){tr,&no});
 float pos[3]={1.92f*ratio*([row[3]intValue]-100)*.01f,1.92f*([row[4]intValue]-100)*.01f,kind?layerZ(kind)*.1f:(planeOf(row)?artZ(row)*.1f:.38f)-j*.003f};
 invoke(child,"set_localPosition",1,(P[]){pos});
 P renderer=addUI(node,unitySpriteRenderer);if(!renderer||fault)return NO;
 invoke(renderer,"set_sprite",1,(P[]){sprite});

 return !fault;
}
static void removeStamps(Stamp *a){
 for(int j=0;j<16;j++){
 fault=0;P node=managed(a[j].node);
 if(existsUnity(node)){unsigned char no=0;invoke(node,"SetActive",1,(P[]){&no});}
 disposeArt(a[j].node);disposeArt(a[j].sprite);disposeArt(a[j].tex);
 }
}
static Portrait mini;

// Opt-in observation only: samples the next ordinary studio preview after
// its existing native coroutine returns. Never starts a render or writes game state.
static BOOL wearTraceArmed;
static S wearTraceText;
static BOOL wearTraceField(P obj,const char *name,P out){
 if(!obj)return NO;
 P cls=object_get_class(obj),f=cls?class_get_field_from_name(cls,name):0;
 if(!f)return NO;field_get_value(obj,f,out);return YES;
}
static void wearTraceCapture(P work,P fc,P p,P img,P dict,P beforeSprite,int beforeJob,P *renderers,int pid){
 if(!wearTraceArmed)return;wearTraceArmed=NO;
 int saved=fault;fault=0;
 @try{
 NSMutableArray *lines=[NSMutableArray new];
 [lines addObject:@"ZZ-WEAR-TRACE-01（只读）"];
 if(saved||!work||!fc||!p||!img||!dict){wearTraceText=fmt(@"ZZ-WEAR-TRACE-01 原预览未就绪 fault=%d",saved);return;}
 if(strcmp(class_get_name(object_get_class(work)),"<creatface>d__59")){wearTraceText=@"ZZ-WEAR-TRACE-01 原版协程类型不符";return;}
 int state=-99,id0=-1,adult=-1,afterJob=-2147483647;unsigned char deferred=0,onshow=0;
 P owner=0,target=0,wp=0,afterSprite=0;
 BOOL fields=wearTraceField(work,"<>1__state",&state)&&wearTraceField(work,"id",&id0)&&wearTraceField(work,"<>4__this",&owner)&&wearTraceField(work,"img",&target)&&wearTraceField(work,"<p0>5__2",&wp)&&wearTraceField(work,"<isadault>5__4",&adult)&&wearTraceField(work,"<deferredUiAssignment>5__7",&deferred)&&wearTraceField(fc,"onshow",&onshow);
 [lines addObject:fmt(@"字段齐全=%d state=%d id匹配=%d this匹配=%d img匹配=%d person匹配=%d adult=%d deferred=%d onshow=%d",fields,state,id0==pid,owner==fc,target==img,wp==p,adult,deferred,onshow)];
 if(!fields||id0!=pid||owner!=fc||target!=img||wp!=p){wearTraceText=[lines componentsJoinedByString:@"\n"];return;}
 int age=val(p,"get_age"),sex=val(p,"get_sex"),job=val(p,"get_job"),pj=val(p,"get_pjob");BOOL latest=boolean(invoke(fc,"IsLatestFaceRequest",2,(P[]){&pid,img}));
 [lines addObject:fmt(@"年龄=%d 性别=%d 职位=%d 配偶职=%d latest=%d 读错=%d",age,sex,job,pj,latest,fault)];
 if(fault){wearTraceText=[lines componentsJoinedByString:@"\n"];return;}
 P after=boolean(invoke(dict,"ContainsKey",1,(P[]){&pid}))?invoke(dict,"get_Item",1,(P[]){&pid}):0;
 BOOL cached=after&&wearTraceField(after,"Job",&afterJob)&&wearTraceField(after,"Sprite",&afterSprite);
 [lines addObject:fmt(@"缓存可读=%d Job原=%d Job后=%d Sprite后非空=%d Sprite变化=%d",cached,beforeJob,afterJob,afterSprite!=0,afterSprite!=beforeSprite)];
 if(fault){wearTraceText=[lines componentsJoinedByString:@"\n"];return;}
 const char *rnames[]={"cloth","cloth_c","acch","acch_b","acch_u","acch_c","acch_b_c","acch_u_c"};const int index[]={7,8,10,11,12,13,14,15};
 for(int j=0;j<8;j++){
 P r=renderers[index[j]];if(!r){[lines addObject:fmt(@"%s　缺失",rnames[j])];continue;}
 P go0=invoke(r,"get_gameObject",0,0);BOOL active=go0&&boolean(invoke(go0,"get_activeSelf",0,0));BOOL enabled=boolean(invoke(r,"get_enabled",0,0));P sprite=invoke(r,"get_sprite",0,0);
 S nm=sprite?asText(invoke(sprite,"get_name",0,0)):@"-";
 [lines addObject:fmt(@"%s　active=%d enabled=%d sprite=%@ error=%d",rnames[j],active,enabled,nm?:@"-",fault)];
 if(fault)break;
 }
 wearTraceText=[lines componentsJoinedByString:@"\n"];
 }@catch(id exc){wearTraceText=@"ZZ-WEAR-TRACE-01 只读采样异常";}@finally{fault=saved;}
}
typedef struct {P renderer,go;unsigned oldSprite,oldMaterial,newSprite,newMaterial;unsigned char active,enabled;BOOL touched,dye,visible;} WearLayer;
typedef struct {WearLayer layer[8];BOOL used;} WearTxn;
static const int wearRenderIndex[]={7,8,10,11,12,13,14,15};
static P wearResourceClass,wearAtlasClass,wearMF,wearMP,wearMG;
static P wearNativeMethod(P cls,const char *name,int count,int type0,int type1){
 P (*methods)(P,P*)=dlsym(handle,"il2cpp_class_get_methods");const char *(*nm)(P)=dlsym(handle,"il2cpp_method_get_name");
 unsigned (*cnt)(P)=dlsym(handle,"il2cpp_method_get_param_count");P (*arg)(P,unsigned)=dlsym(handle,"il2cpp_method_get_param");int (*typ)(P)=dlsym(handle,"il2cpp_type_get_type");
 if(!methods||!nm||!cnt||!arg||!typ||!cls)return 0;P it=0,m=0,found=0;
 while((m=methods(cls,&it))){const char *n=nm(m);if(!n||strcmp(n,name)||cnt(m)!=(unsigned)count)continue;
 if(typ(arg(m,0))!=type0||(count==2&&typ(arg(m,1))!=type1))continue;if(found)return 0;found=m;}
 return found;
}
static P wearInvoke(P method,P obj,P *args){if(!method||fault){fault=2;return 0;}P exc=0,v=runtime_invoke(method,obj,args,&exc);if(exc){fault=3;return 0;}return v;}
static BOOL wearMaterialColor(P material,int h,int s,int v){
 if(!material||fault)return NO;P cls=object_get_class(material);
 if(!wearMP||!wearMF||!wearMG){wearMP=wearNativeMethod(cls,"HasProperty",1,14,0);wearMF=wearNativeMethod(cls,"SetFloat",2,14,12);wearMG=wearNativeMethod(cls,"GetFloat",1,14,0);}
 if(!wearMP||!wearMF||!wearMG)return NO;
 const char *names[]={"_Hue","_Sat","_Val"};float values[]={h,s/100.f,v/100.f};
 for(int j=0;j<3;j++){P prop=string_new(names[j]);if(!prop||!boolean(wearInvoke(wearMP,material,(P[]){prop}))||fault)return NO;float f=values[j];wearInvoke(wearMF,material,(P[]){prop,&f});float got=real(wearInvoke(wearMG,material,(P[]){prop}));if(fault||got<f-.0001f||got>f+.0001f)return NO;}
 return YES;
}
static P wearAtlas(int n){
 if(!wearResourceClass||!wearAtlasClass){U count=0;P *assemblies=domain_get_assemblies(domain_get(),&count);if(!assemblies||count>1024)return 0;
 for(U i=0;i<count;i++){P im=assembly_get_image(assemblies[i]);const char *name=im?image_get_name(im):0;
 if(name&&!strcmp(name,"UnityEngine.CoreModule.dll")){wearResourceClass=class_from_name(im,"UnityEngine","Resources");wearAtlasClass=class_from_name(im,"UnityEngine.U2D","SpriteAtlas");break;}}}
 if(!wearResourceClass||!wearAtlasClass)return 0;
 P type=type_get_object(class_get_type(wearAtlasClass));P path=string_new(fmt(@"body/c%d",n).UTF8String);
 P a=type&&path?call(wearResourceClass,0,"Load",2,(P[]){path,type}):0;
 return a&&object_get_class(a)==wearAtlasClass&&!fault?a:0;
}
@interface NSString(ZZEarName)
-(BOOL)hasSuffix:(NSString*)suffix;
@end
@interface NSArray(ZZEarSort)
-(NSArray*)sortedArrayUsingSelector:(SEL)selector;
@end
static BOOL earNameValid(int cat,S name){
 if(cat<1||cat>6||!name.length||name.length>96)return NO;
 int n=cat>4?cat-4:cat;S prefix=fmt(@"c%d_%s",n,cat>4?"babyear":"ear");
 if(![name hasPrefix:prefix]||name.length<=prefix.length)return NO;
 U i=prefix.length;while(i<name.length){ch c=[name characterAtIndex:i];if(c<'0'||c>'9')break;i++;}
 if(i==prefix.length)return NO;
 while(i<name.length){if([name characterAtIndex:i++]!='_'||i>=name.length)return NO;U start=i;
 while(i<name.length){ch c=[name characterAtIndex:i];if(!((c>='a'&&c<='z')||(c>='A'&&c<='Z')||(c>='0'&&c<='9')))break;i++;}
 if(i==start)return NO;}
 return YES;
}
static S earSpriteName(P sprite){
 if(!sprite||object_get_class(sprite)!=spriteClass||fault)return nil;
 S n=asText(invoke(sprite,"get_name",0,0));if(!fault&&[n hasSuffix:@"(Clone)"])return [n substringToIndex:n.length-7];return nil;
}
// 1.89 IL2CPP strips GetSprites/get_spriteCount. Derive candidates from the actual
// version-22 serialized resources.assets (length-prefixed aligned UTF-8 strings).
// Every candidate is still looked up against its actual native SpriteAtlas.
@interface NSBundle(ZZEarBundle)
@property(readonly) S bundlePath;
@end
@interface NSData(ZZEarMap)
+(instancetype)dataWithContentsOfFile:(S)path options:(U)options error:(P)error;
@end
static U earBE(const unsigned char *b){U v=0;for(int j=0;j<8;j++)v=(v<<8)|b[j];return v;}
static NSArray *earScanNames(int cat){
 static NSMutableArray *lists[6];static BOOL done;
 if(!done){done=YES;for(int j=0;j<6;j++)lists[j]=[NSMutableArray new];
 @try{
 S path=fmt(@"%@/Data/resources.assets",NSBundle.mainBundle.bundlePath);
 NSData *data=[NSData dataWithContentsOfFile:path options:8 error:0]; // NSDataReadingMappedAlways
 const unsigned char *raw=data.bytes;U n=data.length;
 if(raw&&n>=48&&n<=268435456UL&&raw[8]==0&&raw[9]==0&&raw[10]==0&&raw[11]==22&&raw[16]==0&&earBE(raw+24)==n){
 U begin=earBE(raw+32);if(begin>=48&&begin<n&&!(begin&3)){
 for(U i=begin+4;i+9<=n;i+=4){
 if(raw[i]!='c'||raw[i+1]<'1'||raw[i+1]>'4'||raw[i+2]!='_'||(raw[i+3]!='e'&&raw[i+3]!='b'))continue;
 unsigned len=(unsigned)raw[i-4]|((unsigned)raw[i-3]<<8)|((unsigned)raw[i-2]<<16)|((unsigned)raw[i-1]<<24);
 if(len<7||len>96||len+((4-len%4)%4)>n-i)continue;
 unsigned char pad=0;for(unsigned k=len;k<len+((4-len%4)%4);k++)pad|=raw[i+k];if(pad)continue;
 int group=raw[i+1]-'0';BOOL infant=raw[i+3]=='b';int c0=infant?(group<=2?group+4:0):group;if(!c0||lists[c0-1].count>=512)continue;
 ch name0[96];BOOL ascii=YES;for(unsigned k=0;k<len;k++){unsigned char ch0=raw[i+k];if(!((ch0>='a'&&ch0<='z')||(ch0>='A'&&ch0<='Z')||(ch0>='0'&&ch0<='9')||ch0=='_')){ascii=NO;break;}name0[k]=ch0;}
 if(!ascii)continue;S name=[NSString stringWithCharacters:name0 length:len];
 if(earNameValid(c0,name)&&![lists[c0-1]containsObject:name])[lists[c0-1]addObject:name];
 }
 }}
 }@catch(id ex){/* Unsupported or unmappable package: known base names only. */}
 }
 return cat>=1&&cat<=6?lists[cat-1]:@[];
}
static NSArray *earCatalog(int cat){
 static NSArray *cache[6];if(cat<1||cat>6)return @[];if(cache[cat-1])return cache[cat-1];
 int before=fault;fault=0;NSMutableArray *out=[NSMutableArray new];BOOL ready0=NO;
 @try{
 int family=cat>4?cat-4:cat;P atlas=wearAtlas(family);if(!atlas||!spriteClass||fault)return @[];
 NSMutableArray *candidates=[NSMutableArray arrayWithArray:earScanNames(cat)];
 for(int j=0;j<2;j++){S name=fmt(@"c%d_%s%d",family,cat>4?"babyear":"ear",j);if(![candidates containsObject:name])[candidates addObject:name];}
 for(U j=0;j<candidates.count;j++){fault=0;S name=candidates[j];if(!earNameValid(cat,name))continue;
 P sprite=invoke(atlas,"GetSprite",1,(P[]){string_new(name.UTF8String)});S actual=earSpriteName(sprite);
 if(!fault&&[actual isEqual:name])[out addObject:name];
 if(actual){fault=0;call(unityObj,0,"Destroy",1,(P[]){sprite});}
 }
 ready0=YES;
 }@finally{fault=before;}
 if(!ready0||!out.count)return @[];
 cache[cat-1]=[out sortedArrayUsingSelector:@selector(compare:)];return cache[cat-1];
}
static P earNewSprite(int cat,S name){
 if(!earNameValid(cat,name)||![earCatalog(cat)containsObject:name]||fault)return 0;
 P atlas=wearAtlas(cat>4?cat-4:cat);P sprite=atlas?invoke(atlas,"GetSprite",1,(P[]){string_new(name.UTF8String)}):0;
 if(!sprite||fault||![earSpriteName(sprite)isEqual:name])return 0;
 return sprite;
}
static BOOL earPrepare(WearTxn *tx,P *renderers,int cat,S name){
 P body=renderers[0]?invoke(renderers[0],"get_sprite",0,0):0;S bodyName=body?asText(invoke(body,"get_name",0,0)):nil;
 if(fault||![bodyName hasPrefix:fmt(@"c%d_",cat>4?cat-4:cat)]||!renderers[9])return NO;
 WearLayer *l=&tx->layer[0];l->renderer=renderers[9];l->go=invoke(l->renderer,"get_gameObject",0,0);
 if(!l->go||fault)return NO;l->active=boolean(invoke(l->go,"get_activeSelf",0,0));l->enabled=boolean(invoke(l->renderer,"get_enabled",0,0));
 P old=invoke(l->renderer,"get_sprite",0,0);if(old)l->oldSprite=gchandle_new(old,0);if(fault||(old&&!l->oldSprite))return NO;
 P fresh=earNewSprite(cat,name);if(!fresh||fault)return NO;l->newSprite=gchandle_new(fresh,0);
 if(!l->newSprite){call(unityObj,0,"Destroy",1,(P[]){fresh});return NO;}l->visible=YES;return YES;
}
static BOOL wearOwnership(P work,P fc,P p,P img,P dict,P before,int pid){
 if(fault||!work||!fc||!p||!img||!dict||!before||strcmp(class_get_name(object_get_class(work)),"<creatface>d__59"))return NO;
 int state=-99,id0=-1,job=-1;P owner=0,target=0,person0=0,afterSprite=0;unsigned char deferred=1,onshow=1;
 BOOL fields=wearTraceField(work,"<>1__state",&state)&&wearTraceField(work,"id",&id0)&&wearTraceField(work,"<>4__this",&owner)&&wearTraceField(work,"img",&target)&&wearTraceField(work,"<p0>5__2",&person0)&&wearTraceField(work,"<deferredUiAssignment>5__7",&deferred)&&wearTraceField(fc,"onshow",&onshow);
 if(!fields||state!=-1||id0!=pid||owner!=fc||target!=img||person0!=p||deferred||onshow||!boolean(invoke(fc,"IsLatestFaceRequest",2,(P[]){&pid,img}))||fault)return NO;
 P after=boolean(invoke(dict,"ContainsKey",1,(P[]){&pid}))?invoke(dict,"get_Item",1,(P[]){&pid}):0;
 if(!after||strcmp(class_get_name(object_get_class(after)),"FaceCacheEntry")||!wearTraceField(after,"Job",&job)||!wearTraceField(after,"Sprite",&afterSprite)||!afterSprite||afterSprite==before||fault)return NO;
 return job==val(p,"get_job")&&afterSprite==invoke(img,"get_sprite",0,0)&&!fault;
}
static BOOL wearPrepare(WearTxn *tx,P fc,P *renderers,NSArray *a){
 int cat=[a[0]intValue],n=cat>4?cat-4:cat;P body=invoke(renderers[0],"get_sprite",0,0);
 S bodyName=body?asText(invoke(body,"get_name",0,0)):nil;
 // Check actual sprite atlas family independently of age/sex before replacing a layer.
 if(fault||![bodyName hasPrefix:fmt(@"c%d_",n)])return NO;
 P atlas=wearAtlas(n);if(!atlas||fault)return NO;
 int clothes=[a[1]intValue],head=[a[5]intValue];unsigned cm=wearMask(cat,0,clothes),hm=wearMask(cat,1,head);
 const char *suffix[]={"","_c","","_b","_u","_c","_b_c","_u_c"};
 for(int j=0;j<8;j++){
 if((j<2?clothes:head)<0)continue;
 WearLayer *l=&tx->layer[j];l->renderer=renderers[wearRenderIndex[j]];l->go=invoke(l->renderer,"get_gameObject",0,0);
 if(!l->renderer||!l->go||fault)return NO;
 l->active=boolean(invoke(l->go,"get_activeSelf",0,0));l->enabled=boolean(invoke(l->renderer,"get_enabled",0,0));
 P old=invoke(l->renderer,"get_sprite",0,0);if(old)l->oldSprite=gchandle_new(old,0);
 l->dye=dyeLayer(j,cm,hm,[a[2]intValue]!=0||[a[3]intValue]!=100||[a[4]intValue]!=100,[a[6]intValue]!=0||[a[7]intValue]!=100||[a[8]intValue]!=100);l->visible=j<2?(cm&(1u<<j))!=0:(hm&(1u<<(j-2)))!=0;
 if(fault||(old&&!l->oldSprite))return NO;
 if(!l->visible)continue;
 S name=cat>4?(j==0?fmt(@"c%d_babycloth",n):fmt(@"c%d_babyacch_b",n)):fmt(@"c%d_%s%d%s",n,j<2?"cloth":"acch",j<2?clothes:head,suffix[j]);
 P sprite=invoke(atlas,"GetSprite",1,(P[]){string_new(name.UTF8String)});if(!sprite||fault)return NO;
 l->newSprite=gchandle_new(sprite,0);if(!l->newSprite){wearDisabled=YES;styleDirty=YES;return NO;}
 S actual=asText(invoke(sprite,"get_name",0,0));if(fault||![actual isEqual:[name stringByAppendingString:@"(Clone)"]]){gchandle_free(l->newSprite);l->newSprite=0;wearDisabled=YES;styleDirty=YES;return NO;}
 if(l->dye){
 P oldMat=invoke(l->renderer,"get_sharedMaterial",0,0),template=dataOf(fc,j<2?"clothm":"acchm");
 if(oldMat)l->oldMaterial=gchandle_new(oldMat,0);
 if(!template||fault||(oldMat&&!l->oldMaterial))return NO;
 P clone=call(unityObj,0,"Internal_CloneSingle",1,(P[]){template});if(!clone||clone==template||object_get_class(clone)!=object_get_class(template)||fault)return NO;
 l->newMaterial=gchandle_new(clone,0);if(!l->newMaterial){call(unityObj,0,"Destroy",1,(P[]){clone});return NO;}
 if(!wearMaterialColor(clone,[a[j<2?2:6]intValue],[a[j<2?3:7]intValue],[a[j<2?4:8]intValue]))return NO;
 }
 }
 return !fault;
}
static BOOL wearApply(WearTxn *tx){
 for(int j=0;j<8;j++){
 WearLayer *l=&tx->layer[j];if(!l->renderer)continue;l->touched=YES;unsigned char flag=l->visible;
 if(l->visible){invoke(l->renderer,"set_sprite",1,(P[]){managed(l->newSprite)});if(l->newMaterial)invoke(l->renderer,"set_sharedMaterial",1,(P[]){managed(l->newMaterial)});}
 invoke(l->go,"SetActive",1,(P[]){&flag});invoke(l->renderer,"set_enabled",1,(P[]){&flag});if(fault)return NO;
 }
 tx->used=YES;return YES;
}
static BOOL wearRestore(WearTxn *tx){
 BOOL ok=YES;
 for(int j=7;j>=0;j--){WearLayer *l=&tx->layer[j];BOOL layerOK=YES;
 if(l->touched){fault=0;invoke(l->renderer,"set_sprite",1,(P[]){managed(l->oldSprite)});layerOK&=!fault;fault=0;
 if(l->newMaterial)invoke(l->renderer,"set_sharedMaterial",1,(P[]){managed(l->oldMaterial)});layerOK&=!fault;fault=0;
 invoke(l->renderer,"set_enabled",1,(P[]){&l->enabled});layerOK&=!fault;fault=0;
 invoke(l->go,"SetActive",1,(P[]){&l->active});layerOK&=!fault;fault=0;
 // Validate exact original values before freeing temporary objects. No forced repair on an unknown state.
 P spr=invoke(l->renderer,"get_sprite",0,0);layerOK&=!fault&&spr==managed(l->oldSprite);fault=0;
 if(l->newMaterial){P mat0=invoke(l->renderer,"get_sharedMaterial",0,0);layerOK&=!fault&&mat0==managed(l->oldMaterial);fault=0;}
 layerOK&=(boolean(invoke(l->renderer,"get_enabled",0,0))==l->enabled)&&!fault;fault=0;
 layerOK&=(boolean(invoke(l->go,"get_activeSelf",0,0))==l->active)&&!fault;fault=0;
 }
 if(l->oldSprite)gchandle_free(l->oldSprite);if(l->oldMaterial)gchandle_free(l->oldMaterial);
 // If a restoration failed, never destroy an object potentially still assigned to a native renderer.
 if(layerOK){disposeArt(l->newSprite);disposeArt(l->newMaterial);}else{if(l->newSprite)gchandle_free(l->newSprite);if(l->newMaterial)gchandle_free(l->newMaterial);}
 ok&=layerOK;fault=0;
 }
 if(!ok){wearDisabled=YES;styleDirty=YES;wearStatus=@"ZZ-WEAR-RESTORE 原生层恢复回读失败，本次运行关闭衣饰";}return ok;
}

#include "mini_sync.h"
static P *miniSyncSlot(void){
 LibraryInfo d={0};P symbol=dlsym(handle,"il2cpp_domain_get");
 if(!symbol||!dladdr(symbol,&d)||!d.base||(U)symbol-(U)d.base!=0xc7e4b4)return 0;
 unsigned char *base=d.base;if(!miniSyncVerified(base))return 0;
 return (P*)(base+0x38f7880);
}
// Both native cameras independently track Image -> person requests.
// root.showpeopleface uses facecamera2 (+0x50); root.showinfo uses facecamera0 (+0x48).
static P rootedFaceCamera(P root,const char *fieldName){
 if(!root||!faceClass)return 0;P f=class_get_field_from_name(object_get_class(root),fieldName),obj=0;
 if(!f){fault=1;return 0;}field_get_value(root,f,&obj);
 if(!obj)return 0;P fc=object_get_class(obj)==faceClass?obj:typed(obj,faceClass);
 if(!fc||fault||!existsUnity(fc)){fault=1;return 0;}return fc;
}
static P nativeRequestCamera(P root,int pid,P img){
 if(!root||pid<=0||!img||fault)return 0;P a=rootedFaceCamera(root,"facecamera0"),b=rootedFaceCamera(root,"facecamera2");
 if(fault)return 0;P found=0;P cameras[]={a,b};
 for(int i=0;i<2;i++){P fc=cameras[i];if(!fc||(i&&fc==a))continue;
  P f=class_get_field_from_name(object_get_class(fc),"latestFaceRequest"),requests=0;
  if(!f){fault=1;return 0;}field_get_value(fc,f,&requests);if(!requests)continue;
  BOOL known=boolean(invoke(requests,"ContainsKey",1,(P[]){img}));if(fault)return 0;
  if(!known)continue;
  if(found||!boolean(invoke(fc,"IsLatestFaceRequest",2,(P[]){&pid,img}))||fault)return 0;
  found=fc;
 }return found;
}
// root.showmoveto @10126dc: facecamera0 and current encounter Image, not the list/detail/crown cameras.
static P movementCamera(P root,int pid,P img){
 if(!root||root!=field("root0")||pid<=0||!img||rootInt(root,"tofaceid")!=pid||fault)return 0;
 if(component(find("Canvas/infotoface/face/Image"),"Image")!=img||fault)return 0;
 P expected=rootedFaceCamera(root,"facecamera0");if(!expected||fault)return 0;
 return nativeRequestCamera(root,pid,img)==expected&&!fault?expected:0;
}
static P movementBase(P root,int pid,P img,P fc,BOOL idle){
 if(!fc||movementCamera(root,pid,img)!=fc||fault)return 0;
 if(idle){unsigned char running=1;if(!wearTraceField(fc,"onshow",&running)||running||fault)return 0;}
 P dict=field("faceCache");
 if(!dict||!boolean(invoke(dict,"ContainsKey",1,(P[]){&pid}))||fault)return 0;
 P e=invoke(dict,"get_Item",1,(P[]){&pid});
 if(!e||strcmp(class_get_name(object_get_class(e)),"FaceCacheEntry")||fault)return 0;
 P src=dataOf(e,"Sprite");
 return src&&existsUnity(src)&&!fault&&invoke(img,"get_sprite",0,0)==src&&!fault?src:0;
}
static P nativeCutEx(Portrait *v,P img,int pid,int mask,BOOL movement){
 S key=speechKey(pid);NSArray *wear=wearFor(pid,key);BOOL wantWear=wear.count!=0;S ear=earFor(pid,key);BOOL wantEar=ear.length!=0;
 if(fault||!unitySpriteRenderer||!rtClass||!camera||!spriteClass||!img||(!wantWear&&!wantEar&&!mask&&!v->count&&v!=&preview&&v!=&mini))return 0;
 P root=field("root0"),p=person(pid);if(!root||!p||busy(root)||fault)return 0;
 P fc=v==&mini?nativeRequestCamera(root,pid,img):rootedFaceCamera(root,"facecamera0");
 if(!fc||fault)return 0;
 if(movement&&(v==&mini||v==&preview||!movementBase(root,pid,img,fc,YES)||fault))return 0;
 if(v==&mini){unsigned char running=1;if(!wearTraceField(fc,"onshow",&running)||running||fault)return 0;}
 P cam=typed(invoke(fc,"get_gameObject",0,0),camera);
 P tr=invoke(fc,"get_transform",0,0);
 if(!cam||!tr||fault)return 0;
 const char *names[]={"body","brow","eye","eyeb","mou","fhair","bhair","cloth","cloth_c","ear","acch","acch_b","acch_u","acch_c","acch_b_c","acch_u_c","acce","accf"};
 const char *extra[]={"oe","om","ico"};
 P renderers[21]={0};
 for(int i=0;i<21;i++){
 P node=invoke(tr,"Find",1,(P[]){string_new(i<18?names[i]:extra[i-18])});
 if(node)renderers[i]=typed(invoke(node,"get_gameObject",0,0),unitySpriteRenderer);
 if(!renderers[i]||fault)return 0;
 }
 P dictionary=field("faceCache");
 if(!dictionary||!boolean(invoke(dictionary,"ContainsKey",1,(P[]){&pid})))return 0;
 P entry=invoke(dictionary,"get_Item",1,(P[]){&pid});
 if(!entry||strcmp(class_get_name(object_get_class(entry)),"FaceCacheEntry")||fault)return 0;
 if(studio&&pid==studio)img=component(find("Canvas1/info/bg/content/face"),"Image");
 P original=dataOf(entry,"Sprite");
 if(!original||original!=invoke(img,"get_sprite",0,0)||fault)return 0;
 P source=invoke(original,"get_texture",0,0);
 int width=val(source,"get_width"),height=val(source,"get_height");
 if(width<2||height<2||width>4096||height>4096||fault)return 0;
 P jobField=class_get_field_from_name(object_get_class(entry),"Job");
 if(!jobField)return 0;
 P work=invoke(fc,"creatface",2,(P[]){&pid,img});
 if(!work||fault)return 0;
 invoke(fc,"addface",2,(P[]){&pid,img});
 if(!boolean(invoke(fc,"IsLatestFaceRequest",2,(P[]){&pid,img}))||fault)return 0;
 invoke(fc,"RemovePendingRequestsForImage",1,(P[]){img});
 if(fault)return 0;
 int stale=-2147483647,jobID=0;field_get_value(entry,jobField,&jobID);
 int *model=v==&preview?ints(faceOf(pid),studioFaceLength()):0;
 if(v==&preview&&(!model||fault))return 0;
 if(model)for(int i=0;i<studioSlotCount;i++)if(model[slots[i]]!=baseFace[slots[i]])return 0;
 // Our own mini wear/ear composition requires the original renderer to finish this exact
 // work object synchronously. Never change the original adaptive readback setting or accept deferred ownership.
 P *syncSlot=0;BOOL syncOwned=NO;
 if((v==&mini&&(wantWear||wantEar))||movement){
  syncSlot=miniSyncSlot();P empty=0;
  if(!syncSlot||!__atomic_compare_exchange_n(syncSlot,&empty,work,NO,__ATOMIC_ACQ_REL,__ATOMIC_ACQUIRE)){
   wearStatus=@"ZZ-WEAR-MINI-SCOPE 原生同步入口未核实或已被占用";return 0;}
  syncOwned=YES;
  if(__atomic_load_n(syncSlot,__ATOMIC_ACQUIRE)!=work){P expected=work;__atomic_compare_exchange_n(syncSlot,&expected,0,NO,__ATOMIC_ACQ_REL,__ATOMIC_ACQUIRE);wearStatus=@"ZZ-WEAR-MINI-SCOPE 原生同步归属未核实";return 0;}
 }
 @try{
 field_set_value(entry,jobField,&stale);
 if(model)for(int i=0;i<studioSlotCount;i++)model[slots[i]]=draftFace[slots[i]];
 invoke(fc,"StartCoroutine_Auto",1,(P[]){work});
 }@finally{
 if(syncOwned){P expected=work;if(!__atomic_compare_exchange_n(syncSlot,&expected,0,NO,__ATOMIC_ACQ_REL,__ATOMIC_ACQUIRE)||__atomic_load_n(syncSlot,__ATOMIC_ACQUIRE)!=0)fault=6;}
 if(model)for(int i=0;i<studioSlotCount;i++)model[slots[i]]=baseFace[slots[i]];
 }
 if(v==&preview&&wearTraceArmed)wearTraceCapture(work,fc,p,img,dictionary,original,jobID,renderers,pid);
 if(fault||dataOf(work,"<p0>5__2")!=p||fault){
 fault=0;field_set_value(entry,jobField,&jobID);
 invoke(fc,"addface",2,(P[]){&pid,img});return 0;
 }
 if(v==&preview&&studio==pid&&!fault){readOutfit(renderers);fault=0;}
 WearTxn tx={0},etx={0};BOOL prepared=NO,earPrepared=NO;
 BOOL ownership=(wantWear||wantEar||movement)&&wearOwnership(work,fc,p,img,dictionary,original,pid);
 // Encounter PNG-only cuts also require completed native ownership; never draw partial layers from a yielded coroutine.
 if(movement&&(!ownership||movementCamera(root,pid,img)!=fc||fault))return 0;
 if(wantWear){
 if(ownership)prepared=wearPrepare(&tx,fc,renderers,wear);
 if(!prepared){wearStatus=ownership?@"ZZ-WEAR-PREPARE 图集、层或材质验证失败":@"ZZ-WEAR-OWNER 原版渲染归属未满足";wearRestore(&tx);fault=0;if(v==&preview||!layersOf(speechKey(pid)).count)return 0;}
 }
 if(wantEar){
 int cat=wearCat(pid);earPrepared=ownership&&earPrepare(&etx,renderers,cat,ear);
 if(!earPrepared){wearRestore(&etx);fault=0;if(v==&preview){if(prepared)wearRestore(&tx);return 0;}}
 }
 P previous=invoke(cam,"get_targetTexture",0,0);int depth=24,format=0;
 P rt=call(rtClass,0,"GetTemporary",4,(P[]){&width,&height,&depth,&format});
 if(!rt||fault){if(earPrepared)wearRestore(&etx);if(prepared)wearRestore(&tx);return 0;}
 BOOL enabled[21]={0};int failed=0;Stamp stamps[16]={0};
 NSArray *layers=layersOf(speechKey(pid));
 @try{
 if(prepared&&!wearApply(&tx)){wearStatus=@"ZZ-WEAR-APPLY 原生层应用失败";failed=1;}
 if(!failed&&earPrepared&&!wearApply(&etx))failed=1;
 for(int i=0;i<21&&!fault&&!failed;i++)enabled[i]=boolean(invoke(renderers[i],"get_enabled",0,0));
 invoke(cam,"set_targetTexture",1,(P[]){rt});
 if(v==&mini){
 int seen=0;
 for(int j=(int)layers.count-1;j>=0&&!fault;j--){
 NSArray *row=layers[j];int kind=nativePart(row[0]);
 if(!visibleLayer(row)||(kind&seen))continue;seen|=kind;
 if(!stampArt(&stamps[j],tr,row,j,kind,(float)width/height)){failed=1;break;}
 }
 }
 int upper=103;
 for(int k=0;k<=v->count&&!fault&&!failed;k++){
 int lower=0;
 if(k<v->count){NSArray *row=layers[v->order[k]];lower=artZ(row);}
 BOOL any=NO;
 for(int i=0;i<21&&!fault;i++)if(enabled[i]){
 unsigned char visible=!(i<18?maskSlot(mask,i):(slotPart(i)&mask))&&z10[i]<upper&&z10[i]>lower;
 invoke(renderers[i],"set_enabled",1,(P[]){&visible});any|=visible;
 }
 upper=lower;
 if(k&&!any)continue;
 invoke(cam,"Render",0,0);
 P t=invoke(fc,"getTexture2d",2,(P[]){rt,string_new("ZouzhePortrait")});
 if(!t||fault){failed=1;break;}
 if(!k)v->cutTex=gchandle_new(t,0);else v->bands[v->order[k-1]]=gchandle_new(t,0);
 }
 }@finally{
 failed|=fault;if(v==&mini)removeStamps(stamps);fault=0;invoke(cam,"set_targetTexture",1,(P[]){previous});failed|=fault;
 for(int i=0;i<21;i++)if(enabled[i]){fault=0;unsigned char yes=1;invoke(renderers[i],"set_enabled",1,(P[]){&yes});failed|=fault;}
 fault=0;call(rtClass,0,"ReleaseTemporary",1,(P[]){rt});failed|=fault;
 if(earPrepared&&!wearRestore(&etx))failed=1;
 if(prepared&&!wearRestore(&tx))failed=1;
 }
 if((prepared||earPrepared)&&!failed&&!fault){P base=invoke(img,"get_sprite",0,0);if(base)v->wearSrc=gchandle_new(base,0);if(!v->wearSrc)failed=1;}
 P texture=managed(v->cutTex);
 if(!texture||failed||fault)return 0;
 Frame4 rect={0,0,width,height-1};XY mid={.5f,.5f};float ppu=100;
 P sprite=call(spriteClass,0,"Create",4,(P[]){texture,&rect,&mid,&ppu});
 if(!sprite||fault)return 0;
 v->cutSprite=gchandle_new(sprite,0);v->earApplied=earPrepared&&v->cutSprite!=0;v->wearApplied=prepared&&v->cutSprite!=0;if(prepared&&v->cutSprite)wearStatus=@"ZZ-WEAR-OK 衣饰原生层合成且恢复通过";return sprite;
}

static P nativeCut(Portrait *v,P img,int pid,int mask){return nativeCutEx(v,img,pid,mask,NO);}
static U lookStamp(int pid){
 P p=person(pid);if(!p||fault)return 0;
 U h=1+(unsigned)val(p,"get_job");h=h*16777619u+(unsigned)val(p,"get_pjob");h=h*16777619u+wearCat(pid);h=h*16777619u+(unsigned)val(p,"get_age");
 if(rejuvenationOwner(pid,p))h=h*16777619u+18u;
 P a=faceOf(pid);int *f=ints(a,19);
 if(!f||fault)return 0;
 for(U i=0;i<array_length(a)&&i<46;i++)h=(h^(unsigned)f[i])*1099511628211UL;
 return h?:1;
}

static BOOL syncSurface(Portrait *v,P img,int pid,BOOL dirty){
 if(v->pid==pid&&managed(v->img)==img&&!dirty&&(!pid||v->stamp==lookStamp(pid))){
 if(v->cutSprite&&existsUnity(managed(v->cutSprite))&&invoke(img,"get_overrideSprite",0,0)!=managed(v->cutSprite))invoke(img,"set_overrideSprite",1,(P[]){managed(v->cutSprite)});
 return !fault;}
 clearSurface(v);if(!img||pid<=0)return YES;
 S key=speechKey(pid);if(!key||fault)return NO;
 v->stamp=lookStamp(pid);fault=0;v->pid=pid;v->img=gchandle_new(img,0);
 NSArray *a=stills[key],*layers=layersOf(key);BOOL wantWear=hasNativeLook(pid,key);
 int mask=partsFor(layers);
 if(layers.count&&!makeClip(v,img))return NO;
 int seen=0;
 for(int j=(int)layers.count-1;j>=0;j--){
 NSArray *row=layers[j];int kind=nativePart(row[0]);
 if(!visibleLayer(row)||(seen&kind))continue;
 seen|=kind;int k=v->count++;
 while(k){NSArray *prev=layers[v->order[k-1]];if(artZ(prev)>artZ(row))break;
 v->order[k]=v->order[k-1];k--;}
 v->order[k]=j;
 }
 if(v->count||v==&preview||wantWear){
 P cut=0;
 for(int j=0;j<3;j++){
 Portrait *other=&viewSlots[j];if(other==v||v==&preview||wantWear)break;
 if(other->pid==pid&&other->cutSprite&&existsUnity(managed(other->cutSprite))){
 P src=managed(other->cutTex),tex=call(unityObj,0,"Internal_CloneSingle",1,(P[]){src});
 if(tex&&!fault){
 v->cutTex=gchandle_new(tex,0);Frame4 box0={0,0,val(tex,"get_width"),val(tex,"get_height")-1};
 XY middle={.5f,.5f};float per=100;
 cut=call(spriteClass,0,"Create",4,(P[]){tex,&box0,&middle,&per});
 if(cut)v->cutSprite=gchandle_new(cut,0);
 for(int h=0;h<16;h++)if(other->bands[h]){
 P copy=call(unityObj,0,"Internal_CloneSingle",1,(P[]){managed(other->bands[h])});
 if(!copy||fault)return NO;v->bands[h]=gchandle_new(copy,0);
 }
 }break;}
 }
 if(!cut&&!fault)cut=nativeCut(v,img,pid,mask);
 if(!cut||fault)return NO;
 invoke(img,"set_overrideSprite",1,(P[]){cut});v->override=YES;
 }else if(a){P sprite=managed((unsigned)[a[0]intValue]);if(existsUnity(sprite)){invoke(img,"set_overrideSprite",1,(P[]){sprite});v->override=YES;}}
 for(int k=0;k<v->count;k++){
 int j=v->order[k];
 if(!buildArt(v,j,layers[j])||(v->bands[j]&&!showBand(v,j)))return NO;
 }
 return !fault;
}
@interface NSFileManager:NSObject
+(instancetype)defaultManager;
-(NSArray*)contentsOfDirectoryAtPath:(S)path error:(P)error;
@end
@interface NSString(IndexM)
-(NSArray*)componentsSeparatedByString:(S)pattern;
-(BOOL)hasSuffix:(S)tail;
@end
typedef struct {int pid;unsigned src,tex,sprite;BOOL seen,wear;U stamp;} FaceThumb;
static FaceThumb thumbs[48];static S thumbKeys[48],thumbEars[48];static NSArray *thumbLayers[48],*thumbWears[48];
static unsigned users[160],bound[160];
static NSArray *styledIDs;
static P looksRoot;static U looksRun;static int looksKing;static S looksKey;
#include "thumb_guard.inc"
static void releaseUser(int j){
 fault=0;P img=managed(users[j]);P old=managed(bound[j]),uncertain=quarantineSprite(bound[j]);
 if(existsUnity(img)&&!fault){P active=invoke(img,"get_overrideSprite",0,0);if(fault)return;
 if(active&&(active==old||active==uncertain)){invoke(img,"set_overrideSprite",1,(P[]){0});if(fault)return;active=invoke(img,"get_overrideSprite",0,0);if(fault||(active&&(active==old||active==uncertain)))return;}}
 else if(fault)return;
 if(users[j])gchandle_free(users[j]);users[j]=bound[j]=0;fault=0;
}
static void dropThumb(int j){
 FaceThumb *t=thumbs+j;if(!t->pid)return;
 for(int i=0;i<160;i++)if(bound[i]==t->sprite)releaseUser(i);
 for(int i=0;i<160;i++)if(users[i]&&bound[i]==t->sprite)return;
 if(t->src)gchandle_free(t->src);
 disposeArt(t->sprite);disposeArt(t->tex);*t=(FaceThumb){0};thumbKeys[j]=thumbEars[j]=nil;thumbLayers[j]=thumbWears[j]=nil;fault=0;
}
// The native Image.set_sprite writes m_Sprite, not m_OverrideSprite. Keep this
// separately owned, complete composite active while the native face is refreshed.
static U crownStamp,crownRun;
static int crownPID;
static unsigned crownImage,crownTex,crownSprite,crownWearSrc;
static P crownRoot,crownActor;
static S crownKey,crownEar;
static NSArray *crownLayers,*crownWear;
static double crownNext;
static int crownTries;
static BOOL crownBlocked,crownBorrowed;
// Presentation lifetime is independent of the native ongame interaction flag.
static void clearLooksOwner(void){looksRoot=0;looksRun=0;looksKing=0;looksKey=nil;}
static Portrait crownPending;
#include "crown_trace.inc"
static void clearCrown(void){
 crownTraceEvent("CLEAR.enter",0,0,crownPID);fault=0;P img=managed(crownImage),old=managed(crownSprite),pending=managed(crownPending.cutSprite);
 BOOL canFree=YES,alive=existsUnity(img);
 if(fault)canFree=NO;else if(alive){
 P active=invoke(img,"get_overrideSprite",0,0);
 if(fault)canFree=NO;
 else if((old&&active==old)||(pending&&active==pending)){
 invoke(img,"set_overrideSprite",1,(P[]){0});fault=0;
 P got=invoke(img,"get_overrideSprite",0,0);
 canFree=!fault&&(!old||got!=old)&&(!pending||got!=pending);
 }}
 if(!canFree){crownTraceEvent("CLEAR.blocked",img,old,crownPID);crownBlocked=YES;fault=0;return;}
 if(crownImage)gchandle_free(crownImage);if(crownWearSrc)gchandle_free(crownWearSrc);
 if(crownBorrowed&&crownSprite)gchandle_free(crownSprite);else disposeArt(crownSprite);disposeArt(crownTex);clearSurface(&crownPending);
 crownImage=crownTex=crownSprite=crownWearSrc=0;crownKey=crownEar=nil;crownLayers=crownWear=nil;
 crownTraceEvent("CLEAR.done",img,old,crownPID);crownNext=0;crownTries=0;crownPID=0;crownRoot=crownActor=0;crownRun=0;crownStamp=0;crownBlocked=crownBorrowed=NO;fault=0;
}
static BOOL crownOwn(P root,int k,P img,S key){
 return crownRoot==root&&crownRun==campaign&&crownPID==k&&managed(crownImage)==img&&key&&[key isEqual:crownKey];
}
// The existing native cache callback can synchronously recover a known owner.
// Do not bind a new image or manufacture a composite inside a game callback.
static void crownOnFace(P img,P src){
 if(crownBlocked||!crownSprite||img!=managed(crownImage)||!src||studio){crownTraceCallback("CROWN.callback_skip",img,src,0);return;}
 crownTraceCallback("CROWN.callback",img,src,0);
 int saved=fault;fault=0;
 @try{
 P root=field("root0");int k=king();S key=speechKey(k);
 if(!root||k<=0||!crownOwn(root,k,img,key)||fault||person(k)!=crownActor||fault){crownTraceCallback("CROWN.owner_reject",img,src,k);return;}
 U freshStamp=lookStamp(k);if(fault){fault=0;crownTraceCallback("CROWN.stamp_unready_hold",img,src,k);}else if(crownStamp!=freshStamp)crownTraceCallback("CROWN.stamp_changed_hold",img,src,k);
 P old=managed(crownSprite);if(!existsUnity(old)||invoke(img,"get_sprite",0,0)!=src||fault){crownTraceCallback("CROWN.base_reject",img,src,k);return;}
 P active=invoke(img,"get_overrideSprite",0,0);
 if(!fault&&active!=old&&(!active||active==src)){crownTraceEvent("CROWN.reapply",img,src,k);invoke(img,"set_overrideSprite",1,(P[]){old});}
 }@finally{fault=saved;}
}
static void followCrown(P root,int k,BOOL dirty){
 (void)dirty;double now=[NSDate.date timeIntervalSinceReferenceDate];
 if(k<=0){clearCrown();crownTraceEvent("FOLLOW.3",0,0,k);return;}
 P img=component(find("Canvas/top/face/Image"),"Image");
 if(!img||fault){crownTraceEvent("FOLLOW.5",0,0,k);return;}
 S key=speechKey(k);P actor=person(k);if(!key||!actor||fault){crownTraceEvent("FOLLOW.6",0,0,k);return;}
 if(!crownOwn(root,k,img,key)||crownActor!=actor){
 clearCrown();if(crownBlocked){crownTraceEvent("FOLLOW.8",0,0,k);return;}
 crownKey=key;crownImage=gchandle_new(img,0);if(!crownImage){crownKey=nil;crownTraceEvent("FOLLOW.9",0,0,k);return;}
 crownRoot=root;crownActor=actor;crownRun=campaign;crownPID=k;
 }
 if(crownBlocked||now<crownNext){crownTraceEvent("FOLLOW.12",0,0,k);return;}crownNext=now+.5;
 NSArray *layers=layersOf(key),*wear=wearFor(k,key);S ear=earFor(k,key);
 if(fault){crownTraceEvent("FOLLOW.14",0,0,k);return;}
 if(!layers.count&&!wear.count&&!ear.length){
 // Legacy stills are borrowed, never destroyed here; crown remains the only top Image owner.
 NSArray *still=stills[key];P portrait=still.count==2?managed((unsigned)[still[0]intValue]):0;
 if(!portrait||!existsUnity(portrait)||fault){if(crownSprite||crownPending.cutSprite)clearCrown();crownTraceEvent("FOLLOW.18",0,0,k);return;}
 P old=managed(crownSprite),base=invoke(img,"get_sprite",0,0),active=invoke(img,"get_overrideSprite",0,0);
 if(fault||(active&&active!=base&&active!=old)){crownTraceEvent("FOLLOW.20",0,0,k);return;}
 if(crownBorrowed&&old==portrait&&active==portrait){crownTraceEvent("FOLLOW.21",0,0,k);return;}
 unsigned borrowed=gchandle_new(portrait,0);if(!borrowed){crownTraceEvent("FOLLOW.22",0,0,k);return;}
 invoke(img,"set_overrideSprite",1,(P[]){portrait});fault=0;
 if(invoke(img,"get_overrideSprite",0,0)!=portrait||fault){gchandle_free(borrowed);crownTraceEvent("FOLLOW.24",0,0,k);return;}
 if(crownWearSrc)gchandle_free(crownWearSrc);crownWearSrc=0;
 if(crownBorrowed&&crownSprite)gchandle_free(crownSprite);else disposeArt(crownSprite);disposeArt(crownTex);crownTex=0;
 crownSprite=borrowed;crownBorrowed=YES;crownLayers=crownWear=nil;crownEar=nil;crownStamp=0;crownTraceEvent("FOLLOW.27",0,0,k);return;
 }
 U stamp=lookStamp(k);if(!stamp||fault){crownTraceEvent("FOLLOW.29",0,0,k);return;}
 P old=managed(crownSprite),base=invoke(img,"get_sprite",0,0),active=invoke(img,"get_overrideSprite",0,0);
 if(fault){crownTraceEvent("FOLLOW.31",0,0,k);return;}
 if(old&&existsUnity(old)&&!fault){
 if(active!=old){
 if(active&&active!=base){crownTraceEvent("FOLLOW.34",0,0,k);return;} // respect a separately owned native override
 invoke(img,"set_overrideSprite",1,(P[]){old});if(fault){crownTraceEvent("FOLLOW.35",0,0,k);return;}
 }
 if(crownStamp==stamp&&[layers isEqual:crownLayers]&&[wear isEqual:crownWear]&&((!ear&&!crownEar)||[ear isEqual:crownEar])){crownTraceEvent("FOLLOW.37",0,0,k);return;}
 }else if(active&&active!=base){crownTraceEvent("FOLLOW.38",0,0,k);return;}
 P dict=field("faceCache");if(!dict||fault){crownTraceEvent("FOLLOW.39",0,0,k);return;}
 P entry=boolean(invoke(dict,"ContainsKey",1,(P[]){&k}))?invoke(dict,"get_Item",1,(P[]){&k}):0;
 P src=entry?dataOf(entry,"Sprite"):0;
 // Wait for the base owner, never clear the current complete composite while waiting.
 if(!src||!existsUnity(src)||base!=src||fault){
 if(!fault&&crownTries<3){
 P obj=dataOf(root,"facecamera0");P fc=obj&&object_get_class(obj)==faceClass?obj:typed(obj,faceClass);
 if(fc&&!fault){invoke(fc,"addface",2,(P[]){&k,img});crownTries++;crownNext=now+1.5;}
 }
 crownTraceEvent("FOLLOW.48",0,0,k);return;
 }
 // Only the existing native rendering transaction may produce the replacement.
 P sprite=nativeCut(&mini,img,k,partsFor(layers));
 if(!sprite||fault||(wear.count&&!mini.wearApplied)||(ear.length&&!mini.earApplied)){
 fault=0;clearSurface(&mini);crownNext=now+3;crownTraceEvent("FOLLOW.53",0,0,k);return;}
 // Recheck the entire identity and effective rules after the native coroutine.
 if(!crownOwn(field("root0"),king(),img,speechKey(k))||fault||person(k)!=actor||crownActor!=actor||fault||lookStamp(k)!=stamp||fault||
 ![layers isEqual:layersOf(key)]||![wear isEqual:wearFor(k,key)]||fault||
 !((!ear&&!earFor(k,key))||[ear isEqual:earFor(k,key)])||fault){
 fault=0;clearSurface(&mini);crownNext=now+3;crownTraceEvent("FOLLOW.58",0,0,k);return;}
 base=invoke(img,"get_sprite",0,0);active=invoke(img,"get_overrideSprite",0,0);
 if(fault||(active&&active!=base&&active!=old)){fault=0;clearSurface(&mini);crownTraceEvent("FOLLOW.60",0,0,k);return;}
 // Set the complete new Sprite first. Release old assets only after readback verifies ownership.
 invoke(img,"set_overrideSprite",1,(P[]){sprite});fault=0;
 P got=invoke(img,"get_overrideSprite",0,0);
 if(fault||got!=sprite){
 fault=0;invoke(img,"set_overrideSprite",1,(P[]){old});fault=0;
 P recovered=invoke(img,"get_overrideSprite",0,0);
 if(!fault&&recovered!=sprite&&((old&&recovered==old)||(!old&&recovered==base))){clearSurface(&mini);}
 else {crownPending=mini;mini=(Portrait){0};crownBlocked=YES;} // retain anything possibly assigned
 fault=0;crownNext=now+3;crownTraceEvent("FOLLOW.69",0,0,k);return;
 }
 unsigned oldSprite=crownSprite,oldTex=crownTex,oldSrc=crownWearSrc;BOOL oldBorrowed=crownBorrowed;
 crownStamp=stamp;crownLayers=[layers copy];crownWear=[wear copy];crownEar=[ear copy];crownTries=0;
 crownTex=mini.cutTex;crownSprite=mini.cutSprite;crownWearSrc=mini.wearSrc;crownBorrowed=NO;mini=(Portrait){0};
 if(oldSrc)gchandle_free(oldSrc);if(oldBorrowed&&oldSprite)gchandle_free(oldSprite);else disposeArt(oldSprite);disposeArt(oldTex);fault=0;crownTraceEvent("FOLLOW.commit",img,sprite,k);
}

static BOOL originalNames;
static int aliasCount,aliasID[256];
static unsigned aliasRefs[256];
static P aliasRoot;
static P showAlias(P original,int pid){
 if(originalNames||!original)return original;
 for(int i=0;i<aliasCount;i++)if(aliasID[i]==pid){P text=managed(aliasRefs[i]);return text?text:original;}
 return original;
}
static void forgetAliases(void){
 int n=aliasCount;aliasCount=0;aliasRoot=0;
 for(int j=0;j<n;j++)gchandle_free(aliasRefs[j]);
}
static NSArray *aliasList(void){return privateArray(setting(@"ZZPersonNames"))?:@[];}
static void refreshAliases(P root){
 forgetAliases();NSArray *list=aliasList();
 for(U i=0;i<list.count&&aliasCount<256;i++){
 NSArray *row=list[i];int pid=[row[0]intValue];fault=0;
 if(![row[1]isEqual:speechKey(pid)]||fault)continue;
 S name=row[2];P value=string_new(name.UTF8String);if(!value)continue;
 unsigned h=gchandle_new(value,0);if(!h)continue;
 aliasID[aliasCount]=pid;aliasRefs[aliasCount++]=h;
 }
 fault=0;aliasRoot=root;
}
static void renameAliasKey(int id0,S old,S now){
 NSMutableArray *a=[NSMutableArray arrayWithArray:aliasList()];
 for(U i=0;i<a.count;i++){
 NSArray *row=a[i];if([row[0]intValue]!=id0||![row[1]isEqual:old])continue;
 [a removeObjectAtIndex:i];[a addObject:@[@(id0),now,row[2]]];
 privateSet(setting(@"ZZPersonNames"),a);break;
 }}

static S proposalNameAt(const char *key,int i);
static S rootName(int pid,S name){
 NSArray *a=privateArray(setting(@"ZZNameRoots"));
 for(U i=0;i<a.count;i++){NSArray *v=a[i];if(v.count==3&&[v[0]intValue]==pid&&[name isEqual:v[1]])return v[2];}
 return name;
}
static void nameSet(P p,int l,int f,unsigned char ls,unsigned char fs){
 invoke(p,"set_namel",1,(P[]){&l});invoke(p,"set_namef",1,(P[]){&f});
 invoke(p,"set_namels",1,(P[]){&ls});invoke(p,"set_namefs",1,(P[]){&fs});
}
static S rawName(int pid){
 BOOL prev=originalNames;originalNames=YES;S n=nil;@try{n=nameOf(pid);}@finally{originalNames=prev;}return n;
}
static void libraryPage(int pid,S key,int l,int start,S filter){
 P r=permit(),p=person(pid);if(!r||!p||![key isEqual:speechKey(pid)]||fault)return;
 int sex=val(p,"get_sex");if(sex!=3&&sex!=4)return;
 const char *field0=l<0?"namel":sex==3?"namef3":"namef4";
 P arr=field(field0);if(!arr||fault||strcmp(class_get_name(object_get_class(arr)),"String[]")||array_object_header_size()!=32){report(@"ZZ-NAME-04",@"原版字库未就绪");return;}
 S surname=l<0?@"":proposalNameAt("namel",l);
 Box b=box(l<0?@"字库 · 选姓":fmt(@"%@ · 选名",surname),@"按原版姓名编号保存。新生子代依原版规则继姓，名字仍由游戏生成。");
 item(b,l<0?@"返回人物":@"重新选姓",^{if(l<0)card(pid);else libraryPage(pid,key,-1,0,@"");});
 item(b,filter.length?fmt(@"筛选 · %@",filter):@"搜索字词或编号",^{ask(@"搜索字库",@"输入字词或编号，留空显示全部。",filter,NO,^(S q){libraryPage(pid,key,l,0,q);});});
 int found=0,n=number(filter,0,2147483647);
 for(int i=0;i<(int)array_length(arr);i++){
 S v=asText(((P*)((char*)arr+32))[i]);if(!v.length||[v containsString:@"/"]||(filter.length&&i!=n&&![v containsString:filter]))continue;
 if(found++<start)continue;if(found>start+12)break;
 item(b,fmt(@"%@%@ · #%d",surname,v,i),^{
 if(l<0){libraryPage(pid,key,i,0,@"");return;}
 S full=fmt(@"%@%@",surname,v);
 Box q=box(@"确认改名",fmt(@"%@ → %@\n写入原版姓与名，原版按姓判定的关系可能变化。保留既有亲属、历史文字和已出生子代。",identity(pid),full));
 item(q,@"取消",^{libraryPage(pid,key,l,start,filter);});
 item(q,@"确认使用",^{
 if(permit()!=r||person(pid)!=p||![key isEqual:speechKey(pid)]||val(p,"get_sex")!=sex||![surname isEqual:proposalNameAt("namel",l)]||![v isEqual:proposalNameAt(field0,i)]||fault){report(@"ZZ-NAME-01",@"当前人物或字库已变化");return;}
 int ol=val(p,"get_namel"),of=val(p,"get_namef");BOOL ls=boolean(invoke(p,"get_namels",0,0)),fs=boolean(invoke(p,"get_namefs",0,0));
 S old=rawName(pid),pref=setting(@"ZZNameRoots");NSArray *prev=privateArray(pref)?:@[],*aliases=aliasList();
 NSMutableArray *roots=[NSMutableArray new],*names=[NSMutableArray new];
 for(U j=0;j<prev.count;j++)if([prev[j][0]intValue]!=pid)[roots addObject:prev[j]];
 for(U j=0;j<aliases.count;j++)if([aliases[j][0]intValue]!=pid)[names addObject:aliases[j]];
 if(fault||!old.length)return;
 [roots addObject:@[@(pid),full,rootName(pid,old)]];
 nameSet(p,l,i,0,0);
 BOOL ok=!fault&&val(p,"get_namel")==l&&val(p,"get_namef")==i&&!boolean(invoke(p,"get_namels",0,0))&&!boolean(invoke(p,"get_namefs",0,0))&&[full isEqual:rawName(pid)]&&!fault;
 if(ok){privateSet(pref,roots);if(names.count!=aliases.count)privateSet(setting(@"ZZPersonNames"),names);
 ok=!fault&&[roots isEqual:privateArray(pref)]&&[names isEqual:aliasList()]&&[key isEqual:speechKey(pid)]&&!fault;}
 if(!ok){
 fault=0;nameSet(p,ol,of,ls,fs);privateSet(pref,prev);privateSet(setting(@"ZZPersonNames"),aliases);
 BOOL restored=[old isEqual:rawName(pid)]&&!fault;
 report(@"ZZ-NAME-03",restored?@"回读不符，已恢复原名":@"恢复未核实，请勿覆盖原档");return;}
 refreshAliases(r);if(find("Canvas1/info")&&infoID(r)==pid){int who=pid;invoke(r,"showinfo",1,(P[]){&who});}card(pid);
 });finish();
 });
 }
 if(!found)disabled(b,@"没有匹配项");
 if(start)item(b,@"上一页",^{libraryPage(pid,key,l,start-12,filter);});
 if(found>start+12)item(b,@"下一页",^{libraryPage(pid,key,l,start+12,filter);});
 finish();
}
static void renameCard(int pid){libraryPage(pid,speechKey(pid),-1,0,@"");}
static int fastFaceBusy;
static double lastSwap;
#include "portrait_callbacks.inc"
#include "portrait_async.h"
static BOOL bindAdditions(void){
 BirthTable *t=birthTable();if(!t)return NO;
 unsigned char *base=(unsigned char*)t-ZZ_TABLE;
 if(*(unsigned*)(base+0x31da100)!=0xb00038f0)return NO;
 P *cb=(P*)((char*)t+0x810);
 cb[0]=(P)showAlias;cb[1]=(P)onFace;
 static int verified=0;if(!verified)verified=portraitAsyncVerified(base)?1:-1;
 if(verified>0){cb[2]=(P)onPortraitRequest;cb[3]=(P)onAsyncPortrait;}
 return YES;
}

static void resetThumbs(void){
 clearPortraitMasks();for(int j=0;j<48;j++)dropThumb(j);styledIDs=nil;
}
static NSArray *indexedFaces(void){
 NSMutableArray *a=[NSMutableArray new];
 S dir=privateRoot();
 NSArray *fs=[NSFileManager.defaultManager contentsOfDirectoryAtPath:dir error:0];
 for(U k=0;k<fs.count;k++){@autoreleasepool{
 S f=fs[k];BOOL nw=[f hasPrefix:wearPrefix()];if((!nw&&![f hasPrefix:imagePrefix()])||![f hasSuffix:@".plist"])continue;
 NSArray *record=[NSArray arrayWithContentsOfFile:fmt(@"%@/%@",dir,f)];
 if(nw){if(!record.count||!wearSelected(wearRecord(record,record[0])))continue;}
 else if(record.count!=2||![record[1]count])continue;
 S key=record[0];NSArray *parts=[key componentsSeparatedByString:@"/"];if(parts.count<6)continue;
 int pid=number(parts[parts.count-4],1,2147483647);
 if(pid>0&&[key isEqual:speechKey(pid)]&&![a containsObject:@(pid)])[a addObject:@(pid)];
 fault=0;
 }}
 NSArray *rules44=uniformRules();if(rules44.count){
 NSArray *people=ids();for(U i=0;i<=people.count;i++){int who=i==people.count?king():[people[i]intValue];
 if(who>0&&uniformMatch(who,rules44)&&![a containsObject:@(who)])[a addObject:@(who)];fault=0;}
 }
 NSArray *ears=earRecords();if(ears.count<=4096)for(U k=0;k<ears.count;k++){
 NSArray *r=ears[k];if(![r isKindOfClass:[NSArray class]]||r.count!=3||![r[0]isKindOfClass:[NSString class]])continue;
 S key=r[0];NSArray *parts=[key componentsSeparatedByString:@"/"];if(parts.count<6)continue;
 int pid=number(parts[parts.count-4],1,2147483647);
 if(pid>0&&[key isEqual:speechKey(pid)]&&earFor(pid,key).length&&![a containsObject:@(pid)])[a addObject:@(pid)];fault=0;
 }
 return a;
}
#include "thumb_swap.inc"

// Detail and encounter each have one verified native Image. A replacement
// surface is assembled out of sight while the old same-owner surface remains.
static P viewRoots[2];static U viewRuns[2];static S viewKeys[2],viewEars[2];
static NSArray *viewLayers[2],*viewWears[2];static unsigned viewApplied[2],viewPendingApplied[2];
static Portrait viewPending[2];static BOOL viewBlocked[2],viewNeeds[2];static double viewNext[2];
static BOOL movementWaiting;
static void movementNativeReady(P root,P fc,int pid,P img,P src,S key){
 // Already inside a native callback: only wake the next timer, never render here.
 if(!movementWaiting||viewSlots[1].pid!=pid||managed(viewSlots[1].img)!=img||viewRoots[1]!=root||viewRuns[1]!=campaign||![viewKeys[1]isEqual:key])return;
 if(movementBase(root,pid,img,fc,NO)!=src||fault)return;
 movementWaiting=NO;viewNext[1]=0;viewNeeds[1]=YES;
}
static BOOL viewClip(P node,BOOL shown){
 if(!node)return YES;if(!existsUnity(node))return !shown&&!fault;unsigned char flag=shown;
 invoke(node,"SetActive",1,(P[]){&flag});
 return !fault&&boolean(invoke(node,"get_activeSelf",0,0))==flag&&!fault;
}
static BOOL clearBoundView(int j){
 Portrait *v=&viewSlots[j],*pending=&viewPending[j];fault=0;
 P img=managed(v->img),old=managed(viewApplied[j]),candidate=managed(viewPendingApplied[j]);
 if(!img)img=managed(pending->img);
 BOOL live=existsUnity(img),ok=!fault;fault=0;
 if(live){
 P active=invoke(img,"get_overrideSprite",0,0);
 if(fault)ok=NO;
 else if((old&&active==old)||(candidate&&active==candidate)){
 invoke(img,"set_overrideSprite",1,(P[]){0});fault=0;P got=invoke(img,"get_overrideSprite",0,0);
 ok&=!fault&&(!old||got!=old)&&(!candidate||got!=candidate);
 }}
 fault=0;if(!viewClip(managed(v->clip),NO))ok=NO;fault=0;if(!viewClip(managed(pending->clip),NO))ok=NO;
 if(!ok){viewBlocked[j]=YES;fault=0;return NO;}
 // Only exact owned overrides are removed; generic clear must not clear a newer or foreign sprite.
 v->override=pending->override=NO;clearSurface(v);clearSurface(pending);
 if(viewApplied[j])gchandle_free(viewApplied[j]);if(viewPendingApplied[j])gchandle_free(viewPendingApplied[j]);
 viewApplied[j]=viewPendingApplied[j]=0;viewRoots[j]=0;viewRuns[j]=0;viewKeys[j]=viewEars[j]=nil;viewLayers[j]=viewWears[j]=nil;viewBlocked[j]=viewNeeds[j]=NO;viewNext[j]=0;if(j==1)movementWaiting=NO;fault=0;return YES;
}
static void clearBoundViews(void){for(int j=0;j<2;j++)clearBoundView(j);clearSurface(&viewSlots[2]);}
static BOOL viewOwner(int j,P root,int pid,P img,S key){
 const char *path=j?"Canvas/infotoface/face/Image":"Canvas1/info/bg/content/face";
 if(!root||root!=field("root0")||pid<=0||!key||!img||fault||!existsUnity(img))return NO;
 if((j?rootInt(root,"tofaceid"):infoID(root))!=pid||component(find(path),"Image")!=img||fault)return NO;
 return [key isEqual:speechKey(pid)]&&!fault;
}
static BOOL prepareBound(Portrait *stage,P img,int pid,S key,U stamp,NSArray *layers,NSArray *wear,S ear,P *wanted,BOOL movement){
 stage->pid=pid;stage->stamp=stamp;stage->img=gchandle_new(img,0);if(!stage->img)return NO;
 if(layers.count&&(!makeClip(stage,img)||!viewClip(managed(stage->clip),NO)))return NO;
 int seen=0;
 for(int j=(int)layers.count-1;j>=0;j--){
 NSArray *row=layers[j];int kind=nativePart(row[0]);if(!visibleLayer(row)||(seen&kind))continue;
 seen|=kind;int k=stage->count++;while(k){NSArray *prev=layers[stage->order[k-1]];if(artZ(prev)>artZ(row))break;stage->order[k]=stage->order[k-1];k--;}stage->order[k]=j;
 }
 // Do not reuse a different page's stale composite; use the proven native renderer.
 if(stage->count||wear.count||ear.length){
 if(movement){
  portraitRendering++;@try{*wanted=nativeCutEx(stage,img,pid,partsFor(layers),YES);}@finally{portraitRendering--;}
 }else *wanted=nativeCut(stage,img,pid,partsFor(layers));
 if(!*wanted||fault||(wear.count&&!stage->wearApplied)||(ear.length&&!stage->earApplied))return NO;
 }else{
 NSArray *a=stills[key];if(a.count==2){P still=managed((unsigned)[a[0]intValue]);if(existsUnity(still))*wanted=still;}
 }
 for(int k=0;k<stage->count;k++){int j=stage->order[k];if(!buildArt(stage,j,layers[j])||(stage->bands[j]&&!showBand(stage,j)))return NO;}
 return !fault;
}
static BOOL syncBoundView(int j,P root,int pid,P img,BOOL force){
 Portrait *v=&viewSlots[j];U run=campaign;fault=0;S key=pid>0&&img?speechKey(pid):nil;
 BOOL owner=pid>0&&img&&viewOwner(j,root,pid,img,key),same=owner&&v->pid==pid&&managed(v->img)==img&&viewRoots[j]==root&&viewRuns[j]==campaign&&[viewKeys[j]isEqual:key];
 if(!same){fault=0;if(!clearBoundView(j))return NO;if(!owner)return pid<=0||!img;
 v->pid=pid;v->img=gchandle_new(img,0);if(!v->img)return NO;viewRoots[j]=root;viewRuns[j]=run;viewKeys[j]=key;}
 if(viewBlocked[j])return NO;
 if(!owner)return NO;
 U stamp=lookStamp(pid);if(!stamp||fault)return NO;
 NSArray *layers=layersOf(key),*wear=wearFor(pid,key);S ear=earFor(pid,key);if(fault)return NO;
 BOOL current=same&&v->stamp==stamp&&[layers isEqual:viewLayers[j]]&&[wear isEqual:viewWears[j]]&&((!ear&&!viewEars[j])||[ear isEqual:viewEars[j]]);
 P base=invoke(img,"get_sprite",0,0),old=managed(viewApplied[j]),active=invoke(img,"get_overrideSprite",0,0);
 if(fault)return NO;
 if(current){viewNeeds[j]=NO;
 if(old&&active!=old){if(active&&active!=base)return YES;if(!existsUnity(old)||fault){viewNeeds[j]=YES;}else{invoke(img,"set_overrideSprite",1,(P[]){old});return !fault;}}
 else return YES;
 }
 // Only actual movement encounter rendering takes this fast-ready path. Other portrait paths keep their existing behavior.
 P moveFC=j==1&&(layers.count||wear.count||ear.length)?movementCamera(root,pid,img):0;if(fault)return NO;
 BOOL movement=moveFC!=0;
 if(movement){
  if(!movementBase(root,pid,img,moveFC,YES)||fault){movementWaiting=YES;viewNeeds[j]=YES;return NO;}
  if(movementWaiting){movementWaiting=NO;viewNext[j]=0;}
 }
 double now=[NSDate.date timeIntervalSinceReferenceDate];if(!force&&now<viewNext[j])return NO;viewNext[j]=now+1.5;viewNeeds[j]=YES;
 if(active&&active!=base&&active!=old)return NO;
 Portrait stage={0};P wanted=0;
 if(!prepareBound(&stage,img,pid,key,stamp,layers,wear,ear,&wanted,movement)){
 fault=0;clearSurface(&stage);return NO;
 }
 // Revalidate after native coroutine and complete PNG construction; candidate has not been displayed.
 if(run!=campaign||!viewOwner(j,root,pid,img,key)||fault||lookStamp(pid)!=stamp||fault||![layers isEqual:layersOf(key)]||![wear isEqual:wearFor(pid,key)]||fault||
 !((!ear&&!earFor(pid,key))||[ear isEqual:earFor(pid,key)])||fault){fault=0;clearSurface(&stage);return NO;}
 base=invoke(img,"get_sprite",0,0);active=invoke(img,"get_overrideSprite",0,0);
 if(fault||(active&&active!=base&&active!=old)){fault=0;clearSurface(&stage);return NO;}
 unsigned ref=wanted?gchandle_new(wanted,0):0;if(wanted&&!ref){clearSurface(&stage);return NO;}
 // All changes in one main-thread call, before the next Unity frame.
 invoke(img,"set_overrideSprite",1,(P[]){wanted});
 BOOL committed=!fault&&invoke(img,"get_overrideSprite",0,0)==(wanted?:base)&&!fault;
 if(committed)committed=viewClip(managed(stage.clip),YES)&&viewClip(managed(v->clip),NO);
 if(!committed){
 fault=0;BOOL restored=viewClip(managed(stage.clip),NO);fault=0;restored&=viewClip(managed(v->clip),YES);
 fault=0;invoke(img,"set_overrideSprite",1,(P[]){old});fault=0;restored&=invoke(img,"get_overrideSprite",0,0)==(old?:base)&&!fault;
 if(restored){if(ref)gchandle_free(ref);fault=0;clearSurface(&stage);}
 else {viewPending[j]=stage;viewPendingApplied[j]=ref;viewBlocked[j]=YES;} // retain potentially active assets
 fault=0;return NO;
 }
 // The new complete surface is visible. Dispose old resources without touching the assigned override.
 v->override=NO;clearSurface(v);if(viewApplied[j])gchandle_free(viewApplied[j]);
 *v=stage;v->override=wanted!=0;viewApplied[j]=ref;viewRoots[j]=root;viewRuns[j]=run;viewKeys[j]=key;viewLayers[j]=[layers copy];viewWears[j]=[wear copy];viewEars[j]=[ear copy];viewNeeds[j]=NO;viewNext[j]=0;fault=0;return YES;
}
static BOOL renderStyles(P root,BOOL force){
 if(studio){
 static double nextPaint;
 double now=[NSDate.date timeIntervalSinceReferenceDate];
 if(!force&&(painted||now<nextPaint))return painted;
 nextPaint=now+.8;return drawStudio();
 }
 if(!root||!unityObj)return NO;
 int detail=find("Canvas1/info")?infoID(root):0,meet=find("Canvas/infotoface")?rootInt(root,"tofaceid"):0,k=king();
 BOOL dirty=force||styleDirty;styleDirty=NO;
 fault=0;S lk=speechKey(k);if(k>0&&lk&&!fault){looksRoot=root;looksRun=campaign;looksKing=k;looksKey=lk;}
 fault=0;sweepThumbs(dirty);fault=0;followCrown(root,k,dirty);fault=0;
 int ids0[]={detail,meet};const char *nodes[]={"Canvas1/info/bg/content/face","Canvas/infotoface/face/Image"};
 BOOL ok=YES;
 for(int j=0;j<2;j++){
 fault=0;P img=ids0[j]>0?component(find(nodes[j]),"Image"):0;
 if(!syncBoundView(j,root,ids0[j],img,force)){if(!j)ok=NO;}else if(img){fault=0;P src0=invoke(img,"get_sprite",0,0),active0=invoke(img,"get_overrideSprite",0,0);if(!fault&&active0&&active0!=src0)maskForImage(img);fault=0;}
 }
 fault=0;return ok;
}
static void wardrobe(int pid);
static void tune(int pid,S key,int index);
static BOOL correctModel(int pid,S key){
 P r=permit();if(!r)return NO;
 if(infoID(r)!=pid||!find("Canvas1/info")||![speechKey(pid)isEqual:key]||fault){report(@"ZZ-ART-001",@"当前人物已变化，请重新打开捏脸");return NO;}return YES;
}
static BOOL commitLayers(int pid,S key,NSArray *next){
 if(!correctModel(pid,key))return NO;
 NSArray *old=layersOf(key);if(!storeStyle(key,next))return NO;
 if(renderStyles(field("root0"),YES)&&(studio?preview.img:viewSlots[0].img))return YES;
 fault=0;storeStyle(key,old);renderStyles(field("root0"),YES);
 report(@"ZZ-ART-003",@"立绘尚未就绪或部件加载失败，已尝试恢复上一版。请等原图显示完整后重试。");return NO;
}
static void importBytes(int pid,S key,S label,int idx,NSData *bytes){
 if(!correctModel(pid,key))return;
 NSArray *orig=layersOf(key);
 if(idx<0&&nativePart(label))for(int j=(int)orig.count-1;j>=0;j--){NSArray *r=orig[j];if([r[0]isEqual:label]){idx=j;break;}}
 if(idx<0&&orig.count>=16){note(@"每人可放 16 层，请先移除一层。",^{wardrobe(pid);});return;}

 if(!bytes||!validPNG(bytes.bytes,bytes.length)){report(@"ZZ-ART-002",@"未读到支持的透明 PNG，请使用 8 位 RGBA。单边不超过 2048，最多 209 万像素、4 MiB。");return;}
 NSMutableArray *all=[NSMutableArray arrayWithArray:orig];
 NSArray *a=@[label,bytes,@(100),@(100),@(100),@(1180),@(100),@(100)];
 int dest=idx;
 if(idx>=0){
 if((U)idx>=orig.count)return;
 NSArray *prev=orig[idx];a=@[label,bytes,prev[2],prev[3],prev[4],prev[5],prev[6],prev[7]];if(prev.count==10)a=onPlane(a,planeOf(prev),NO);
 [all removeObjectAtIndex:idx];
 }else dest=(int)orig.count;
 [all insertObject:a atIndex:dest];
 U pixels=0;
 for(U j=0;j<all.count;j++){
 NSArray *record=all[j];NSData *d=record[1];const unsigned char *q=d.bytes;
 if(!validPNG(q,d.length)){report(@"ZZ-ART-002",@"已有图层格式异常");return;}
 pixels+=(q[18]*256+q[19])*(q[22]*256+q[23]);
 }
 if(pixels>6291456){report(@"ZZ-ART-010",@"此人贴图合计超过 629 万像素，请缩小图片后重试");return;}
 if(commitLayers(pid,key,all))tune(pid,key,dest);
}
@interface UIDocumentPickerViewController:UIViewController
-(instancetype)initWithDocumentTypes:(NSArray*)types inMode:(U)mode;
@property(weak) id delegate;
@end
static void (^artPick)(NSData*);
static void chooseFile(int pid,S key,S name,int idx){
 if(!correctModel(pid,key))return;
 UIViewController *vc=window().rootViewController;
 if(!vc||vc.presentedViewController){report(@"ZZ-ART-008",@"请关闭其他系统窗口后重试");return;}
 UIDocumentPickerViewController *picker=[[UIDocumentPickerViewController alloc]initWithDocumentTypes:@[@"public.png"] inMode:0];
 if(!picker){report(@"ZZ-ART-008",@"未能打开文件选择器");return;}
 long ticket=generation;
 artPick=^(NSData *data){
 if(ticket!=generation||!correctModel(pid,key))return;
 importBytes(pid,key,name,idx,data);
 };
 picker.delegate=controller;
 [vc presentViewController:picker animated:YES completion:nil];
}
static void importArt(int pid,S key,S label,int idx){
 if(!correctModel(pid,key))return;
 nextFaceLayout=YES;Box b=box(label,@"选择透明 PNG。建议 8 位 RGBA，每张最多 4 MiB、209 万像素，长边不超过 2048。");
 item(b,@"从「文件」选择 PNG",^{chooseFile(pid,key,label,idx);});
 item(b,@"从剪贴板导入 PNG",^{importBytes(pid,key,label,idx,[UIPasteboard.generalPasteboard dataForPasteboardType:@"public.png"]);});
 item(b,@"取消",^{if(idx<0)wardrobe(pid);else tune(pid,key,idx);});finish();
}

static void newArt(int pid,S key,BOOL extra){
 if(!correctModel(pid,key))return;
 nextFaceLayout=YES;
 Box b=box(extra?@"新增图层":@"导入部件", extra?@"痣、花纹、颈饰等可多次添加。原版已有的耳朵、头饰、耳饰和面饰按部件替换。":@"同类再次导入会替换此前的 PNG。鼻子未发现独立原件，可单独添加。脸型会移除整个原版身体底图。");
 NSArray *items=extra?@[@"耳朵",@"头饰",@"耳饰",@"面饰",@"痣",@"面部花纹",@"饰品",@"自定义"]:@[@"脸型",@"眉毛",@"眼睛",@"鼻子",@"嘴巴",@"前发",@"后发",@"衣服"];
 for(U j=0;j<items.count;j++){
 S label=items[j];
 item(b,[label isEqual:@"饰品"]?@"附加饰品 · 颈饰等":label,^{
 if([label isEqual:@"自定义"])ask(@"新图层名称",@"最多十二字，确认后选择 PNG",@"",NO,^(S title){
 if(!title.length||title.length>12){note(@"名称应为 1 至 12 字",^{newArt(pid,key,YES);});return;}
 importArt(pid,key,fmt(@"自定 · %@",title),-1);
 });else importArt(pid,key,label,-1);
 });
 }
 item(b,@"返回图层",^{wardrobe(pid);});finish();
}
static void reorderArt(int pid,S key,int index,int dest){
 if(!correctModel(pid,key))return;
 NSMutableArray *a=[NSMutableArray arrayWithArray:layersOf(key)];
 if((U)index>=a.count||dest>=(int)a.count)return;
 NSArray *row=a[index];[a removeObjectAtIndex:index];if(dest>=0)[a insertObject:row atIndex:dest];
 if(commitLayers(pid,key,a)){if(dest<0)wardrobe(pid);else tune(pid,key,dest);}
}
static void changeVisibility(int pid,S key,int index){
 if(!correctModel(pid,key))return;
 NSMutableArray *all=[NSMutableArray arrayWithArray:layersOf(key)];
 if((U)index>=all.count)return;
 NSMutableArray *row=[NSMutableArray arrayWithArray:all[index]];
 if(row.count==10)row=[NSMutableArray arrayWithArray:onPlane(row,planeOf(row),visibleLayer(row))];else if(row.count==9)[row removeObjectAtIndex:8];else [row addObject:@(1)];
 [all removeObjectAtIndex:index];[all insertObject:row atIndex:index];
 if(commitLayers(pid,key,all))wardrobe(pid);
}
static void shiftPlane(int pid,S key,int index,int plane){
 if(!correctModel(pid,key)||plane<0||plane>13)return;
 NSMutableArray *a=[NSMutableArray arrayWithArray:layersOf(key)];
 if((U)index>=a.count)return;NSArray *row=a[index];if(nativePart(row[0]))return;
 [a removeObjectAtIndex:index];[a insertObject:onPlane(row,plane,NO) atIndex:index];
 if(commitLayers(pid,key,a))tune(pid,key,index);
}
static void planePicker(int pid,S key,int index,int here){
 NSArray *names=planeNames();
 Box b=box(@"选择层级",@"由前向后排列。点选后预览，应用时保存。");
 for(int j=0;j<14;j++)item(b,fmt(@"%@%@",j==here?@"✓  ":@"",names[j]),^{shiftPlane(pid,key,index,j);});
 item(b,@"返回",^{tune(pid,key,index);});finish();
}
static UIView *mat;
static UILabel *legend;

static void tune(int pid,S key,int index){
 if(!correctModel(pid,key))return;
 NSArray *a=layersOf(key);if((U)index>=a.count){wardrobe(pid);return;}
 NSArray *row=a[index];S label=row[0];
 NSMutableArray *draft=[NSMutableArray arrayWithArray:row];
 if([row[5]intValue]<1000)for(int h=5;h<=7;h++){[draft removeObjectAtIndex:h];[draft insertObject:@(h==5?1180:100) atIndex:h];}
 nextFaceLayout=YES;remember(^{tune(pid,key,index);},king());editorPID=pid;editorKey=speechKey(pid);
 Box b=box(fmt(@"%d · %@",index+1,label),@"拖动即预览，点应用保存。左右、上下以立绘宽高百分比计。");
 if(!visibleLayer(row)){
 item(b,@"重新显示",^{changeVisibility(pid,key,index);});
 item(b,@"返回图层",^{wardrobe(pid);});finish();return;
 }
 if(!nativePart(label)){
 int plane=planeOf(row);
 item(b,fmt(@"层级 · %@　▾",planeNames()[plane]),^{planePicker(pid,key,index,plane);});
 double half=(span-6)*.5;
 rowButton(plane?@"向前一层":@"已在最前",0,half,^{if(plane)shiftPlane(pid,key,index,plane-1);});
 rowButton(plane<13?@"向后一层":@"已在最后",half+6,half,^{if(plane<13)shiftPlane(pid,key,index,plane+1);});y+=49;
 }
 item(b,nativePart(label)?@"临时隐藏 · 恢复原件":@"临时隐藏此层",^{changeVisibility(pid,key,index);});
 BOOL sampled=[row[5]intValue]>=2000;

 NSArray *names=@[@"大小 %",@"左右",@"上下",@"色相 °",@"饱和度 %",@"明度 %"];
 long ticket=generation;
 for(int j=0;j<6;j++){
 int col=j+2,off=(j==1||j==2)?100:j==3&&!sampled?180:0,max=j==0?300:(j==3||j==4)?360:200,low=j==0?1:0;
 S name=names[j];int v=[draft[col]intValue]-(col==5?(sampled?2000:1000):0);
 UILabel *readout=caption(rows,fmt(@"%@　%d",name,v-off),(Rect){0,y,span,26},15,0xffdb91);
 UISlider *sl=[UISlider new];sl.frame=(Rect){4,y+24,span-8,36};sl.minimumValue=low;sl.maximumValue=max;sl.value=v;sl.continuous=YES;
 sl.minimumTrackTintColor=ink(0xe9b56a,1);sl.maximumTrackTintColor=ink(0x916253,1);sl.thumbTintColor=ink(0xffe6bc,1);
 __weak UISlider *weak=sl;__weak UILabel *out=readout;__block double next=0;
 Action action=^{
 UISlider *x=weak;if(!x||generation!=ticket)return;
 int goal=(int)(x.value+.5f);out.text=fmt(@"%@　%d",name,goal-off);
 double now=[NSDate.date timeIntervalSinceReferenceDate];if(!slideEnded&&now<next)return;next=now+.032;
 if(!correctModel(pid,key))return;
 [draft removeObjectAtIndex:col];[draft insertObject:@(goal+(col==5?(sampled?2000:1000):0)) atIndex:col];
 if(col>=5&&preview.nodes[index]){
 P tex=decodePNG(tonePNG(draft,slideEnded?768:384),NO);
 P raw=component(managed(preview.nodes[index]),"RawImage");
 if(!tex||!raw||fault){fault=0;if(slideEnded)report(@"ZZ-ART-011",@"调色预览失败，请重试");return;}
 invoke(raw,"set_texture",1,(P[]){tex});if(fault)return;
 disposeArt(preview.textures[index]);preview.textures[index]=gchandle_new(tex,0);
 }
 if(preview.pid==pid&&preview.nodes[index])placeArt(&preview,index,draft);
 if(slideEnded){
 NSMutableArray *all=[NSMutableArray arrayWithArray:layersOf(key)];
 if((U)index>=all.count)return;
 NSArray *prior=all[index];[all removeObjectAtIndex:index];
 NSArray *final=col<5?@[draft[0],draft[1],draft[2],draft[3],draft[4],prior[5],prior[6],prior[7]]:[draft copy];
 if(prior.count==10)final=onPlane(final,planeOf(prior),NO);
 [all insertObject:final atIndex:index];
 if(!storeStyle(key,all))renderStyles(field("root0"),YES);
 }
 };
 sl.tag=actions.count;[actions addObject:[action copy]];
 [sl addTarget:controller action:@selector(selectRow:) forControlEvents:4096];[sl addTarget:controller action:@selector(slideEnd:) forControlEvents:448];
 [rows addSubview:sl];y+=62;
 }
 if(nativePart(label))disabled(b,@"沿用原版部件层级");else{
 int up=index+1,down=index-1;
 while(up<(int)a.count){NSArray *r=a[up];if(!nativePart(r[0])&&planeOf(r)==planeOf(row))break;up++;}
 while(down>=0){NSArray *r=a[down];if(!nativePart(r[0])&&planeOf(r)==planeOf(row))break;down--;}
 if(up<(int)a.count){item(b,@"同层上移一层",^{reorderArt(pid,key,index,up);});item(b,@"同层置顶",^{reorderArt(pid,key,index,(int)a.count-1);});}
 if(down>=0){item(b,@"同层下移一层",^{reorderArt(pid,key,index,down);});item(b,@"同层置底",^{reorderArt(pid,key,index,0);});}}
 for(int j=0;j<2;j++)item(b,j?@"恢复大小和位置":@"恢复原色",^{
 NSMutableArray *all=[NSMutableArray arrayWithArray:layersOf(key)];if((U)index>=all.count)return;
 NSArray *v=all[index];[all removeObjectAtIndex:index];
 NSArray *reset=(j?@[v[0],v[1],@(100),@(100),@(100),v[5],v[6],v[7]]:@[v[0],v[1],v[2],v[3],v[4],@(1180),@(100),@(100)]);
 [all insertObject:v.count==10?onPlane(reset,planeOf(v),NO):reset atIndex:index];
 if(commitLayers(pid,key,all))tune(pid,key,index);
 });
 item(b,@"替换此层 PNG",^{importArt(pid,key,label,index);});
 item(b,@"移除此层",^{Box c=box(@"移除图层",fmt(@"仅移除第 %d 层「%@」",index+1,label));item(c,@"取消",^{tune(pid,key,index);});item(c,@"确认移除",^{reorderArt(pid,key,index,-1);});finish();});
 item(b,@"返回图层",^{wardrobe(pid);});finish();
}
static void takeParent(int pid,S key,int parent,BOOL confirm){
 if(!correctModel(pid,key))return;
 P p=person(pid);if(!p||parent<=0||parent==pid||(val(p,"get_fa")!=parent&&val(p,"get_mo")!=parent)||!person(parent)||fault){report(@"ZZ-ART-012",@"已无法核对亲代关系");return;}
 S from=speechKey(parent);NSArray *source=layersOf(from);
 NSMutableArray *next=[NSMutableArray arrayWithArray:layersOf(key)],*labels=[NSMutableArray new];
 int used=0;U pixels=0;
 for(U j=0;j<next.count;j++){NSArray *a=next[j];used|=nativePart(a[0]);NSData *d=a[1];if(!validPNG(d.bytes,d.length))return;const unsigned char *q=d.bytes;pixels+=(q[18]*256+q[19])*(q[22]*256+q[23]);}
 for(int j=(int)source.count-1;j>=0;j--){
 NSArray *a=source[j];if(!visibleLayer(a))continue;
 int part=nativePart(a[0]);if(!part||(used&part)||(part&~(Body|Brow|Eye|Mouth|Front|Back|Ear)))continue;
 NSData *d=a[1];if(!validPNG(d.bytes,d.length))continue;
 const unsigned char *q=d.bytes;U size=(q[18]*256+q[19])*(q[22]*256+q[23]);
 if(next.count>=16||pixels+size>6291456){note(@"图层空间不足，请先移除不需要的贴图。",^{wardrobe(pid);});return;}
 pixels+=size;used|=part;[labels insertObject:a[0] atIndex:0];[next insertObject:a atIndex:next.count-labels.count+1];
 }
 if(!labels.count){note(@"没有可沿用的部件。只取亲代已显示的脸型、眉眼、嘴、前后发和耳朵，跳过已有部件。",^{wardrobe(pid);});return;}
 if(confirm){if(commitLayers(pid,key,next))wardrobe(pid);return;}
 Box b=box(@"沿用亲代贴图",fmt(@"%@ → %@\n%@\n复制上述图层，不改变原版遗传数据、衣服和饰品。",identity(parent),identity(pid),[labels componentsJoinedByString:@"、"]));
 item(b,@"确认沿用",^{takeParent(pid,key,parent,YES);});
 item(b,@"取消",^{wardrobe(pid);});finish();
}
static void parentList(int pid,S key){
 if(!correctModel(pid,key))return;
 P p=person(pid);if(!p)return;
 int f=val(p,"get_fa"),m=val(p,"get_mo");
 Box b=box(@"沿用亲代贴图",@"按原版亲属记录选一位在世亲代。可在确认前查看部件清单。");
 int total=0;
 for(int j=0;j<2;j++){
 int id0=j?m:f;
 if(id0<=0||id0==pid||(j&&f==m)||!person(id0))continue;
 item(b,identity(id0),^{takeParent(pid,key,id0,NO);});total++;
 }
 if(!total)disabled(b,@"未找到可核实的在世亲代");
 item(b,@"返回图层",^{wardrobe(pid);});finish();
}

static UIView *sides[4],*rim;

static Rect crop;
static unsigned stageRef,imageRef;
static void layoutStudio(void){
 UIWindow *w=window();if(!studio||!panel||!w)return;
 if(!mat){
 mat=[UIView new];[w addSubview:mat];
 for(int i=0;i<4;i++){sides[i]=[UIView new];sides[i].backgroundColor=ink(0x281513,1);[mat addSubview:sides[i]];}
 rim=[UIView new];line(rim,0xf6cc85,0);[mat addSubview:rim];
 legend=caption(mat,@"人物详情 · 游戏显示范围",(Rect){0,0,200,28},15,0xffdf9f);
 [w bringSubviewToFront:panel];
 }
 Rect b=w.bounds,panelRect=panel.frame;Insets sa=w.safeAreaInsets;mat.frame=b;
 double aw=b.w-sa.left-sa.right,ah=b.h-sa.top-sa.bottom;
 if(aw>ah)aw=panelRect.x-sa.left;else ah=panelRect.y-sa.top;
 double d=larger(1,smaller(aw-24,ah-86));
 double x=sa.left+(aw-d)/2,y0=sa.top+(ah-d+34)/2;
 crop=(Rect){x,y0,d,d};rim.frame=crop;
 sides[0].frame=(Rect){0,0,b.w,y0};sides[1].frame=(Rect){0,y0+d,b.w,b.h-y0-d};
 sides[2].frame=(Rect){0,y0,x,d};sides[3].frame=(Rect){x+d,y0,b.w-x-d,d};
 legend.frame=(Rect){sa.left+64,y0-34,aw-70,28};
 seal.frame=(Rect){sa.left+4,sa.top+4,54,46};
}
static P studioImage(P parent,int layer,unsigned *ref){
 P node=object_new(go);if(!node)return 0;
 call(go,node,".ctor",1,(P[]){string_new("ZouzheStudio")});if(fault)return 0;
 *ref=gchandle_new(node,0);
 P tr=addUI(node,rectClass);if(!tr)return 0;
 invoke(node,"set_layer",1,(P[]){&layer});
 unsigned char no=0;invoke(tr,"SetParent",2,(P[]){parent,&no});
 XY mid={.5,.5};
 invoke(tr,"set_anchorMin",1,(P[]){&mid});invoke(tr,"set_anchorMax",1,(P[]){&mid});
 invoke(tr,"set_pivot",1,(P[]){&mid});invoke(tr,"SetAsLastSibling",0,0);
 P img=addUI(node,class_from_name(uiImage,"UnityEngine.UI","Image"));
 invoke(img,"set_raycastTarget",1,(P[]){&no});return fault?0:img;
}
static BOOL drawStudio(void){
 fault=0;if(!studio||!mat||!find("Canvas1/info/bg/content/face")||infoID(field("root0"))!=studio||!go||!rectClass||!uiImage)return NO;
 P canvas=find("Canvas1"),parent=invoke(canvas,"get_transform",0,0);
 P rt=unbox(invoke(parent,"get_rect",0,0),"Rect");if(!rt||fault)return NO;
 Frame4 r=*(Frame4*)rt;Rect b=window().bounds;
 if(r.w<=0||r.h<=0||b.w<=0||b.h<=0)return NO;
 if(!stageRef||!imageRef){
 disposeArt(imageRef);disposeArt(stageRef);imageRef=stageRef=0;
 int layer=val(canvas,"get_layer");
 P bg=studioImage(parent,layer,&stageRef);if(!bg)return NO;
 Tint c={.94,.83,.68,1};invoke(bg,"set_color",1,(P[]){&c});
 if(!studioImage(invoke(bg,"get_transform",0,0),layer,&imageRef))return NO;
 }
 P bg=invoke(managed(stageRef),"get_transform",0,0),tr=invoke(managed(imageRef),"get_transform",0,0);
 XY sz={r.w*crop.w/b.w,r.h*crop.h/b.h},pos={r.w*((crop.x+crop.w*.5)/b.w-.5),r.h*(.5-(crop.y+crop.h*.5)/b.h)},zero={0,0};
 invoke(bg,"set_sizeDelta",1,(P[]){&sz});invoke(bg,"set_anchoredPosition",1,(P[]){&pos});
 invoke(tr,"set_sizeDelta",1,(P[]){&sz});invoke(tr,"set_anchoredPosition",1,(P[]){&zero});
 P img=component(managed(imageRef),"Image");
 if(!img||fault)return NO;
 painted=syncSurface(&preview,img,studio,YES);
 if(!painted){fault=0;clearSurface(&preview);fault=0;}
 legend.text=painted?@"人物详情 · 游戏显示范围":@"预览载入中 · ZZ-FACE-008";
 return painted;
}
static void leaveStudio(void){
 mode127=0;
 if(!studio)return;
 int pid=studio;BOOL repaint=NO;
 for(int i=0;i<studioSlotCount;i++)repaint|=baseFace[slots[i]]!=draftFace[slots[i]];
 editorOffset=(Point){0,0};studio=0;studioSlotCount=14;wearMenu=-1;painted=NO;studioKey=nil;draftLayers=savedLayers=nil;savedWear=baseWear=draftWear=nil;wearExpanded=-1;
 savedEar=baseEar=draftEar=nil;earExpanded=NO;earFirst=0;
 editorPID=0;editorKey=nil;resumePage=nil;artPick=nil;lastFace=nil;
 [mat removeFromSuperview];mat=rim=nil;legend=nil;for(int i=0;i<4;i++)sides[i]=nil;
 fault=0;clearSurface(&preview);
 if(existsUnity(managed(stageRef))){unsigned char no=0;invoke(managed(stageRef),"SetActive",1,(P[]){&no});}
 if(imageRef)gchandle_free(imageRef);disposeArt(stageRef);imageRef=stageRef=0;fault=0;styleDirty=YES;
 if(repaint&&inGame()&&find("Canvas1/info/bg/content/face")&&infoID(field("root0"))==pid&&!fault)refreshPortrait(pid);fault=0;
}
static void cancelStudio(void){
 int pid=studio;leaveStudio();if(pid)card(pid);else home();
}
static BOOL o124mark(int pid,BOOL keep){
 S k=setting(@"ZZSculpt124");NSArray *old=privateArray(k)?:@[];
 if(fault||privateFault||pid<=0)return NO;
 if([old containsObject:@(pid)]==keep)return YES;
 NSMutableArray *next=[NSMutableArray arrayWithArray:old];
 if(keep)[next addObject:@(pid)];else [next removeObject:@(pid)];
 privateSet(k,next);return !fault&&!privateFault&&[next isEqual:privateArray(k)];
}
static void applyStudio(void){
 if(mode127)return;
 int pid=studio;S key=studioKey;
 if(!pid||!correctModel(pid,key))return;
 if(!painted){report(@"ZZ-FACE-008",@"预览未就绪，请稍后重试");return;}
 if(wearDraftChanged()&&(wearDisabled||(wearSelected(draftWear)&&!preview.wearSrc))){report(@"ZZ-WEAR-002",@"原版衣饰尚未通过预览核验，未保存");return;}
 if(earDraftChanged()&&draftEar.length&&(!preview.earApplied||!earFor(pid,key).length)){report(@"ZZ-EAR-002",@"耳朵原生预览尚未核验，未保存");return;}
 P a=faceOf(pid);int *f=ints(a,studioFaceLength());BOOL changed=NO;
 if(!f||f[1]!=baseFace[1]||fault){report(@"ZZ-FACE-002",@"人物已变化");return;}
 for(int j=0;j<studioSlotCount;j++){
 int k=slots[j];if(f[k]!=baseFace[k]){report(@"ZZ-FACE-002",@"外貌已变化，请取消并重新打开");return;}
 changed|=f[k]!=draftFace[k];
 }
 NSArray *oldLock=locks[@(pid)];int editCount=studioSlotCount;
 if(oldLock&&changed){
  if(manualLock(pid,key,f[1])!=oldLock){report(@"ZZ-AGE-012",@"驻颜身份或当前外貌已改变，请取消后重新打开捏脸。");return;}
  editCount=14;
  for(int j=14;j<studioSlotCount;j++)if(baseFace[slots[j]]!=draftFace[slots[j]]){report(@"ZZ-AGE-012",@"仅允许修改个人外貌，不改原生官服与身份数据。");return;}
 }
 BOOL marked=[privateArray(setting(@"ZZSculpt124")) containsObject:@(pid)];
 BOOL protect=changed||draftLayers!=savedLayers||wearDraftChanged()||earDraftChanged();
 if(fault||privateFault||(protect&&!o124mark(pid,YES))){report(@"LOOK-124",@"无法保存单独捏脸保护，未应用");return;}
 if(changed){
 for(int j=0;j<editCount;j++)f[slots[j]]=draftFace[slots[j]];
 call(dns,0,"savenewface",1,(P[]){a});
 if(!fault){
 P saved=field("saveface");P entry=invoke(saved,"get_Item",1,(P[]){&pid});
 if(!asText(entry).length||faceOf(pid)!=a)fault=6;
 for(int j=0;j<editCount;j++)if(f[slots[j]]!=draftFace[slots[j]])fault=6;
 }
 }
 BOOL layerChanged=draftLayers!=savedLayers,wearChanged=wearDraftChanged(),wearWritten=NO,layerWritten=NO;
 if(!fault&&wearChanged){if(!persistWear(key,draftWear))fault=6;else wearWritten=YES;}
 BOOL earWritten=NO;int earCat=wearCat(pid);
 if(!fault&&earDraftChanged()){if(!persistEar(key,earCat,draftEar))fault=6;else earWritten=YES;}
 if(!fault&&layerChanged){if(!persistStyle(key,draftLayers))fault=6;else layerWritten=YES;}
 if(!fault&&oldLock&&changed&&!commitManualLock(pid,key,oldLock))fault=6;
 if(fault){
 if(earWritten){fault=0;persistEar(key,earCat,savedEar);}
 if(layerWritten)persistStyle(key,savedLayers);
 if(wearWritten)persistWear(key,savedWear);
 if(changed){fault=0;if(faceOf(pid)==a&&!fault){for(int j=0;j<editCount;j++)f[slots[j]]=baseFace[slots[j]];call(dns,0,"savenewface",1,(P[]){a});}}
 if(!marked&&protect&&!fault)o124mark(pid,NO);
 report(@"ZZ-FACE-004",@"保存异常，已尝试恢复，请核对");return;
 }
 leaveStudio();fold();
}

static void wardrobe(int pid){
 if(!permit())return;
 S key=speechKey(pid);if(!key||!correctModel(pid,key))return;
 BOOL shown=renderStyles(field("root0"),NO)&&painted;
 NSArray *a=layersOf(key);nextFaceLayout=YES;remember(^{wardrobe(pid);},king());editorPID=pid;editorKey=speechKey(pid);
 Box b=box(@"贴图与饰品",fmt(@"%@ · %lu 层\n替换件沿用原版层级。新增图层可排序，上方在前。隐藏后显示原件。",nameOf(pid),a.count));
 if(!shown)item(b,@"重新生成预览",^{painted=NO;wardrobe(pid);});
 if(a.count)item(b,@"全部恢复原版外貌",^{
 Box ask0=box(@"恢复原件",@"只清除此人的自定义 PNG，保留原版捏脸数值。");
 item(ask0,@"取消",^{wardrobe(pid);});item(ask0,@"确认清除",^{if(commitLayers(pid,key,@[]))wardrobe(pid);});finish();
 });
 item(b,@"导入部件 · 五官、头发、衣服",^{newArt(pid,key,NO);});
 item(b,@"新增图层 · 饰品、耳朵、痣、花纹",^{newArt(pid,key,YES);});
 if(val(person(pid),"get_age")>=18)item(b,@"沿用亲代贴图",^{parentList(pid,key);});else disabled(b,@"亲代贴图 · 成年后可沿用");
 int display[16],n=0;
 for(int i=(int)a.count-1;i>=0;i--){int k=n++;while(k&&artZ(a[display[k-1]])>artZ(a[i])){display[k]=display[k-1];k--;}display[k]=i;}
 for(int k=0;k<n;k++){int j=display[k];NSArray *v=a[j];item(b,fmt(@"%@ · %@　%d%%",!visibleLayer(v)?@"隐藏":nativePart(v[0])?@"替换":planeNames()[planeOf(v)],v[0],[v[2]intValue]),^{tune(pid,key,j);});}
 item(b,@"返回捏脸",^{appearance(pid,nil,nil);});finish();
}
static P lockRoot;
static void saveGroups(void){
 NSMutableArray *all=[NSMutableArray new];NSArray *keys=groups.allKeys;
 for(U i=0;i<keys.count;i++){
 S name=keys[i];NSArray *members=groups[name];NSMutableArray *rows0=[NSMutableArray new];
 for(U j=0;j<members.count;j++){
 NSNumber *num=members[j];S key=speechKey(num.intValue);if(fault){fault=0;return;}
 if(key)[rows0 addObject:@[num,key]];
 }
 [all addObject:@[name,rows0]];
 }
 privateSet(setting(@"ZZWatchGroups"),all);
}
// Only personal face values (the first 14 established editor slots), never uniform/identity or PNG layers.
static NSArray *lockFaceValues(int pid,int *sex){
 int *f=ints(faceOf(pid),19);if(!f||fault)return nil;
 NSMutableArray *nums=[NSMutableArray new];if(sex)*sex=f[1];
 for(int j=0;j<14;j++){int v=f[slots[j]],max=faceMax(j,f[1]);if(v<0||v>max||fault)return nil;[nums addObject:@(v)];}
 return nums;
}
static BOOL lockFaceRecordOK(int sex,NSArray *v){
 if((sex!=3&&sex!=4)||v.count!=14)return NO;
 for(int j=0;j<14;j++){int n=[v[j]intValue],max=faceMax(j,sex);if(![v[j]isEqual:@(n)]||n<0||n>max||fault)return NO;}
 return YES;
}
static BOOL lockAlive(P p){return p&&boolean(invoke(p,"get_live",0,0))&&!boolean(invoke(p,"get_leave",0,0))&&!fault;}
// NPC natural-old-death guard; exactly the existing portrait-lock identity.
#include "life_guard.h"
#include "visual_guard.h"
typedef struct {P object;int id0,kept,visual,mode;} AgingEntry;
typedef struct AgingSnapshot {U count;AgingEntry *people;unsigned *refs;struct AgingSnapshot *retired;} AgingSnapshot;
typedef struct {U readers;AgingSnapshot *snapshot;} AgingTable;
_Static_assert(sizeof(AgingEntry)==24&&__builtin_offsetof(AgingEntry,id0)==8&&__builtin_offsetof(AgingEntry,kept)==12&&__builtin_offsetof(AgingEntry,visual)==16&&__builtin_offsetof(AgingEntry,mode)==20&&sizeof(AgingTable)==16&&__builtin_offsetof(AgingSnapshot,people)==8,"aging table layout");
static AgingTable *agingTable(void){
 static AgingTable *t;if(t)return t;
 LibraryInfo d={0};P symbol=dlsym(handle,"il2cpp_domain_get");
 if(!symbol||!dladdr(symbol,&d)||!d.base||(U)symbol-(U)d.base!=0xc7e4b4)return 0;
 unsigned char *b=d.base;
 if(!lifeAgeHooksVerified(b)||!visualAgeHooksVerified(b))return 0;
 return t=(AgingTable*)(b+0x38f7840);
}
static __attribute__((unused)) BOOL agingMode2Ready(void){return agingTable()!=0;}
static AgingSnapshot *agingActive,*agingRetired;
static P agingRoot;static int agingKing;static U agingCampaign;static double agingNext;static BOOL agingWarned;
static P (*agingCalloc)(U,U);static void (*agingFree)(P);
static BOOL agingAllocators(void){
 if(!agingCalloc)agingCalloc=dlsym((P)(long)-2,"calloc");
 if(!agingFree)agingFree=dlsym((P)(long)-2,"free");
 return agingCalloc&&agingFree;
}
static void freeAgingSnapshot(AgingSnapshot *s){
 if(!s)return;
 if(s->refs){for(U j=0;j<s->count;j++)if(s->refs[j])gchandle_free(s->refs[j]);agingFree(s->refs);}
 if(s->people)agingFree(s->people);agingFree(s);
}
// Writer is the existing main-queue timer/UI. Native readers increment before loading pointer, and decrement after last access.
// SC exchange + full barrier + acquire count load: no reader can observe an old pointer while writer observes zero active readers.
static void collectAging(AgingTable *t){
 if(!t||!agingRetired)return;
 __atomic_thread_fence(__ATOMIC_SEQ_CST);
 if(__atomic_load_n(&t->readers,__ATOMIC_SEQ_CST))return;
 AgingSnapshot *list=agingRetired;agingRetired=0;
 while(list){AgingSnapshot *next=list->retired;freeAgingSnapshot(list);list=next;}
}
static void publishAging(AgingTable *t,AgingSnapshot *next){
 AgingSnapshot *old=__atomic_exchange_n(&t->snapshot,next,__ATOMIC_SEQ_CST);
 agingActive=next;
 if(old){old->retired=agingRetired;agingRetired=old;}
 collectAging(t);
}
static void clearAging(void){
 if(!agingRoot&&!agingActive&&!agingRetired)return;
 AgingTable *t=agingTable();if(t){if(agingActive)publishAging(t,0);else collectAging(t);}
 agingRoot=0;agingKing=0;agingCampaign=0;agingNext=0;
}
static BOOL protectedAge(P p){
 AgingSnapshot *s=agingActive;if(!s||!agingRoot)return NO;
 for(U i=0;i<s->count;i++)if(s->people[i].object==p&&gchandle_get_target(s->refs[i])==p)return YES;
 return NO;
}
static int agingRowMode(NSArray *row){if(row.count==6)return 1;if(row.count==7&&[row[6]intValue]==2)return 2;return 0;}
static BOOL syncAgingEx(P root,BOOL force,int addedPID){
 int oldFault=fault;
 if(oldFault||!root||root!=lockRoot){clearAging();return NO;}
 if(!locks.allKeys.count){clearAging();return YES;}
 int e=king();if(e<=0||fault){fault=oldFault;clearAging();return NO;}
 if(agingRoot!=root||agingKing!=e||agingCampaign!=campaign)clearAging();
 AgingTable *t=agingTable();if(!t){clearAging();return NO;}
 collectAging(t);
 BOOL preserve=addedPID>0&&agingActive&&agingRoot==root&&agingKing==e&&agingCampaign==campaign;
 double now=[NSDate.date timeIntervalSinceReferenceDate];
 if(!force&&root==agingRoot&&now<agingNext)return YES;
 NSArray *keys=locks.allKeys;U eligible=0;
 for(U i=0;i<keys.count;i++){NSNumber *num=keys[i];NSArray *row=locks[num];int mode=agingRowMode(row);if(!mode)continue;int kept=[row[0]intValue];if(num.intValue>0&&num.intValue!=e&&((mode==1&&kept>=65)||(mode==2&&kept>=18)))eligible++;}
 if(!eligible){clearAging();return YES;}
 // Physical resource bounds only; no numeric NPC quota.
 if(!agingAllocators()||eligible>(~(U)0)/sizeof(AgingEntry)||eligible>(~(U)0)/sizeof(unsigned)){if(!preserve)clearAging();return NO;}
 AgingSnapshot *s=agingCalloc(1,sizeof(AgingSnapshot));
 if(s){s->people=agingCalloc(eligible,sizeof(AgingEntry));s->refs=agingCalloc(eligible,sizeof(unsigned));}
 BOOL good=s&&s->people&&s->refs;U n=0;
 for(U i=0;good&&i<keys.count;i++){
  NSNumber *num=keys[i];int pid=num.intValue;NSArray *row=locks[num];int mode=agingRowMode(row);if(!mode||pid<=0||pid==e)continue;
  int kept=[row[0]intValue];if(mode==1?kept<65:kept<18)continue;
  fault=0;P p=person(pid);if(!lockAlive(p)||[row[2]unsignedLongValue]!=(U)p||fault){good=NO;if(pid!=addedPID)preserve=NO;break;}
  int age=val(p,"get_age");if(fault||age!=kept||![row[1]isEqual:speechKey(pid)]||fault){good=NO;if(pid!=addedPID)preserve=NO;break;}
  if(n>=eligible){good=NO;preserve=NO;break;}s->people[n++]=(AgingEntry){p,pid,kept,mode==2?18:kept,mode};
 }
 fault=oldFault;
 if(!good||n!=eligible){freeAgingSnapshot(s);if(!preserve)clearAging();return NO;}
 BOOL same=agingRoot==root&&agingKing==e&&agingCampaign==campaign&&agingActive&&agingActive->count==n;
 for(U i=0;same&&i<n;i++)if(s->people[i].object!=agingActive->people[i].object||s->people[i].id0!=agingActive->people[i].id0||s->people[i].kept!=agingActive->people[i].kept||s->people[i].visual!=agingActive->people[i].visual||s->people[i].mode!=agingActive->people[i].mode||gchandle_get_target(agingActive->refs[i])!=s->people[i].object)same=NO;
 if(same){freeAgingSnapshot(s);agingNext=now+1;return YES;}
 U pinned=0;for(;pinned<n;pinned++){unsigned g=gchandle_new(s->people[pinned].object,0);if(!g)break;s->refs[pinned]=g;s->count=pinned+1;}
 if(pinned!=n){freeAgingSnapshot(s);if(!preserve)clearAging();return NO;}
 publishAging(t,s);agingRoot=root;agingKing=e;agingCampaign=campaign;agingNext=now+1;return YES;
}
static BOOL syncAging(P root,BOOL force){return syncAgingEx(root,force,0);}
static void checkAgingStatus(P root,BOOL force){
 if(syncAging(root,force)){agingWarned=NO;return;}
 if(!agingWarned){agingWarned=YES;report(@"ZZ-AGE-010",@"寿终或重返十八岁原生护卫未核实。驻颜记录保留，但暂不能保证高龄保护；请勿推进月份，检查后重试。");}
}

// Preserve other records, including unmatched legacy records from an earlier save. Extend the existing
// four-column record with sex + 14 numeric values. Old versions cannot misinterpret the new format.
static BOOL rejuvenationOwner(int pid,P p){
 NSArray *v=locks[@(pid)];if(lockMode(v)!=2||!p||[v[2]unsignedLongValue]!=(U)p||!lockRoot||field("root0")!=lockRoot||!protectedAge(p)||fault)return NO;
 return [v[1]isEqual:speechKey(pid)]&&!fault;
}
static void saveLockRecord(int pid,S key,NSArray *v){
 __attribute__((unused)) NSUserDefaults *ud=NSUserDefaults.standardUserDefaults;S pref=setting(@"ZZPortraitLocks");
 NSArray *old=privateArray(pref);NSMutableArray *all=[NSMutableArray new];
 for(U j=0;j<old.count;j++){NSArray *x=old[j];if(x.count>=4&&[x[0]intValue]==pid&&[x[2]isEqual:key])continue;[all addObject:x];}
 if(v)[all addObject:lockDiskRow(pid,v)];
 privateSet(pref,all);
}
static NSArray *manualLock(int pid,S key,int sex){
 NSArray *old=locks[@(pid)];P r=field("root0"),p=person(pid);
 if(!old||old.count<6||!lockMode(old)||!r||r!=lockRoot||!lockAlive(p)||[old[2]unsignedLongValue]!=(U)p||![old[1]isEqual:key]||![speechKey(pid)isEqual:key]||[old[4]intValue]!=sex||val(p,"get_age")!=[old[0]intValue]||fault)return nil;
 int actualSex=0;NSArray *actual=lockFaceValues(pid,&actualSex);
 if(actualSex!=sex||![actual isEqual:old[5]]||fault)return nil;
 return old;
}
static BOOL commitLook124(int pid,S key,NSArray *old,NSArray *expectedFace){
 if(locks[@(pid)]!=old||old.count<6||!lockMode(old)||![speechKey(pid)isEqual:key]||fault)return NO;
 P r=field("root0"),p=person(pid);int sex=0;
 if(r!=lockRoot||!lockAlive(p)||[old[2]unsignedLongValue]!=(U)p||val(p,"get_age")!=[old[0]intValue]||fault)return NO;
 NSArray *nums=lockFaceValues(pid,&sex);
 if(sex!=[old[4]intValue]||!lockFaceRecordOK(sex,nums)||fault)return NO;
 for(int j=0;j<14;j++)if([nums[j]intValue]!=(expectedFace?[expectedFace[j]intValue]:draftFace[slots[j]]))return NO;
 NSArray *next=lockedWithFace(old,sex,nums);
 __attribute__((unused)) NSUserDefaults *ud=NSUserDefaults.standardUserDefaults;S pref=setting(@"ZZPortraitLocks");NSArray *prior=privateArray(pref);
 BOOL ok=NO;@try{
 saveLockRecord(pid,key,next);
 NSArray *saved=privateArray(pref);NSArray *expected=lockDiskRow(pid,next);
 int matches=0;for(U i=0;i<saved.count;i++)if([saved[i]isEqual:expected])matches++;
 ok=matches==1;
 }@catch(id exc){ok=NO;}
 if(!ok){@try{privateSet(pref,prior?:@[]);}@catch(id exc){}return NO;}
 locks[@(pid)]=next;return YES;
}
static BOOL commitManualLock(int pid,S key,NSArray *old){return commitLook124(pid,key,old,nil);}
static BOOL restoreLockedFace(int pid,int sex,NSArray *wanted,BOOL *changed){
 *changed=NO;P a=faceOf(pid);int *f=ints(a,19);
 if(!f||f[1]!=sex||fault||!lockFaceRecordOK(sex,wanted))return NO;
 int before[14];for(int j=0;j<14;j++){before[j]=f[slots[j]];*changed|=before[j]!=[wanted[j]intValue];}
 if(!*changed)return YES;
 for(int j=0;j<14;j++)f[slots[j]]=[wanted[j]intValue];
 call(dns,0,"savenewface",1,(P[]){a});
 if(!fault){P saved=field("saveface");P entry=invoke(saved,"get_Item",1,(P[]){&pid});
 if(!asText(entry).length||faceOf(pid)!=a||fault)fault=6;
 for(int j=0;j<14;j++)if(f[slots[j]]!=[wanted[j]intValue])fault=6;}
 if(!fault)return YES;
 // A failure must never overwrite a replacement array or any of its unrelated fields.
 fault=0;if(faceOf(pid)==a&&!fault){for(int j=0;j<14;j++)f[slots[j]]=before[j];call(dns,0,"savenewface",1,(P[]){a});}
 return NO;
}
static void staleLockedFace(P r,int pid){
 // Existing proven refresh when the correct person is already open; never navigate to someone else.
 if(find("Canvas1/info")&&infoID(r)==pid&&!fault){refreshPortrait(pid);styleDirty=YES;return;}
 if(fault)return;
 P cache=field("faceCache");if(cache&&boolean(invoke(cache,"ContainsKey",1,(P[]){&pid}))){
 P entry=invoke(cache,"get_Item",1,(P[]){&pid});
 if(entry&&!strcmp(class_get_name(object_get_class(entry)),"FaceCacheEntry")){
 P f=class_get_field_from_name(object_get_class(entry),"Job");if(f){int stale=-2147483647;field_set_value(entry,f,&stale);}}
 }
 styleDirty=YES;
}
static void resumePeople(P root){
 static P priorRoot;static U priorRun;if(root!=priorRoot||campaign!=priorRun){styleDirty=YES;styles=nil;priorRoot=root;priorRun=campaign;}
 __attribute__((unused)) NSUserDefaults *ud=NSUserDefaults.standardUserDefaults;
 NSArray *saved=privateArray(setting(@"ZZWatchGroups"));
 if(!groups)groups=[NSMutableDictionary new];
 for(U i=0;i<saved.count&&i<12;i++){
 NSArray *g=saved[i];if(g.count!=2)continue;
 S name=g[0];NSArray *list=g[1];NSMutableArray *members=[NSMutableArray new];
 for(U j=0;j<list.count;j++){
 NSArray *pair=list[j];if(pair.count!=2)continue;
 int pid=[pair[0]intValue];fault=0;
 if([pair[1]isEqual:speechKey(pid)]&&!fault)[members addObject:pair[0]];
 }
 groups[name]=members;
 }
 fault=0;int now=val(root,"get_year")*12+val(root,"get_month");if(fault)return;
 NSArray *records=privateArray(setting(@"ZZPortraitLocks"));BOOL mode2Unavailable=NO;
 for(U j=0;j<records.count;j++){
 NSArray *row=records[j];int mode=lockMode(row);if(!mode||now<[row[3]intValue])continue;
 if(mode==2&&!agingMode2Ready()){mode2Unavailable=YES;continue;}
 int pid=[row[0]intValue];fault=0;P p=person(pid);
 if(!lockAlive(p)||![row[2]isEqual:speechKey(pid)]||fault)continue;
 // Legacy snapshots were volatile full portraits. Only migrate when the original saved age matches;
 // use the actual saved personal face, not a guessed old texture. Do not regenerate missing faces.
 int age=val(p,"get_age"),kept=[row[1]intValue],last=[row[3]intValue],sex=0;
 if(fault||kept<0||age<kept||age>kept+1||(row.count==4&&age!=kept)||(row.count>=6&&now-last>12)||(mode==2&&(pid==king()||kept<=18)))continue;
 NSArray *actual=lockFaceValues(pid,&sex);if(!actual||fault)continue;
 NSArray *nums=row.count==4?actual:row[5];
 if((row.count>=6&&sex!=[row[4]intValue])||!lockFaceRecordOK(sex,nums))continue;
 if(!locks)locks=[NSMutableDictionary new];
 lockRoot=root;NSArray *v=@[row[1],row[2],@((U)p),@(row.count==4?now:last),@(sex),nums];
 if(mode==2)v=@[v[0],v[1],v[2],v[3],v[4],v[5],@2];locks[row[0]]=v;
 if(row.count==4)saveLockRecord(pid,row[2],v);
 }
 fault=0;if(mode2Unavailable){report(@"ZZ-AGE18-006",@"存档中的重返十八岁原生保护未能核验，暂未载入年轻状态；原记录保留。请勿推进月份。");fault=0;}
}

static void freezePanel(int pid){
 if(!permit())return;S key=speechKey(pid);if(!key||!correctModel(pid,key))return;
 BOOL frozen=locks[@(pid)]!=nil;
 S desc=@"固定当前年龄与个人五官、头发、肤色、瞳色。主动应用捏脸后更新锁定样貌。重启核对存档后恢复；官职服饰与头饰仍随原版变化，贴图照常编辑。生日照原版处理，年龄于结算后复位。";
 S scope=pid==king()?@"主控仅驻颜，不免除自然老死或其他死亡。":@"普通NPC有效驻颜时免原版寿终正寝；病死、意外、血脉猝死等保持原版。高龄保护不设固定人数上限；内存或身份核验失败会提示。";
 if(frozen&&pid!=king()&&([locks[@(pid)][0]intValue]>=65||lockMode(locks[@(pid)])==2)&&!protectedAge(person(pid)))scope=@"当前寿终保护尚未核实，请勿推进月份。解除后可重新尝试。";
 if(lockMode(locks[@(pid)])==2)scope=fmt(@"已重返十八岁。真实年龄固定为 %d 岁，不改生日；18岁外貌和已支持的高龄限制仅在此驻颜生效期间调整。解除驻颜同时取消年轻状态。\n%@",[locks[@(pid)][0]intValue],scope);
 Box b=box(@"驻颜",frozen?fmt(@"解除后年龄继续增长，个人五官和发色保留此刻原版数据。\n%@",scope):fmt(@"%@\n%@",desc,scope));
 item(b,frozen?@"解除驻颜":@"确认驻颜",^{
 if(!correctModel(pid,key))return;
 if(frozen)unlockModel(pid);else lockModel(pid,key);
 appearance(pid,nil,nil);
 });
 item(b,@"返回捏脸",^{appearance(pid,nil,nil);});finish();
}


static __attribute__((noinline)) int ageStep(int age,int kept,int last,int now){
 if(kept<0||age<kept||age>kept+1||now<last||now-last>12)return -1;
 return age==kept?0:1;
}
static void checkLocks(P r){
 if(!locks||studio||busy(r)||tutor()||fault)return;
 if(r!=lockRoot){clearAging();leaveLooks();locks=nil;return;}
 NSArray *keys=locks.allKeys;if(!keys.count){clearAging();locks=nil;return;}
 int now=val(r,"get_year")*12+val(r,"get_month");if(fault)return;BOOL tableDirty=NO;
 static double nextSweep;static int previousMonth;double clock0=[NSDate.date timeIntervalSinceReferenceDate];
 if(keys.count>12&&now==previousMonth&&clock0<nextSweep&&nextSweep-clock0<1)return;
 nextSweep=clock0+.4;previousMonth=now;NSMutableDictionary *updates=nil;NSMutableArray *youngRefresh=nil;
 for(U i=0;i<keys.count;i++){
 NSNumber *key=keys[i];int pid=key.intValue;NSArray *x=locks[key];P p=person(pid);
 if(fault){fault=0;continue;}
 if(!p||[x[2]unsignedLongValue]!=(U)p||!lockAlive(p)||![x[1]isEqual:speechKey(pid)]||fault){[locks removeObjectForKey:key];tableDirty=YES;fault=0;continue;}
 int kept=[x[0]intValue],last=[x[3]intValue],age=val(p,"get_age");
 int mode=lockMode(x);
 if(fault||x.count<6||!mode||(mode==2&&(pid==king()||kept<=18))||ageStep(age,kept,last,now)<0){[locks removeObjectForKey:key];tableDirty=YES;fault=0;continue;}
 if(mode==2&&!protectedAge(p)){if(!youngRefresh)youngRefresh=[NSMutableArray new];[youngRefresh addObject:key];}
 BOOL changed=NO;if(!rawHeld137(pid)&&!restoreLockedFace(pid,[x[4]intValue],x[5],&changed)){[locks removeObjectForKey:key];tableDirty=YES;fault=0;report(@"ZZ-AGE-009",@"原版五官回读异常，本次运行已停止该人物的驻颜");continue;}
 if(age!=kept){
 int value=kept;invoke(p,"set_age",1,(P[]){&value});
 if(fault||val(p,"get_age")!=kept||fault){[locks removeObjectForKey:key];clearAging();report(@"ZZ-AGE-008",@"驻颜回读异常，本次运行已停止该人物的驻颜");return;}
 }
 if(changed||age!=kept){staleLockedFace(r,pid);fault=0;}
 if(now!=last){NSArray *next=lockedWithMonth(x,now);locks[key]=next;if(!updates)updates=[NSMutableDictionary new];updates[key]=lockDiskRow(pid,next);}
 }
 if(updates){
 S pref=setting(@"ZZPortraitLocks");NSArray *old=privateArray(pref);NSMutableArray *out=[NSMutableArray new];
 for(U j=0;j<old.count;j++){NSArray *row=old[j];if(row.count<4)continue;NSArray *v=updates[row[0]];
 if(v&&[v[2]isEqual:row[2]]){[out addObject:v];[updates removeObjectForKey:row[0]];}else [out addObject:row];}
 NSArray *left=updates.allKeys;for(U j=0;j<left.count;j++)[out addObject:updates[left[j]]];
 privateSet(pref,out);if(fault||![out isEqual:privateArray(pref)])report(@"ZZ-YOUNG-05",@"当月驻颜状态未能回读");
 }
 checkAgingStatus(r,tableDirty);
 if(youngRefresh.count){fault=0;for(U i=0;i<youngRefresh.count;i++){int pid=[youngRefresh[i]intValue];P p=person(pid);if(p&&!fault&&protectedAge(p))staleLockedFace(r,pid);fault=0;}}
}

static void unlockModel(int pid){
 NSArray *a=locks[@(pid)];if(!a)return;
 if(lockMode(a)==2){
 S pref=setting(@"ZZPortraitLocks");NSArray *prior=privateArray(pref)?:@[];if(privateFault||fault){report(@"ZZ-AGE18-004",@"年轻状态的保存尚未就绪，未解除驻颜。");return;}
 NSMutableArray *out=[NSMutableArray new];for(U i=0;i<prior.count;i++){NSArray *v=prior[i];if([v isKindOfClass:[NSArray class]]&&v.count>=4&&[v[0]intValue]==pid&&[v[2]isEqual:a[1]])continue;[out addObject:v];}
 BOOL ok=NO;@try{privateSet(pref,out);ok=!fault&&!privateFault&&[out isEqual:privateArray(pref)];}@catch(id exc){ok=NO;}
 if(!ok){fault=0;@try{privateSet(pref,prior);}@catch(id exc){}report(@"ZZ-AGE18-004",@"解除驻颜的保存回读异常，请核对后重试。");return;}
 [locks removeObjectForKey:@(pid)];checkAgingStatus(lockRoot,YES);styleDirty=YES;fault=0;
 if(lockRoot&&person(pid)&&!fault)staleLockedFace(lockRoot,pid);fault=0;return;
 }
 [locks removeObjectForKey:@(pid)];saveLockRecord(pid,a[1],nil);checkAgingStatus(lockRoot,YES);styleDirty=YES;
}
static void lockModel(int pid,S key){
 P r=field("root0"),p=person(pid);
 int age=p?val(p,"get_age"):-1,now=val(r,"get_year")*12+val(r,"get_month"),sex=0;
 if(age<0||fault||!lockAlive(p)||![key isEqual:speechKey(pid)]){report(@"ZZ-ART-007",@"未能核实活人年龄身份，未启动驻颜");return;}
 NSArray *nums=lockFaceValues(pid,&sex);if(!nums||fault){report(@"ZZ-ART-007",@"未能核实原版五官数据，未启动驻颜");return;}
 if(!locks)locks=[NSMutableDictionary new];
 lockRoot=r;NSArray *v=@[@(age),key,@((U)p),@(now),@(sex),nums];locks[@(pid)]=v;
 if(pid!=king()&&age>=65){BOOL synced=syncAgingEx(r,YES,pid);if(!synced||!protectedAge(p)){[locks removeObjectForKey:@(pid)];if(synced)syncAging(r,YES);report(@"ZZ-AGE-011",@"未能核实寿终保护（资源或身份校验失败），未开启此人的驻颜。");return;}}
 saveLockRecord(pid,key,v);
}


static S planPath(int slot){
 return fmt(@"%@/ZouFacePlan-%lu-%d.plist",privateRoot(),campaign,slot);
}
static BOOL planTargetOK(int pid,S key){
 return studio==pid&&[studioKey isEqual:key]&&correctModel(pid,key)&&!locks[@(pid)]&&!fault;
}
static __attribute__((noinline,used)) int validPlan(int a,int b,int size,int layers){
 return (a==3||a==4)&&a==b&&size==14&&layers>=0&&layers<=16;
}
static void plans(int pid);
static void loadPlan(int pid,S key,int i,BOOL art){
 if(!planTargetOK(pid,key))return;
 NSArray *r=[NSArray arrayWithContentsOfFile:planPath(i)];
 if(r.count!=4||!validPlan(baseFace[1],[r[1]intValue],(int)[r[2]count],(int)[r[3]count])){report(@"ZZ-PLAN-001",@"此方案与当前外貌类型不匹配");return;}
 NSArray *nums=r[2],*layers=r[3];
 int old[14],next[14];
 for(int j=0;j<14;j++){
 old[j]=draftFace[slots[j]];next[j]=[nums[j]intValue];
 if(next[j]<0||next[j]>faceMax(j,baseFace[1])||fault){report(@"ZZ-PLAN-002",@"此方案含当前人物不可用的部件");return;}}
 if(art){
 U sum=0;
 for(U k=0;k<layers.count;k++){
 NSArray *row=layers[k];if(row.count!=8&&row.count!=9&&row.count!=10){report(@"ZZ-PLAN-003",@"图层记录不完整");return;}
 NSData *d=row[1];const unsigned char *q=d.bytes;
 if(!validPNG(q,d.length)){report(@"ZZ-PLAN-003",@"方案贴图读取失败");return;}
 sum+=(q[18]*256+q[19])*(q[22]*256+q[23]);
 if(sum>6291456){report(@"ZZ-PLAN-003",@"图层超出预览容量");return;}
 }}
 NSArray *prior=draftLayers;
 for(int j=0;j<14;j++)draftFace[slots[j]]=next[j];
 if(art)draftLayers=layers;
 if(!drawStudio()){
 for(int j=0;j<14;j++)draftFace[slots[j]]=old[j];
 draftLayers=prior;fault=0;drawStudio();report(@"ZZ-PLAN-004",@"未能预览，已撤回草稿变动");return;
 }
 appearance(pid,nil,nil);
}
static void plans(int pid){
 S key=studioKey;if(!planTargetOK(pid,key))return;
 nextFaceLayout=YES;
 Box b=box(@"外貌方案",@"本局可存 6 套，供同类型人物使用。保留原方案格式：五官、头发、调色及贴图；衣服和头饰另在原版服饰组选调。套用只预览，点应用才改人物。");
 for(int i=1;i<=6;i++){@autoreleasepool{
 NSArray *r=[NSArray arrayWithContentsOfFile:planPath(i)];
 BOOL occupied=r.count==4;
 S title=occupied?fmt(@"方案 %d · %@ · %lu 层",i,r[0],[r[3]count]):fmt(@"方案 %d · 空",i);
 BOOL match=occupied&&baseFace[1]==[r[1]intValue];
 item(b,title,^{
 if(!planTargetOK(pid,key))return;
 nextFaceLayout=YES;
 Box c=box(title,fmt(@"当前人物 · %@\n完整预览会替换草稿中的贴图。只用原版部件时保留现有贴图。",identity(pid)));
 if(match){
 item(c,@"预览整套方案",^{loadPlan(pid,key,i,YES);});
 item(c,@"只用原版部件和调色",^{loadPlan(pid,key,i,NO);});
 }else if(occupied)disabled(c,@"当前人物外貌类型不同");
 item(c,occupied?@"用当前草稿覆盖":@"保存当前草稿",^{
 if(!planTargetOK(pid,key)||!painted){report(@"ZZ-PLAN-005",@"请等预览就绪再保存");return;}
 nextFaceLayout=YES;
 Box d=box(occupied?@"确认覆盖外貌方案":@"保存外貌方案",title);
 item(d,@"取消",^{plans(pid);});
 item(d,@"确认保存",^{
 if(!planTargetOK(pid,key)||!painted)return;
 NSMutableArray *nums=[NSMutableArray new];
 for(int j=0;j<14;j++)[nums addObject:@(draftFace[slots[j]])];
 if(![@[identity(pid),@(baseFace[1]),nums,draftLayers?:@[]]writeToFile:planPath(i) atomically:YES]){report(@"ZZ-PLAN-006",@"方案保存失败，请检查剩余空间");return;}
 plans(pid);});finish();});
 if(occupied)item(c,@"清空此方案",^{
 nextFaceLayout=YES;Box d=box(@"确认清空方案",@"已应用到人物的外貌会保留。");
 item(d,@"取消",^{plans(pid);});
 item(d,@"确认清空",^{if(!planTargetOK(pid,key))return;
 if(![@[]writeToFile:planPath(i) atomically:YES]){report(@"ZZ-PLAN-006",@"未能清空方案");return;}plans(pid);});finish();});
 item(c,@"返回方案列表",^{plans(pid);});finish();});
 }}
 item(b,@"返回捏脸",^{appearance(pid,nil,nil);});finish();
}


static void earChange(int pid,S name){
 S key=studioKey;if(wearDisabled||!key||studio!=pid||!correctModel(pid,key)||fault)return;
 int cat=wearCat(pid);if(fault||cat<1||cat>6||(name.length&&![earCatalog(cat)containsObject:name]))return;
 S prior=draftEar;draftEar=name?:@"";
 if(!drawStudio()||(draftEar.length&&!preview.earApplied)){draftEar=prior;fault=0;drawStudio();report(@"ZZ-EAR-001",@"耳朵层或图集未通过预览核验，已恢复草稿");return;}
 Point pos=rows.contentOffset;appearance(pid,nil,nil);if(rows)rows.contentOffset=pos;
}
static S earLabel(S name){
 if(!name.length)return @"原版";
 if(name.length<4)return name;
 return [name substringFromIndex:3];
}
static void earRows(Box b,int pid){
 int cat=wearCat(pid);NSArray *names=wearDisabled?@[]:earCatalog(cat);if(wearDisabled||fault||!names.count){fault=0;disabled(b,@"耳朵 · 原版（款位未就绪）");return;}
 NSMutableArray *choices=[NSMutableArray arrayWithArray:@[@""]];for(U i=0;i<names.count;i++)[choices addObject:names[i]];
 int n=(int)choices.count,pos=0;for(int i=1;i<n;i++)if([choices[i]isEqual:draftEar])pos=i;
 double arrow=smaller(46,span*.2);S shown=pos?earLabel(choices[pos]):@"原版";
 rowButton(@"‹",0,arrow,^{earChange(pid,choices[(pos+n-1)%n]);});
 rowButton(fmt(@"耳朵 %@ %@",shown,earExpanded?@"▴":@"▾"),arrow+4,span-2*arrow-8,^{Point p=rows.contentOffset;earExpanded=!earExpanded;earFirst=pos/8*8;appearance(pid,nil,nil);if(rows)rows.contentOffset=p;});
 rowButton(@"›",span-arrow,arrow,^{earChange(pid,choices[(pos+1)%n]);});y+=48;
 if(!earExpanded)return;int start=earFirst;if(start>=n)start=0;
 for(int i=start;i<start+8&&i<n;i++){S choice=choices[i];item(b,fmt(@"%@%@",[choice isEqual:draftEar]?@"● ":@"",earLabel(choice)),^{earChange(pid,choice);});}
 if(start>0)rowButton(@"前八项",0,span/2-3,^{Point p=rows.contentOffset;earFirst=start-8;appearance(pid,nil,nil);if(rows)rows.contentOffset=p;});
 if(start+8<n)rowButton(@"后八项",span/2+3,span/2-3,^{Point p=rows.contentOffset;earFirst=start+8;appearance(pid,nil,nil);if(rows)rows.contentOffset=p;});
 if(start>0||start+8<n)y+=48;
}
static void wearChange(int pid,int index,int value){
 S key=studioKey;if(!key||studio!=pid||!correctModel(pid,key)||wearDisabled||!wearValid(draftWear)||wearCat(pid)!=[draftWear[0]intValue]||fault)return;
 NSMutableArray *next=[NSMutableArray new];for(int j=0;j<9;j++){
 BOOL reset=(index==-1&&j>=2&&j<=4)||(index==-2&&j>=6);
 [next addObject:reset?wearDefault([draftWear[0]intValue])[j]:j==index?@(value):draftWear[j]];
 }
 if(!wearValid(next))return;NSArray *before=draftWear;draftWear=next;
 if(!drawStudio()){draftWear=before;fault=0;drawStudio();report(@"ZZ-WEAR-001",@"原版服饰预览条件未满足，已恢复草稿；未改人物资料");return;}
 Point pos=rows.contentOffset;appearance(pid,nil,nil);if(rows)rows.contentOffset=pos;
}
static void wearColorRow(int pid,S label,int index,int max){
 int value=[draftWear[index]intValue];double w=smaller(82,span*.32);caption(rows,label,(Rect){0,y,span-w-4,38},15,0xffdb91);
 UIButton *digit=button(rows,fmt(@"%d",value),(Rect){span-w,y,w,38},@selector(selectRow:));push(digit,^{ask(label,fmt(@"0 至 %d",max),fmt(@"%d",value),YES,^(S s){int v=number(s,0,max);if(v>=0)wearChange(pid,index,v);});});
 UISlider *slider=[UISlider new];slider.frame=(Rect){4,y+39,span-8,40};slider.minimumValue=0;slider.maximumValue=max;slider.value=value;slider.continuous=YES;
 slider.minimumTrackTintColor=ink(0xe9b56a,1);slider.maximumTrackTintColor=ink(0x916253,1);slider.thumbTintColor=ink(0xffe6bc,1);
 __weak UISlider *weak=slider;long ticket=generation;slider.tag=actions.count;[actions addObject:[^{UISlider *v=weak;if(!v||ticket!=generation)return;
 if(slideEnded){wearChange(pid,index,(int)(v.value+.5f));return;}
 if(studio!=pid||!correctModel(pid,studioKey)||wearDisabled||!wearValid(draftWear)||fault)return;
 int value0=(int)(v.value+.5f);if(value0==[draftWear[index]intValue])return;
 NSMutableArray *next=[NSMutableArray new];for(int j=0;j<9;j++)[next addObject:j==index?@(value0):draftWear[j]];
 NSArray *prior=draftWear;draftWear=next;if(!drawStudio()){draftWear=prior;v.value=[prior[index]intValue];fault=0;drawStudio();}[digit setTitle:fmt(@"%d",[draftWear[index]intValue]) forState:0];} copy]];
 [slider addTarget:controller action:@selector(selectRow:) forControlEvents:4096];[slider addTarget:controller action:@selector(slideEnd:) forControlEvents:448];[rows addSubview:slider];y+=84;
}

static void uniformPage(int pid);
static void uniformResetDraft(int pid,int cat,S key){
 savedWear=wearSaved(key);baseWear=draftWear=effectiveWear(pid,cat,key)?:wearDefault(cat);
 fault=0;painted=NO;drawStudio();fault=0;
}
static void uniformPage(int pid){
 if(studio!=pid||!correctModel(pid,studioKey)||fault)return;
 P p=person(pid);int job0=val(p,"get_job"),group=val(p,"get_pjob"),cat=wearCat(pid);
 NSArray *look=draftWear,*all=uniformRules();S key=studioKey;
 if(fault||!wearValid(look))return;
 int officer=officerKind(job0);NSArray *oldPersonal=wearSaved(key);BOOL hasPersonal=personalWear(cat,key)!=nil;
 Box b=box(@"官职与身份制服",fmt(@"%@ · %@\n个人特别设置 > 具体官职 > 文官/武官大类 > 身份制服 > 原版。\n规则仅同体型；个人指定款不受全局制服覆盖。",nameOf(pid),jobOf(p)));
 item(b,@"返回捏脸",^{appearance(pid,nil,nil);});
 if(wearSelected(look))item(b,@"设为个人特别设置",^{
 Box q=box(@"个人特别设置",@"将当前衣服、头饰及颜色保存为个人优先搭配，不涉及耳朵或 PNG。");
 item(q,@"返回",^{uniformPage(pid);});
 item(q,@"确认",^{
 if(studio!=pid||![key isEqual:speechKey(pid)]||p!=person(pid)||wearCat(pid)!=cat||![wearSaved(key)isEqual:oldPersonal]||![draftWear isEqual:look]||!painted||!preview.wearSrc||fault){report(@"ZZ-UNI-03",@"人物、衣饰预览或个人规则已变化");return;}
 if(!persistWear(key,look)){report(@"ZZ-UNI-02",@"个人衣饰未能回读");return;}
 uniformResetDraft(pid,cat,key);uniformPage(pid);
 });finish();});
 if(hasPersonal)item(b,@"取消个人特别设置（恢复制服或原版）",^{
 Box q=box(@"取消个人特别设置",@"清除本人体型衣饰优先搭配，依官职、文武、身份或原版显示。不移除其他外貌。");
 item(q,@"返回",^{uniformPage(pid);});
 item(q,@"确认",^{
 if(studio!=pid||![key isEqual:speechKey(pid)]||p!=person(pid)||wearCat(pid)!=cat||![wearSaved(key)isEqual:oldPersonal]||fault){report(@"ZZ-UNI-03",@"人物或个人规则已变化");return;}
 if(!persistWear(key,@[])){report(@"ZZ-UNI-02",@"个人衣饰未能回读");return;}
 uniformResetDraft(pid,cat,key);uniformPage(pid);
 });finish();});
 const int order[]={1,2,0};for(int k=0;k<3;k++){int mode=order[k];
 int target=mode==1?job0:mode==2?officer:outfitGroup(job0,group);if(mode&&target<=0)continue;
 S title=mode==1?fmt(@"官职 · %@ #%d",job(target),target):mode==2?(target==1?@"大类 · 文官（文人）":@"大类 · 武官（武将）"):fmt(@"身份 · %@ #%d",target==-100?@"布衣":target==-101?@"女帝":target==13?@"皇嗣":target?pjob(target):@"无副身份在职者",group);
 NSMutableArray *rest=[NSMutableArray new];
 for(U i=0;i<all.count;i++){NSArray *v=all[i];if(v.count==3&&[v[0]intValue]==mode&&[v[1]intValue]==target&&[v[2][0]intValue]==cat)continue;[rest addObject:v];}
 for(int clear=0;clear<=1;clear++){
 if(clear?rest.count==all.count:!wearSelected(look))continue;
 S label=fmt(@"%@ · %@",clear?@"取消":@"设为",title);
 item(b,label,^{
 Box q=box(label,fmt(@"%@ · 仅同体型。离开捏脸后生效。",clear?@"移除此规则":fmt(@"衣服 %@　头饰 %@",look[1],look[5])));
 item(q,@"返回",^{uniformPage(pid);});
 item(q,@"确认",^{
 if(studio!=pid||![key isEqual:speechKey(pid)]||p!=person(pid)||wearCat(pid)!=cat||val(p,"get_job")!=job0||val(p,"get_pjob")!=group||(mode==2&&officerKind(job0)!=target)||![uniformRules()isEqual:all]||fault){report(@"ZZ-UNI-01",@"人物或规则已变化");return;}
 if(!clear)[rest addObject:@[@(mode),@(target),look]];
 privateSet(setting(@"ZZUniform"),rest);styleDirty=YES;
 if(fault||![uniformRules()isEqual:rest]){report(@"ZZ-UNI-02",@"制服未能回读");return;}
 // A draft used to define a global rule is not automatically a personal edit.
 // Re-resolve clothing; explicit personal settings keep priority.
 if(!clear||!wearDraftChanged())uniformResetDraft(pid,cat,key);uniformPage(pid);
 });finish();});
 }}
 finish();
}

static void wearRows(Box b,int pid){
 int cat=[draftWear[0]intValue];if(wearDisabled||!wearValid(draftWear)){disabled(b,@"原版服饰未就绪");return;}
 for(int k=0;k<2;k++){
 int field0=k?5:1,value=[draftWear[field0]intValue],count=0,position=0;const WearStyle *a=wearChoices[cat-1][k];
 NSMutableArray *choices=[NSMutableArray new];for(int j=0;j<52&&a[j].id>=0;j++){[choices addObject:@(a[j].id)];if(a[j].id==value)position=count;count++;}
 S label=k?@"头饰":@"衣服",valueLabel=value<0?@"未识别":fmt(@"#%d",value);double arrow=smaller(46,span*.2);
 rowButton(@"‹",0,arrow,^{wearChange(pid,field0,[choices[(position+count-1)%count]intValue]);});
 rowButton(fmt(@"%@ %@ %@",label,valueLabel,wearExpanded==k?@"▴":@"▾"),arrow+4,span-2*arrow-8,^{Point pos=rows.contentOffset;wearExpanded=wearExpanded==k?-1:k;wearFirst=position/10*10;appearance(pid,nil,nil);if(rows)rows.contentOffset=pos;});
 rowButton(@"›",span-arrow,arrow,^{wearChange(pid,field0,[choices[(position+1)%count]intValue]);});y+=48;
 if(wearExpanded!=k)continue;double cell=(span-16)/5;int start=wearFirst;if(start>=count)start=0;
 for(int j=0;j<10&&start+j<count;j++){int v=[choices[start+j]intValue];S title=v<0?@"—":fmt(@"%@%d",v==value?@"●":@"",v);rowButton(title,(cell+4)*(j%5),cell,^{wearChange(pid,field0,v);});if(j%5==4||start+j==count-1)y+=47;}
 if(start>0)rowButton(@"前十项",0,span/2-3,^{Point pos=rows.contentOffset;wearFirst=start-10;appearance(pid,nil,nil);if(rows)rows.contentOffset=pos;});
 if(start+10<count)rowButton(@"后十项",span/2+3,span/2-3,^{Point pos=rows.contentOffset;wearFirst=start+10;appearance(pid,nil,nil);if(rows)rows.contentOffset=pos;});
 if(start>0||start+10<count)y+=48;
 if(!wearMask(cat,k,value)){disabled(b,@"当前部件未识别，可点编号选款");continue;}
 int color=field0+1;
 wearColorRow(pid,fmt(@"%@色相",label),color,359);
 wearColorRow(pid,fmt(@"%@饱和度",label),color+1,119);
 wearColorRow(pid,fmt(@"%@明度",label),color+2,159);
 item(b,k?@"恢复头饰原色":@"恢复衣服原色",^{wearChange(pid,k?-2:-1,0);});
 }
}
// Native front/back styles have separate indices, but one common HSV tuple [16..18].
static BOOL hairColorTuple(NSArray *r){
 if(![r isKindOfClass:[NSArray class]]||(r.count!=8&&r.count!=10))return NO;
 for(int j=5;j<=7;j++)if(![r[j]isKindOfClass:[NSNumber class]]||![r[j]isEqual:@([r[j]intValue])])return NO;
 int h=[r[5]intValue],s=[r[6]intValue],v=[r[7]intValue];
 return (h>=0&&h<=255&&s>=0&&s<=255&&v>=0&&v<=255)||
 (h>=1000&&h<=1360&&s>=0&&s<=360&&v>=0&&v<=200)||
 (h>=2000&&h<=2360&&s>=0&&s<=360&&v>=0&&v<=200);
}
static void syncHairColors(int pid){
 S key=studioKey;
 if(studio!=pid||!key||!correctModel(pid,key)||fault)return;
 NSArray *old=draftLayers;int front=-1,back=-1;
 if(old.count>16)return;
 for(int j=0;j<(int)old.count;j++){
 NSArray *r=old[j];if(![r isKindOfClass:[NSArray class]]||!r.count)return;
 int part=nativePart(r[0]);if(part!=Front&&part!=Back)continue;
 if(!visibleLayer(r))continue;
 int *found=part==Front?&front:&back;
 if(*found>=0||!hairColorTuple(r)){note(@"前后发图层存在重复或颜色数据异常，未修改。",^{appearance(pid,nil,nil);});return;}
 *found=j;
 }
 Point pos=rows.contentOffset;BOOL both=front>=0&&back>=0;
 if(both){
 NSArray *f=old[front],*b=old[back];NSMutableArray *row=[NSMutableArray new],*next=[NSMutableArray new];
 for(int j=0;j<(int)b.count;j++)[row addObject:j>=5&&j<=7?f[j]:b[j]];
 for(int j=0;j<(int)old.count;j++)[next addObject:j==back?[row copy]:old[j]];
 draftLayers=[next copy];
 }
 // Re-render both native hair sprites through the existing shared-HSV preview.
 // For a pair of imported, visible replacement PNG layers only, the rear layer's color tuple follows front.
 BOOL ok=drawStudio();
 if(ok&&both)ok=preview.pid==pid&&preview.nodes[front]&&preview.nodes[back]&&existsUnity(managed(preview.nodes[front]))&&existsUnity(managed(preview.nodes[back]))&&!fault;
 if(!ok||fault){draftLayers=old;fault=0;drawStudio();report(@"ZZ-HAIR-001",@"前后发预览未就绪，已恢复原草稿");return;}
 appearance(pid,nil,nil);if(rows)rows.contentOffset=pos;
 if(legend)legend.text=both?@"前后发贴图 HSV 已同步，点应用保存":(front>=0||back>=0?@"原版共用 HSV，单独的 PNG 未改动":@"原版前后发共同 HSV 已刷新");
}
static void o123preview(int pid);
static void parts127(int pid);
static S o124revived(int pid);
static void appearance(int pid,NSArray *original,S who){
 if(!permit())return;
 P p=person(pid);S nm=nameOf(pid);
 if(!p||fault||(who&&![who isEqual:nm])){report(@"ZZ-FACE-001",@"人物已变化");return;}
 P a=faceOf(pid);
 if(!a&&!fault){call(dns,0,"checkface",1,(P[]){&pid});a=faceOf(pid);}
 int *f=ints(a,19);
 if(!f||fault){report(@"ZZ-FACE-001",@"未找到可验证的原版外貌记录");return;}
 int capacity=ints(a,46)?42:14;
 if(studio&&studio==pid&&capacity<studioSlotCount){report(@"ZZ-FACE-002",@"原版外貌记录长度已变化，请取消并重新打开");return;}
 if(studio&&studio==pid)capacity=studioSlotCount;
 NSMutableArray *start=[NSMutableArray new];[start addObject:@(f[1])];
 for(int i=0;i<capacity;i++)[start addObject:@(f[slots[i]])];
 if(studio&&pid==studio)original=lastFace;
 NSArray *base=original?:start;
 faceID=pid;faceName=nm;lastFace=base;
 NSArray *labels=@[@"脸型",@"眉形",@"眼形",@"嘴形",@"前发",@"后发",@"肤色饱和度",@"肤色明度",@"眼睛色相",@"眼睛饱和度",@"眼睛明度",@"头发色相",@"头发饱和度",@"头发明度",
 @"衣服款式",@"衣服色相",@"衣服饱和度",@"衣服明度",@"衣服款式",@"衣服色相",@"衣服饱和度",@"衣服明度",
 @"衣服款式",@"衣服色相",@"衣服饱和度",@"衣服明度",@"衣服款式",@"衣服色相",@"衣服饱和度",@"衣服明度",
 @"衣服款式",@"衣服色相",@"衣服饱和度",@"衣服明度",@"头饰款式",@"头饰色相",@"头饰款式",@"头饰色相",@"头饰款式",@"头饰色相",@"头饰款式",@"头饰色相"];
 if(!original){expanded=-1;firstChoice=0;wearMenu=-1;}
 P root=field("root0");
 if(root&&(!find("Canvas1/info")||infoID(root)!=pid))invoke(root,"showinfo",1,(P[]){&pid});
 if(!root||fault||infoID(root)!=pid){report(@"ZZ-FACE-006",@"未能打开该人物立绘");return;}
 if(!studio){
 S k=speechKey(pid);if(!k||fault)return;
 savedLayers=layersOf(k);draftLayers=savedLayers;studioKey=k;
 int cat=wearCat(pid);savedWear=wearSaved(k);baseWear=effectiveWear(pid,cat,k)?:wearDefault(cat);draftWear=baseWear;wearExpanded=-1;fault=0;
 savedEar=earSaved(k,cat);baseEar=draftEar=savedEar;earExpanded=NO;earFirst=0;
 studioSlotCount=capacity;
 for(int j=0;j<studioFaceLength();j++)baseFace[j]=draftFace[j]=f[j];
 studio=pid;painted=NO;
 }
 if(studio!=pid){cancelStudio();return;}
 remember(^{appearance(pid,base,nm);},king());editorPID=pid;editorKey=speechKey(pid);
 nextFaceLayout=YES;
 if(mode127){parts127(pid);return;}
 Box b=box(@"捏脸工坊",fmt(@"%@ · #%d　点应用保存，取消或收起放弃草稿",nm,pid));
 if(!painted&&!drawStudio())fault=0;
 if(pid!=king()&&o124adult(wearCat(pid))&&!fault)item(b,@"预览外貌名单",^{o123preview(pid);});
 if(pid!=king()||locks[@(pid)])item(b,lockMode(locks[@(pid)])==2?@"驻颜 · 重返十八岁中":locks[@(pid)]?@"驻颜 · 已开启":@"驻颜",^{
 if(draftLayers!=savedLayers||wearDraftChanged()||earDraftChanged()){note(@"请先应用或取消贴图、耳朵或服饰草稿，再进入驻颜。",^{appearance(pid,nil,nil);});return;}
 for(int j=0;j<studioSlotCount;j++)if(baseFace[slots[j]]!=draftFace[slots[j]]){note(@"请先应用或取消捏脸草稿，再进入驻颜。",^{appearance(pid,nil,nil);});return;}
 leaveStudio();freezePanel(pid);});
 if(!locks[@(pid)])item(b,@"外貌方案 · 保存与套用",^{plans(pid);});
 item(b,@"贴图与饰品 · 导入 PNG",^{wardrobe(pid);});
 if(locks[@(pid)])disabled(b,@"驻颜已开启。主动应用五官或发色修改后更新锁定样貌；年龄不变，衣饰和贴图独立。");
 int first=0,last=14;
 for(int i=first;i<last;i++){
 if(i==6)earRows(b,pid);
 if(i==6){item(b,@"前后发同色",^{syncHairColors(pid);});wearRows(b,pid);item(b,@"官职与身份制服",^{uniformPage(pid);});}
 int value=draftFace[slots[i]],max=faceMax(i,f[1]);S label=labels[i];
 if(fault||max<0||max>5000||value<0||value>max){disabled(b,fmt(@"%@　%d",label,value));fault=0;continue;}
 if(!faceChoice(i)){
 double w=smaller(82,span*.32);
 caption(rows,label,(Rect){0,y,span-w-4,38},15,0xffdb91);
 UIButton *edit=button(rows,fmt(@"%d",value),(Rect){span-w,y,w,38},@selector(selectRow:));
 __weak UIButton *digit=edit;
 __block int current=value;__block double next=0;long ticket=generation;
 push(edit,^{
 Point pos=rows.contentOffset;
 ask(label,fmt(@"输入 0 至 %d，当前 %d",max,current),fmt(@"%d",current),YES,^(S s){
 int v=number(s,0,max);if(v<0){note(@"数值超出范围",^{appearance(pid,base,nm);});return;}
 faceChange(pid,base,nm,i,current,v);if(rows)rows.contentOffset=pos;
 });
 });
 UISlider *slider=[UISlider new];slider.frame=(Rect){4,y+39,span-8,40};
 slider.minimumValue=0;slider.maximumValue=max;slider.value=value;slider.continuous=YES;
 slider.minimumTrackTintColor=ink(0xe9b56a,1);slider.maximumTrackTintColor=ink(0x916253,1);slider.thumbTintColor=ink(0xffe6bc,1);
 __weak UISlider *weak=slider;
 slider.tag=actions.count;Action action=^{UISlider *control=weak;if(!control)return;
 if(ticket!=generation)return;
 int v=(int)(control.value+.5f);
 [digit setTitle:fmt(@"%d",v) forState:0];
 double now=[NSDate.date timeIntervalSinceReferenceDate];
 if(v==current||(!slideEnded&&now<next))return;
 next=now+.075;
 if(colorWrite(pid,base,nm,i,current,v,YES))current=v;
 else {control.value=current;[digit setTitle:fmt(@"%d",current) forState:0];}
 };
 [actions addObject:[action copy]];[slider addTarget:controller action:@selector(selectRow:) forControlEvents:4096];
 [slider addTarget:controller action:@selector(slideEnd:) forControlEvents:448];
 [rows addSubview:slider];y+=84;continue;
 }
 double arrow=smaller(46,span*.2);
 rowButton(@"‹",0,arrow,^{int v=rotateChoice(value,-1,max);if(expanded==i)firstChoice=v/10*10;faceChange(pid,base,nm,i,value,v);});
 rowButton(fmt(@"%@  %d  %@",label,value,expanded==i?@"▴":@"▾"),arrow+4,span-2*arrow-8,^{
 Point pos=rows.contentOffset;expanded=expanded==i?-1:i;firstChoice=value/10*10;appearance(pid,base,nm);if(rows)rows.contentOffset=pos;
 });
 rowButton(@"›",span-arrow,arrow,^{int v=rotateChoice(value,1,max);if(expanded==i)firstChoice=v/10*10;faceChange(pid,base,nm,i,value,v);});
 y+=48;
 if(expanded==i){
 double cell=(span-16)/5;int start=firstChoice;
 for(int j=0;j<10&&start+j<=max;j++){
 int v=start+j;
 rowButton(fmt(v==value?@"●%d":@"%d",v),(cell+4)*(j%5),cell,^{faceChange(pid,base,nm,i,value,v);});
 if(j%5==4||v==max)y+=47;
 }
 if(start>0)rowButton(@"前十项",0,span/2-3,^{Point pt=rows.contentOffset;firstChoice=start-10;appearance(pid,base,nm);if(rows)rows.contentOffset=pt;});
 if(start+10<=max)rowButton(@"后十项",span/2+3,span/2-3,^{Point pt=rows.contentOffset;firstChoice=start+10;appearance(pid,base,nm);if(rows)rows.contentOffset=pt;});
 if(start>0||start+10<=max)y+=48;
 item(b,fmt(@"恢复%@ · %d",label,[base[i+1]intValue]),^{faceChange(pid,base,nm,i,value,[base[i+1]intValue]);});
 }
 }

 item(b,@"应用并查看原版人物立绘",^{applyStudio();});
 item(b,@"恢复本次进入时的外貌",^{NSArray *prior=draftWear;draftWear=baseWear;if(!colorWrite(pid,base,nm,-1,0,0,NO)){draftWear=prior;fault=0;drawStudio();}});
 item(b,@"取消并返回",^{cancelStudio();});finish();
}
static void pairPage(int a,int b);
static int signedBond(S text){
 BOOL neg=[text hasPrefix:@"-"];S rest=neg?[text substringFromIndex:1]:text;
 int x=number(rest,0,neg?30:100);return x<0?-1000:neg?-x:x;
}
static BOOL setBond(P p,P q,int a,int b,int goal){
 if(a==b||a==king()||b==king()||goal< -30||goal>100||fault)return NO;
 unsigned char init=1,no=0;int id0=b,v=goal;
 invoke(p,"setloyalty",4,(P[]){&id0,&v,&init,&no});
 int read=rel(p,"getloyalty",b);
 if(fault)return NO;
 if(read==goal)return YES;
 if(!has(p,6)||fault)return NO;
 P f=dataOf(p,"loyalty"),r=dataOf(q,"reloyalty");
 if(!f||!r||rel(f,"get_Item",b)!=read||rel(r,"get_Item",a)!=read||fault)return NO;
 invoke(f,"set_Item",2,(P[]){&b,&goal});invoke(r,"set_Item",2,(P[]){&a,&goal});
 return !fault&&rel(p,"getloyalty",b)==goal&&rel(r,"get_Item",a)==goal&&!fault;
}
static void bondEdit(int a,int b,int dir,int x,int y){
 S ka=speechKey(a),kb=speechKey(b);if(!ka||!kb||fault)return;
 S names=dir==2?fmt(@"%@ ↔ %@",identity(a),identity(b)):fmt(@"%@ → %@",identity(dir?b:a),identity(dir?a:b));
 ask(@"人际好感",fmt(@"%@　输入 -30 至 100",names),fmt(@"%d",dir==1?y:x),NO,^(S t){
 int value=signedBond(t);if(value< -30){note(@"范围为 -30 至 100",^{pairPage(a,b);});return;}
 int f=dir==1?x:value,g=dir==0?y:value;
 Box c=box(@"核对好感",fmt(@"%@ → %@　%d → %d\n%@ → %@　%d → %d",identity(a),identity(b),x,f,identity(b),identity(a),y,g));
 item(c,@"取消",^{pairPage(a,b);});
 item(c,@"确认",^{
 if(!permit())return;
 P p=person(a),q=person(b);int e=king();
 if(!p||!q||e==a||e==b||a==b||![ka isEqual:speechKey(a)]||![kb isEqual:speechKey(b)]||rel(p,"getloyalty",b)!=x||rel(q,"getloyalty",a)!=y||fault){report(@"ZZ-REL-004",@"人物或好感已变化");return;}
 int loveA=rel(p,"getlove",b),loveB=rel(q,"getlove",a),loA=rel(p,"getloyalty",e),loB=rel(q,"getloyalty",e);
 if(fault)return;
 BOOL ok=(x==f||setBond(p,q,a,b,f))&&(y==g||setBond(q,p,b,a,g));
 if(!ok||rel(p,"getloyalty",b)!=f||rel(q,"getloyalty",a)!=g||rel(p,"getlove",b)!=loveA||rel(q,"getlove",a)!=loveB||rel(p,"getloyalty",e)!=loA||rel(q,"getloyalty",e)!=loB||fault){
 fault=0;if(x!=f)setBond(p,q,a,b,x);fault=0;if(y!=g)setBond(q,p,b,a,y);
 report(@"ZZ-REL-005",@"回读异常，已尝试恢复两人的原值");return;}
 pairPage(a,b);
 });finish();
 });
}

static void relationEdit(int a,int b,int dir,int x,int y,S na,S nb){
 int from=dir==1?b:a,to=dir==1?a:b;
 S label=dir==2?fmt(@"%@ ↔ %@",na,nb):fmt(@"%@ → %@",dir?nb:na,dir?na:nb);
 ask(@"设置爱意",fmt(@"%@　输入 0 至 100",label),@"",YES,^(S s){
 int v=number(s,0,100);
 if(v<0){note(@"超出范围",^{pairPage(a,b);});return;}
 Box box0=box(@"确认爱意",fmt(@"%@\n%@  #%d → %@  #%d　%d → %d\n%@  #%d → %@  #%d　%d → %d",label,na,a,nb,b,x,dir==1?x:v,nb,b,na,a,y,dir==0?y:v));
 item(box0,@"确认修改",^{
 if(!permit())return;
 P pa=person(a),pb=person(b);
 if(!pa||!pb||a==king()||b==king()||![na isEqual:nameOf(a)]||![nb isEqual:nameOf(b)]||rel(pa,"getlove",b)!=x||rel(pb,"getlove",a)!=y||fault){report(@"ZZ-REL-002",@"人物或关系发生变化，请重新选择");return;}
 int src=from,dst=to,z=v;
 invoke(dir==1?pb:pa,"setlove",2,(P[]){&dst,&z});
 if(dir==2&&!fault)invoke(pb,"setlove",2,(P[]){&src,&z});
 if(fault||rel(pa,"getlove",b)!=(dir==1?x:v)||rel(pb,"getlove",a)!=(dir==0?y:v)||fault){
 int prev=x,next=y,forward=b;fault=0;invoke(pa,"setlove",2,(P[]){&forward,&prev});
 fault=0;int back=a;invoke(pb,"setlove",2,(P[]){&back,&next});report(@"ZZ-REL-003",@"回读不一致，已尝试恢复，请核对双方");return;}
 pairPage(a,b);
 });
 item(box0,@"取消",^{pairPage(a,b);});finish();
 });
}
static void pairPage(int a,int b){
 if(!permit())return;
 P pa=person(a),pb=person(b);S na=nameOf(a),nb=nameOf(b);
 if(!pa||!pb||a==b||a==king()||b==king()||fault){report(@"ZZ-REL-001",@"请选择两名不同的存活 NPC");return;}
 int x=rel(pa,"getlove",b),y=rel(pb,"getlove",a);
 if(fault){report(@"ZZ-REL-001",@"未能读取双向爱意");return;}
 remember(^{pairPage(a,b);},king());
 int u=rel(pa,"getloyalty",b),v=rel(pb,"getloyalty",a);
 BOOL bonds=!fault&&u>=-30&&u<=100&&v>=-30&&v<=100;fault=0;
 S text=fmt(@"%@ → %@　爱意 %d\n%@ → %@　爱意 %d",identity(a),identity(b),x,identity(b),identity(a),y);
 if(bonds)text=fmt(@"%@\n%@ → %@　好感 %d\n%@ → %@　好感 %d\n好感取两名 NPC 之间的原版关系值，与对女帝的忠诚分开。",text,na,nb,u,nb,na,v);
 Box box0=box(@"双向关系",text);
 NSArray *titles=@[fmt(@"%@ → %@",na,nb),fmt(@"%@ → %@",nb,na),@"双向设为同一数值"];
 for(int i=0;i<3;i++)item(box0,fmt(@"爱意 · %@",titles[i]),^{relationEdit(a,b,i,x,y,na,nb);});
 if(bonds)for(int i=0;i<3;i++)item(box0,fmt(@"好感 · %@",titles[i]),^{bondEdit(a,b,i,u,v);});
 item(box0,@"返回人物",^{card(a);});finish();
}
static void pickOther(int pid,S filter,int page){
 if(!permit())return;
 P source=person(pid);if(!source||pid==king()||fault){report(@"ZZ-REL-001",@"当前人物尚未确认");return;}
 remember(^{pickOther(pid,filter,page);},king());
 NSArray *all=ids();int n=0;Box b=box(@"选择另一人",fmt(@"从 %@  #%d 查看双向好感与爱意",nameOf(pid),pid));
 item(b,@"搜索姓名或编号",^{ask(@"查找另一人",@"输入姓名或编号",@"",NO,^(S s){pickOther(pid,s,0);});});
 for(U i=0;i<all.count&&!fault;i++){
 int other=[all[i]intValue];if(other==pid)continue;
 S nm=nameOf(other);if(filter.length&&![nm containsString:filter]&&![fmt(@"%d",other)isEqual:filter])continue;
 if(n++<page*8)continue;if(n>page*8+8)break;
 P target=person(other);if(!target||fault){report(@"ZZ-REL-001",@"人物名册数据已变化，请重新选择");return;}
 int forward=rel(source,"getloyalty",other);BOOL fOK=!fault&&forward>=-30&&forward<=100;fault=0;
 int backward=rel(target,"getloyalty",pid);BOOL bOK=!fault&&backward>=-30&&backward<=100;fault=0;
 item(b,fmt(@"%@  #%d",nm,other),^{pairPage(pid,other);});
 S fText=fOK?fmt(@"%d",forward):@"未确认",bText=bOK?fmt(@"%d",backward):@"未确认";
 caption(rows,fmt(@"#%d → #%d 好感 %@　#%d → #%d 好感 %@",pid,other,fText,other,pid,bText),(Rect){0,y-3,span,28},14,0xffdb91);y+=29;
 }
 if(page)item(b,@"上一页",^{pickOther(pid,filter,page-1);});
 if(n>page*8+8)item(b,@"下一页",^{pickOther(pid,filter,page+1);});
 if(!n)disabled(b,@"无匹配人物");
 item(b,@"返回人物",^{card(pid);});finish();
}
static NSMutableDictionary *sceneIndex;
static S readLine(P af,S key){
 P k=string_new(key.UTF8String);
 if(!boolean(invoke(af,"ContainsKey",1,(P[]){k})))return nil;
 return asText(invoke(af,"get_Item",1,(P[]){k}));
}
static BOOL writeLine(P af,S key,S text){
 sceneIndex=nil;
 invoke(af,"set_Item",2,(P[]){string_new(key.UTF8String),string_new(text.UTF8String)});
 return !fault&&[readLine(af,key)isEqual:text];
}
static NSArray *lineEdits(void){return privateArray(setting(@"ZZLines189"))?:@[];}
static NSArray *savedEdit(S key){
 NSArray *a=lineEdits();for(U i=0;i<a.count;i++){NSArray *r=a[i];if(r.count==3&&[r[0]isEqual:key])return r;}return nil;
}
static void restoreEdits(void){
 NSArray *a=lineEdits();if(!a.count)return;
 P af=field("af");if(!af)return;
 for(U i=0;i<a.count&&!fault;i++){
 NSArray *r=a[i];if(r.count==3&&[readLine(af,r[0])isEqual:r[1]])writeLine(af,r[0],r[2]);
 }
}
static const struct {const char *key;int mask;} entries[]={
#include "scenesG.h"
};
static NSArray *scenes(void){
 return @[@"全部原句",@"聊天与教导",@"召见与问候",@"宴会与邀约",@"出行交谈",@"调情",@"宠幸",@"赏赐",@"斥责",@"升职",@"贬职",@"在场人物反应",@"其他互动",@"其他原句"];
}
static BOOL matches(int scene,int mask){return !scene||(scene>0&&scene<=13&&(mask&(1<<(scene-1))));}
static int globalScene;
static void dialogue(S query,int page,BOOL edited);
static void globalDirectory(void){
 if(!permit())return;
 remember(^{globalDirectory();},king());
 Box b=box(@"全局对话",@"改动原版共用台词。只想改某个人，请从名册进入人物对话。");
 item(b,@"仅看已修改",^{globalScene=0;dialogue(@"",0,YES);});
 NSArray *names=scenes();
 for(int j=0;j<(int)names.count;j++)item(b,names[j],^{globalScene=j;dialogue(@"",0,NO);});
 item(b,@"返回奏折",^{home();});finish();
}
static void linePage(S key,S query,int page,BOOL edited){
 if(!permit())return;
 remember(^{linePage(key,query,page,edited);},king());
 S now=readLine(field("af"),key);NSArray *prior=savedEdit(key);
 if(!now||fault){report(@"ZZ-TEXT-001",@"原版台词不可用");return;}
 S original=prior?prior[1]:now;
 Box b=box(key,fmt(@"原句\n%@\n\n当前\n%@",original,now));
 void (^save)(S)=^(S replacement){
 if(!permit())return;
 P af=field("af");
 if(![now isEqual:readLine(af,key)]||fault||(prior&&![now isEqual:prior[2]]&&![now isEqual:original])){report(@"ZZ-TEXT-002",@"语言或台词已变化，请重新选择");return;}
 if(!replacement.length||[replacement containsString:@"%"]||[replacement containsString:@"["]||replacement.length>160||[replacement containsString:@"<"]||[replacement containsString:@">"]||[replacement containsString:@"{"]||[replacement containsString:@"}"]){note(@"请使用 1 至 160 字的纯文本",^{linePage(key,query,page,edited);});return;}
 if(!writeLine(af,key,replacement)){report(@"ZZ-TEXT-003",@"台词回读失败");return;}
 NSMutableArray *a=[NSMutableArray arrayWithArray:lineEdits()];if(prior)[a removeObject:prior];
 if(![replacement isEqual:original])[a addObject:@[key,original,replacement]];
 privateSet(setting(@"ZZLines189"),a);
 linePage(key,query,page,edited);
 };
 item(b,@"编辑台词",^{ask(@"编辑台词",@"修改此句的全部引用，下次触发时生效。最多 160 字。",now,NO,save);});
 if(prior)item(b,@"恢复原句",^{save(original);});
 item(b,@"返回目录",^{dialogue(query,page,edited);});finish();
}
static void dialogue(S query,int page,BOOL edited){
 if(!permit())return;
 P af=field("af");if(!af){report(@"ZZ-TEXT-001",@"文本表未加载");return;}
 remember(^{dialogue(query,page,edited);},king());

 Box b=box(scenes()[globalScene],fmt(@"全局台词 · 第 %d 页　已修改 %lu 句\n同一句的所有引用共用改稿，保存在本机。仅开放纯文本。",page+1,lineEdits().count));
 item(b,@"返回全局场景",^{globalDirectory();});
 item(b,@"按内容或编号搜索",^{ask(@"查找台词",@"输入台词片段或编号",@"",NO,^(S q){dialogue(q,0,NO);});});
 item(b,edited?@"全部台词":@"仅看已修改",^{dialogue(@"",0,!edited);});
 int n=0;
 for(U i=0;i<sizeof(entries)/sizeof(entries[0]);i++){@autoreleasepool{
 if(!matches(globalScene,entries[i].mask))continue;S key=asText(string_new(entries[i].key));if(edited&&!savedEdit(key))continue;
 S text=readLine(af,key);if(fault){report(@"ZZ-TEXT-001",@"读取台词失败");return;}
 if(!text.length||text.length>160||[text containsString:@"<"]||[text containsString:@">"]||[text containsString:@"{"]||[text containsString:@"}"]||[text containsString:@"%"]||[text containsString:@"["])continue;
 if(query.length&&![key containsString:query]&&![text containsString:query])continue;
 if(n++<page*10)continue;if(n>page*10+10)break;
 item(b,fmt(@"%@ · %@",key,text.length>18?[text substringToIndex:18]:text),^{linePage(key,query,page,edited);});
 }}
 if(!n)disabled(b,@"暂无匹配台词");
 if(page)item(b,@"上一页",^{dialogue(query,page-1,edited);});
 if(n>page*10+10)item(b,@"下一页",^{dialogue(query,page+1,edited);});
 item(b,@"返回奏折",^{home();});finish();
}

static S speechKey(int pid){
 P p=person(pid);int ownerID=king();if(!p||ownerID<=0||fault)return nil;
 originalNames=YES;S who=nil,realm=nil;@try{who=rootName(pid,nameOf(pid));realm=rootName(ownerID,nameOf(ownerID));}@finally{originalNames=NO;}int m=val(p,"get_birthm"),d=val(p,"get_birthd");
 return fault?nil:fmt(@"%d/%@/%d/%@/%d/%d",ownerID,realm,pid,who,m,d);
}
// Always edit the complete store, including dormant original additions.
static NSArray *storedRules122(void){return privateArray(setting(@"ZZSpeech1F"))?:@[];}
static NSArray *rules(void){
 NSArray *all=storedRules122();
 static NSArray *last,*view;
 if(last&&[last isEqual:all])return view;
 NSMutableArray *active=[NSMutableArray new];
 for(U i=0;i<all.count;i++){
  NSArray *row=all[i];
  if((row.count==4||row.count==5)&&[row[2]length])[active addObject:row];
 }
 last=[all copy];view=[active copy];return view;
}
static S seenKey(S key){return setting(fmt(@"ZZSeen/%@",key));}
static BOOL plain(S x){
 return x.length&&x.length<=120&&![x hasPrefix:@"n"]&&![x containsString:@"<"]&&![x containsString:@">"]&&![x containsString:@"{"]&&![x containsString:@"}"]&&![x containsString:@"["]&&![x containsString:@"%"];
}
static __attribute__((noinline)) int routeRank(int count,BOOL found,BOOL personal){
 if(count<0)return 0;
 return !count?1:(!found?0:(personal?3:2));
}
static int rankFor(NSArray *row,S key){
 if(row.count!=4&&row.count!=5)return 0;
 NSArray *keys=row[1];return routeRank((int)keys.count,[keys containsObject:key],[row[0]isEqual:@"个人"]);
}
#include "rules148.h"
#include "speech_gate.h"
static S lastSpoken,rendered;
static int speaker,lastNode;
static NSMutableDictionary *rotations;
static BOOL say(P r,int pid,S text){
 if(!plain(text)||!r||rootInt(r,"tofaceid")!=pid||!find("Canvas/infotoface/face/talk/Text")||fault)return NO;
 P line=string_new(text.UTF8String);
 if(!line||array_object_header_size()!=32)return NO;
 P a=array_new(object_get_class(line),1);if(!a)return NO;
 gc_wbarrier_set_field(a,(P*)((char*)a+32),line);
 invoke(r,"showtofacetalk",1,(P[]){a});
 if(!fault){rendered=text;speaker=pid;lastNode=0;return YES;}return NO;
}
static int draftScene;
static NSMutableDictionary *lastBubble;
static void indexLines(void){
 if(sceneIndex)return;
 P af=field("af");if(!af||fault)return;
 NSMutableDictionary *m=[NSMutableDictionary new];
 for(U j=0;j<sizeof(entries)/sizeof(entries[0]);j++){@autoreleasepool{
 S key=asText(string_new(entries[j].key));S t=readLine(af,key);
 if(fault)return;
 if(plain(t))m[t]=@([m[t]intValue]|entries[j].mask);
 }}
 sceneIndex=m;
}
// Compile author entries independently of the currently visible sentence.
// Never add per-character lines to the game's shared localisation dictionary.
static NSMutableDictionary *spPools;
static NSArray *spRules;
// Resolve priority once per scene mask. Build candidate lists without changing
// the rotation; only receipt of an eligible line advances it.
static NSArray *spPlan(NSArray *pool,int mask){
 NSMutableDictionary *plans=pool[3];
 if(plans[@(mask)])return plans[@(mask)];
 for(int rank=2;rank>=0;--rank){
  NSArray *rows=pool[1][rank];if(!rows.count)continue;
  NSMutableArray *items=[NSMutableArray new];
  for(U j=0;j<rows.count;j++)if(matches([rows[j][0]intValue],mask))[items addObject:rows[j][1]];
  if(items.count){plans[@(mask)]=items;return items;}
 }
 plans[@(mask)]=@[];return @[];
}
static NSArray *spPool(S key,int area){
 if(!key)return nil;
 NSArray *all=rules();
 if(!spPools||![all isEqual:spRules]){
  spPools=[NSMutableDictionary new];spRules=[all copy];
 }
 if(!all.count)return nil;
 S id0=fmt(@"%d/%@",area,key);
 NSArray *cached=spPools[id0];if(cached)return cached;
 if([[spPools allKeys]count]>=64)spPools=[NSMutableDictionary new];
 NSMutableDictionary *fixed=[NSMutableDictionary new],*weights=[NSMutableDictionary new];
 NSMutableArray *pools=[NSMutableArray arrayWithArray:@[[NSMutableArray new],[NSMutableArray new],[NSMutableArray new]]];
 BOOL scoped=NO;
 for(U i=0;i<all.count;i++){
  NSArray *a=all[i];int rank=rankFor(a,key);if(rank<1||rank>3)continue;
  int scene=a.count==5?[a[4]intValue]:0;
  if(!spArea121(area,scene))continue;
  S original=a[2],value=a[3];
  if(original.length){
   // A scene-specific edit must not override a different scene sharing its area.
   if(scene){
    if(!sceneIndex)indexLines();
    if(fault)return nil;
    if(!matches(scene,[sceneIndex[original]intValue]))continue;
   }
   if(rank>=[weights[original]intValue]){weights[original]=@(rank);fixed[original]=value;}
  }else{
   if(scene)scoped=YES;
   [pools[rank-1]addObject:@[@(scene),value]];
  }
 }
 if(scoped&&!sceneIndex)indexLines();
 NSArray *out=@[fixed,pools,@((int)scoped),[NSMutableDictionary new]];
 spPlan(out,0);
 if(scoped)for(int bit=0;bit<13;bit++)spPlan(out,1<<bit);
 if(!fault)spPools[id0]=out;
 return out;
}
static S spPick(NSArray *pool,S key,int area,int mask){
 NSArray *extras=spPlan(pool,mask);
 if(!extras.count)return nil;
 if(!rotations)rotations=[NSMutableDictionary new];
 S slot=fmt(@"%@/%d",key,area);int seq=[rotations[slot]intValue];
 int extra=spExtraIndex(seq,(int)extras.count);
 rotations[slot]=@((seq+1)%((int)extras.count*2));
 return extra<0?nil:extras[extra];
}
static S substitute(S key,S text,int area){
 NSArray *pool=spPool(key,area);if(!pool||fault)return nil;
 S fixed=pool[0][text];if(fixed)return fixed;
 if([pool[2]intValue]&&!sceneIndex)indexLines();
 if(fault)return nil;
 return spPick(pool,key,area,[sceneIndex[text]intValue]);
}
static void spWarm(P r){
 if(!r||fault||!rules().count||!find("Canvas/infotoface")||fault)return;
 int pid=rootInt(r,"tofaceid");if(pid>0&&!fault)spPool(speechKey(pid),1);
}
static P childObj(P tr,const char *path){
 P t=invoke(tr,"Find",1,(P[]){string_new(path)});
 return t?invoke(t,"get_gameObject",0,0):0;
}
static BOOL partyActive(P r){P f=class_get_field_from_name(game,"onparty");unsigned char v=0;if(f)field_get_value(r,f,&v);return v==1;}
static void recordLine(S key,S text){
 if(!key||!plain(text))return;
 __attribute__((unused)) NSUserDefaults *ud=NSUserDefaults.standardUserDefaults;S id0=seenKey(key);
 NSArray *prior=privateArray(id0)?:@[];
 if([prior containsObject:text])return;
 NSMutableArray *a=[NSMutableArray arrayWithArray:prior];
 [a insertObject:text atIndex:0];if(a.count>80)[a removeObjectAtIndex:80];privateSet(id0,a);
}
static void watchBubbles(P r){
 if(!tmpImage||!loveClass)return;
 P container=find("Canvas/move/rrect/content");
 if(!container||fault){lastBubble=nil;return;}
 if(tutor()||fault)return;
 P tr=invoke(container,"get_transform",0,0);int n=val(tr,"get_childCount");
 if(fault||n<1||n>250)return;
 if(!lastBubble)lastBubble=[NSMutableDictionary new];
 for(int i=0;i<n;i++){@autoreleasepool{
 fault=0;int idx=i;P c=invoke(tr,"GetChild",1,(P[]){&idx});
 P t=childObj(c,"talk/Text");
 if(!t||!boolean(invoke(t,"get_activeInHierarchy",0,0)))continue;
 P love=typed(childObj(c,"text4"),loveClass);if(!love||fault)continue;
 P f=class_get_field_from_name(loveClass,"id");int pid=0;if(!f)continue;
 field_get_value(love,f,&pid);
 if(pid<=0||pid==king())continue;
 P tmp=typed(t,class_from_name(tmpImage,"TMPro","TextMeshProUGUI"));if(!tmp||fault)continue;
 S text=asText(invoke(tmp,"get_text",0,0));if(!plain(text)||fault)continue;
 S node=fmt(@"%d/%d",pid,val(t,"GetInstanceID"));if(fault||[lastBubble[node]isEqual:text])continue;
 S key=speechKey(pid);if(!key||fault)continue;
 S value=substitute(key,text,partyActive(r)?3:2);
 lastBubble[node]=text;
 if(value&&!fault&&![value isEqual:text]){
 invoke(tmp,"set_text",1,(P[]){string_new(value.UTF8String)});
 if(!fault&&[asText(invoke(tmp,"get_text",0,0))isEqual:value]&&!fault)lastBubble[node]=value;else lastBubble[node]=@"";
 }
 if(!fault)recordLine(key,text);
 }}
 fault=0;
}

static BOOL ndpSkipOwnedSpeech(P r);
#include "speech122.inc"
static int spReason123;
static void spUpdate(P r,S forced){
 spReason123=1;
 if(ndpSkipOwnedSpeech(r))return;
 int pid=rootInt(r,"tofaceid");
 P container=pid>0?find("Canvas/infotoface/face/talk/Text"):0;
 if(!container||!tmpImage||fault){lastSpoken=nil;rendered=nil;lastNode=0;speaker=0;return;}
 P tr=invoke(container,"get_transform",0,0);int count=val(tr,"get_childCount");
 if(fault||count<1||count>32)return;
 spReason123=2;S text=@"";int node=0;P visible=0;int parts=0;
 for(int j=0;j<count;j++){
 int idx=j;P ch=invoke(tr,"GetChild",1,(P[]){&idx});P obj=invoke(ch,"get_gameObject",0,0);
 if(!obj||fault)return;
 if(!boolean(invoke(obj,"get_activeInHierarchy",0,0)))continue;
 P label=typed(obj,class_from_name(tmpImage,"TMPro","TextMeshProUGUI"));
 if(!label||fault)return;
 S s=asText(invoke(label,"get_text",0,0));if(!s||fault)return;
 if(s.length){visible=label;parts++;}
 text=[text stringByAppendingString:s];if(!node)node=val(obj,"GetInstanceID");
 }
 spReason123=3;
 if(!text.length||text.length>8192||(!forced&&!plain(text))||fault||!node)return;
 if(!forced&&sameSpeech148(pid==speaker,node==lastNode,[text isEqual:lastSpoken],[text isEqual:rendered],rendered!=nil))return;
 // The native presenter owns its own rendered marker even if it built new children.
 if(!forced&&pid==speaker&&[text isEqual:rendered]&&!lastNode){lastNode=node;lastSpoken=nil;return;}
 if(tutor()||fault)return;
 S key=speechKey(pid);if(!key||fault)return;
 spReason123=parts!=1?4:5;
 if(parts!=1||!visible||rootInt(r,"tofaceid")!=pid||fault)return;
 if(!forced&&spOutputs122[text]){
  speaker=pid;lastSpoken=text;lastNode=node;rendered=text;generalTraceNote(@"speech.result",@"source=1 result=1");return;
 }
 spReason123=6;S custom=forced?:substitute(key,text,1);
 {speaker=pid;lastSpoken=text;lastNode=node;rendered=nil;}
 BOOL ok=NO;
 if(custom&&plain(custom)&&!fault&&find("Canvas/infotoface/face/talk/Text")==container&&
    [asText(invoke(visible,"get_text",0,0))isEqual:text]&&!fault){
  if([text isEqual:custom])ok=YES;
  else{
   P line=string_new(custom.UTF8String);
   if(line&&!fault){
    invoke(visible,"set_text",1,(P[]){line});
    ok=!fault&&[asText(invoke(visible,"get_text",0,0))isEqual:custom]&&!fault;
   }
  }
  if(ok){rendered=custom;spReason123=0;}
  else if(!forced){lastSpoken=nil;lastNode=0;}
 }
 {
  int source=forced?2:custom?(spPools[fmt(@"1/%@",key)][0][text]?1:3):0;
  generalTraceNote(@"speech.result",fmt(@"source=%d result=%d",source,custom?(ok?1:-1):0));
 }
 if(!forced&&!fault&&(!custom||ok))recordLine(key,text);
 if(generalTraceArmed)generalTraceNote(@"speech.write",ok?@"verified":custom?@"unverified":@"original");
}
static void watchSpeech(P r){spUpdate(r,nil);}
// Keep the normal menu cadence. Only sample text while a customised meeting is open.
static NSTimer *speechTimer;
static void spStart(P root){
 if(speechTimer||!root||!ready||panel||privateFault||fault||!find("Canvas/infotoface")||fault||!rules().count)return;
 U run=campaign;
 speechTimer=[NSTimer scheduledTimerWithTimeInterval:1.0/120 repeats:YES block:^(NSTimer *tm){
  @autoreleasepool{
   int saved=fault;fault=0;BOOL keep=NO;
   @try{
    P r=0;
    if(!ready||panel||studio||artPick||privateFault||run!=campaign||UIApplication.sharedApplication.applicationState||
       !thread_current()||trialUIBlocked()||slotLabLocked()||stateNow(&r)!=3||r!=root||
       !find("Canvas/infotoface")||fault)return;
    watchSpeech(r);keep=!fault;
   }@catch(id ex){keep=NO;}
   @finally{if(!keep){[tm invalidate];if(speechTimer==tm)speechTimer=nil;if(ready&&thread_current()&&!fault)spUndo122();}fault=saved;}
  }
 }];
}
static void speech(int pid);
static void saveSpeech(int pid,S source,S target,S scope,NSArray *people){
 if(!source.length)return;
 if(!permit())return;
 if(!plain(target)||(!people.count&&![scope isEqual:@"全局"])){note(@"请选择对象并输入 1 至 120 字纯文本，避开标签与控制符。",^{speech(pid);});return;}
 Box b=box(scenes()[draftScene],fmt(@"%@  ·  %@\n%@\n→ %@",scope,people.count?fmt(@"%lu 人",people.count):@"所有人物",source,target));
 item(b,@"确认应用",^{
 if(!permit())return;
 NSMutableArray *a=[NSMutableArray arrayWithArray:storedRules122()];
 if(source.length)for(U i=a.count;i>0;i--){NSArray *v=a[i-1];if([v[0]isEqual:scope]&&[v[1]isEqual:people]&&[v[2]isEqual:source]&&(v.count==5?[v[4]intValue]:0)==draftScene)[a removeObjectAtIndex:i-1];}
 NSArray *row=@[scope,people,source,target,@(draftScene)];if(![a containsObject:row])[a addObject:row];
 privateSet(setting(@"ZZSpeech1F"),a);speech(pid);
 });
 item(b,@"取消",^{speech(pid);});finish();
}
static void chooseSpeechGroup(int pid,S source,S target,NSMutableArray *chosen,S filter,int page){
 if(!permit())return;
 remember(^{chooseSpeechGroup(pid,source,target,chosen,filter,page);},king());
 Box b=box(@"选择对话组",fmt(@"已选 %lu 人，可跨页、搜索或加入关注组成员。",chosen.count));
 item(b,@"使用已选人物",^{saveSpeech(pid,source,target,@"分组",[chosen copy]);});
 item(b,@"按姓名查找",^{ask(@"查找人物",@"留空查看全部",@"",NO,^(S q){chooseSpeechGroup(pid,source,target,chosen,q,0);});});
 NSArray *keys=groups.allKeys;
 for(U j=0;j<keys.count;j++){S group=keys[j];item(b,fmt(@"加入关注组成员 · %@",group),^{
 if(!permit())return;NSArray *members=groups[group];
 for(U k=0;k<members.count;k++){S id0=speechKey([members[k]intValue]);if(id0&&![chosen containsObject:id0])[chosen addObject:id0];}
 chooseSpeechGroup(pid,source,target,chosen,filter,page);
 });}
 NSArray *all=ids();int n=0;
 for(U i=0;i<all.count&&!fault;i++){
 int other=[all[i]intValue];S nm=nameOf(other);if(filter.length&&![nm containsString:filter])continue;
 if(n++<page*8)continue;if(n>page*8+8)break;
 S key=speechKey(other);if(!key)continue;BOOL on=[chosen containsObject:key];
 item(b,fmt(@"%@  %@  #%d",on?@"已选":@"选择",nm,other),^{
 if(on)[chosen removeObject:key];else [chosen addObject:key];
 chooseSpeechGroup(pid,source,target,chosen,filter,page);
 });
 }
 if(page)item(b,@"上一页",^{chooseSpeechGroup(pid,source,target,chosen,filter,page-1);});
 if(n>page*8+8)item(b,@"下一页",^{chooseSpeechGroup(pid,source,target,chosen,filter,page+1);});
 item(b,@"返回人物对话",^{speech(pid);});finish();
}
static void composeSpeech(int pid,S source);
static void library(int pid,int scene,S q,int page){
 if(!permit())return;
 remember(^{library(pid,scene,q,page);},king());
 P af=field("af");if(!af){report(@"ZZ-TEXT-001",@"台词库尚未加载");return;}
 Box b=box(scenes()[scene],fmt(@"%@ · 第 %d 页\n点原句改写；出现相同文本时生效。特殊格式仅供查看。",nameOf(pid),page+1));
 item(b,@"返回场景目录",^{speech(pid);});
 item(b,@"搜索原句或编号",^{ask(@"查找台词",@"留空查看全部",@"",NO,^(S t){library(pid,scene,t,0);});});
 int n=0;
 for(U j=0;j<sizeof(entries)/sizeof(entries[0]);j++){@autoreleasepool{
 if(!matches(scene,entries[j].mask))continue;
 S key=asText(string_new(entries[j].key));S t=readLine(af,key);
 if(fault){report(@"ZZ-TEXT-001",@"未能读取原句");return;}
 if(q.length&&![t containsString:q]&&![key containsString:q])continue;
 if(n++<page*10)continue;if(n>page*10+10)break;
 S shortText=t.length>20?[t substringToIndex:20]:t;
 item(b,fmt(@"%@ · %@",key,shortText.length?shortText:@"空白或缺失"),^{
 Box row=box(@"查看原句",fmt(@"%@ · %@\n%@\n%@",scenes()[scene],key,t?:@"",plain(t)?@"只改显示文字，剧情条件和人物行为不变。":@"该句含格式或变量，保留原版。"));
 if(plain(t))item(row,@"改写这句",^{draftScene=scene;composeSpeech(pid,t);});
 item(row,@"返回这一页",^{library(pid,scene,q,page);});finish();
 });
 }}
 if(!n)disabled(b,@"没有匹配的原句");
 if(page)item(b,@"上一页",^{library(pid,scene,q,page-1);});
 if(n>page*10+10)item(b,@"下一页",^{library(pid,scene,q,page+1);});
 finish();
}

static void composeSpeech(int pid,S source){
 if(!source.length)return;
 if(!permit())return;S key=speechKey(pid);if(!key)return;S nm=nameOf(pid);
 ask(@"改写原句",fmt(@"%@ · %@，最多 120 字",scenes()[draftScene],@"输入替换文本"),source,NO,^(S t){
 if(!permit()||![key isEqual:speechKey(pid)])return;
 if(!plain(t)){note(@"请使用纯文本，避免标签、格式符或以小写 n 开头。",^{speech(pid);});return;}
 Box b=box(@"应用范围",t);
 item(b,fmt(@"只给 %@ 使用",nm),^{saveSpeech(pid,source,t,@"个人",@[key]);});
 item(b,@"勾选多个人物",^{chooseSpeechGroup(pid,source,t,[NSMutableArray arrayWithArray:@[key]],@"",0);});
 item(b,@"所有人物 · 使用同一规则",^{saveSpeech(pid,source,t,@"全局",@[]);});
 item(b,@"取消",^{speech(pid);});finish();
 });
}
static void speechRules(int pid);
static void speech(int pid){
 P r=permit();if(!r)return;S key=speechKey(pid);if(!key){report(@"ZZ-TEXT-004",@"未识别此人");return;}
 remember(^{if([key isEqual:speechKey(pid)])speech(pid);else home();},king());

 Box b=box(@"人物对话",fmt(@"%@ · 选场景 → 点原句 → 改写\n实际发言取决于人物与剧情。同文可能共用。下方可管理已改台词。",nameOf(pid)));
 NSArray *heard=privateArray(seenKey(key))?:@[];
 item(b,fmt(@"此人说过的原句 · %lu",heard.count),^{
 if(!permit()||![key isEqual:speechKey(pid)])return;
 Box h=box(@"此人说过的原句",@"记录可识别的召见、出行与宴会纯文本，最多 80 句。点原句可改写，未遇到的内容在全部原句中查找。");
 for(U j=0;j<heard.count;j++){S line=heard[j];item(h,line,^{draftScene=0;composeSpeech(pid,line);});}
 item(h,@"返回人物对话",^{speech(pid);});finish();});
 item(b,@"查看已改台词",^{speechRules(pid);});
 item(b,@"全部原句 · 搜索与改写",^{library(pid,0,@"",0);});
 NSArray *list=scenes();
 for(int j=1;j<(int)list.count;j++){
 int count=0;for(U k=0;k<sizeof(entries)/sizeof(entries[0]);k++)if(matches(j,entries[k].mask))count++;
 item(b,fmt(@"%@　%d 句",list[j],count),^{library(pid,j,@"",0);});
 }
 item(b,@"单独召见",^{nativeInfo(pid,@"单独召见");});
 item(b,@"返回人物",^{card(pid);});finish();
}
static void speechRules(int pid){
 if(!permit())return;S key=speechKey(pid);if(!key)return;
 remember(^{speechRules(pid);},king());
 NSArray *seen=privateArray(seenKey(key))?:@[];
 Box b=box(@"已改台词",fmt(@"%@ · 点规则修改或移除。个人优先于分组，分组优先于全局。",nameOf(pid)));
 item(b,@"返回场景",^{speech(pid);});
 NSArray *all=rules();
 for(U i=all.count;i>0;i--){
 NSArray *a=all[i-1];if(!rankFor(a,key))continue;
 item(b,fmt(@"%@ · %@ · %@",a[0],scenes()[a.count==5?[a[4]intValue]:0],a[3]),^{
 if(!permit())return;
 NSArray *members=a[1];S original=a[2];
 Box d=box(@"已应用台词",fmt(@"%@ · %@\n%@\n→ %@",a[0],members.count?fmt(@"%lu 人",members.count):@"全部人物",original,a[3]));
 item(d,@"在当前召见中显示",^{P root=permit();if(!root)return;
 if([speechKey(pid)isEqual:key]&&say(root,pid,a[3])){saveScroll();fold();}
 else note(@"请先进入该人物的召见对话界面。",^{speech(pid);});});
 item(d,@"修改这句 · 保留范围",^{ask(@"修改台词",@"更新原范围内的台词，最多 120 字",a[3],NO,^(S next){
 if(!permit())return;
 if(!plain(next)){note(@"请输入有效纯文本",^{speech(pid);});return;}
 NSMutableArray *m=[NSMutableArray arrayWithArray:storedRules122()];
 if([m containsObject:a]){[m removeObject:a];[m addObject:@[a[0],a[1],a[2],next,a.count==5?a[4]:@(0)]];privateSet(setting(@"ZZSpeech1F"),m);}
 speech(pid);
 });});
 item(d,@"移除此条规则",^{Box confirm=box(@"确认移除",@"将同时对该条规则的全部适用人物撤销。");
 item(confirm,@"确认移除",^{NSMutableArray *m=[NSMutableArray arrayWithArray:storedRules122()];[m removeObject:a];privateSet(setting(@"ZZSpeech1F"),m);speech(pid);});
 item(confirm,@"取消",^{speech(pid);});finish();});
 item(d,@"返回",^{speech(pid);});finish();
 });
 }
 if(seen.count)disabled(b,@"听过的原句 · 召见、出行与宴会");
 for(U j=0;j<seen.count;j++){S text=seen[j];item(b,fmt(@"原句 · %@",text),^{draftScene=0;composeSpeech(pid,text);});}
 item(b,@"返回人物",^{card(pid);});finish();
}

static __attribute__((noinline)) BOOL validBirth(int m,int d){return m>=1&&m<=12&&d>=1&&d<=28;}
static __attribute__((noinline)) BOOL minorAge(int n){return n>=0&&n<18;}
static void renameWaiting(int pid,S old,S now);
static void copySpeech(S old,S now){
 if(!old||!now||[old isEqual:now])return;
 __attribute__((unused)) NSUserDefaults *u=NSUserDefaults.standardUserDefaults;
 NSMutableArray *rows0=[NSMutableArray new];
 NSArray *allRules=storedRules122();for(U ix=0;ix<allRules.count;ix++){NSArray *row=allRules[ix];
 if(row.count<4||![row[1]containsObject:old]||[row[1]containsObject:now]){[rows0 addObject:row];continue;}
 NSMutableArray *keys=[NSMutableArray arrayWithArray:row[1]];[keys addObject:now];
 NSMutableArray *next=[NSMutableArray arrayWithArray:row];[next removeObjectAtIndex:1];[next insertObject:keys atIndex:1];[rows0 addObject:next];
 }
 privateSet(setting(@"ZZSpeech1F"),rows0);
 NSArray *prev=privateArray(seenKey(old));if(prev.count&&!privateArray(seenKey(now)))privateSet(seenKey(now),prev);
}
static void birthday(int pid){
 if(locks[@(pid)]){note(@"请先在捏脸页解除驻颜",^{card(pid);});return;}
 P r=permit();if(!r)return;
 P p=person(pid);S key=speechKey(pid);
 if(!p||!key||fault){report(@"ZZ-DATE-001",@"无法确认人物");return;}
 int m=val(p,"get_birthm"),d=val(p,"get_birthd"),age=val(p,"get_age"),yr=val(r,"get_year"),mo=val(r,"get_month");
 if(fault){report(@"ZZ-DATE-001",@"无法读取生日");return;}
 ask(@"生日 · 月份",fmt(@"原生日 %d 月 %d 日。请输入 1 至 12 月。",m,d),fmt(@"%d",m),YES,^(S month){
 int a=number(month,1,12);if(a<1){note(@"月份应为 1 至 12",^{birthday(pid);});return;}
 ask(@"生日 · 日期",fmt(@"%d 月，按原版生成范围输入 1 至 28 日。",a),fmt(@"%d",d),YES,^(S day){
 int b=number(day,1,28);if(!validBirth(a,b)){note(@"日期应为 1 至 28",^{birthday(pid);});return;}
 if(a==m&&b==d){card(pid);return;}
 Box c=box(@"确认修改生日",fmt(@"%@　%d 月 %d 日 → %d 月 %d 日\n当前 %d 岁。%@",identity(pid),m,d,a,b,age,@"之后按新生日增长。"));
 item(c,@"取消",^{card(pid);});
 item(c,@"确认修改",^{
 P t=permit();if(!t)return;
 P q=person(pid);
 if(!q||q!=p||t!=r||![key isEqual:speechKey(pid)]||age!=val(q,"get_age")||yr!=val(t,"get_year")||mo!=val(t,"get_month")||fault){report(@"ZZ-DATE-002",@"人物或年月已变化，未修改");return;}
 int ma=a,da=b;
 invoke(q,"set_birthm",1,(P[]){&ma});if(!fault)invoke(q,"set_birthd",1,(P[]){&da});
 S now=speechKey(pid);
 if(!now||fault||val(q,"get_birthm")!=a||val(q,"get_birthd")!=b||val(q,"get_age")!=age||fault){
 int mm=m,dd=d;fault=0;invoke(q,"set_birthm",1,(P[]){&mm});invoke(q,"set_birthd",1,(P[]){&dd});
 BOOL restored=!fault&&val(q,"get_birthm")==m&&val(q,"get_birthd")==d&&!fault;
 report(@"ZZ-DATE-003",restored?@"写入异常，原生日已恢复":@"生日回读异常，请核对人物");return;}
 renameAliasKey(pid,key,now);renameWaiting(pid,key,now);copySpeech(key,now);NSArray *custom=layersOf(key);if(custom.count)storeStyle(now,custom);
 if(find("Canvas1/info")&&infoID(t)==pid){int i=pid;invoke(t,"showinfo",1,(P[]){&i});}
 card(pid);
 });finish();
 });
 });
}
static NSArray *minors(void){
 NSMutableArray *result=[NSMutableArray new];NSArray *all=ids();
 for(U j=0;j<all.count&&!fault;j++){
 int pid=[all[j]intValue];P p=person(pid);if(!p)continue;
 int age=val(p,"get_age");if(!minorAge(age))continue;
 S k=speechKey(pid);if(!k){fault=1;return nil;}
 [result addObject:@[@(pid),@(age),k,nameOf(pid)]];
 }
 return fault?nil:result;
}
static void grow(int page,BOOL confirm){
 P root=permit();if(!root)return;
 int yr=val(root,"get_year"),mo=val(root,"get_month"),e=king();
 NSArray *a=minors();if(!a||fault){report(@"ZZ-AGE-004",@"未能核对在世人物");return;}
 int idx=(U)page*8<a.count?page:0;
 S detail=fmt(@"%lu 人 · 在世且未满 18 岁的 NPC，含皇嗣，不含主控。\n调到 18 岁，解除名单内驻颜，保留生日和婚期，不补跑成长事件。",a.count);
 for(U j=idx*8;!confirm&&j<a.count&&j<idx*8+8;j++){NSArray *x=a[j];detail=fmt(@"%@\n%@  #%d　%d 岁",detail,x[3],[x[0]intValue],[x[1]intValue]);}
 Box c=box(confirm?@"再次确认 · 全部成年":@"一键成年 · 预览",detail);
 if(!confirm){
 if(idx)item(c,@"上一页",^{grow(idx-1,NO);});
 if((U)(idx+1)*8<a.count)item(c,@"下一页",^{grow(idx+1,NO);});
 if(a.count)item(c,fmt(@"核对全部 %lu 人",a.count),^{if(!permit())return;if(![a isEqual:minors()]||fault){report(@"ZZ-AGE-005",@"名单变化，请重新预览");return;}grow(0,YES);});
 }else if(a.count){
 item(c,@"取消",^{home();});
 item(c,fmt(@"确认将 %lu 人调至 18 岁",a.count),^{
 P r=permit();if(!r)return;
 if(root!=r||e!=king()||yr!=val(r,"get_year")||mo!=val(r,"get_month")||![a isEqual:minors()]||fault){report(@"ZZ-AGE-005",@"年月或名单变化，请重新预览");return;}
 U done=0;
 for(U ix=0;ix<a.count;ix++){NSArray *x=a[ix];
 int pid=[x[0]intValue],v=18;P p=person(pid);
 if(!p||pid==e||val(p,"get_age")!=[x[1]intValue]||![x[2]isEqual:speechKey(pid)]||fault)break;
 invoke(p,"set_age",1,(P[]){&v});
 if(fault||val(p,"get_age")!=18||![x[2]isEqual:speechKey(pid)]||fault)break;
 unlockModel(pid);done++;
 }
 if(done!=a.count){report(@"ZZ-AGE-006",fmt(@"已核实 %lu 人，余下已停止。请核对并重新预览。",done));return;}
 note(fmt(@"%lu 人已调至 18 岁",done),^{home();});
 });
 }
 item(c,@"返回奏折",^{home();});closeBox(c,@"关闭");
}
static S jobQuery;
static int compareGroup=-1;
static NSArray *readCandidates(P bucket){
 if(!bucket||!intClass||strcmp(class_get_name(object_get_class(bucket)),"HashSet`1"))return nil;
 int n=val(bucket,"get_Count");
 if(fault||n<0||n>50000)return nil;
 if(!n)return @[];
 P values=array_new(intClass,n);if(!values)return nil;
 int zero=0;
 invoke(bucket,"CopyTo",2,(P[]){values,&zero});
 if(fault){fault=0;invoke(bucket,"CopyTo",1,(P[]){values});}
 if(fault){fault=0;invoke(bucket,"CopyTo",3,(P[]){values,&zero,&n});}
 if(fault){
 fault=0;NSArray *live=ids();NSMutableArray *matches=[NSMutableArray new];
 for(U i=0;i<live.count&&!fault;i++){int candidate=[live[i]intValue];if(boolean(invoke(bucket,"Contains",1,(P[]){&candidate})))[matches addObject:@(candidate)];}
 if(!fault&&matches.count==(U)n)return matches;
 return nil;
 }
 if(val(bucket,"get_Count")!=n||fault)return nil;
 int *a=ints(values,n);if(!a)return nil;
 NSMutableArray *result=[NSMutableArray new];
 for(int j=0;j<n;j++)if(a[j]>0)[result addObject:@(a[j])];
 return result;
}
static NSArray *jobLists(P root){
 if(!root||fault)return nil;
 NSMutableArray *all=[NSMutableArray new];
 for(int j=0;j<4;j++){
 if(compareGroup>=0&&compareGroup!=j)continue;
 int mode=4,idx=j;
 P bucket=invoke(root,"refreshchoosemapeople",2,(P[]){&mode,&idx});
 if(!bucket||fault){
 fault=0;P set=dataOf(root,"choosemalist");
 if(!set||fault||array_object_header_size()!=32||array_length(set)<4||array_length(set)>64)return nil;
 bucket=((P*)((char*)set+32))[j];
 }
 NSArray *group=readCandidates(bucket);
 if(!group||fault)return nil;
 for(U k=0;k<group.count;k++)[all addObject:group[k]];
 }
 return all;
}

// Appointment selection remains a native preview; only the game's own confirm
// button commits the temporary appointment. Verify the exact runtime closures.
static P startTraceCore(const char *ns,const char *name);
static P startTraceField(P cls,P obj,const char *name);
static BOOL candidateInt(P obj,const char *key,int *value){
 P f=obj?class_get_field_from_name(object_get_class(obj),key):0;
 if(!f)return NO;field_get_value(obj,f,value);return !fault;
}
static S candidateReason;
static P candidateSystemClass(const char *name){
 U n=0;P *a=domain_get_assemblies(domain_get(),&n);if(!a||n>1024)return 0;
 for(U i=0;i<n;i++){P im=assembly_get_image(a[i]);const char *f=im?image_get_name(im):0;
 if(f&&!strcmp(f,"mscorlib.dll"))return class_from_name(im,"System",name);}
 return 0;
}
static P candidateListener(P button0,const char *expectedClass,const char *expectedMethod){
 candidateReason=@"J01 按钮/事件";if(!button0||fault)return 0;
 P event=invoke(button0,"get_onClick",0,0);if(!event||fault)return 0;
 P base=startTraceCore("UnityEngine.Events","UnityEventBase"),callsClass=startTraceCore("UnityEngine.Events","InvokableCallList"),groupClass=startTraceCore("UnityEngine.Events","PersistentCallGroup");
 candidateReason=@"J02 监听类";if(!base||!callsClass||!groupClass||fault)return 0;
 P calls=startTraceField(base,event,"m_Calls"),persistent=startTraceField(base,event,"m_PersistentCalls");
 P serialized=startTraceField(groupClass,persistent,"m_Calls"),rebuilt=startTraceField(callsClass,calls,"m_PersistentCalls"),runtime=startTraceField(callsClass,calls,"m_RuntimeCalls");
 candidateReason=@"J03 监听列表";if(!serialized||!rebuilt||!runtime||fault)return 0;
 int ns=val(serialized,"get_Count"),nb=val(rebuilt,"get_Count"),nr=val(runtime,"get_Count");
 candidateReason=fmt(@"J04 监听数量 %d/%d/%d",ns,nb,nr);if(ns!=0||nb!=0||nr!=1||fault)return 0;
 int ix=0;P one=invoke(runtime,"get_Item",1,(P[]){&ix});
 candidateReason=@"J05 InvokableCall";if(!one||fault||strcmp(class_get_name(object_get_class(one)),"InvokableCall"))return 0;
 P dg=dataOf(one,"Delegate"),dc=candidateSystemClass("Delegate"),mc=candidateSystemClass("MulticastDelegate");
 candidateReason=@"J06 Delegate";if(!dg||!dc||!mc||fault||strcmp(class_get_name(object_get_class(dg)),"UnityAction"))return 0;
 P mf=class_get_field_from_name(mc,"delegates"),multi=0;candidateReason=@"J07 多播委托";
 if(!mf)return 0;field_get_value(dg,mf,&multi);if(multi||fault)return 0;
 P target=startTraceField(dc,dg,"m_target"),method=startTraceField(dc,dg,"method");
 candidateReason=@"J08 方法及对象";if(!target||!method||fault||target!=invoke(dg,"get_Target",0,0)||fault||strcmp(class_get_name(object_get_class(target)),expectedClass))return 0;
 P want=class_get_method_from_name(object_get_class(target),expectedMethod,0);
 candidateReason=@"J09 原生方法";if(!want||method!=want||fault)return 0;
 candidateReason=@"J00 原生监听核实";return target;
}
static BOOL candidateClosure(P target,P root,const char *name){
 return target&&!fault&&!strcmp(class_get_name(object_get_class(target)),name)&&dataOf(target,"<>4__this")==root&&!fault;
}
static int candidateJob(void){return integer(invoke(field("ints"),"get_Item",1,(P[]){string_new("tempjob")}));}
static P candidateGroupButton(P list,P root,int g){
 P tr=invoke(list,"get_transform",0,0);
 P button0=usable(childObj(tr,fmt(@"bt%d",g).UTF8String));
 P target=candidateListener(button0,"<>c__DisplayClass99_0","<choosepforj>b__2");int group=-1;
 if(!target)return 0;candidateReason=@"J10 原生分组身份";
 return candidateClosure(target,root,"<>c__DisplayClass99_0")&&candidateInt(target,"n",&group)&&group==g?button0:0;
}
static P candidateRow(P list,int g,int pid){
 P row=childObj(invoke(list,"get_transform",0,0),fmt(@"bg%d/face%d",g,pid).UTF8String);
 return row&&!fault&&boolean(invoke(row,"get_activeInHierarchy",0,0))&&!fault?row:0;
}
static P candidateNameButton(P row,P r,int pid){
 P button0=usable(childObj(invoke(row,"get_transform",0,0),"namebt"));
 P target=candidateListener(button0,"<>c__DisplayClass420_0","<showchoosemapeopleface>b__0");int mode=-1,id0=-1;
 if(!target)return 0;candidateReason=@"J11 原生预选身份";
 return candidateClosure(target,r,"<>c__DisplayClass420_0")&&candidateInt(target,"num",&mode)&&candidateInt(target,"pid",&id0)&&mode==4&&id0==pid?button0:0;
}
typedef struct{float x,y,z;} CandidateVec;
static BOOL candidateRect(P tr,Frame4 *rect){
 P raw=unbox(invoke(tr,"get_rect",0,0),"Rect");if(!raw||fault)return NO;*rect=*(Frame4*)raw;
 return rect->x>=-1e7f&&rect->x<=1e7f&&rect->y>=-1e7f&&rect->y<=1e7f&&rect->w>0&&rect->w<=1e7f&&rect->h>0&&rect->h<=1e7f;
}
static BOOL candidatePoint(P from,P to,CandidateVec p,CandidateVec *v){
 P q=unbox(invoke(from,"TransformPoint",1,(P[]){&p}),"Vector3");if(!q||fault)return NO;CandidateVec world=*(CandidateVec*)q;
 q=unbox(invoke(to,"InverseTransformPoint",1,(P[]){&world}),"Vector3");if(!q||fault)return NO;*v=*(CandidateVec*)q;
 return v->y>=-1e8f&&v->y<=1e8f;
}
static BOOL candidateScroll(P list,P row){
 P canvas=startTraceCore("UnityEngine","Canvas");if(canvas)call(canvas,0,"ForceUpdateCanvases",0,0);
 if(fault)return NO;
 P obj=find("Canvas1/chooselist1"),sc=component(obj,"ScrollRect");
 P content=invoke(sc,"get_content",0,0),view=invoke(sc,"get_viewport",0,0);
 if(!view&&!fault)view=invoke(obj,"get_transform",0,0);
 P rt=invoke(row,"get_transform",0,0),lt=invoke(list,"get_transform",0,0);
 if(!sc||!content||!view||!rt||lt!=content||fault)return NO;
 Frame4 c,v,a;CandidateVec low,high,mid;
 if(!candidateRect(content,&c)||!candidateRect(view,&v)||!candidateRect(rt,&a)||
 !candidatePoint(content,view,(CandidateVec){c.x,c.y,0},&low)||
 !candidatePoint(content,view,(CandidateVec){c.x,c.y+c.h,0},&high)||
 !candidatePoint(rt,view,(CandidateVec){a.x+a.w*.5f,a.y+a.h*.5f,0},&mid))return NO;
 float extent=high.y-low.y-v.h;if(extent<=.5f)return YES;
 // Equivalent to ScrollRect.SetNormalizedPosition in viewport coordinates:
 // top of content aligns to top of viewport at 1; bottom aligns at 0.
 float goal=(mid.y-low.y-v.h*.5f)/extent;
 if(!(goal>=-1e6f&&goal<=1e6f))return NO;
 goal=(float)clamp(goal,0,1);invoke(sc,"StopMovement",0,0);
 invoke(sc,"set_verticalNormalizedPosition",1,(P[]){&goal});
 float actual=real(invoke(sc,"get_verticalNormalizedPosition",0,0));
 return !fault&&actual>=goal-.02f&&actual<=goal+.02f;
}
static void locateCandidate(P expected,P list,int slot,U run,int emperor,int pid,S key){
 P r=permit();if(!r)return;
 if(r!=expected||campaign!=run||king()!=emperor||candidateJob()!=slot||find("Canvas1/chooselist1/content")!=list||!person(pid)||![key isEqual:speechKey(pid)]||fault){
 report(@"ZZ-JOB-003",@"原版任命职位或人物已经变化，请返回原版重新打开候选对比");return;}
 int fallback=-1,first=-1,groupsOK=0,bucketsOK=0,members=0;P row=0;S groupFailure=nil;
 for(int g=0;g<4;g++){
 fault=0;if(!candidateGroupButton(list,r,g)||fault){groupFailure=candidateReason;fault=0;continue;}groupsOK++;
 int mode=4,ix=g;P bucket=invoke(r,"refreshchoosemapeople",2,(P[]){&mode,&ix});
 if(!bucket||fault||strcmp(class_get_name(object_get_class(bucket)),"HashSet`1")){fault=0;continue;}bucketsOK++;
 if(!boolean(invoke(bucket,"Contains",1,(P[]){&pid}))||fault){fault=0;continue;}members++;
 if(first<0)first=g;
 P existing=candidateRow(list,g,pid);
 if(existing&&!fault){row=existing;fallback=g;break;}
 fault=0;
 }
 if(!row&&first>=0){
 // Exact native group-open method, confirmed by the original group button.
 int mode=4,group=first,count=4;invoke(r,"refrechoosema",3,(P[]){&mode,&group,&count});
 if(fault){report(@"ZZ-JOB-004",@"J12 原版候选组未能展开，请手动展开后重试");return;}
 row=candidateRow(list,first,pid);fallback=first;
 }
 if(!row||fallback<0||fault){report(@"ZZ-JOB-004",fmt(@"J13 原版候选组/行未核实：监听%d 组%d 包含%d 展开%d；%@。请返回重新选择职位",groupsOK,bucketsOK,members,first>=0,groupFailure?:@""));return;}
 // Revalidate live page, group membership and exact row after native expansion, before invoking preview.
 int mode=4,g=fallback;P liveBucket=invoke(r,"refreshchoosemapeople",2,(P[]){&mode,&g});
 if(field("root0")!=r||campaign!=run||king()!=emperor||candidateJob()!=slot||find("Canvas1/chooselist1/content")!=list||candidateRow(list,g,pid)!=row||!liveBucket||strcmp(class_get_name(object_get_class(liveBucket)),"HashSet`1")||!boolean(invoke(liveBucket,"Contains",1,(P[]){&pid}))||fault){report(@"ZZ-JOB-004",@"J14 原版页面、分组成员或行已变化，未预选");return;}
 P button0=candidateNameButton(row,r,pid);
 if(!button0||fault){
 // Geometry-only fallback if native preview listener failed verification.
 fault=0;BOOL located=candidateScroll(list,row);fault=0;
 if(located){fold();return;}
 report(@"ZZ-JOB-005",fmt(@"%@。原版预选按钮或滚动位置未核实，请手动选择",candidateReason?:@"J11"));return;
 }
 if(candidateJob()!=slot||!person(pid)||![key isEqual:speechKey(pid)]||fault){report(@"ZZ-JOB-003",@"人物或任命职位已变化，未选中");return;}
 // This exact closure only writes temppid and calls refreshcl1pforj, NOT settempjob.
 fold();invoke(button0,"Press",0,0);
 int selected=-1;
 if(fault||!candidateInt(r,"temppid",&selected)||selected!=pid||candidateJob()!=slot||fault){
 report(@"ZZ-JOB-006",@"原版候选预选结果未能核实。请检查当前原版候选详情，仍须手动确定任命");return;}
 // The original upper preview now displays the selected candidate. Scroll is
 // additional, best-effort; do not overwrite the native selected state.
 fault=0;candidateScroll(list,row);fault=0;
}

static void candidates(int order,int page){
 P r=permit();if(!r)return;
 const char *path="Canvas1/chooselist1/content";
 P list=find(path);
 if(!list||(!childObj(invoke(list,"get_transform",0,0),"bg3")&&!childObj(invoke(list,"get_transform",0,0),"bt3"))){
 note(@"请先点选原版职位，出现候选分组后直接打开对比。",^{home();});return;}
 NSMutableArray *data=[NSMutableArray new];NSMutableDictionary *seen=[NSMutableDictionary new];int e=king();
 fault=0;NSArray *fullSet=jobLists(field("root0"));fault=0;
 NSMutableArray *shown=[NSMutableArray new];
 if(!fullSet.count){
 for(int g=0;g<4&&!fault;g++){
 if(compareGroup>=0&&compareGroup!=g)continue;
 P obj=find(fmt(@"%s/bg%d",path,g).UTF8String);if(!obj)continue;
 P tr=invoke(obj,"get_transform",0,0);int count=val(tr,"get_childCount");
 if(count<0||count>50000){fault=1;break;}
 for(int j=0;j<count&&!fault;j++){
 int ix=j;P ch=invoke(tr,"GetChild",1,(P[]){&ix});
 S nm=asText(invoke(ch,"get_name",0,0));if(![nm hasPrefix:@"face"])continue;
 int pid=number([nm substringFromIndex:4],1,2147483647);
 if(pid<=0||pid==e)continue;
 P row=invoke(ch,"get_gameObject",0,0);
 if(!row||!boolean(invoke(row,"get_activeInHierarchy",0,0)))continue;
 [shown addObject:@(pid)];
 }}}
 NSArray *roster=fullSet.count?fullSet:shown;
 for(U ix0=0;ix0<roster.count&&!fault;ix0++){
 int pid=[roster[ix0]intValue];if(pid<=0||pid==e||seen[@(pid)])continue;
 P p=person(pid);if(!p)continue;
 seen[@(pid)]=@(pid);
 if(jobQuery.length&&![identity(pid) containsString:jobQuery]&&![jobOf(p) containsString:jobQuery])continue;
 float civil=attr(p,0),mil=attr(p,1),pre=attr(p,2);
 int lo=rel(p,"getshowloyalty",e),eff=val(p,"geteff");
 int score=order==1?(int)(civil*100):order==2?(int)(mil*100):order==3?lo:order==4?eff:order==5?(int)(pre*100):0;
 S text=fmt(@"%@　%@\n政略 %.2f　军事 %.2f　忠诚 %d\n影响力 %d　声望 %.2f",identity(pid),jobOf(p),civil,mil,lo,eff,pre);
 U left=0,right=data.count;
 while(left<right){U mid=(left+right)/2;NSArray *r=data[mid];if([r[0]intValue]<score)right=mid;else left=mid+1;}
 [data insertObject:@[@(score),text,@(pid),identity(pid)] atIndex:left];
 }
 if(fault){report(@"ZZ-JOB-002",@"候选资料未完整读取，请重新打开原版任命列表");return;}
 if(!data.count){
 if(jobQuery.length&&seen.allKeys.count){note(@"当前名单中没有匹配的人选。",^{jobQuery=nil;candidates(order,0);});return;}
 if(fullSet&&compareGroup>=0){note(@"这一组暂无候选人。",^{compareGroup=-1;candidates(order,0);});return;}
 if(!fullSet){note(@"请展开原版候选分类，再点任命候选对比。展开多组时会合并显示。",^{fold();});return;}
 note(@"该职位暂无符合原版条件的人选。",^{home();});return;}
 NSArray *titles=@[@"原顺序",@"政略",@"军事",@"忠诚",@"影响力",@"声望"];
 int idx=(U)page*5<data.count?page:0;
 S desc=fmt(@"%@ %lu 人 · %@ · 第 %d/%lu 页",fullSet.count?(compareGroup<0?@"原版四组":fmt(@"第 %d 组",compareGroup+1)):@"仅读到已展开部分",data.count,titles[order],idx+1,(data.count+4)/5);
 int slot=candidateJob();BOOL slotOK=!fault;fault=0;U run=campaign;
 Box b=box(@"任命候选对比",fmt(@"%@\n点击人物回到原版候选页并预选，仅定位与预选，不会自动任命。",desc));
 if(!b)return;long ticket=generation;
 for(U j=idx*5;j<data.count&&j<idx*5+5;j++){
 NSArray *entry=data[j];int pid=[entry[2]intValue];S key=speechKey(pid);BOOL link=slotOK&&key&&!fault;fault=0;
 S label=fmt(@"定位并预选 · %@",entry[3]);
 if(link)item(b,label,^{if(ticket==generation)locateCandidate(r,list,slot,run,e,pid,key);});else disabled(b,label);
 UILabel *detail=caption(rows,entry[1],(Rect){3,y,span-6,45},14,0xffc6b6);detail.numberOfLines=0;detail.adjustsFontSizeToFitWidth=NO;
 Size size=[detail sizeThatFits:(Size){span-6,3000}];double h=larger(size.h+8,45);detail.frame=(Rect){3,y,span-6,h};y+=h+9;
 }
 item(b,@"收起 · 回原版选择任命",^{fold();});
 if(jobQuery.length)item(b,fmt(@"取消搜索 · %@",jobQuery),^{jobQuery=nil;candidates(order,0);});
 item(b,@"搜索姓名、编号或官职",^{ask(@"搜索任命人选",@"只在本次原版候选名单中筛选，留空恢复全部。",jobQuery?:@"",NO,^(S q){jobQuery=q;candidates(order,0);});});
 if(idx)item(b,@"上一页",^{candidates(order,idx-1);});
 if((U)(idx+1)*5<data.count)item(b,@"下一页",^{candidates(order,idx+1);});
 if(compareGroup>=0)item(b,@"查看全部分组",^{compareGroup=-1;candidates(order,0);});
 if(fullSet.count){
 for(int g=0;g<4;g++){
 double w=(span-12)/4;
 rowButton(fmt(@"第%d组",g+1),g*(w+4),w,^{compareGroup=g;candidates(order,0);});
 }y+=49;}
 for(int k=0;k<6;k++)item(b,k?fmt(@"按%@从高到低",titles[k]):@"恢复原顺序",^{candidates(k,0);});
 closeBox(b,@"关闭");
}
static S plainLog(S raw){
 if(!raw.length||raw.length>6000)return @"";
 if(![raw containsString:@"<"])return raw;
 ch buf[6000];U used=0;BOOL tag=NO;
 for(U j=0;j<raw.length;j++){ch c=[raw characterAtIndex:j];if(c=='<')tag=YES;else if(c=='>')tag=NO;else if(!tag)buf[used++]=c;}
 return [NSString stringWithCharacters:buf length:used];
}
static void readLog(P tr,int depth,int *budget,NSMutableArray *out){
 if(!tr||depth>5||fault||--*budget<0)return;
 P obj=invoke(tr,"get_gameObject",0,0);if(!obj||!boolean(invoke(obj,"get_activeInHierarchy",0,0)))return;
 P txt=component(obj,"Text");
 if(!txt&&tmpImage)txt=typed(obj,class_from_name(tmpImage,"TMPro","TextMeshProUGUI"));
 if(txt){S t=plainLog(asText(invoke(txt,"get_text",0,0)));if(t.length)[out addObject:t];}
 int n=val(tr,"get_childCount");for(int j=0;j<n&&*budget>0&&!fault;j++){int ix=j;readLog(invoke(tr,"GetChild",1,(P[]){&ix}),depth+1,budget,out);}
}
static NSArray *recentLog;
static NSMutableDictionary *logPages;
static NSMutableArray *pageOrder;
static BOOL allSeen=YES;


static P logOwner;
static BOOL logWasOpen,homeHadLog;
static int logPage=-1,logSize=-1;
static void resetFullReport(void);
static void clearLogs(void){resetFullReport();logPages=nil;pageOrder=nil;recentLog=nil;logSize=-1;}
static P logList(void){
 if(!ready||!thread_current())return 0;
 fault=0;P root=field("root0");
 if(root&&!fault){
 P tr=invoke(root,"get_transform",0,0),obj=tr?childObj(tr,"alllog/rect/content"):0;
 if(obj&&!fault&&boolean(invoke(obj,"get_activeInHierarchy",0,0)))return obj;
 }
 fault=0;P active=find("Canvas5/alllog/rect/content");if(!active)active=find("Canvas/alllog/rect/content");
 return active;
}
static BOOL copyLog(P list,BOOL force){
 if(!list)return NO;
 fault=0;P root=field("root0");int page=root?rootInt(root,"alllogpagenum"):0;
 if(logOwner!=root){logOwner=root;clearLogs();}
 fault=0;P tr=invoke(list,"get_transform",0,0);int n=val(tr,"get_childCount"),budget=3000;
 if(!force&&n==logSize&&page==logPage&&recentLog.count)return YES;
 if(n<=0||fault)return NO;
 NSMutableArray *entries=[NSMutableArray new];
 for(int j=0;j<n&&!fault&&budget>0;j++){
 int ix=j;NSMutableArray *parts=[NSMutableArray new];readLog(invoke(tr,"GetChild",1,(P[]){&ix}),0,&budget,parts);
 S text=[parts componentsJoinedByString:@""];if(text.length)[entries addObject:text];
 }
 if(fault||budget<=0||!entries.count)return NO;
 logSize=n;logPage=page;recentLog=[entries copy];
 if(!logPages){logPages=[NSMutableDictionary new];pageOrder=[NSMutableArray new];}
 if(!logPages[@(page)])[pageOrder addObject:@(page)];
 logPages[@(page)]=recentLog;return YES;
}
static void reports(S key,int page);
static UIButton *filterBadge;
static BOOL logSheet;
static __attribute__((noinline)) Rect filterFrame(Rect b,Insets s,Rect icon,double cw,double ch){
 double aw=b.w-s.left-s.right,ah=b.h-s.top-s.bottom;
 double width=smaller(88,larger(68,aw*.14)),height=smaller(44,larger(38,ah*.065));
 double offset=cw>=900&&cw<10000?360*b.w/cw:aw*.34;
 double x=clamp(b.w*.5+offset-width*.5,s.left+6,b.w-s.right-width-6);
 double top=ch>=300&&ch<10000?86*b.h/ch:ah*.075;
 double y0=clamp(top-height*.5,s.top+5,b.h-s.bottom-height-5);
 if(x<icon.x+icon.w+6&&icon.x<x+width+6&&y0<icon.y+icon.h+6&&icon.y<y0+height+6)x=clamp(b.w*.5-offset-width*.5,s.left+6,b.w-s.right-width-6);
 return (Rect){x,y0,width,height};
}
static P visibleReport(void){
 if(!ready||!thread_current())return 0;
 fault=0;
 P dialog=find("Canvas/alllog");if(!dialog)dialog=find("Canvas5/alllog");
 if(!dialog){
 P list=logList();
 if(list){
 P tr=invoke(list,"get_transform",0,0);
 P up=invoke(tr,"get_parent",0,0);
 P owner0=invoke(up,"get_parent",0,0);
 if(owner0)dialog=invoke(owner0,"get_gameObject",0,0);
 }}
 fault=0;return dialog;
}
static void detachFilter(void){
 [filterBadge removeFromSuperview];filterBadge=nil;
}
static void showFilter(P dialog){
 UIWindow *w=window();
 if(!dialog||!w||panel||artPick){detachFilter();return;}
 if(filterBadge.superview!=w){detachFilter();filterBadge=button(w,@"筛选",(Rect){0,0,78,42},@selector(openFilter:));
 filterBadge.backgroundColor=ink(0x78291e,.98);line(filterBadge,0xe6bf76,9);
 filterBadge.titleLabel.font=[UIFont systemFontOfSize:17 weight:.42];}
 P tr=invoke(dialog,"get_transform",0,0);
 P raw=unbox(invoke(tr,"get_rect",0,0),"Rect");
 Frame4 area=raw?*(Frame4*)raw:(Frame4){0};fault=0;
 filterBadge.frame=filterFrame(w.bounds,w.safeAreaInsets,seal.frame,area.w,area.h);
 [w bringSubviewToFront:filterBadge];
}
static S normalizedLog(S text);
static BOOL logHit(S text,S key){
 if(!key.length)return YES;
 if(![key hasPrefix:@"分类·"]){S query=normalizedLog(key);return !query.length||[normalizedLog(text) containsString:query];}
 NSArray *words=[key isEqual:@"分类·婚姻"]?@[@"婚约",@"赐婚",@"结婚",@"订婚",@"成婚",@"退婚",@"婚礼",@"婚事",@"婚期",@"婚房",@"成亲",@"迎娶",@"嫁",@"娶",@"和离",@"结为夫妻",@"联姻",@"庚帖",@"圆房",@"结为连理",@"续弦",@"复婚",@"入赘",@"入宫为妃",@"入宫为"]:
 [key isEqual:@"分类·生育"]?@[@"孕",@"分娩",@"临产",@"生下",@"诞下",@"产子",@"产女",@"产下",@"流产",@"有喜",@"胎",@"喜脉",@"难产",@"身怀六甲",@"生子",@"为孩子赐名",@"孩子生了下来",@"一尸两命"]:
 [key isEqual:@"分类·疾病"]?@[@"病",@"康复",@"痊愈",@"染疾",@"患疾",@"医治",@"积郁成疾",@"伤势",@"重伤",@"中毒",@"失明",@"失忆",@"身体虚寒",@"治愈",@"失去了视力",@"身受重伤",@"残疾",@"昏迷"]:
 [key isEqual:@"分类·死亡"]?@[@"去世",@"病逝",@"过世",@"死亡",@"身亡",@"离世",@"亡故",@"斩首",@"薨",@"寿终",@"早逝",@"逝世",@"阵亡",@"暴毙",@"不幸殒命",@"难产而亡",@"急症而亡",@"撒手人寰",@"自缢",@"服毒而亡",@"处斩",@"一尸两命",@"夭折",@"难产而死",@"已逝"]:
 [key isEqual:@"分类·任免"]?@[@"任命",@"升任",@"升职",@"贬",@"罢免",@"免职",@"调任",@"辞官",@"致仕",@"革职",@"就任",@"封为",@"册封",@"削去了爵位",@"失去了爵位",@"卸除了身上的职务",@"被废为",@"继承了他的位置",@"降职",@"升迁",@"提拔",@"授官"]:@[];
 for(U j=0;j<words.count;j++)if([text containsString:words[j]])return YES;
 return NO;
}

static UIView *bar;
static UITextField *queryBox;
static UIButton *badgeCount;
static UILabel *inlineStat;
static S currentWord;
static unsigned hiddenRow[500],heldList;
static int nHidden,filteredPage=-1,filteredSize;
static unsigned heldRows[10];
static int heldRowsCount;
static P heldReportRoot;
static U heldReportRun;
static NSArray *heldRowNames;
static XY heldReportSize;static BOOL heldReportSizeValid;static float heldReportScroll;
static void inlineSelect(S key,BOOL global);
static void inlineStatus(void);
static BOOL restoreGeneratedReportRows(BOOL own);
static BOOL heldOwnerSame(void){
 if(!heldList||heldRowsCount<1||heldRowsCount>10||heldRowNames.count!=(U)heldRowsCount)return NO;
 fault=0;P content=managed(heldList),root=field("root0");
 if(!root||root!=heldReportRoot||campaign!=heldReportRun||rootInt(root,"alllogpagenum")!=filteredPage||
 !existsUnity(content)||fault){fault=0;return NO;}
 P tr=invoke(root,"get_transform",0,0);
 if(!tr||childObj(tr,"alllog/rect/content")!=content||fault){fault=0;return NO;}
 return YES;
}
static void restoreRows(void){
 BOOL own=heldOwnerSame();int restored=restoreGeneratedReportRows(own)?1:0;
 P content=managed(heldList);unsigned char yes=1;
 for(int j=0;j<nHidden;j++){
 if(own){
 fault=0;P obj=managed(hiddenRow[j]);
 if(existsUnity(obj)&&existsUnity(content)){
 P parent=invoke(invoke(obj,"get_transform",0,0),"get_parent",0,0);
 S name=asText(invoke(obj,"get_name",0,0));BOOL known=NO;
 for(int k=0;k<heldRowsCount;k++)if(heldRows[k]&&obj==managed(heldRows[k])&&[name isEqual:heldRowNames[k]]){known=YES;break;}
 if(known&&parent&&invoke(parent,"get_gameObject",0,0)==content&&!fault){invoke(obj,"SetActive",1,(P[]){&yes});if(!fault)restored++;}
 }}
 if(hiddenRow[j])gchandle_free(hiddenRow[j]);hiddenRow[j]=0;
 }
 fault=0;if(own&&restored&&existsUnity(content)){
 P tr=invoke(content,"get_transform",0,0);BOOL active=boolean(invoke(content,"get_activeInHierarchy",0,0));
 if(active&&!fault)invoke(heldReportRoot,"refreshAllLogHeight",1,(P[]){tr});
 else if(!fault&&heldReportSizeValid)invoke(tr,"set_sizeDelta",1,(P[]){&heldReportSize});
 fault=0;P above=invoke(tr,"get_parent",0,0),scroll=component(invoke(above,"get_gameObject",0,0),"ScrollRect");
 if(scroll&&!fault){invoke(scroll,"StopMovement",0,0);invoke(scroll,"set_verticalNormalizedPosition",1,(P[]){&heldReportScroll});}
 }
 for(int j=0;j<heldRowsCount;j++){if(heldRows[j])gchandle_free(heldRows[j]);heldRows[j]=0;}
 heldRowsCount=0;heldRowNames=nil;heldReportRoot=0;heldReportRun=0;heldReportSizeValid=NO;
 if(heldList)gchandle_free(heldList);heldList=0;nHidden=0;filteredPage=-1;filteredSize=0;fault=0;
}
static void collapseBar(void){
 [bar endEditing:YES];[bar removeFromSuperview];bar=nil;queryBox=nil;badgeCount=nil;inlineStat=nil;
 [filterBadge setTitle:currentWord.length?@"已筛选":@"筛选" forState:0];
}
static void stopBar(void){
 restoreRows();resetFullReport();currentWord=nil;collapseBar();
}
static void selectLogs(S word){inlineSelect(word,NO);}
static NSArray *filters(void){return @[@"清除",@"婚姻",@"生育",@"疾病",@"死亡",@"任免"];}
static void setBarFrame(void){
 UIWindow *w=window();if(!bar||!w)return;
 Rect b=w.bounds,anchor=filterBadge.frame;Insets sa=w.safeAreaInsets;
 double width=smaller(527,b.w-sa.left-sa.right-10);
 double left=sa.left+(b.w-sa.left-sa.right-width)*.5;
 bar.frame=(Rect){left,anchor.y+anchor.h+2,width,76};
 [w bringSubviewToFront:bar];[w bringSubviewToFront:seal];
}
static void startBar(void){
 if(bar)return;
 UIScrollView *strip=[UIScrollView new];bar=strip;strip.clipsToBounds=YES;
 strip.backgroundColor=ink(0x421913,.97);line(strip,0xd5a060,7);[window() addSubview:strip];setBarFrame();
 queryBox=[UITextField new];queryBox.frame=(Rect){5,4,120,36};queryBox.backgroundColor=ink(0xffeed3,1);
 if(currentWord.length&&![currentWord hasPrefix:@"分类·"])queryBox.text=currentWord;queryBox.placeholder=@"关键词";queryBox.textColor=ink(0x4f1b11,1);queryBox.textAlignment=1;queryBox.clearButtonMode=1;queryBox.font=[UIFont systemFontOfSize:15 weight:0];line(queryBox,0xd5a060,4);[strip addSubview:queryBox];
 badgeCount=button(strip,@"搜索",(Rect){129,4,62,36},@selector(inlineLog:));badgeCount.tag=9;
 NSArray *a=filters();
 for(int i=0;i<6;i++){UIButton *bt=button(strip,a[i],(Rect){195+i*55,4,52,36},@selector(inlineLog:));bt.tag=i;}
 inlineStat=caption(strip,@"输入关键词或选择分类",(Rect){5,45,510,27},12,0xffdb91);
 inlineStat.numberOfLines=1;inlineStat.minimumScaleFactor=.66;
 strip.contentSize=(Size){527,76};inlineStatus();
}


#include "full_report.inc"
static void watchLog(void){
 static double after=0;double now=[NSDate.date timeIntervalSinceReferenceDate];
 if(now<after)return;after=now+.16;
 P dialog=visibleReport();if(dialog&&!logWasOpen&&panel&&!logSheet){saveScroll();fold();}showFilter(dialog);
 P list=dialog?logList():0;BOOL active=dialog!=0;
 if(!active&&logSheet&&panel){fold();logSheet=NO;}
 if(!panel)logSheet=NO;
 if(!active||!filterBadge){if(bar||heldList||currentWord)stopBar();}
 if(active){
 if(bar)setBarFrame();
 if(!logWasOpen){restoreRows();clearLogs();currentWord=nil;}
 if(currentWord.length)watchFullReport();
 else if(list){fault=0;copyLog(list,NO);}
 fault=0;inlineStatus();
 }else if(logOwner&&field("root0")!=logOwner){clearLogs();logOwner=0;}
 logWasOpen=active;fault=0;
 if(panel&&showingHome&&homeHadLog!=active)home();
}
static void reports(S key,int page){
 resumePage=nil;editorPID=0;editorKey=nil;pageOwner=0;
 P list=logList();BOOL live=list!=0;
 if(live){fold();showFilter(visibleReport());startBar();if(key.length)beginFullReport(key);return;}
 logSheet=NO;detachFilter();
 if(live&&!logWasOpen){clearLogs();logWasOpen=YES;}
 if(live&&!copyLog(list,YES)){
 fault=0;Box wait=box(@"密报筛选",@"本页文字尚未就绪，可刷新或收起查看原版。");
 item(wait,@"重新读取",^{reports(key,0);});item(wait,@"收起",^{fold();});finish();return;
 }
 if(!recentLog.count){note(@"本局尚未读到密报。月终密报显示时点击奏折，可直接筛选。",^{home();});return;}
 NSMutableArray *matches=[NSMutableArray new];int count=0;
 for(U k=0;k<pageOrder.count;k++){
 if(!allSeen&&[pageOrder[k]intValue]!=logPage)continue;
 NSArray *entries=logPages[pageOrder[k]];
 for(U j=0;j<entries.count;j++){S text=entries[j];count++;if(logHit(text,key))[matches addObject:text];}
 }
 int idx=(U)page*4<matches.count?page:0;
 S desc=fmt(@"%@ · %@　%lu/%d 条",allSeen?fmt(@"已读 %lu 页",pageOrder.count):(live?@"原版当前页":@"最近阅读的一页"),key.length?key:@"全部",matches.count,count);
 for(U j=idx*4;j<matches.count&&j<idx*4+4;j++)desc=fmt(@"%@\n\n%@",desc,matches[j]);
 Box b=box(@"密报筛选",desc);
 if(pageOrder.count>1)item(b,allSeen?@"只筛选最近一页":@"筛选本次已读全部页",^{allSeen=!allSeen;reports(key,0);});
 if(live)item(b,@"全报搜索 · 含未打开页",^{ask(@"筛选全部密报",@"输入姓名或关键词，检索本次密报全部页",key,NO,^(S s){beginFullReport(s);});});
 item(b,@"按姓名或关键词筛选",^{ask(@"筛选密报",@"输入原文中的姓名或关键词，留空显示全部",key,NO,^(S s){reports(s,0);});});
 item(b,live?@"收起 · 回原版点黄字":@"收起",^{fold();});item(b,@"刷新",^{reports(key,0);});
 if(idx)item(b,@"上一页",^{reports(key,idx-1);});
 if((U)(idx+1)*4<matches.count)item(b,@"下一页",^{reports(key,idx+1);});
 if(key.length)item(b,@"清除筛选",^{reports(@"",0);});
 NSArray *tags=@[@"婚姻",@"生育",@"疾病",@"死亡",@"任免"];
 for(U k=0;k<tags.count;k++){S t=tags[k];item(b,fmt(@"%@ · 事件归类",t),^{if(live)beginFullReport(fmt(@"分类·%@",t));else reports(fmt(@"分类·%@",t),0);});}
 closeBox(b,@"关闭");
}

#include "sex2k.h"
#include "age18.inc"
static void ageEdit(int pid){
 if(locks[@(pid)]){note(@"请先在捏脸页解除驻颜",^{card(pid);});return;}
 P r=permit();if(!r)return;
 P p=person(pid);if(!p){report(@"ZZ-AGE-001",@"人物已变化");return;}
 int e=king(),yr=val(r,"get_year"),mo=val(r,"get_month");
 int age=val(p,"get_age"),m=val(p,"get_birthm"),d=val(p,"get_birthd");
 S who=nameOf(pid);
 if(fault||!who.length||age<0||m<1||m>12||d<1||d>31){report(@"ZZ-AGE-001",@"无法核对年龄和生日");return;}
 ask(fmt(@"%@ · 年龄",who),fmt(@"当前 %d 岁　生日 %d 月 %d 日，保持不变。输入 1 至 99。",age,m,d),fmt(@"%d",age),YES,^(S t){
 int v=number(t,1,99);
 if(v<1){note(@"请输入 1 至 99",^{card(pid);});return;}
 if(v==age){card(pid);return;}
 Box confirm=box(@"修改年龄",fmt(@"%@  #%d　%d → %d 岁\n只改当前年龄，原生日和婚期不变。不会补跑或撤回过往事件。",who,pid,age,v));
 item(confirm,@"取消",^{card(pid);});
 item(confirm,@"确认修改",^{
 P now=permit();if(!now)return;
 P q=person(pid);
 if(!q||q!=p||e!=king()||yr!=val(now,"get_year")||mo!=val(now,"get_month")||![nameOf(pid)isEqual:who]||age!=val(q,"get_age")||m!=val(q,"get_birthm")||d!=val(q,"get_birthd")||fault){report(@"ZZ-AGE-002",@"人物或日期已变化，请重新选择");return;}
 int goal=v;invoke(q,"set_age",1,(P[]){&goal});
 if(fault||val(q,"get_age")!=v||val(q,"get_birthm")!=m||val(q,"get_birthd")!=d||fault){report(@"ZZ-AGE-003",@"未能核实修改结果，请核对该人物");return;}
 if(find("Canvas1/info")&&infoID(now)==pid){int id0=pid;invoke(now,"showinfo",1,(P[]){&id0});}
 card(pid);
 });finish();
 });
}
static P deceased(int pid);
static void deadInfo(int pid,int page);
static NSArray *deceasedIDs(void);
static void deadInfoFrom(int pid,Action back);
static void deadListFrom(int page,Action exit);
static void kinButton(Box b,S title,int id0){
 if(id0<=0){disabled(b,fmt(@"%@ · 未记录",title));return;}
 P p=person(id0);
 if(p&&!fault){
 S key=speechKey(id0);if(!key||fault)return;
 item(b,fmt(@"%@ · %@　%d 岁",title,identity(id0),val(p,"get_age")),^{
 if(!permit())return;
 if([key isEqual:speechKey(id0)]&&!fault)card(id0);else report(@"ZZ-KIN-002",@"人物资料已变化，请重新打开");});
 }else if(!fault&&deceased(id0)){
 item(b,fmt(@"%@ · %@　已故",title,identity(id0)),^{deadInfo(id0,0);});
 }else disabled(b,fmt(@"%@ · #%d 未载入或已离开",title,id0));
}
static __attribute__((noinline,used)) int kinKind(int id0,int fa,int mo,int other,int f,int m){
 if(id0<=0||other<=0||other==id0)return 0;
 if(f==id0||m==id0)return 1;
 if(other==fa||other==mo)return 0;
 int shared=(fa>0&&fa==f)+(mo>0&&mo==m);
 return shared?shared+1:0;
}
static void kinPage(int pid,int page,BOOL siblings){
 if(!permit())return;
 P p=person(pid);S key=speechKey(pid);if(!p||!key||fault)return;
 int e=king(),fa=val(p,"get_fa"),mo=val(p,"get_mo"),partner0=val(p,"get_par"),wait=val(p,"get_waitm");
 NSArray *people=ids();NSMutableArray *kids=[NSMutableArray new],*peers=[NSMutableArray new];
 for(U i=0;i<=people.count&&!fault;i++){
 int other=i==people.count?e:[people[i]intValue];if(other==pid)continue;
 P q=person(other);if(!q)continue;
 int kind=kinKind(pid,fa,mo,other,val(q,"get_fa"),val(q,"get_mo"));
 if(kind==1)[kids addObject:@(other)];
 if(kind>=2)[peers addObject:@(other)];
 }
 if(fault){report(@"ZZ-KIN-001",@"人物亲属记录不完整");return;}
 NSArray *list=siblings?peers:kids;
 int index=page*6<list.count?page:0;
 remember(^{if([key isEqual:speechKey(pid)])kinPage(pid,index,siblings);else home();},e);
 Box b=box(@"亲属与婚姻",fmt(@"%@ · 在世子女 %lu 人，兄弟姐妹 %lu 人\n按当前父母记录查找，含同父或同母。",identity(pid),kids.count,peers.count));
 kinButton(b,@"父亲",fa);kinButton(b,@"母亲",mo);
 if(partner0>0){
 kinButton(b,wait>0?fmt(@"婚约 · 余 %d 月",wait):@"配偶",partner0);
 if(pid!=e&&partner0!=e&&partner0!=pid&&person(partner0))item(b,@"查看双方好感与爱意",^{pairPage(pid,partner0);});
 }else disabled(b,@"未记录婚配对象");
 item(b,siblings?@"切换至在世子女":@"切换至兄弟姐妹",^{kinPage(pid,0,!siblings);});
 for(U j=index*6;j<list.count&&j<index*6+6;j++)kinButton(b,siblings?@"手足":@"子女",[list[j]intValue]);
 if(!list.count)disabled(b,siblings?@"未查到在世兄弟姐妹":@"未查到在世子女");
 if(index)item(b,@"上一页",^{kinPage(pid,index-1,siblings);});
 if((index+1)*6<list.count)item(b,@"下一页",^{kinPage(pid,index+1,siblings);});
 item(b,@"返回人物",^{card(pid);});finish();
}
static void tagBrowse(int t,int page){
 if(!permit()||t<0||t>21)return;
 int e=king();NSArray *all=ids();NSMutableArray *list=[NSMutableArray new];
 for(U j=0;j<=all.count&&!fault;j++){
 int pid=j?[all[j-1]intValue]:e;P p=person(pid);
 if(p&&has(p,t))[list addObject:@(pid)];
 }
 if(fault){report(@"ZZ-NPC-005",@"无法完整读取人物特质");return;}
 int idx=page*8<list.count?page:0;
 remember(^{tagBrowse(t,idx);},e);
 Box b=box(tag(t),fmt(@"符合条件的在世人物 · %lu 人",list.count));
 for(U j=idx*8;j<list.count&&j<idx*8+8;j++){
 int pid=[list[j]intValue];kinButton(b,pid==e?@"主控":jobOf(person(pid)),pid);}
 if(idx)item(b,@"上一页",^{tagBrowse(t,idx-1);});
 if((idx+1)*8<list.count)item(b,@"下一页",^{tagBrowse(t,idx+1);});
 item(b,@"返回名册",^{backList();});finish();
}
static void tagDirectory(void){
 if(!permit())return;
 Box b=box(@"按特质查人",@"查询主控及在世 NPC。伤病、血脉与身份状态仅供筛选。");
 for(int i=0;i<22;i++)item(b,tag(i),^{tagBrowse(i,0);});
 item(b,@"返回名册",^{backList();});finish();
}

static void starList(int page,S query){
 if(!permit())return;
 NSArray *all=ids();NSMutableArray *list=[NSMutableArray new];
 for(U j=0;j<all.count&&!fault;j++){
 int id0=[all[j]intValue];P p=person(id0);
 if(!p||!boolean(invoke(p,"get_onstar",0,0)))continue;
 if(query.length&&![identity(id0) containsString:query]&&![jobOf(p) containsString:query])continue;
 [list addObject:@(id0)];}
 if(fault){report(@"ZZ-STAR-001",@"原版关注列表尚未就绪");return;}
 int idx=page*8<list.count?page:0;
 remember(^{starList(idx,query);},king());
 Box b=box(@"原版关注列表",fmt(@"在世 NPC · %lu 人。关注状态沿用原版人物详情页。",list.count));
 item(b,@"查找姓名、编号或官职",^{ask(@"搜索关注列表",@"留空显示全部",query,NO,^(S text){starList(0,text);});});
 if(query.length)item(b,@"显示全部",^{starList(0,@"");});
 for(U i=idx*8;i<list.count&&i<idx*8+8;i++){int id0=[list[i]intValue];kinButton(b,jobOf(person(id0)),id0);}
 if(idx)item(b,@"上一页",^{starList(idx-1,query);});
 if((idx+1)*8<list.count)item(b,@"下一页",^{starList(idx+1,query);});
 item(b,@"返回名册",^{backList();});finish();
}
/* Blackening: native person.get_blacknum / set_blacknum, Int32 ni[33]. */
static void blackeningEdit(int pid){
 P root=permit();if(!root)return;
 P p=person(pid);int emperor=king();U owner=campaign;S key=speechKey(pid),nm=nameOf(pid);
 if(!p||!key.length||!nm.length||fault){report(@"ZZ-BLACK-001",@"人物或黑化值尚未就绪");return;}
 int old=val(p,"get_blacknum");
 if(fault){report(@"ZZ-BLACK-001",@"原版黑化值读取失败");return;}
 ask(fmt(@"%@ · 黑化值",nm),fmt(@"原值 %d；可输入 0 至 100 的整数。会影响后续原版黑化事件。",old),@"",YES,^(S s){
 int v=number(s,0,100);if(v<0){note(@"请输入 0 至 100 的整数",^{card(pid);});return;}
 Box b=box(@"确认修改黑化值",fmt(@"%@  #%d\n黑化值 %d → %d\n不立即触发事件；后续沿用原版判定。",nm,pid,old,v));
 item(b,@"取消",^{card(pid);});
 item(b,@"确认修改",^{
 P now=permit();if(!now)return;P q=person(pid);
 if(now!=root||owner!=campaign||king()!=emperor||p!=q||!q||![key isEqual:speechKey(pid)]||val(q,"get_blacknum")!=old||fault){report(@"ZZ-BLACK-002",@"人物、存档或黑化值已变化，未修改");return;}
 if(v==old){card(pid);return;}
 int value=v;invoke(q,"set_blacknum",1,(P[]){&value});
 if(fault||val(q,"get_blacknum")!=v||fault){
 fault=0;P check=person(pid);
 if(check==q&&campaign==owner&&field("root0")==root&&[key isEqual:speechKey(pid)]&&!fault){
 int saved=old;invoke(q,"set_blacknum",1,(P[]){&saved});
 BOOL restored=!fault&&val(q,"get_blacknum")==old&&!fault;
 report(@"ZZ-BLACK-003",restored?@"原版回读失败，已恢复原值。":@"原版回读及恢复未确认，请核对当前值。");
 }else report(@"ZZ-BLACK-003",@"原版回读失败，人物身份变化，未继续写入。");
 return;}
 card(pid);
 });finish();
 });
}
static S personalityLabel(int value){
 switch(value){case 0:return @"刚正";case 1:return @"风流";case 2:return @"温柔";case 3:return @"绿茶";default:return @"未核实";}
}
static void personality(int pid){
 if(!permit())return;
 P p=person(pid);S key=speechKey(pid);if(!p||!key||fault)return;
 int current=val(p,"get_cha");
 if(fault||current<0||current>3){report(@"ZZ-CHA-001",@"当前性格编号未核实，保留原值");return;}
 Box b=box(@"选择人物性格",fmt(@"%@ · 当前性格 %@\n仅改性格值，保留特质、外貌与关系。",identity(pid),personalityLabel(current)));
 for(int k=0;k<=3;k++){
 S title=personalityLabel(k);
 if(k==current){disabled(b,title);continue;}
 item(b,title,^{
 Box c=box(@"确认更换性格",fmt(@"%@ · 性格 %@ → %@\n将影响原版后续对话及行为判断。",identity(pid),personalityLabel(current),personalityLabel(k)));
 item(c,@"取消",^{personality(pid);});
 item(c,@"确认修改",^{
 if(!permit())return;P now=person(pid);
 if(!now||now!=p||![key isEqual:speechKey(pid)]||val(now,"get_cha")!=current||fault){report(@"ZZ-CHA-003",@"人物或原值已变化");return;}
 int value=k;invoke(now,"set_cha",1,(P[]){&value});
 if(fault||val(now,"get_cha")!=k||fault){fault=0;int old=current;invoke(now,"set_cha",1,(P[]){&old});report(@"ZZ-CHA-004",@"回读失败，已尝试恢复");return;}
 personality(pid);
 });finish();});}
 item(b,@"返回人物",^{card(pid);});finish();
}

static void o123cure(int pid),o123json(int pid),o124data(int pid);
static void card(int pid){
 P root=guard();if(!root)return;
 P p=person(pid);if(!p){report(@"ZZ-NPC-002",@"未找到存活人物");return;}
 int emperor=king();S nm=nameOf(pid),role=jobOf(p);
 int age=val(p,"get_age"),m=val(p,"get_birthm"),d=val(p,"get_birthd");
 if(pid==emperor){
 S info=fmt(@"%d 岁　生日 %d 月 %d 日\n政略 %.2f　军事 %.2f　声望 %.2f\n黑化值 %d",age,m,d,attr(p,0),attr(p,1),attr(p,2),val(p,"get_blacknum"));
 if(fault){report(@"ZZ-NPC-003",@"未能读取主控");return;}
 remember(^{if(king()==pid&&[nameOf(pid)isEqual:nm])card(pid);else home();},pid);
 selectedID=pid;Box main=box(fmt(@"主控 · %@",nm),info);
 if(!paused){
 if(val(person(pid),"get_age")>=18||hasPill(pid))item(main,hasPill(pid)?@"避孕丹 · 已生效":@"避孕丹",^{pillPage(pid);});
 pairRow(@"捏脸与衣饰",^{appearance(pid,nil,nil);},@"修改姓名",^{renameCard(pid);});
 pairRow(@"年龄",^{ageEdit(pid);},@"生日",^{birthday(pid);});
 pairRow(@"性格",^{personality(pid);},@"特质",^{traits(pid);});
 pairRow(@"血脉修改",^{modify127(pid,1);},@"状态修改",^{modify127(pid,0);});
 pairRow(@"消除伤病状态",^{o123cure(pid);},@"人物原始数据",^{o124data(pid);});
 pairRow(@"政略",^{edit(pid,0,@"政略");},@"军事",^{edit(pid,1,@"军事");});
 pairRow(@"声望",^{edit(pid,2,@"声望");},@"亲属与婚姻",^{kinPage(pid,0,NO);});
 item(main,@"黑化值",^{blackeningEdit(pid);});
 }
 item(main,@"返回名册",^{backList();});closeBox(main,@"关闭");return;
 }
 int l=rel(p,"getshowloyalty",emperor),love=rel(p,"getlove",emperor);
 S desc=fmt(@"%@　%d 岁　生日 %d 月 %d 日\n政略 %.2f　军事 %.2f　声望 %.2f\n影响力 %d　对女帝忠诚 %d　爱意 %d\n黑化值 %d",role,age,m,d,attr(p,0),attr(p,1),attr(p,2),val(p,"geteff"),l,love,val(p,"get_blacknum"));
 if(fault){report(@"ZZ-NPC-003",@"未能完整读取此人");return;}
 remember(^{if([nameOf(pid)isEqual:nm])card(pid);else home();},emperor);
 selectedID=pid;
 Box b=box(fmt(@"%@  #%d",nm,pid),desc);
 if(!b)return;
 // This addon detail replaces its previous panel; exiting it retains no visited ID.
 if(!paused){
 item(b,@"定位到原版人物详情",^{nativeInfo(pid,nil);});
 if(age>=18||hasPill(pid))item(b,hasPill(pid)?@"避孕丹 · 已生效":@"避孕丹",^{pillPage(pid);});
 item(b,@"人物操作与诏令",^{orders(pid);});
 pairRow(@"捏脸与衣饰",^{appearance(pid,nil,nil);},@"修改姓名",^{renameCard(pid);});
 pairRow(@"年龄",^{ageEdit(pid);},@"生日",^{birthday(pid);});
 if(age>18){if(lockMode(locks[@(pid)])==2)disabled(b,@"重返十八岁 · 已开启（解除驻颜可关闭）");else item(b,@"重返十八岁",^{age18Panel(pid);});}
 item(b,fmt(@"性别 · %@",val(p,"get_sex")==3?@"男性":val(p,"get_sex")==4?@"女性":@"未核实"),^{sexEdit(pid);});
 pairRow(@"性格",^{personality(pid);},@"特质",^{traits(pid);});
 pairRow(@"血脉修改",^{modify127(pid,1);},@"状态修改",^{modify127(pid,0);});
 pairRow(@"消除伤病状态",^{o123cure(pid);},@"人物原始数据",^{o124data(pid);});
 pairRow(@"政略",^{edit(pid,0,@"政略");},@"军事",^{edit(pid,1,@"军事");});
 pairRow(@"声望",^{edit(pid,2,@"声望");},@"亲属与婚姻",^{kinPage(pid,0,NO);});
 pairRow(@"对女帝的忠诚",^{edit(pid,3,@"对女帝的忠诚");},@"对女帝的爱意",^{edit(pid,4,@"对女帝的爱意");});
 item(b,@"黑化值",^{blackeningEdit(pid);});
 pairRow(@"两人关系",^{pickOther(pid,@"",0);},@"自定义对话",^{speech(pid);});
 }
 if(paused)item(b,@"查看特质",^{traits(pid);});item(b,@"返回名册",^{backList();});closeBox(b,@"关闭");
}
static void browse(S filter,S group,int page,int children){
 P root=guard();if(!root)return;
 // The addon detail has no persisted pin; only the still-open original profile qualifies.
 int current=currentRosterProfile(root),focused=current<0?-current:current;NSArray *recent=focused>0?@[@(focused)]:@[];
 pinID=focused;selectedID=focused;
 NSArray *all=ids();int emperor=king();NSMutableArray *names=[NSMutableArray new],*numbers=[NSMutableArray new];
 for(U i=0;i<all.count&&!fault;i++){
 int pid=[all[i] intValue];if(group&&![groups[group] containsObject:@(pid)])continue;
 P p=person(pid);if(!p){if(fault)break;continue;}
 if(children&&val(p,"get_fa")!=emperor&&val(p,"get_mo")!=emperor)continue;
 S nm=nameOf(pid),role=jobOf(p);
 if(filter.length&&![nm containsString:filter]&&![role containsString:filter]&&![fmt(@"%d",pid)isEqual:filter]&&![fmt(@"#%d",pid)isEqual:filter])continue;
 [numbers addObject:@(pid)];[names addObject:fmt(@"%@ #%d · %@ · %d岁",nm,pid,role,val(p,"get_age"))];
 }
 if(fault){report(@"ZZ-NPC-001",@"存活名册或人物数据暂不可用");return;}
 // Existing living list is unchanged. Only the currently open deceased original profile may appear.
 // An existing group admits a deceased profile only by its retained exact membership, never by guessing a role.
 // The explicitly living-children view stays living-only; the home revival list remains exhaustive.
 U living=names.count;NSMutableDictionary *deadRows=[NSMutableDictionary new],*alreadyListed=[NSMutableDictionary new];
 for(U j=0;j<numbers.count;j++)alreadyListed[numbers[j]]=@1;U owner=campaign;S branch=privateGeneration?:@"";
 if(!children){
 for(U di=0;di<recent.count;di++){NSNumber *number=recent[di];
 int pid=number.intValue;
 if(alreadyListed[number]||(group&&![groups[group] containsObject:number]))continue;
 P p=deceased(pid);if(fault)break;if(!p)continue;
 S nm=nameOf(pid),role=jobOf(p);int year=val(p,"get_deadyear"),age=val(p,"get_age");
 if(fault)break;
 if(filter.length&&![nm containsString:filter]&&![role containsString:filter]&&![@"已故" containsString:filter]&&![@"亡故" containsString:filter]&&![fmt(@"%d",pid)isEqual:filter]&&![fmt(@"#%d",pid)isEqual:filter])continue;
 [numbers addObject:number];[names addObject:fmt(@"%@ #%d · 已故 · %@ · %d岁",nm,pid,role,age)];
 // Retain immutable display identity and exact object pointer, never pass a dead row to card().
 deadRows[number]=@[@((U)p),@(year),nm];
 }
 if(fault||root!=field("root0")||owner!=campaign||![(privateGeneration?:@"")isEqual:branch]||emperor!=king()){report(@"ZZ-NPC-001",@"已故名册或当前存档已变化");return;}
 }
 NSMutableDictionary *display=[NSMutableDictionary new],*inserted=[NSMutableDictionary new];
 for(U j=0;j<numbers.count;j++)display[numbers[j]]=names[j];
 NSMutableArray *orderedNames=[NSMutableArray new],*orderedNumbers=[NSMutableArray new];
 for(U j=0;j<recent.count;j++){NSNumber *key=recent[j];S label=display[key];if(!label||inserted[key])continue;
  [orderedNumbers addObject:key];[orderedNames addObject:label];inserted[key]=@1;
 }
 U pinned=orderedNumbers.count;
 for(U j=0;j<numbers.count;j++){NSNumber *key=numbers[j];if(inserted[key])continue;
  [orderedNumbers addObject:key];[orderedNames addObject:names[j]];
 }
 names=orderedNames;numbers=orderedNumbers;
 U start=page>=0?(U)page*6:0;if(start>=names.count)start=names.count?((names.count-1)/6)*6:0;
 remember(^{browse(filter,group,page,children);},emperor);
 Box b=box(group?: (children?@"在世子女":@"人物名册"),fmt(@"在世 %lu 人 · 当前已故 %lu 人　%lu / %lu 页　姓名、官职或编号",living,(names.count-living),start/6+1,names.count?(names.count+5)/6:1));
 if(!b){recentRosterClear();return;}
 rosterVisible=YES;renderedRosterID=current;renderedRosterRoot=root;renderedRosterRun=owner;renderedRosterKing=emperor;renderedRosterBranch=branch;lastFilter=filter;lastGroup=group;lastPage=(int)(start/6);lastChildren=children;
 input=[UITextField new];input.frame=(Rect){0,y,span-78,42};input.backgroundColor=ink(0xffeed3,1);
 input.textColor=ink(0x4f1b11,1);input.textAlignment=1;input.clearButtonMode=1;input.font=[UIFont systemFontOfSize:16 weight:0];input.text=filter?:@"";line(input,0xd5a060,5);[rows addSubview:input];
 rowButton(@"搜索",span-72,72,^{S q=input.text?:@"";[panel endEditing:YES];browse(q,group,0,children);});y+=48;
 if(filter.length||group||children)item(b,@"清除筛选 · 全部人物",^{browse(@"",nil,0,0);});
 if(!paused)pairRow(@"特质筛选",^{tagDirectory();},@"我的关注",^{starList(0,@"");});
 item(b,fmt(@"主控 · %@",identity(emperor)),^{listOffset146=rows.contentOffset;if(king()==emperor)card(emperor);else backList();});
 // Only the active original profile is pinned here; home retains the complete 已故与复活 list.
 for(U i=start;i<names.count&&i<start+6;i++){
 int pid=[numbers[i]intValue];NSArray *row=deadRows[@(pid)];
 item(b,i<pinned?fmt(@"当前资料 · %@",names[i]):names[i],^{
 listOffset146=rows.contentOffset;if(!row){card(pid);return;}
 P now=guard();if(!now)return;
 P q=deceased(pid);
 if(now!=root||campaign!=owner||![(privateGeneration?:@"")isEqual:branch]||king()!=emperor||!q||(U)q!=[row[0]unsignedLongValue]||val(q,"get_deadyear")!=[row[1]intValue]||![nameOf(pid)isEqual:row[2]]||fault){report(@"ZZ-REV-006",@"人物或存档已变化，请重新选择");return;}
 deadInfoFrom(pid,^{backList();});
 });}

 if(start)rowButton(@"上一页",0,span/2-3,^{browse(filter,group,(int)start/6-1,children);});
 if(start+6<names.count)rowButton(@"下一页",span/2+3,span/2-3,^{browse(filter,group,(int)start/6+1,children);});
 if(start||start+6<names.count)y+=49;
 item(b,@"返回奏折",^{home();});closeBox(b,@"关闭");
}
static void refreshRosterProjection(P root,BOOL readOnly){
 if(!panel||!rosterVisible)return;
 if(!rosterScopeCurrent(root)){fault=0;fold();recentRosterClear();return;}
 int focused=currentRosterProfile(root);
 if(focused!=renderedRosterID||paused!=readOnly){
  S filter=lastFilter?:@"",group=lastGroup;int page=lastPage,children=lastChildren;
  browse(filter,group,page,children);
 }
}
static BOOL weddingPending(P p){
 int flag=70;return boolean(invoke(dataOf(p,"flags"),"Contains",1,(P[]){&flag}));
}
#include "wedding145.inc"
static void unions(int page,int kind){
 if(!guard())return;
 NSArray *all=ids();int e=king(),engaged=0,wed=0,odd=0;
 NSMutableArray *pairs=[NSMutableArray new],*labels=[NSMutableArray new];
 for(U j=0;j<all.count&&!fault;j++){
 int a=[all[j]intValue];P p=person(a);if(!p)continue;
 int b=val(p,"get_par");if(b<=0||b==e)continue;
 P q=person(b);if(!q)continue;
 if(a==b||val(q,"get_par")!=a){odd++;continue;}
 if(a>b)continue;
 int x=val(p,"get_waitm"),z=val(q,"get_waitm");
 BOOL held=weddingPending(p)||weddingPending(q);
 int mode=held?0:((x>0)!=(z>0)?2:(x>0?0:1));
 if(mode==0)engaged++;else if(mode==1)wed++;else odd++;
 if(kind!=mode)continue;
 S state=held?@"待原版处理":mode==2?@"待核对":mode==1?@"已婚":fmt(@"余 %d / %d 月",x,z);
 [pairs addObject:@[@(a),@(b)]];
 [labels addObject:fmt(@"%@ · %@　%@",nameOf(a),nameOf(b),state)];
 }
 if(fault){report(@"ZZ-PAIR-011",@"未能读取双方婚约");return;}
 if(page<0||(U)page*6>=pairs.count)page=0;
 int index=page;remember(^{unions(index,kind);},e);
 Box box0=box(kind==0?@"婚约":kind==1?@"已婚":@"婚期待核对",fmt(@"在世 NPC　婚约 %d 对　已婚 %d 对\n双方剩余月数按姓名顺序显示。关系不一致 %d 处。",engaged,wed,odd));
 item(box0,kind==0?@"查看已婚":@"查看婚约",^{unions(0,kind==0?1:0);});
 if(odd&&kind!=2)item(box0,@"查看婚期状态不一致的配对",^{unions(0,2);});
 for(U j=index*6;j<pairs.count&&j<index*6+6;j++){
 NSArray *pair=pairs[j];int a=[pair[0]intValue],b=[pair[1]intValue];
 item(box0,labels[j],^{
 if(!guard())return;
 P p=person(a),q=person(b);
 if(!p||!q||val(p,"get_par")!=b||val(q,"get_par")!=a||fault){unions(index,kind);return;}
 Box detail=box(@"双方资料",kind==1?fmt(@"%@ 与 %@ · 已成婚",identity(a),identity(b)):fmt(@"%@　%d 岁　婚期余 %d 月\n%@　%d 岁　婚期余 %d 月",identity(a),val(p,"get_age"),val(p,"get_waitm"),identity(b),val(q,"get_age"),val(q,"get_waitm")));
 if(!paused&&kind==0&&!weddingPending(p)&&!weddingPending(q)&&val(p,"get_waitm")>0&&val(q,"get_waitm")>0&&!fault)item(detail,@"修改婚期",^{wedding145(a,b,index,kind);});
 item(detail,nameOf(a),^{card(a);});item(detail,nameOf(b),^{card(b);});
 if(!paused&&a!=king()&&b!=king())item(detail,@"查看双方好感与爱意",^{pairPage(a,b);});
 item(detail,@"返回列表",^{unions(index,kind);});closeBox(detail,@"关闭");
 });
 }
 if(index)item(box0,@"上一页",^{unions(index-1,kind);});
 if((U)(index+1)*6<pairs.count)item(box0,@"下一页",^{unions(index+1,kind);});
 item(box0,@"返回奏折",^{home();});closeBox(box0,@"关闭");
}
static void court(void);

/* Pending proposals: mirror the *read* predicates of root.clearpro(false).
   Never invoke clearpro/showgov/getpro1/acceptpro/refusepro from the board. */
static int proposalInt(P p,const char *key){
 if(!p||strcmp(class_get_name(object_get_class(p)),"pro")){fault=2;return 0;}
 P f=class_get_field_from_name(object_get_class(p),key);int n=0;
 if(!f){fault=2;return 0;}field_get_value(p,f,&n);return n;
}

// Original mail group dns.apply[4], subtype 0 = birthday gift (apply400/401).
// Native <showapplyd>b__7 (d408b0): -1 hp, history60 both parties, loyalty,
// replaces only selected list index with Int32[0], destroys its row.
static UIButton *bdMailBadge;
static NSArray *bdMailQueue,*feastQueue;
static U bdMailRun;
static P bdMailRoot,bdMailList;
static int bdMailKing,bdMailYear,bdMailMonth,bdMailDone,bdMailPos;
static double bdMailNext,bdMailDBWait;
static S bdMailKey,bdMailBranch;
// Compact per-branch diagnostics: no names, person IDs, pointers or save writes.
static BOOL mailTraceArmed;
static NSMutableArray *mailTraceLines;
static S mailTraceLast[2],mailPageReason,mailFrameReason,mailCollectReason[2];
static void mailTraceStage(int group,S stage,S details){
 if(!mailTraceArmed)return;
 int ix=group==4?1:0;
 S line=fmt(@"G%d %@ %@ fault=%d",group,stage,details?:@"",fault);
 if([mailTraceLast[ix]isEqual:line])return;
 mailTraceLast[ix]=line;
 if(!mailTraceLines)mailTraceLines=[NSMutableArray new];
 [mailTraceLines addObject:line];
 if(mailTraceLines.count>80)[mailTraceLines removeObjectAtIndex:0];
}
static void mailTraceBegin(void){
 mailTraceArmed=YES;mailTraceLines=[NSMutableArray new];mailTraceLast[0]=mailTraceLast[1]=nil;
}
static S mailTraceCopy(void){
 mailTraceArmed=NO;
 return fmt(@"ZZ-MAIL-TRACE-2Z build66 (G4生日/G3宫宴)\n%@",[mailTraceLines componentsJoinedByString:@"\n"]?:@"暂无记录");
}
static void bdMailDetach(void){[bdMailBadge removeFromSuperview];bdMailBadge=nil;}
static BOOL bdMailActive(P obj){return obj&&!fault&&boolean(invoke(obj,"get_activeInHierarchy",0,0))&&!fault;}
static P bdMailGroup(void){
 P apply=field("apply");if(!apply||fault||array_object_header_size()!=32)return 0;
 const char *name=class_get_name(object_get_class(apply));
 if(!name||strcmp(name,"List`1[]")||array_length(apply)<5||array_length(apply)>10)return 0;
 P list=((P*)((char*)apply+32))[4];
 if(!list||fault||strcmp(class_get_name(object_get_class(list)),"List`1"))return 0;
 int n=val(list,"get_Count");
 if(fault||n<0||n>20000)return 0;
 return list;
}
static P bdMailContent(P list,int ix){
 if(!list||ix<0||ix>=val(list,"get_Count")||fault)return 0;
 P a=invoke(list,"get_Item",1,(P[]){&ix});
 return a&&!fault&&!strcmp(class_get_name(object_get_class(a)),"Int32[]")?a:0;
}
static BOOL bdMailGift(P a,int *pid,int *value){
 if(!a||array_length(a)!=3)return NO;
 int *c=ints(a,3);if(!c||c[0]!=0||c[1]<=0||c[2]<10)return NO;
 *pid=c[1];*value=c[2];return YES;
}
// Visibility is tied to native apply panel, not the presence of matching data.
// Canvas/apply is shared by root.showapply (批奏) and root.showpeople (人物).
// The actual back button is rebound on entry by each method, with the exact
// native root target and distinct back delegates. Do not infer from path or active header.
static BOOL bdMailApplyOwner(P r,P page){
 mailPageReason=@"P09 apply owner/back button";
 P tr=page?invoke(page,"get_transform",0,0):0;
 P back=tr?usable(childObj(tr,"bts/backbt")):0;
 if(!r||!back||fault)return NO;
 P e=invoke(back,"get_onClick",0,0);
 P base=startTraceCore("UnityEngine.Events","UnityEventBase");
 P cls=startTraceCore("UnityEngine.Events","InvokableCallList");
 if(!e||!base||!cls||fault)return NO;
 P calls=startTraceField(base,e,"m_Calls");
 P runtime=startTraceField(cls,calls,"m_RuntimeCalls");
 if(!runtime||val(runtime,"get_Count")!=1||fault)return NO;
 int ix=0;P one=invoke(runtime,"get_Item",1,(P[]){&ix});
 if(!one||fault||strcmp(class_get_name(object_get_class(one)),"InvokableCall"))return NO;
 P dg=dataOf(one,"Delegate");
 if(!dg||fault||invoke(dg,"get_Target",0,0)!=r||fault)return NO;
 const char *expected="<showapply>b__145_0";
 P wanted=class_get_method_from_name(object_get_class(r),expected,0);
 if(!wanted||fault)return NO;
 P df=class_get_field_from_name(object_get_class(dg),"method"),actual=0;
 if(df)field_get_value(dg,df,&actual);
 if(fault)return NO;
 if(actual==wanted)return YES;
 P reflected=invoke(dg,"get_Method",0,0);
 S nm=reflected?asText(invoke(reflected,"get_Name",0,0)):nil;
 if(fault||![nm isEqual:fmt(@"%s",expected)]){mailPageReason=@"P10 apply belongs to another native page";return NO;}
 return YES;
}
static P bdMailVisiblePage(P r){
 mailPageReason=@"P01 root/runtime";
 if(!r||!ready||!thread_current()||fault)return 0;
 P tr=invoke(r,"get_transform",0,0),obj=tr?childObj(tr,"apply"):0;
 mailPageReason=@"P06 apply inactive";if(!bdMailActive(obj)||fault)return 0;
 mailPageReason=@"P07 detail";if(bdMailActive(childObj(tr,"applydetail"))||fault)return 0;
 if(!bdMailApplyOwner(r,obj)||fault)return 0;
 const char *blocked[]={"Canvas1/info","Canvas/infotoface","Canvas/alllog","Canvas5/alllog","Canvas/config","Canvas1/chooselist1",0};
 for(int i=0;blocked[i];i++)if(bdMailActive(find(blocked[i]))||fault){mailPageReason=fmt(@"P08 blocked %s",blocked[i]);return 0;}
 mailPageReason=@"P00 visible";
 return obj;
}
static P bdMailPage(P r){
 P obj=bdMailVisiblePage(r);if(!obj||fault)return 0;
 mailPageReason=@"P02 game";if(!inGame()||fault)return 0;
 mailPageReason=@"P03 busy";if(busy(r)||fault)return 0;
 mailPageReason=@"P04 tutor";if(tutor()||fault)return 0;
 mailPageReason=@"P05 slot";if(slotLabLocked())return 0;
 mailPageReason=@"P00 ready";return obj;
}
static P bdMailRow(P page,int ix){
 P t=invoke(page,"get_transform",0,0);
 return t?childObj(t,fmt(@"content/bg4/bt%d",ix).UTF8String):0;
}
static BOOL bdMailDB(void){
 P f=class_get_field_from_name(dns,"ondb");unsigned char flag=0;
 if(!f){fault=2;return YES;}
 field_static_get_value(f,&flag);return flag!=0||fault;
}
static NSArray *bdMailCollect(P page,P list){
 int n=val(list,"get_Count"),k=king();mailCollectReason[1]=@"C01 list/count/king";
 if(fault||n<0||n>20000||k<=0)return nil;
 NSMutableArray *q=[NSMutableArray new];int shape=0,wrong=0,missing=0,rows=0,keys=0,low=0,high=0;
 for(int i=0;i<n;i++){
  P a=bdMailContent(list,i);if(!a||fault){mailCollectReason[1]=fmt(@"C02 invalid item index=%d count=%d",i,n);return nil;}
  int pid=0,value=0;
  if(!bdMailGift(a,&pid,&value)||pid==k){wrong++;continue;}
  shape++;if(shape==1||value<low)low=value;if(value>high)high=value;
  if(!person(pid)||fault){missing++;fault=0;continue;}
  P row=bdMailRow(page,i);if(!row||fault){rows++;fault=0;continue;}
  S key=speechKey(pid);if(!key||fault){keys++;fault=0;continue;}
  [q addObject:@[@(i),@(pid),@(value),key,@((U)a)]];
 }
 mailCollectReason[1]=fmt(@"C00 total=%d exact=%d excluded=%d personMissing=%d rowMissing=%d keyMissing=%d amountMin=%d amountMax=%d eligible=%lu",n,shape,wrong,missing,rows,keys,low,high,q.count);
 return !fault&&bdMailGroup()==list&&val(list,"get_Count")==n?q:nil;
}
// Exact native listener validation, using fields included in this shipped IL2CPP.
static S mailConfirmReason;
static P mailConfirmButton(P r,int ix,P content,int group){
 mailConfirmReason=@"L01 detail";
 if(group!=3&&group!=4)return 0;
 P tr=invoke(r,"get_transform",0,0),d=tr?childObj(tr,"applydetail"):0;
 if(!bdMailActive(d)||fault)return 0;
 mailConfirmReason=@"L02 原版按钮未启用";
 P bt=usable(childObj(invoke(d,"get_transform",0,0),group==4?"bt2":"bt1"));if(!bt||fault)return 0;
 mailConfirmReason=@"L03 onClick";
 P event=invoke(bt,"get_onClick",0,0);if(!event||fault)return 0;
 // GetPersistentEventCount is stripped from this version (UnityEventBase
 // metadata). Read the two real persistent lists and the runtime list instead.
 P base=startTraceCore("UnityEngine.Events","UnityEventBase");
 P cls=startTraceCore("UnityEngine.Events","InvokableCallList");
 P pg=startTraceCore("UnityEngine.Events","PersistentCallGroup");
 mailConfirmReason=@"L04 监听字段类型";if(!base||!cls||!pg)return 0;
 P calls=startTraceField(base,event,"m_Calls"),persistent=startTraceField(base,event,"m_PersistentCalls");
 P serialized=startTraceField(pg,persistent,"m_Calls"),rebuilt=startTraceField(cls,calls,"m_PersistentCalls"),runtime=startTraceField(cls,calls,"m_RuntimeCalls");
 mailConfirmReason=@"L05 监听列表缺失";if(!serialized||!rebuilt||!runtime||fault)return 0;
 int ns=val(serialized,"get_Count"),nb=val(rebuilt,"get_Count"),nr=val(runtime,"get_Count");
 mailConfirmReason=fmt(@"L06 监听数量 serialized=%d rebuilt=%d runtime=%d",ns,nb,nr);
 if(ns!=0||nb!=0||nr!=1||fault)return 0;
 int zero=0;P call0=invoke(runtime,"get_Item",1,(P[]){&zero});
 mailConfirmReason=@"L07 InvokableCall";if(!call0||fault||strcmp(class_get_name(object_get_class(call0)),"InvokableCall"))return 0;
 P dg=dataOf(call0,"Delegate");mailConfirmReason=@"L08 Delegate";if(!dg||fault)return 0;
 P target=invoke(dg,"get_Target",0,0);int n=-1,j=-1;
 mailConfirmReason=@"L09 监听对象/root";if(!candidateClosure(target,r,"<>c__DisplayClass172_0")||fault)return 0;
 mailConfirmReason=@"L10 监听组号/索引";if(!candidateInt(target,"n",&n)||!candidateInt(target,"j",&j)||n!=group||j!=ix||fault){mailConfirmReason=fmt(@"L10 组号=%d 索引匹配=%d",n,j==ix);return 0;}
 mailConfirmReason=@"L11 原生条目身份";if(dataOf(target,"content")!=content||fault)return 0;
 const char *expected=group==4?"<showapplyd>b__7":"<showapplyd>b__6";
 P wanted=class_get_method_from_name(object_get_class(target),expected,0);
 mailConfirmReason=@"L12 原生目标方法缺失";if(!wanted||fault)return 0;
 // The actual delegate stores MethodInfo* in its IntPtr "method" field.
 // Comparing identity needs no reflection allocation. Fall back to exact
 // reflected name only if direct equality is unavailable.
 P df=class_get_field_from_name(object_get_class(dg),"method"),actual=0;
 if(df)field_get_value(dg,df,&actual);
 if(actual!=wanted){
  P reflected=invoke(dg,"get_Method",0,0);
  S nm=reflected?asText(invoke(reflected,"get_Name",0,0)):nil;
  mailConfirmReason=@"L13 原生回调方法不匹配";
  if(fault||![nm isEqual:fmt(@"%s",expected)])return 0;
 }
 mailConfirmReason=@"L00 verified";
 return bt;
}
static P bdMailReplyButton(P r,int ix,P content){return mailConfirmButton(r,ix,content,4);}
static void bdMailStop(S why,BOOL alert){
 int done=bdMailDone,total=(int)bdMailQueue.count;
 bdMailQueue=nil;bdMailKey=bdMailBranch=nil;bdMailRoot=bdMailList=0;bdMailPos=bdMailDone=0;bdMailDBWait=0;bdMailDetach();fault=0;
 if(alert){note(fmt(@"生日贺礼：已确认回复 %d 封，原队列剩余 %d 封。%@",done,total-done,why?:@""),nil);}
}
static void bdMailStep(void){
 if(!bdMailQueue)return;
 if(UIApplication.sharedApplication.applicationState||panel||artPick){bdMailStop(nil,NO);return;}
 double now=[NSDate.date timeIntervalSinceReferenceDate];if(now<bdMailNext)return;
 fault=0;
 P r=field("root0"),page=bdMailPage(r);int k=king();
 if(!page||r!=bdMailRoot||campaign!=bdMailRun||!(privateGeneration==bdMailBranch||[privateGeneration isEqual:bdMailBranch])||k!=bdMailKing||val(r,"get_year")!=bdMailYear||val(r,"get_month")!=bdMailMonth||![bdMailKey isEqual:speechKey(k)]||bdMailGroup()!=bdMailList||fault){bdMailStop(@"已离开原版来信页面或本局已变化，停止。",YES);return;}
 if(bdMailPos>=(int)bdMailQueue.count){bdMailStop(@"批量回复完成。",YES);return;}
 int hp=val(r,"get_hp");long long gold=amount(invoke(r,"get_money",0,0));if(fault||hp<=0){bdMailStop(@"当前精力不足，未处理部分仍可手动回复。",YES);return;}
 if(bdMailDB()){
  if(fault){bdMailStop(@"R05 原版互动状态读取失败，未继续回复。",YES);return;}
  if(!bdMailDBWait)bdMailDBWait=now;
  if(now-bdMailDBWait<5){mailTraceStage(4,@"R05 等待原生结算",nil);bdMailNext=now+.25;return;}
  bdMailStop(@"R05 原版互动仍未就绪，未动下一封。",YES);return;
 }
 bdMailDBWait=0;
 NSArray *row=bdMailQueue[bdMailPos];int ix=[row[0]intValue],pid=[row[1]intValue],value=0,id0=0;
 P content=bdMailContent(bdMailList,ix),p=person(pid);
 // Skip a stale/already-replied/unavailable slot, never act on a replacement.
 if(!p||fault||content!=(P)[row[4]unsignedLongValue]||!bdMailGift(content,&id0,&value)||id0!=pid||value!=[row[2]intValue]||![row[3] isEqual:speechKey(pid)]||!bdMailRow(page,ix)||fault){fault=0;bdMailPos++;bdMailNext=now+.18;return;}
 int group=4;
 // Open the exact original row detail. This is the same call performed by
 // <showapply>b__3; then independently verify the generated reply listener.
 invoke(r,"showapplyd",2,(P[]){&group,&ix});
 P bt=bdMailReplyButton(r,ix,content);
 if(!bt||fault){
  mailTraceStage(4,@"R03 callback",mailConfirmReason);
  bdMailStop(fmt(@"%@  原版回信未执行。详情已打开。",mailConfirmReason?:@"L99"),YES);return;
 }
 if(bdMailGroup()!=bdMailList||bdMailContent(bdMailList,ix)!=content||val(r,"get_hp")!=hp||person(pid)!=p||![row[3]isEqual:speechKey(pid)]||fault||bdMailDB()){
  mailTraceStage(4,@"R04 context",@"组/原记录/精力/人物/互动状态");
  bdMailStop(@"R04 原版来信或人物状态变化，未执行回信。详情已打开。",YES);return;
 }
 invoke(bt,"Press",0,0);
 P after=bdMailContent(bdMailList,ix);
 if(fault||!after||array_length(after)!=0||val(r,"get_hp")!=hp-1||amount(invoke(r,"get_money",0,0))!=gold||fault){mailTraceStage(4,@"R02 原生回信结果未核实",@"检查清空、精力、国库不重复增加");
  bdMailStop(@"原版回信结果未能确认，请核对当前来信和精力，未自动重试。",YES);return;
 }
 mailTraceStage(4,@"R00 原生回信确认",@"已清空该信、精力-1、国库未重复入账");bdMailDone++;bdMailPos++;bdMailNext=now+.35;
}
static P bdMailCanvasClass(void){
 U n=0;P *a=domain_get_assemblies(domain_get(),&n);if(!a||n>1024)return 0;
 for(U j=0;j<n;j++){P im=assembly_get_image(a[j]);const char *name=im?image_get_name(im):0;
  if(name&&(!strcmp(name,"UnityEngine.UIModule.dll")||!strcmp(name,"UnityEngine.CoreModule.dll"))){P c=class_from_name(im,"UnityEngine","Canvas");if(c)return c;}
 }
 return 0;
}
static BOOL bdMailProject(P tr,P cam,Rect *out,Rect bounds){
 Frame4 f;if(!candidateRect(tr,&f)||!cam)return NO;
 int sw=integer(call(screen,0,"get_width",0,0)),sh=integer(call(screen,0,"get_height",0,0));
 if(fault||sw<=0||sh<=0)return NO;
 double x0=1e9,x1=-1e9,y0=1e9,y1=-1e9;
 for(int j=0;j<4;j++){
  CandidateVec local={f.x+(j&1?f.w:0),f.y+(j&2?f.h:0),0};
  P world=unbox(invoke(tr,"TransformPoint",1,(P[]){&local}),"Vector3");if(!world||fault)return NO;
  CandidateVec w=*(CandidateVec*)world;
  P v=unbox(invoke(cam,"WorldToScreenPoint",1,(P[]){&w}),"Vector3");if(!v||fault)return NO;
  CandidateVec p=*(CandidateVec*)v;if(p.z<=0||!(p.x>-1e6f&&p.x<1e6f&&p.y>-1e6f&&p.y<1e6f))return NO;
  double x=p.x*bounds.w/sw,y=bounds.h-p.y*bounds.h/sh;
  x0=smaller(x0,x);x1=larger(x1,x);y0=smaller(y0,y);y1=larger(y1,y);
 }
 *out=(Rect){x0,y0,x1-x0,y1-y0};return out->w>0&&out->h>0;
}
static BOOL requestMailFrame(P page,UIWindow *w,Rect *result,int group){
 mailFrameReason=@"F01 header";
 if(group!=0&&group!=3&&group!=4)return NO;
 P tr=invoke(page,"get_transform",0,0),header=tr?childObj(tr,group==0?"content/bt0":group==3?"content/bt3":"content/bt4"):0;
 if(!bdMailActive(header)||fault)return NO;
 mailFrameReason=@"F02 canvas";
 P canvas=typed(find("Canvas"),bdMailCanvasClass());if(!canvas||fault)return NO;
 // Canvas.get_renderMode returns UnityEngine.RenderMode, not System.Int32.
 // runtime_invoke boxes the enum itself; integer()/val() always rejected it.
 P boxedMode=invoke(canvas,"get_renderMode",0,0);
 int *mode=unbox(boxedMode,"RenderMode");
 mailFrameReason=@"F02 RenderMode type/value";if(!mode||fault||*mode!=1)return NO;
 P cam=invoke(canvas,"get_worldCamera",0,0);
 mailFrameReason=@"F03 camera";if(!cam||fault)return NO;
 P scr=component(page,"ScrollRect"),viewport=scr?invoke(scr,"get_viewport",0,0):0;
 if(fault)return NO;if(!viewport)viewport=tr;
 Rect head,clip,help,bb=w.bounds;Insets sa=w.safeAreaInsets;
 mailFrameReason=@"F04 projection header";if(!bdMailProject(invoke(header,"get_transform",0,0),cam,&head,bb)||fault)return NO;
 mailFrameReason=@"F05 projection viewport";if(!bdMailProject(viewport,cam,&clip,bb)||fault)return NO;
 // The original applybt0 prefab has add (left), Text (center), helpbt (right).
 // Use the actual runtime question-mark position, not a presumed screen corner.
 P htr=invoke(header,"get_transform",0,0),helpObj=htr?childObj(htr,"helpbt"):0;
 mailFrameReason=@"F08 help anchor";if(!helpObj||fault||!bdMailProject(invoke(helpObj,"get_transform",0,0),cam,&help,bb)||fault)return NO;
 // Keep badge in the header's right-hand safe region. Allow compact devices and
 // partially clipped horizontal header edges, but never place on another group.
 double lo=larger(larger(sa.left,clip.x),head.x+head.w*.56);
 double hi=smaller(smaller(bb.w-sa.right,clip.x+clip.w),smaller(head.x+head.w,help.x-3));
 double top=larger(larger(sa.top,clip.y),head.y+1);
 double bottom=smaller(smaller(bb.h-sa.bottom,clip.y+clip.h),head.y+head.h-1);
 double bh=smaller(32,bottom-top),bw=smaller(115,hi-lo);
 mailFrameReason=fmt(@"F06 clipped head=%.0fx%.0f available=%.0fx%.0f",head.w,head.h,hi-lo,bottom-top);
 if(bh<16||bw<58)return NO;
 Rect a={hi-bw,top+(bottom-top-bh)*.5,bw,bh};
 Rect z=seal.frame;
 if(a.x<z.x+z.w&&a.x+a.w>z.x&&a.y<z.y+z.h&&a.y+a.h>z.y){
  mailFrameReason=@"F07 seal overlap";hi=smaller(hi,z.x-2);bw=smaller(115,hi-lo);if(bw<58)return NO;a.x=hi-bw;a.w=bw;
 }
 *result=a;mailFrameReason=fmt(@"F00 frame %.0f,%.0f %.0fx%.0f",a.x,a.y,a.w,a.h);return YES;
}
static BOOL bdMailFrame(P page,UIWindow *w,Rect *result){return requestMailFrame(page,w,result,4);}
static BOOL nativeMenuDialogActive(void);
static void bdMailWatch(void){
 if(nativeMenuDialogActive()){bdMailDetach();return;}
 if(feastQueue){mailTraceStage(4,@"W01 宫宴处理中",nil);bdMailDetach();return;}
 if(bdMailQueue){bdMailDetach();bdMailStep();return;}
 if(panel||studio||artPick||!ready||!thread_current()||UIApplication.sharedApplication.applicationState){mailTraceStage(4,@"W02 UI/runtime guard",nil);bdMailDetach();return;}
 fault=0;
 P r=field("root0"),page=bdMailVisiblePage(r);UIWindow *w=window();Rect frame;
 if(!page||!w){mailTraceStage(4,@"W03 page/window",mailPageReason);fault=0;bdMailDetach();return;}
 if(!bdMailFrame(page,w,&frame)||fault){mailTraceStage(4,@"W05 frame",mailFrameReason);fault=0;bdMailDetach();return;}
 // Always show the native-header entry, even when all letters are other types
 // or there are no letters. Validate exact targets only when clicked.
 if(bdMailBadge.superview!=w){bdMailDetach();bdMailBadge=button(w,@"一键领取生日贺礼",frame,@selector(replyBirthMail:));bdMailBadge.titleLabel.font=[UIFont systemFontOfSize:13 weight:.24];}
 bdMailBadge.frame=frame;[w bringSubviewToFront:bdMailBadge];
 mailTraceStage(4,@"W00 visible",mailFrameReason);fault=0;
}
static void bdMailStart(id sender){
 if(nativeMenuDialogActive()||sender!=bdMailBadge||bdMailQueue||feastQueue)return;
 fault=0;P r=field("root0"),page=bdMailPage(r),list=bdMailGroup();
 UIWindow *w=window();Rect frame;
 if(!page||!list||!w||!bdMailFrame(page,w,&frame)||fault){mailTraceStage(4,@"R01 page/group/frame",fmt(@"%@ %@",mailPageReason,mailFrameReason));fault=0;note(@"当前原版来信或游戏状态未就绪，未领取。",nil);return;}
 NSArray *q=bdMailCollect(page,list);int k=king(),yr=val(r,"get_year"),mo=val(r,"get_month");
 S key=speechKey(k);
 if(!q.count||fault||!key){mailTraceStage(4,@"W06 collection",mailCollectReason[1]);BOOL bad=fault||!q||!key;fault=0;note(bad?@"生日贺礼列表无法确认，未领取。":@"当前没有待回信的生日贺礼。",nil);return;}
 bdMailRun=campaign;bdMailBranch=privateGeneration;bdMailRoot=r;bdMailList=list;bdMailKing=k;bdMailYear=yr;bdMailMonth=mo;bdMailKey=key;
 bdMailDone=bdMailPos=0;bdMailQueue=q;bdMailNext=bdMailDBWait=0;bdMailDetach();bdMailStep();
}

#include "annual_feast.inc"

static S proposalNameAt(const char *key,int i){
 P a=field(key);
 if(!a||fault||array_object_header_size()!=32||strcmp(class_get_name(object_get_class(a)),"String[]")||i<0||(unsigned)i>=array_length(a))return nil;
 return asText(((P*)((char*)a+32))[i]);
}
static S proposalName(int pid,P r){
 int saved=fault;fault=0;S answer=nil;
 if(aliasRoot==r)for(int i=0;i<aliasCount;i++)if(aliasID[i]==pid){answer=asText(managed(aliasRefs[i]));break;}
 if(!answer.length){
 P ps=field("persons");P p=ps&&boolean(invoke(ps,"ContainsKey",1,(P[]){&pid}))?invoke(ps,"get_Item",1,(P[]){&pid}):0;
 if(p&&!fault){
 BOOL ls=boolean(invoke(p,"get_namels",0,0)),fs=boolean(invoke(p,"get_namefs",0,0));
 int l=val(p,"get_namel"),f=val(p,"get_namef"),sex=val(p,"get_sex");
 if(!fault){
 P sf=field("sf");
 S a=ls?readLine(sf,@"hnamel"):proposalNameAt("namel",l);
 S b=fs?readLine(sf,fmt(@"hnamef%d",f)):proposalNameAt(sex==3?"namef3":"namef4",f);
 if(a&&b&&!fault)answer=fmt(@"%@%@",a,b);
 }}
 }
 fault=saved;return answer.length?answer:fmt(@"人物 #%d",pid);
}
static BOOL proposalFlag(S key){
 return flag(field("flags"),key.UTF8String);
}
static int proposalGameInt(S key){
 return integer(invoke(field("ints"),"get_Item",1,(P[]){string_new(key.UTF8String)}));
}
static BOOL proposalLive(int pid){return boolean(call(dns,0,"checklive",1,(P[]){&pid}));}
static BOOL proposalPending(int pid,int *c,unsigned count,int emperor){
 // Native clearpro(false): no time decrement, no mutation. The checks at
 // fc0cb8..fc1218 decide whether the existing entry is retained.
 if(!proposalLive(pid)||fault)return NO;
 if(!count){fault=4;return NO;}
 int t=c[0];
 if(t==1||t==2){
 if(count<2){fault=4;return NO;}
 if(!proposalLive(c[1])||fault)return NO;
 P p=invoke(field("persons"),"get_Item",1,(P[]){&c[1]});
 if(!p||fault){fault=4;return NO;}
 if(val(p,t==1?"get_mo":"get_par")!=emperor||fault)return NO;
 }
 if(t==8||t==11){
 if(count<2){fault=4;return NO;}
 BOOL state=proposalFlag(fmt(@"prov%dt1",c[1]));
 if(fault||(t==8?state:!state))return NO;
 }
 if(t>=0&&t<=23&&((0xe3f000u>>t)&1u)){
 if(count<2){fault=4;return NO;}
 if(proposalFlag(fmt(@"onwar%d",c[1]))||fault)return NO;
 }
 if(t==12){
 if(proposalFlag(fmt(@"rarmy%d",c[1]))||fault)return NO;
 if(proposalFlag(fmt(@"kingdom%ds1",c[1]))||fault)return NO;
 if(proposalFlag(fmt(@"kingdom%ds2",c[1]))||fault)return NO;
 if(proposalGameInt(fmt(@"rkingdom%dtime",c[1]))>0||fault)return NO;
 }
 if(t==17){
 if(count<3){fault=4;return NO;}
 if(!proposalLive(c[2])||fault)return NO;
 }
 return !fault;
}
static S proposalTitle(P r,P content,int *c,unsigned count){
 int t=c[0];S title=nil;
 // Native getpro invokes dns.rename for types 1/2/17, which can repair
 // name indexes using setters/random. Format those branches without it.
 if(t==1||t==2||t==17){
 if(count<(unsigned)(t==17?3:2)){fault=4;return nil;}
 P af=field("af");
 S a=readLine(af,fmt(@"pro%d0",t)),b=readLine(af,fmt(@"pro%d1",t));
 if(fault||!a||!b)return nil;
 if(t==17){
 S country=readLine(af,fmt(@"kingdom%d",c[1]));
 if(!fault&&country)title=fmt(@"%@%@%@%@",a,proposalName(c[2],r),b,country);
 }else title=fmt(@"%@%@%@",a,proposalName(c[1],r),b);
 }else title=asText(invoke(r,"getpro",1,(P[]){content}));
 return title;
}
static NSArray *proposalRows(P r){
 P list=field("pros");
 if(!list||fault||!intClass||strcmp(class_get_name(object_get_class(list)),"Dictionary`2"))return nil;
 int count=val(list,"get_Count");if(fault||count<0||count>500)return nil;
 if(!count)return @[];
 P keys=invoke(list,"get_Keys",0,0);
 P tmp=array_new(intClass,count);int zero=0;
 if(!keys||!tmp||fault||strcmp(class_get_name(object_get_class(keys)),"KeyCollection"))return nil;
 if(val(keys,"get_Count")!=count||fault)return nil;
 invoke(keys,"CopyTo",2,(P[]){tmp,&zero});
 if(fault||array_length(tmp)!=(unsigned)count||val(list,"get_Count")!=count||fault)return nil;
 int *values=ints(tmp,count);if(!values)return nil;
 NSMutableArray *ids0=[NSMutableArray new];NSMutableDictionary *seen=[NSMutableDictionary new];
 for(int i=0;i<count;i++){int k=values[i];if(k<0||seen[@(k)])return nil;seen[@(k)]=@(1);[ids0 addObject:@(k)];}
 int e=king(),current=proposalGameInt(@"nowpro");if(fault||e<1)return nil;
 NSMutableArray *result=[NSMutableArray new];
 for(U j=0;j<ids0.count;j++){
 int k=[ids0[j]intValue];P entry=invoke(list,"get_Item",1,(P[]){&k});
 int id0=proposalInt(entry,"id"),pid=proposalInt(entry,"pid"),time=proposalInt(entry,"time");
 if(fault||id0!=k)return nil;
 P content=dataOf(entry,"content");int *c=ints(content,1);
 if(fault||!c)return nil;
 unsigned n=array_length(content);if(!n||n>128)return nil;
 BOOL valid=proposalPending(pid,c,n,e);
 if(fault)return nil;if(!valid)continue;
 S title=proposalTitle(r,content,c,n);
 if(fault||!title.length){fault=0;title=fmt(@"提案类型 %d（标题未能读取）",c[0]);}
 S nm=proposalName(pid,r);
 S remaining=asText(call(dns,0,"getprotime",1,(P[]){&time}));
 if(!remaining||fault){fault=0;remaining=@"期限未能读取";}
 [result addObject:@[@(id0),@(pid),title,nm,remaining,@(current==id0)]];
 }
 if(field("pros")!=list||val(list,"get_Count")!=count||fault)return nil;
 return result;
}
static void proposalBoard(int page,int selected){
 P r=permit();if(!r)return;
 NSArray *data=proposalRows(r);
 if(!data||fault){fault=0;note(@"待处理提案暂时无法核对。请停留在正常游戏界面后刷新，不会自动跳转或修改原版提案。",^{proposalBoard(0,-1);});return;}
 int e=king();if(fault)return;
 if(page<0||(U)page*6>=data.count)page=0;
 if(selected>=0){
 for(U i=0;i<data.count;i++){
 NSArray *v=data[i];if([v[0]intValue]!=selected)continue;
 int pid=[v[1]intValue];remember(^{proposalBoard(page,selected);},e);
 Box d=box(@"提案详情",fmt(@"%@\n提案人　%@ #%d\n期限　%@\n%@ · 编号 %d",v[2],v[3],pid,v[4],[v[5]intValue]?@"原版正在处理":@"等待处理",selected));
 if(pid!=e)item(d,@"查看提案人",^{if(guard()&&person(pid)&&!fault)card(pid);else proposalBoard(page,-1);});
 item(d,@"返回提案列表",^{proposalBoard(page,-1);});finish();return;
 }}
 remember(^{proposalBoard(page,-1);},e);
 Box b=box(@"当前待处理提案",fmt(@"共 %lu 项 · 只读列表，不进入原版政务，不改变处理状态。若提案有变化可刷新。",data.count));
 for(U i=page*6;i<data.count&&i<page*6+6;i++){
 NSArray *v=data[i];int id0=[v[0]intValue];
 item(b,fmt(@"%@%@ · %@",[v[5]intValue]?@"处理中 · ":@"",v[2],v[3]),^{proposalBoard(page,id0);});
 }
 if(!data.count)disabled(b,@"暂无待处理提案");
 if(page)item(b,@"上一页",^{proposalBoard(page-1,-1);});
 if((U)(page+1)*6<data.count)item(b,@"下一页",^{proposalBoard(page+1,-1);});
 item(b,@"刷新提案",^{proposalBoard(page,-1);});item(b,@"返回朝堂",^{court();});finish();
}
static void proposals(void){proposalBoard(0,-1);}

static __attribute__((noinline)) void court(void){
 if(!guard())return;
 remember(^{court();},king());
 NSArray *all=ids();int emperor=king(),children=0,heirId=0,empty=0;
 int posts[]={11,24,37,48,62,77,91,105,119,133};
 NSMutableDictionary *r=[NSMutableDictionary new];S heir=@"未查到";
 for(U i=0;i<all.count&&!fault;i++){
 int pid=[all[i] intValue];P p=person(pid);if(!p){if(fault)break;continue;}
 if(val(p,"get_fa")==emperor||val(p,"get_mo")==emperor)children++;
 if(val(p,"get_pjob")==9){heir=nameOf(pid);heirId=pid;}
 int j=val(p,"get_job");for(int k=0;k<10;k++)if(j==posts[k])r[@(j)]=@(pid);
 }
 if(fault){report(@"ZZ-JOB-001",@"未能核对在世人物及官位");return;}
 S msg=fmt(@"皇储　%@　　子女　%d 人\n",heir,children);
 for(int k=0;k<10;k++){int j=posts[k];if(!r[@(j)]){empty++;msg=fmt(@"%@\n未见在任 · %@",msg,job(j));}}
 msg=fmt(@"%@\n十个关键官位中 %d 席未见在任",msg,empty);
 Box b=box(@"皇嗣与朝堂",msg);if(!paused){item(b,@"当前待处理提案",^{proposals();});caseEntry(b,field("root0"));}
 if(heirId){int h=heirId;item(b,@"查看皇储",^{card(h);});}
 for(int k=0;k<10;k++){int j=posts[k],pid=[r[@(j)]intValue];if(pid)item(b,fmt(@"%@ · %@",job(j),nameOf(pid)),^{card(pid);});}
 item(b,@"查看在世子女",^{browse(@"",nil,0,1);});item(b,@"返回奏折",^{home();});closeBox(b,@"关闭");
}
static int screenLoyalty(P p,int e){return rel(p,"getshowloyalty",e);}
static BOOL targetOK(P p,int e){
 int actual=rel(p,"getloyalty",e);
 return !fault&&actual==130&&screenLoyalty(p,e)==100&&!fault;
}
static BOOL candidate(P p,int e){
 if(!p||fault)return NO;
 P fieldInfo=class_get_field_from_name(object_get_class(p),"loyalty"),dic=0;
 if(!fieldInfo){fault=2;return NO;}
 field_get_value(p,fieldInfo,&dic);
 if(!dic)return NO;
 int x=rel(p,"getloyalty",e);
 return !fault&&x<130;
}
static void applyAll(NSArray *targets,int emperor,int year,int month,int skipped){
 P r=permit();if(!r)return;
 if(emperor!=king()||year!=val(r,"get_year")||month!=val(r,"get_month")||fault){
 report(@"ZZ-LOY-002",@"君主或年月已变，请重新核对");return;
 }
 int ok=0,failed=0,first=0,kind=0;
 for(U i=0;i<targets.count;i++){@autoreleasepool{
 int pid=[targets[i]intValue];fault=0;
 P p=person(pid);
 if(p&&candidate(p,emperor))loyal(p,emperor,130);
 if(p&&targetOK(p,emperor))ok++;
 else{failed++;if(!first){first=pid;kind=fault;}}
 }}
 fault=0;
 S text=fmt(@"成功 %d 人　未通过 %d 人\n检查时跳过 %d 人。原人物页最多显示 100。\n已打开的人物页可关闭后重看。",ok,failed,skipped);
 note(text,^{home();});
 if(failed)report(@"ZZ-LOY-003",fmt(@"%@\n首个未通过编号 %d，读取状态 %d",text,first,kind));
}
static void previewAgeList(void){
 P r=permit();if(!r)return;
 int e=king(),yr=val(r,"get_year"),mo=val(r,"get_month");
 NSArray *all=ids();if(!all||fault){int f=fault;home();report(@"ZZ-LOY-001",fmt(@"未取得名单，状态 %d",f));return;}
 NSMutableArray *targets=[NSMutableArray new];int skipped=0,already=0;
 for(U i=0;i<all.count;i++){@autoreleasepool{
 int pid=[all[i]intValue];fault=0;P p=person(pid);
 if(candidate(p,e))[targets addObject:@(pid)];
 else if(p&&!fault&&targetOK(p,e))already++;
 else skipped++;
 }}
 fault=0;
 Box b=box(@"一键满忠诚",fmt(@"待调整 %lu 人　已满 %d 人　跳过 %d 人\n仅改这些人对女帝的忠诚，不锁值。\n内部上限 130，原版显示 100。",targets.count,already,skipped));
 if(targets.count)item(b,fmt(@"确认调整 %lu 人",targets.count),^{
  Box progress=box(@"一键满忠诚",@"正在写入并逐人核对…");finish();
  long ticket=generation;
  later(.06,^{if(progress==panel&&ticket==generation)applyAll(targets,e,yr,mo,skipped);});
 });
 item(b,@"返回首页",^{home();});finish();
 if(skipped&&skipped==all.count)report(@"ZZ-LOY-001",@"没有取得可核对的忠诚记录，未执行");
}
static __attribute__((noinline)) void full(void){
 Box progress=box(@"一键满忠诚",@"正在核对存活人物和忠诚记录…");finish();
 long ticket=generation;
 later(.06,^{if(panel==progress&&ticket==generation)previewAgeList();});
}

// Global skill buttons: one-time edit of verified living non-ruler NPCs.
static U bulkSkillBits(float value){union {float f;unsigned int u;} bits;bits.f=value;return (U)bits.u;}
static S bulkSkillTitle(int k){return k==0?@"一键满政略":@"一键满军事";}
static BOOL bulkSkillWorld(P r,P expected,U owner,S branch,int emperor,int yr,int mo){
 return r&&r==expected&&campaign==owner&&(privateGeneration==branch||[privateGeneration isEqual:branch])&&king()==emperor&&val(r,"get_year")==yr&&val(r,"get_month")==mo&&!fault;
}
static void bulkSkillApply(int k,P expected,U owner,S branch,int emperor,int yr,int mo,NSArray *all,NSArray *snapshot,NSArray *targets,int already,int dead){
 P r=permit();if(!r)return;
 if(!bulkSkillWorld(r,expected,owner,branch,emperor,yr,mo)){report(@"ZZ-SKILL-02",@"游戏进度或存档已变化，未修改。");return;}
 NSArray *current=ids();if(!current||![current isEqual:all]||fault){report(@"ZZ-SKILL-02",@"存活名册已变化，未修改。");return;}
 for(U i=0;i<snapshot.count;i++){@autoreleasepool{
  NSArray *row=snapshot[i];int pid=[row[0]intValue];
  if(row.count==1){if(alive(pid)||fault){report(@"ZZ-SKILL-02",fmt(@"人物 %d 存活状态已变化，整批未修改。",pid));return;}continue;}
  P p=person(pid);
  if(pid==emperor||!p||(U)p!=[row[1]unsignedLongValue]||bulkSkillBits(attr(p,k))!=[row[2]unsignedLongValue]||fault){report(@"ZZ-SKILL-02",fmt(@"人物 %d 或属性已变化，整批未修改。",pid));return;}
 }}
 int ok=0,first=0,kind=0;
 for(U i=0;i<targets.count;i++){@autoreleasepool{
  NSArray *row=targets[i];int pid=[row[0]intValue];P p=person(pid);
  if(!p||(U)p!=[row[1]unsignedLongValue]||fault){first=pid;kind=fault;break;}
  float v=100.0f;invoke(p,k==0?"set_skill0":"set_skill1",1,(P[]){&v});
  if(fault||attr(p,k)!=100.0f||fault){first=pid;kind=fault;break;}ok++;
 }}
 fault=0;
 S msg=fmt(@"已调满 %d 人，原已满 %d 人，跳过已故 %d 人。仅修改一次，不锁定数值。",ok,already,dead);
 if(first){report(@"ZZ-SKILL-03",fmt(@"%@\n编号 %d 回读失败（状态 %d），已停止；后续 %lu 人未执行，请勿盲目重试。",msg,first,kind,targets.count-(U)ok-1));return;}
 note(msg,^{home();});
}
static void bulkSkillPreview(int k){
 P r=permit();if(!r)return;
 U owner=campaign;S branch=privateGeneration;int e=king(),yr=val(r,"get_year"),mo=val(r,"get_month");
 NSArray *all=ids();if(!owner||!all||fault){report(@"ZZ-SKILL-01",@"无法确认本局存档或存活名册，未修改。");return;}
 NSMutableArray *targets=[NSMutableArray new],*snapshot=[NSMutableArray new];int already=0,dead=0;
 for(U i=0;i<all.count;i++){@autoreleasepool{
  int pid=[all[i]intValue];BOOL live=alive(pid);
  if(fault){report(@"ZZ-SKILL-01",fmt(@"编号 %d 存活状态无法核实，未修改。",pid));return;}
  if(!live){[snapshot addObject:@[@(pid)]];dead++;continue;}
  P p=person(pid);if(!p||pid==e||fault){report(@"ZZ-SKILL-01",fmt(@"编号 %d 人物无法核实，未修改。",pid));return;}
  float v=attr(p,k);if(fault||!(v>=0.0f&&v<=100.0f)){report(@"ZZ-SKILL-01",fmt(@"编号 %d 属性读取异常，未修改。",pid));return;}
  NSArray *row=@[@(pid),@((U)p),@(bulkSkillBits(v))];[snapshot addObject:row];
  if(v==100.0f){already++;continue;}[targets addObject:row];
 }}
 if(!bulkSkillWorld(r,r,owner,branch,e,yr,mo)){report(@"ZZ-SKILL-01",@"游戏状态变化，未修改。");return;}
 Box b=box(bulkSkillTitle(k),fmt(@"存活 NPC：待调整 %lu 人，已满 %d 人。\n仅将该属性设为 100，不包含主控及已故人物。",targets.count,already));
 if(targets.count)item(b,fmt(@"确认调满 %lu 人",targets.count),^{
  Box progress=box(bulkSkillTitle(k),@"正在写入并逐人回读…");finish();long ticket=generation;
  later(.06,^{if(panel==progress&&ticket==generation)bulkSkillApply(k,r,owner,branch,e,yr,mo,all,snapshot,targets,already,dead);});
 });
 item(b,@"返回首页",^{home();});finish();
}
static void bulkSkill(int k){
 if(k!=0&&k!=1)return;
 Box progress=box(bulkSkillTitle(k),@"正在核对存活人物…");finish();long ticket=generation;
 later(.06,^{if(panel==progress&&ticket==generation)bulkSkillPreview(k);});
}

static void treasury(void){
 P r=permit();if(!r)return;
 long long old=amount(invoke(r,"get_money",0,0));if(fault){report(@"ZZ-GOLD-001",@"读取余额失败");return;}
 ask(@"国库调整",fmt(@"当前 %lld 金\n目标余额 1 至 2000000000",old),@"",YES,^(S s){
 int v=number(s,1,2000000000);if(v<1){note(@"请输入范围内的正整数",^{treasury();});return;}
 Box b=box(@"确认国库余额",fmt(@"%lld 金 → %d 金",old,v));
 item(b,@"确认",^{
 P r=permit();if(!r)return;long long sum=v;
 if(amount(invoke(r,"get_money",0,0))!=old||fault){report(@"ZZ-GOLD-002",@"余额已变化，未修改");return;}
 invoke(r,"set_money",1,(P[]){&sum});
 if(amount(invoke(r,"get_money",0,0))!=sum||fault){report(@"ZZ-GOLD-003",@"读取结果与目标不符");return;}
 home();
 });closeBox(b,@"取消");
 });
}

/* Explicitly armed, metadata-only save observation. No native save/load calls,
   no file-content reads, no file writes, and no diagnostic activity by default. */
@interface NSFileManager(ZZSaveObservation)
-(id)attributesOfItemAtPath:(S)path error:(P)error;
@end
@interface NSObject(ZZSaveMetadata)
-(unsigned long long)fileSize;
-(NSDate*)fileModificationDate;
-(S)fileType;
@end
@interface NSArray(ZZSaveMetadata)
-(NSArray*)sortedArrayUsingSelector:(SEL)selector;
@end
static BOOL saveTraceArmed;
static double saveTraceStart,saveTraceNext;
static S saveTraceDir,saveTraceLast;
static NSMutableArray *saveTraceRows;
static U saveTraceDropped;
static U saveTraceMix(U h,U n){
 for(int i=0;i<8;i++){h^=(unsigned char)n;h*=1099511628211UL;n>>=8;}
 return h;
}
static U saveTraceName(U h,S n){
 const unsigned char *p=(const unsigned char*)n.UTF8String;
 if(p)while(*p){h^=*p++;h*=1099511628211UL;}
 return h;
}
static S saveTracePath(void){
 U count=0;P *a=domain_get_assemblies(domain_get(),&count);
 if(!a||count>1024)return nil;
 for(U i=0;i<count;i++){
  P im=assembly_get_image(a[i]);const char *n=im?image_get_name(im):0;
  if(n&&!strcmp(n,"UnityEngine.CoreModule.dll")){
   P cls=class_from_name(im,"UnityEngine","Application");
   if(!cls)return nil;
   S dir=asText(call(cls,0,"get_persistentDataPath",0,0));
   S home=NSHomeDirectory();
   if(fault||!dir.length||!home.length||[dir isEqual:home]||
      ![dir hasPrefix:[home stringByAppendingString:@"/"]]||
      [dir containsString:@"/../"]||[dir hasSuffix:@"/.."])return nil;
   return dir;
  }
 }
 return nil;
}
static int saveTraceKind(S name){
 if([name hasPrefix:@"__save_snapshot_"]&&[name hasSuffix:@".incomplete"])return 5;
 if(![name hasSuffix:@".sa"])return -1;
 if([name hasSuffix:@"_backup1.sa"])return 2;
 if([name hasSuffix:@"_backup.sa"])return 1;
 if([name hasSuffix:@"temp.sa"])return 3;
 if([name containsString:@"_memory"])return 4;
 /* Native current slot base names only, not unknown extra *.sa. */
 NSArray *names=@[@"floats_value",@"flags_key",@"persons_value1",@"floats_key",@"ints_value",
 @"helps_value",@"sf_key",@"flags_value",@"events",@"persons_face1",@"persons_value",
 @"gossips",@"persons_face",@"cases",@"helps_key",@"apply",@"sf_value",@"tempapply",
 @"onstars",@"ints_key",@"pros"];
 for(U i=0;i<names.count;i++)if([name isEqual:fmt(@"%@.sa",names[i])])return 0;
 NSArray *prefixes=@[@"zpersons_log",@"zdeadpersons_value",@"persons_log"];
 for(U i=0;i<prefixes.count;i++){
  S p=prefixes[i];
  if(![name hasPrefix:p]||name.length<=p.length+3)continue;
  BOOL digits=YES;
  for(U j=p.length;j<name.length-3;j++){ch c=[name characterAtIndex:j];if(c<'0'||c>'9'){digits=NO;break;}}
  if(digits)return 0;
 }
 return 6; /* Unknown .sa files are counted separately: not assumed current. */
}
static S saveTraceFiles(void){
 NSArray *raw=[NSFileManager.defaultManager contentsOfDirectoryAtPath:saveTraceDir error:0];
 if(!raw||raw.count>4096)return @"文件枚举失败/超限";
 NSArray *names=[raw sortedArrayUsingSelector:@selector(compare:)];
 U count[7]={0},bytes[7]={0},finger[7]={0};
 for(int j=0;j<7;j++)finger[j]=14695981039346656037UL;
 U missing=0;
 for(U i=0;i<names.count;i++){
  S n=names[i];int k=saveTraceKind(n);if(k<0)continue;
  if(!n.length||[n containsString:@"/"]||[n isEqual:@"."]||[n isEqual:@".."]){missing++;continue;}
  id a=[NSFileManager.defaultManager attributesOfItemAtPath:fmt(@"%@/%@",saveTraceDir,n) error:0];
  if(!a||![[a fileType]isEqual:@"NSFileTypeRegular"]){missing++;continue;}
  unsigned long long size=[a fileSize];NSDate *mt=[a fileModificationDate];
  if(!mt){missing++;continue;}
  double when=[mt timeIntervalSinceReferenceDate];
  if(!(when>=-1000000000.0&&when<=5000000000.0)){missing++;continue;}
  count[k]++;bytes[k]+=(U)size;
  /* Metadata comparison only; this is deliberately not a content hash. */
  finger[k]=saveTraceMix(saveTraceMix(saveTraceName(finger[k],n),(U)size),(U)(N)(when*1000000.0));
 }
 NSMutableArray *parts=[NSMutableArray new];NSArray *labels=@[@"当前",@"备份",@"次备份",@"临时",@"回忆",@"标记",@"未知"];
 for(int k=0;k<7;k++)[parts addObject:fmt(@"%@=%lu/%lu/%016lx",labels[(U)k],count[k],bytes[k],finger[k])];
 return fmt(@"%@ 采样缺失=%lu",[parts componentsJoinedByString:@" "],missing);
}
static int saveTraceFlag(P r,const char *name){
 P f=r?class_get_field_from_name(game,name):0;unsigned char value=0;
 if(!f)return -1;field_get_value(r,f,&value);return value<=1?value:-1;
}
static void saveTraceAppend(S row){
 if(saveTraceRows.count>=48){[saveTraceRows removeObjectAtIndex:1];saveTraceDropped++;}
 [saveTraceRows addObject:row];
}
static void saveTraceObserve(void){
 if(!saveTraceArmed)return;
 int oldFault=fault;fault=0;
 @try{
  double now=[NSDate.date timeIntervalSinceReferenceDate];
  if(now<saveTraceStart||now-saveTraceStart>(generalTraceArmed?600:120)){saveTraceArmed=NO;saveTraceAppend(@"已结束：到时/时钟变化。");return;}
  if(now<saveTraceNext)return;saveTraceNext=now+1.0;
  P r=field("root0");
  BOOL live=inGame();int year=0,month=0;
  if(live&&r){year=val(r,"get_year");month=val(r,"get_month");}
  BOOL ok=!fault&&year>0&&month>0&&month<=12;
  int skip=saveTraceFlag(r,"onskip"),save=saveTraceFlag(r,"onsave"),cfg=saveTraceFlag(r,"onConfigSave"),party=saveTraceFlag(r,"onparty");
  fault=0;int main=find("Canvas/sysbt")?1:0;int configFound=find("Canvas1/config")?1:0;if(fault)ok=NO;
  fault=0;int log=logList()?1:0;if(fault)ok=NO;
  S record=fmt(@"年月=%d/%d valid=%d ingame=%d skip=%d save=%d configSave=%d party=%d main=%d config=%d log=%d %@",year,month,ok,live,skip,save,cfg,party,main,configFound,log,saveTraceFiles());
  if(![record isEqual:saveTraceLast]){saveTraceLast=record;saveTraceAppend(fmt(@"t=%.2f %@",now-saveTraceStart,record));}
 }@catch(id e){saveTraceArmed=NO;saveTraceAppend(@"只读观察异常，已停止。");}
 @finally{fault=oldFault;}
}
static void saveTraceToggle(void){
 if(saveTraceArmed){saveTraceArmed=NO;saveTraceAppend(@"已手动结束。");diagnose();return;}
 int oldFault=fault;fault=0;S dir=nil;
 @try{
  if(ready&&thread_current()&&inGame())dir=saveTracePath();
 }@catch(id e){dir=nil;}
 @finally{fault=oldFault;}
 if(!dir.length){note(@"游戏环境或持久化目录未就绪，未开始观察。",^{diagnose();});return;}
 saveTraceDir=dir;saveTraceRows=[NSMutableArray new];saveTraceLast=nil;saveTraceDropped=0;
 saveTraceStart=[NSDate.date timeIntervalSinceReferenceDate];saveTraceNext=saveTraceStart;saveTraceArmed=YES;
 saveTraceObserve();
 diagnose();
}
static S saveTraceReport(void){
 return fmt(@"ZZ-SAVE-TRACE-01 | metadata-only | 分组：文件数/总字节/元数据指纹；非内容校验。\n采样间隔约1s，可能漏掉同步保存的瞬时状态，不能据此证明读回。\n丢弃中间记录=%lu\n%@",saveTraceDropped,[saveTraceRows componentsJoinedByString:@"\n"]?:@"");
}
// Native creation UI: opt-in read-only sample via existing diagnostics; never called from tick/setup.
static NSMutableArray *startTraceLines;
static NSArray *startTraceDraft,*startTraceFace,*startTraceNames;
static S startTraceSaved;
static U startTraceRoot,startTracePerson,startTraceCampaign;
static BOOL startTraceBaseline;
static void startTraceReset(void){
 startTraceLines=nil;startTraceDraft=startTraceFace=startTraceNames=nil;startTraceSaved=nil;
 startTraceRoot=startTracePerson=startTraceCampaign=0;startTraceBaseline=NO;
}
static P startTraceField(P cls,P obj,const char *name){
 if(!cls||!obj)return 0;P f=class_get_field_from_name(cls,name),value=0;
 if(f)field_get_value(obj,f,&value);return value;
}
static P startTraceCore(const char *ns,const char *name){
 U n=0;P *a=domain_get_assemblies(domain_get(),&n);if(!a||n>1024)return 0;
 for(U i=0;i<n;i++){P im=assembly_get_image(a[i]);const char *f=im?image_get_name(im):0;
 if(f&&!strcmp(f,"UnityEngine.CoreModule.dll"))return class_from_name(im,ns,name);}
 return 0;
}
static int startTraceCount(P list){
 if(!list)return -1;fault=0;int n=val(list,"get_Count");int result=!fault&&n>=0&&n<100000?n:-1;fault=0;return result;
}
static S startTraceListeners(P event){
 if(!event)return @"事件缺失";
 P base=startTraceCore("UnityEngine.Events","UnityEventBase");
 P callsClass=startTraceCore("UnityEngine.Events","InvokableCallList"),groupClass=startTraceCore("UnityEngine.Events","PersistentCallGroup");
 P calls=startTraceField(base,event,"m_Calls"),group=startTraceField(base,event,"m_PersistentCalls");
 int runtime=startTraceCount(startTraceField(callsClass,calls,"m_RuntimeCalls"));
 int rebuilt=startTraceCount(startTraceField(callsClass,calls,"m_PersistentCalls"));
 int serialized=startTraceCount(startTraceField(groupClass,group,"m_Calls"));
 // Do not call PrepareInvoke, GetRuntimeCall or rebuild/clear any event. -1 means unavailable.
 return fmt(@"监听 serialized=%d runtime=%d rebuilt=%d",serialized,runtime,rebuilt);
}
static void startTraceControl(NSMutableArray *out,const char *relative,int kind){
 fault=0;S path=fmt(@"Canvas1/startgame/content/%s",relative);P obj=find(path.UTF8String);
 if(!obj||fault){[out addObject:fmt(@"控件 %s 缺失",relative)];fault=0;return;}
 P tr=invoke(obj,"get_transform",0,0);int kids=val(tr,"get_childCount");
 XY a={0,0},s0={0,0};P raw=unbox(invoke(tr,"get_anchoredPosition",0,0),"Vector2");if(raw)a=*(XY*)raw;
 raw=unbox(invoke(tr,"get_sizeDelta",0,0),"Vector2");if(raw)s0=*(XY*)raw;
 BOOL layoutOK=!fault;fault=0;
 BOOL active=boolean(invoke(obj,"get_activeInHierarchy",0,0));S listen=@"";
 if(kind){P c=component(obj,kind==1?"Button":"Slider");P ev=c?invoke(c,kind==1?"get_onClick":"get_onValueChanged",0,0):0;
 listen=startTraceListeners(ev);}
 [out addObject:fmt(@"控件 %s active=%d layout=%d 子节点=%d pos=%.1f,%.1f size=%.1f,%.1f %@",relative,active,layoutOK,kids,(double)a.x,(double)a.y,(double)s0.x,(double)s0.y,listen)];fault=0;
}
static void startTraceRenderer(NSMutableArray *out,P root,const char *name){
 fault=0;P tr=invoke(root,"Find",1,(P[]){string_new(name)});P obj=tr?invoke(tr,"get_gameObject",0,0):0;
 P renderer=obj?typed(obj,unitySpriteRenderer):0;
 if(!renderer||fault){[out addObject:fmt(@"层 %s 缺失",name)];fault=0;return;}
 BOOL active=boolean(invoke(obj,"get_activeSelf",0,0)),enabled=boolean(invoke(renderer,"get_enabled",0,0));
 P raw=unbox(invoke(tr,"get_localPosition",0,0),"Vector3");float z=raw?((float*)raw)[2]:0;
 int order=val(renderer,"get_sortingOrder"),layer=val(renderer,"get_sortingLayerID");
 P sprite=invoke(renderer,"get_sprite",0,0),material=invoke(renderer,"get_sharedMaterial",0,0);
 // Do not call Renderer.get_material (can allocate an instance), Camera.Render, or any setter.
 S sn=sprite?asText(invoke(sprite,"get_name",0,0)):@"-",mn=material?asText(invoke(material,"get_name",0,0)):@"-";
 [out addObject:fmt(@"层 %s active=%d enabled=%d z=%.2f sort=%d/%d sprite=%@ mat=%@ err=%d",name,active,enabled,(double)z,layer,order,sn?:@"-",mn?:@"-",fault)];fault=0;
}
static NSArray *startTraceDraftValues(void){
 P d=field("ints");if(!d||fault||strcmp(class_get_name(object_get_class(d)),"mydicint"))return nil;
 const char *keys[]={"bd","br","e","m","fh","bh","bdc","ec","hhue","hsat","hval"};NSMutableArray *a=[NSMutableArray new];
 for(int j=0;j<11;j++){int v=integer(invoke(d,"get_Item",1,(P[]){string_new(keys[j])}));if(fault)return nil;[a addObject:@(v)];}
 return a;
}
static NSArray *startTraceNativeFace(void){
 int *f=ints(faceOf(1),19);if(!f||fault)return nil;NSMutableArray *a=[NSMutableArray new];
 for(int j=0;j<14;j++)[a addObject:@(f[slots[j]])];return a;
}
static NSArray *startTraceNameFields(void){
 // dns.rename is NOT a pure getter (can fill missing names). Read the actual submission dictionary only.
 P d=field("helps");if(!d||fault||strcmp(class_get_name(object_get_class(d)),"mydicstring"))return nil;
 S first=asText(invoke(d,"get_Item",1,(P[]){string_new("hnamel")}));S second=asText(invoke(d,"get_Item",1,(P[]){string_new("hnamef0")}));
 return first&&second&&!fault?@[first,second]:nil;
}
static S startTraceSavedFace(void){
 P d=field("saveface");int pid=1;if(!d||fault||!boolean(invoke(d,"ContainsKey",1,(P[]){&pid}))||fault)return nil;
 return asText(invoke(d,"get_Item",1,(P[]){&pid}));
}
static int startTraceChanged(id now,id before){return now&&before?![now isEqual:before]:-1;}
static void startTraceCapture(void){
 int saved=fault;fault=0;
 @try{
 if(!ready||!thread_current()){startTraceLines=[NSMutableArray new];[startTraceLines addObject:@"ZZ-START-TRACE-01 游戏模块未就绪"];return;}
 P page=find("Canvas1/startgame/content");BOOL visible=page&&boolean(invoke(page,"get_activeInHierarchy",0,0))&&!fault;
 if(!visible&&!startTraceBaseline){startTraceLines=[NSMutableArray new];[startTraceLines addObject:@"ZZ-START-TRACE-01 请先在原版创角画面手动采样；不应为采样覆盖已有存档"];return;}
 if(!startTraceLines||startTraceLines.count>=4)startTraceLines=[NSMutableArray new];
 NSMutableArray *lines=[NSMutableArray new];[lines addObject:fmt(@"ZZ-START-TRACE-01（手动只读） 创角可见=%d 原版游戏=%d campaign仍匹配=%d",visible,inGame(),startTraceBaseline?campaign==startTraceCampaign:-1)];
 fault=0;P r=field("root0"),ps=field("persons");int pid=1;
 P p=ps&&!fault&&boolean(invoke(ps,"ContainsKey",1,(P[]){&pid}))?invoke(ps,"get_Item",1,(P[]){&pid}):0;
 int id0=p?val(p,"get_id"):-1,sex=p?val(p,"get_sex"):-1,age=p?val(p,"get_age"):-1,job=p?val(p,"get_job"):-1;
 BOOL live=p&&boolean(invoke(p,"get_live",0,0));BOOL valid=r&&p&&id0==1&&!fault;
 [lines addObject:fmt(@"root/p1就绪=%d 人物ID1=%d live=%d 年龄=%d 性别=%d 职=%d root仍匹配=%d 人物仍匹配=%d",valid,id0==1,live,age,sex,job,startTraceBaseline?(U)r==startTraceRoot:-1,startTraceBaseline?(U)p==startTracePerson:-1)];
 fault=0;NSArray *draft=startTraceDraftValues();fault=0;NSArray *face=startTraceNativeFace();fault=0;NSArray *names=startTraceNameFields();fault=0;S nativeSave=startTraceSavedFace();fault=0;
 [lines addObject:fmt(@"草稿可读=%d 原生五官可读=%d 原生保存可读=%d 姓名字段齐全=%d 草稿变化=%d 五官变化=%d 保存变化=%d 姓名变化=%d",draft!=nil,face!=nil,nativeSave.length>0,names.count==2&&[names[0]length]>0&&[names[1]length]>0,startTraceChanged(draft,startTraceDraft),startTraceChanged(face,startTraceFace),startTraceChanged(nativeSave,startTraceSaved),startTraceChanged(names,startTraceNames))];
 // No raw names, raw native save, addresses or personal values leave process memory.
 if(visible){
 if(!startTraceBaseline&&valid){startTraceRoot=(U)r;startTracePerson=(U)p;startTraceCampaign=campaign;
 startTraceDraft=draft;startTraceFace=face;startTraceNames=names;startTraceSaved=nativeSave;startTraceBaseline=YES;}
 const char *paths[]={"bg6","bg7","bg6/face6/lbt","bg6/face6/rbt","bg6/face8/lbt","bg6/face8/rbt","bg6/face7/Slider","bg6/face9/Slider","enterbt"};
 for(int j=0;j<9;j++)startTraceControl(lines,paths[j],j<2?0:j==6||j==7?2:1);
 fault=0;P camObj=find("faceCamera1"),cam=camObj?typed(camObj,camera):0,tr=camObj?invoke(camObj,"get_transform",0,0):0;
 P rt=cam?invoke(cam,"get_targetTexture",0,0):0;int w=rt?val(rt,"get_width"):0,h=rt?val(rt,"get_height"):0;
 [lines addObject:fmt(@"faceCamera1=%d target=%d size=%d×%d err=%d",tr!=0,rt!=0,w,h,fault)];fault=0;
 if(tr){const char *nn[]={"body","fhair","bhair","cloth","cloth_c","acch","acch_b","acch_u","acch_c","acch_b_c","acch_u_c"};for(int j=0;j<11;j++)startTraceRenderer(lines,tr,nn[j]);}
 }
 [startTraceLines addObject:[lines componentsJoinedByString:@"\n"]];
 }@catch(id exc){if(!startTraceLines)startTraceLines=[NSMutableArray new];[startTraceLines addObject:@"ZZ-START-TRACE-01 采样异常，未修改游戏"];}
 @finally{fault=saved;}
}


// 1Y isolated save lab. Exact bundle ID is checked at each entry and each tick.
// There is no production save/load path here. User must use a disposable app.
@interface NSFileManager(ZZSlotLab)
-(BOOL)createDirectoryAtPath:(S)path withIntermediateDirectories:(BOOL)create attributes:(id)attributes error:(P)error;
-(BOOL)fileExistsAtPath:(S)path;
@end
@interface NSData(ZZSlotLab)
+(instancetype)dataWithContentsOfFile:(S)path;
@end
@interface NSUserDefaults(ZZSlotLab)
-(id)dictionaryRepresentation;
@end
static int slotLabArm,slotLabPhase,slotLabYear,slotLabMonth,slotLabKing,slotLabWaitEqual;
static U slotLabCampaign,slotLabExpectedMoney;
static double slotLabAt,slotLabNext;
static int importStep148;
static S failure148;
static S slotLabDir,slotLabNote,slotLabInitial,slotLabStatus;
static NSArray *dualTarget,*dualBefore,*dualCapture,*dualOtherLines;
static S dualGen;
static BOOL recoveryTried;static int dualPhase; // 1 pre-commit current, 2 native target load, 3 post-commit target
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wunused-function"
#include "native_slot_receipt_contract.h"
#pragma clang diagnostic pop
static void dssBoundaryClear(void);
static void dssBoundaryAbort(void);
static void dssBoundaryBeginCapture(int slot);
static void dssBoundaryPrepareRead(int slot,NSArray *index,NSArray*record,DSSlotKey*out,BOOL*prepared);
static void dssBoundaryReadStarted(DSSlotKey key,BOOL prepared,NSArray*record);
static void dssBoundaryCaptureFinal(P r,int slot,NSArray*index,NSArray*record);
static void dssBoundaryRestoreFinal(void);
static void dssBoundaryDiagnostic(void);
static void dualAfterSave(int mode);
static void dualRollback(void);
static void dualLoadTarget(BOOL recovering);
static void slotLabStart(int n,S desc);
static NSArray *slotLabExpectedIDs;
static BOOL slotLabLoading,slotLabObserved,slotLabResumePending,slotLabAuto,slotLabClickSent,slotLabOwnedConfig,slotLabStageBlocked;
static P slotLabSeenRoot;
static void slotLabResetTransient(void);
static void slotLabPage(void);
static BOOL revLabFailed(void);
static BOOL slotLabEnabled(void){return [NSBundle.mainBundle.bundleIdentifier isEqual:@"local.zouzhe.nvdi189.test1c"];}
static BOOL prodTrialWriteFault;
static NSArray *prodTrialToken;
static BOOL prodTrialEnabled(void){return slotLabEnabled()&&!privateFault&&!dualBlocked;}
static BOOL slotLabLocked(void){return trialHoldLatched||((slotLabLoading||slotLabStageBlocked||(slotLabArm&&slotLabAuto)||privateFault||dualBlocked)&&slotLabEnabled());}
static S slotLabRoot(void){return fmt(@"%@/Library/ZZSaveSlotArchive",NSHomeDirectory());}
/* dns.files is a 21-name whitelist, not a mandatory set.
   savegame1 writes the 19 current-format base files below. The two legacy
   persons_value/persons_face files, when present, remain in saveTraceKind's
   whitelist and are archived; no need for a fresh game to create them. */
static S slotLabReason;
static NSArray *slotLabCore(void){return @[@"ints_key",@"ints_value",@"floats_key",@"floats_value",@"flags_key",@"flags_value",@"helps_key",@"helps_value",@"sf_key",@"sf_value",@"persons_value1",@"persons_face1"];}
static NSArray *slotLabFixed(void){return @[@"ints_key",@"ints_value",@"floats_key",@"floats_value",@"flags_key",@"flags_value",@"helps_key",@"helps_value",@"sf_key",@"sf_value",@"persons_value1",@"persons_face1",@"pros",@"cases",@"apply",@"tempapply",@"gossips",@"events",@"onstars"];}
static BOOL slotLabLeaf(S name){
 if(!name.length||name.length>180||[name containsString:@"/"]||[name containsString:@"\\"]||
     [name isEqual:@"."]||[name isEqual:@".."])return NO;
 return YES;
}
static NSArray *jrNativeNames(S dir){
 if(!dir.length){slotLabReason=@"沙盒持久化目录未就绪";return nil;}
 NSArray *a=[NSFileManager.defaultManager contentsOfDirectoryAtPath:dir error:0];
 if(!a||a.count>4096){slotLabReason=@"列出存档文件失败或超限";return nil;}
 NSMutableArray *out=[NSMutableArray new];
 for(U i=0;i<a.count;i++){
  S name=a[i];if(!slotLabLeaf(name)){slotLabReason=@"目录含不支持的文件名";return nil;}
  int k=saveTraceKind(name);
  if(k==5){slotLabReason=@"原版未完成快照标记尚未消失";return nil;}
  if(k==6){slotLabReason=@"出现未识别的 .sa 文件，未忽略";return nil;}
  if(k==0)[out addObject:name];
 }
 NSArray *fixed=slotLabFixed();NSMutableArray *missing=[NSMutableArray new];
 for(U i=0;i<fixed.count;i++){S n=fmt(@"%@.sa",fixed[i]);if(![out containsObject:n])[missing addObject:n];}
 if(missing.count){slotLabReason=fmt(@"缺少当前写盘文件：%@",[missing componentsJoinedByString:@"、"]);return nil;}
 NSArray *core=slotLabCore();
 for(U i=0;i<core.count;i++){
  S n=fmt(@"%@.sa",core[i]);
  id attr=[NSFileManager.defaultManager attributesOfItemAtPath:fmt(@"%@/%@",dir,n) error:0];
  if(!attr||![[attr fileType]isEqual:@"NSFileTypeRegular"]||![attr fileSize]){slotLabReason=fmt(@"原生必需文件为空或类型异常：%@",n);return nil;}
 }
 return [out sortedArrayUsingSelector:@selector(compare:)];
}
static NSArray *slotLabNames(S dir){return slotLabEnabled()?jrNativeNames(dir):nil;}
static S slotLabStamp(S dir,NSArray *names){
 if(!names)return nil;
 NSMutableArray *out=[NSMutableArray new];
 for(U i=0;i<names.count;i++){
  S n=names[i];if(!slotLabLeaf(n))return nil;
  id a=[NSFileManager.defaultManager attributesOfItemAtPath:fmt(@"%@/%@",dir,n) error:0];
  if(!a||![[a fileType]isEqual:@"NSFileTypeRegular"]||![a fileModificationDate])return nil;
  double t=[[a fileModificationDate]timeIntervalSinceReferenceDate];
  if(!(t>=-1000000000.0&&t<=5000000000.0))return nil;
  [out addObject:fmt(@"%@:%llu:%.6f",n,[a fileSize],t)];
 }
 return [out componentsJoinedByString:@"|"];
}
static NSMutableDictionary *jrNativeFiles(S dir,NSArray *names,U *total){
 if(!names)return nil;
 NSMutableDictionary *out=[NSMutableDictionary new];
 for(U i=0;i<names.count;i++){
  S n=names[i];if(!slotLabLeaf(n))return nil;S path=fmt(@"%@/%@",dir,n);
  id a=[NSFileManager.defaultManager attributesOfItemAtPath:path error:0];
  if(!a||![[a fileType]isEqual:@"NSFileTypeRegular"])return nil;
  U size=(U)[a fileSize];
  // A RAM-bound disposable test only. Production should use streaming.
  if(size>33554432UL||*total>33554432UL-size)return nil;
  NSData *d=[NSData dataWithContentsOfFile:path];if(!d||d.length!=size)return nil;
  out[n]=d;*total+=size;
 }
 return out;
}
static NSMutableDictionary *slotLabReadFiles(S dir,NSArray *names,U *total){
 return slotLabEnabled()?jrNativeFiles(dir,names,total):nil;
}
static NSArray *slotLabArts(void){
 NSArray *a=[NSFileManager.defaultManager contentsOfDirectoryAtPath:privateRoot() error:0];
 if(!a||a.count>16384||campaign==0)return nil;
 S scenery=fmt(@"ZZRun%lu-Palace-",campaign),plans0=fmt(@"ZouFacePlan-%lu-",campaign);
 NSMutableArray *out=[NSMutableArray new];
 for(U i=0;i<a.count;i++){
  S n=a[i];if(!slotLabLeaf(n))return nil;
  if([n hasPrefix:imagePrefix()]||[n hasPrefix:wearPrefix()]||[n hasPrefix:scenery]||[n hasPrefix:plans0]){
   if(![n hasSuffix:@".plist"]&&![n hasSuffix:@".plist.waiting"])return nil;
   [out addObject:n];
  }
 }
 return out.count<=4096?[out sortedArrayUsingSelector:@selector(compare:)]:nil;
}
static NSMutableDictionary *slotLabPrefs(void){
 if(privateGeneration){NSMutableDictionary *p=privateRead(privateGeneration);return [p isEqual:privateCache]?p:nil;}
 id raw=[NSUserDefaults.standardUserDefaults dictionaryRepresentation];if(!raw||campaign==0)return nil;
 NSMutableDictionary *d=raw,*out=[NSMutableDictionary new];S prefix=fmt(@"ZZRun%lu/",campaign);
 NSArray *keys=d.allKeys;if(keys.count>16384)return nil;
 for(U i=0;i<keys.count;i++){S k=keys[i];if([k hasPrefix:prefix])out[k]=d[k];}
 return out;
}
static BOOL slotLabDirectory(void){
 if(!slotLabEnabled())return NO;
 S path=slotLabRoot();
 if(![NSFileManager.defaultManager fileExistsAtPath:path]&&
    ![NSFileManager.defaultManager createDirectoryAtPath:path withIntermediateDirectories:NO attributes:nil error:0])return NO;
 id a=[NSFileManager.defaultManager attributesOfItemAtPath:path error:0];
 return a&&[[a fileType]isEqual:@"NSFileTypeDirectory"];
}
static S slotLabIndex(int n){return fmt(@"%@/slot-%d-index.plist",slotLabRoot(),n);}
static NSArray *slotLabReadArray(S path){
 id a=[NSFileManager.defaultManager attributesOfItemAtPath:path error:0];
 if(!a||![[a fileType]isEqual:@"NSFileTypeRegular"]||[a fileSize]>67108864UL)return nil;
 return [NSArray arrayWithContentsOfFile:path];
}
// Explicit production-only trial gate. Pending and resolved markers remain in the app-private archive directory.
// No automatic rollback or replacement on launch; an unresolved/corrupt marker only blocks new archive/experimental operations.
static S prodTrialPendingPath(void){return fmt(@"%@/trial-pending.plist",slotLabRoot());}
static S prodTrialResolvedPath(void){return fmt(@"%@/trial-resolved.plist",slotLabRoot());}
@interface NSObject(ZZTrialMarkerType)
 +(id)class;
 -(BOOL)isKindOfClass:(id)cls;
@end
static BOOL prodTrialTokenValid(NSArray *a){
 @try{
 if(!a||![a isKindOfClass:[NSArray class]]||a.count!=4||![a[0]isEqual:@"ZZProdTrial1"]||![a[1]isKindOfClass:[NSString class]]||![a[2]isKindOfClass:[NSString class]]||![a[3]isKindOfClass:[NSString class]])return NO;
 S generation=a[2];if(!generation.length||generation.length>40)return NO;
 BOOL nonzero=NO;for(U i=0;i<generation.length;i++){ch c=[generation characterAtIndex:i];if(c<'0'||c>'9')return NO;if(c!='0')nonzero=YES;}if(!nonzero)return NO;
 S kind=a[1],rollback=a[3];
 if([kind isEqual:@"revival"])return [rollback isEqual:@""];
 return [kind isEqual:@"slot-read"]&&slotLabLeaf(rollback)&&[rollback hasPrefix:@"restore-"]&&[rollback hasSuffix:@"-rollback.plist"];
 }@catch(id e){return NO;}
}
static ZZFenceMode latchTrialFence(S reason){
 if(!trialHoldLatched)trialHoldReason=reason;trialHoldLatched=YES;paused=YES;return ZZ_FENCE_HOLD;
}
static NSArray *boundedTrialMarker(S path){
 id a=[NSFileManager.defaultManager attributesOfItemAtPath:path error:0];
 if(!a||![[a fileType]isEqual:@"NSFileTypeRegular"]||[a fileSize]>65536UL)return nil;
 return slotLabReadArray(path);
}
static ZZFenceMode trialFenceMode(void){
 if(trialHoldLatched)return ZZ_FENCE_HOLD;
 if(prodTrialWriteFault||revLabFailed())return latchTrialFence(@"REV-REC-03 既有失败或中断未核实。");
 @try{
  ZZFenceEvidence e={0};e.stable=1;e.owned=prodTrialToken!=nil;
  // A missing archive is normal only when its parent listing independently confirms absence.
  S lib=fmt(@"%@/Library",NSHomeDirectory());NSArray *parent=[NSFileManager.defaultManager contentsOfDirectoryAtPath:lib error:0];
  e.listing_ok=parent!=nil;e.root_present=[parent containsObject:@"ZZSaveSlotArchive"];
  if(!e.listing_ok||(!e.root_present&&[NSFileManager.defaultManager fileExistsAtPath:slotLabRoot()]))return latchTrialFence(@"REV-REC-01 私有事务目录状态无法核实。");
  if(!e.root_present){
   ZZFenceMode mode=zzFenceClassify(e);return mode==ZZ_FENCE_HOLD?latchTrialFence(@"REV-REC-01 事务目录与运行状态不一致。"):mode;
  }
  NSArray *names=[NSFileManager.defaultManager contentsOfDirectoryAtPath:slotLabRoot() error:0];e.root_readable=names!=nil;
  if(!e.root_readable)return latchTrialFence(@"REV-REC-01 私有事务目录不可读。");
  e.pending_present=[names containsObject:@"trial-pending.plist"];e.resolved_present=[names containsObject:@"trial-resolved.plist"];
  NSArray *a=e.pending_present?boundedTrialMarker(prodTrialPendingPath()):nil,*b=e.resolved_present?boundedTrialMarker(prodTrialResolvedPath()):nil;
  e.pending_valid=prodTrialTokenValid(a);e.resolved_valid=prodTrialTokenValid(b);e.equal=e.pending_valid&&e.resolved_valid&&[a isEqual:b];e.owned_matches=e.owned&&e.pending_valid&&[prodTrialToken isEqual:a];
  NSArray *again=[NSFileManager.defaultManager contentsOfDirectoryAtPath:slotLabRoot() error:0];
  e.stable=again&&e.pending_present==[again containsObject:@"trial-pending.plist"]&&e.resolved_present==[again containsObject:@"trial-resolved.plist"]&&
   (!e.pending_present||(a&&[a isEqual:boundedTrialMarker(prodTrialPendingPath())]))&&(!e.resolved_present||(b&&[b isEqual:boundedTrialMarker(prodTrialResolvedPath())]));
  ZZFenceMode mode=zzFenceClassify(e);
  if(mode==ZZ_FENCE_HOLD)return latchTrialFence(e.pending_valid?@"REV-REC-02 上次事务未确认完成。":@"REV-REC-01 事务标记损坏、缺失或不一致。");
  return mode;
 }@catch(id ex){return latchTrialFence(@"REV-REC-01 事务状态检查失败。");}
}
static BOOL trialUIBlocked(void){return trialFenceMode()!=ZZ_FENCE_CLEAR;}
static BOOL prodTrialPending(void){
 if(!slotLabEnabled())return YES;
 @try{
 S path=prodTrialPendingPath();if(![NSFileManager.defaultManager fileExistsAtPath:path])return NO;
 NSArray *a=slotLabReadArray(path),*b=slotLabReadArray(prodTrialResolvedPath());
 return !prodTrialTokenValid(a)||!prodTrialTokenValid(b)||![a isEqual:b];
 }@catch(id e){return YES;}
}
static BOOL prodTrialStartAllowed(void){return trialFenceMode()==ZZ_FENCE_CLEAR&&prodTrialEnabled()&&!prodTrialWriteFault&&!prodTrialPending();}
// Existing dlsym is used only after explicit request. If file or directory sync is unsupported/fails, no native write/load starts.
static BOOL prodTrialSync(S path){
 int (*op)(const char*,int,...)=dlsym((P)(long)-2,"open");int (*sync0)(int)=dlsym((P)(long)-2,"fsync");int (*cl)(int)=dlsym((P)(long)-2,"close");
 if(!op||!sync0||!cl||!path.length)return NO;
 int fd=op(path.UTF8String,0);if(fd<0)return NO;int a=sync0(fd),b=cl(fd);return a==0&&b==0;
}
static BOOL prodTrialRecord(S path,NSArray *record){
 return [record writeToFile:path atomically:YES]&&[record isEqual:slotLabReadArray(path)]&&prodTrialSync(path)&&prodTrialSync(slotLabRoot());
}
static BOOL prodTrialBegin(S kind,S rollback){
 if(!prodTrialStartAllowed()||!slotLabDirectory()||!prodTrialSync(slotLabRoot()))return NO;
 U gen=(U)([NSDate.date timeIntervalSinceReferenceDate]*1000000.0);
 NSArray *token=@[@"ZZProdTrial1",kind,fmt(@"%lu",gen),rollback?:@""];
 // A clock collision with an already-resolved token is not a new transaction.
 if(!prodTrialTokenValid(token)||[token isEqual:boundedTrialMarker(prodTrialResolvedPath())]){prodTrialWriteFault=YES;return NO;}
 if(!prodTrialRecord(prodTrialPendingPath(),token)){prodTrialWriteFault=YES;return NO;}
 prodTrialToken=token;
 if(trialFenceMode()!=ZZ_FENCE_OWNED){prodTrialWriteFault=YES;return NO;}
 return YES;
}
static BOOL prodTrialResolve(void){
 if(trialFenceMode()!=ZZ_FENCE_OWNED||!prodTrialToken||![prodTrialToken isEqual:slotLabReadArray(prodTrialPendingPath())]){prodTrialWriteFault=YES;return NO;}
 NSArray *finished=prodTrialToken;
 if(!prodTrialRecord(prodTrialResolvedPath(),finished)||![finished isEqual:boundedTrialMarker(prodTrialPendingPath())]||![finished isEqual:boundedTrialMarker(prodTrialResolvedPath())]){prodTrialWriteFault=YES;return NO;}
 prodTrialToken=nil;if(trialFenceMode()!=ZZ_FENCE_CLEAR){prodTrialWriteFault=YES;return NO;}return YES;
}
@interface NSData(ZZPrivateWrite)
-(BOOL)writeToFile:(S)path atomically:(BOOL)atomic;
@end
@interface NSObject(ZZPrivateType)
+(id)class;
-(BOOL)isKindOfClass:(id)cls;
@end
#include "dualstate_private.h"
@interface NSNumber(ZZPrivateDouble)
-(double)doubleValue;
@end
static S privateRoot(void){return privateFault?fmt(@"%@/invalid-private-state-never-created",slotLabRoot()):privateGeneration?slotPrivateBranchDir(privateGeneration):fmt(@"%@/Library",NSHomeDirectory());}
static NSMutableDictionary *privateRead(S gen){
 if(!slotPrivateGenValid(gen))return nil;
 S dir=slotPrivateBranchDir(gen);id attr=[NSFileManager.defaultManager attributesOfItemAtPath:dir error:0];if(!attr||![[attr fileType]isEqual:@"NSFileTypeDirectory"])return nil;
 NSArray *a=slotLabReadArray(fmt(@"%@/private-prefs.plist",dir));
 if(a.count!=4||![a[0]isEqual:@"ZZPrivate1"]||![a[1]isKindOfClass:[NSNumber class]]||[a[1]unsignedLongValue]!=campaign||![a[2]isEqual:gen]||!slotPrivateDictionary(a[3]))return nil;
 NSMutableDictionary *out=[NSMutableDictionary new];NSArray *keys=[a[3] allKeys];
 if(!keys||keys.count>16384)return nil;
 for(U i=0;i<keys.count;i++){S k=keys[i];if(!slotPrivateKeyValid(k))return nil;out[k]=a[3][k];}
 return out;
}
static void privateSelect(void){
 privateGeneration=nil;privateCache=nil;privateFault=NO;
 if(!slotLabEnabled()||!campaign)return;
 @try{
 S p=slotPrivatePointer();if(![NSFileManager.defaultManager fileExistsAtPath:p])return;
 NSArray *a=slotLabReadArray(p);
 if(a.count!=3||![a[0]isEqual:@"ZZPrivatePointer1"]||![a[1]isKindOfClass:[NSNumber class]]||[a[1]unsignedLongValue]!=campaign||!slotPrivateGenValid(a[2])){privateFault=YES;return;}
 privateGeneration=a[2];privateCache=privateRead(privateGeneration);if(!privateCache)privateFault=YES;
 }@catch(id e){privateFault=YES;privateGeneration=nil;privateCache=nil;}
}
static NSArray *privateArray(S key){
 if(privateFault)return nil;
 if(!privateGeneration)return [NSUserDefaults.standardUserDefaults arrayForKey:key];
 id a=privateCache[key];return [a isKindOfClass:[NSArray class]]?a:nil;
}
static double privateDouble(S key){
 if(privateFault)return 0;
 if(!privateGeneration)return [NSUserDefaults.standardUserDefaults doubleForKey:key];
 id a=privateCache[key];return [a isKindOfClass:[NSNumber class]]?[a doubleValue]:0;
}
static void privateSet(S key,id value){
 if(privateFault||dualBlocked){fault=6;return;}
 if(!privateGeneration){[NSUserDefaults.standardUserDefaults setObject:value forKey:key];return;}
 if(privateFault||dualBlocked||!slotPrivateKeyValid(key)||!value){privateFault=YES;fault=6;return;}
 NSMutableDictionary *next=[NSMutableDictionary new];NSArray *keys=privateCache.allKeys;
 for(U i=0;i<keys.count;i++)next[keys[i]]=privateCache[keys[i]];
 next[key]=value;S dir=privateRoot(),path=fmt(@"%@/private-prefs.plist",dir);NSArray *record=@[@"ZZPrivate1",@(campaign),privateGeneration,next];
 if(![record writeToFile:path atomically:YES]||![record isEqual:slotLabReadArray(path)]||!prodTrialSync(path)||!prodTrialSync(dir)){privateFault=YES;fault=6;return;}
 privateCache=next;
}
static __attribute__((unused)) BOOL privatePending(void){return slotLabEnabled()&&(privateFault||prodTrialPending()||prodTrialWriteFault);}
#include "slot143.h"
static BOOL dualHashValue(id v,U *h,int depth,U *nodes,int mode){
 if(!v||!h||!nodes||depth>12||++*nodes>262144)return NO;
 if([v isKindOfClass:[NSArray class]]){
  NSArray *a=v;if(a.count>32768)return NO;*h=saveTraceMix(saveTraceMix(*h,1),a.count);
  for(U i=0;i<a.count;i++)if(!dualHashValue(a[i],h,depth+1,nodes,mode))return NO;
  return YES;
 }
 if(slotPrivateDictionary(v)){
  NSMutableDictionary *d=(NSMutableDictionary*)v;NSArray *raw=d.allKeys;if(raw.count>16384)return NO;
  for(U i=0;i<raw.count;i++){id key=raw[i];if(![key isKindOfClass:[NSString class]]||![key length]||[key length]>65536)return NO;}
  NSArray *keys=[raw sortedArrayUsingSelector:@selector(compare:)];
  *h=saveTraceMix(saveTraceMix(*h,4),keys.count);
  for(U i=0;i<keys.count;i++){
   S key=keys[i];*h=saveTraceMix(saveTraceMix(*h,5),key.length);*h=saveTraceName(*h,key);
   if(!dualHashValue(d[key],h,depth+1,nodes,mode))return NO;
  }
  return YES;
 }
 if([v isKindOfClass:[NSData class]]){
  NSData *d=v;if(d.length>33554432UL||(!d.bytes&&d.length))return NO;
  *h=saveTraceMix(saveTraceMix(*h,6),d.length);const unsigned char *b=d.bytes;
  for(U i=0;i<d.length;i++){*h^=b[i];*h*=1099511628211UL;}return YES;
 }
 if([v isKindOfClass:[NSDate class]]){
  double t=[v timeIntervalSinceReferenceDate];if(t!=t)return NO;unsigned long long bits=0;memcpy(&bits,&t,sizeof(bits));
  *h=saveTraceMix(saveTraceMix(*h,7),bits);return YES;
 }
 if([v isKindOfClass:[NSNumber class]]){
  const char *type=[v objCType];S text=[v description];if(!type||!type[0]||!text||text.length>65536)return NO;
  int t=(unsigned char)type[0];
  if(slotInteger143(t))t=slotType143(t,mode,text.longLongValue,[text hasPrefix:@"-"]);
  *h=saveTraceMix(saveTraceMix(*h,2),(U)t);*h=saveTraceMix(*h,text.length);*h=saveTraceName(*h,text);return YES;
 }
 if([v isKindOfClass:[NSString class]]){
  S text=v;if(!text||text.length>65536)return NO;*h=saveTraceMix(saveTraceMix(*h,3),text.length);*h=saveTraceName(*h,text);return YES;
 }
 return NO;
}
static NSMutableDictionary *dualPrivateManifest(NSMutableDictionary *prefs,NSMutableDictionary *arts){
 if(!slotPrivateRecordValid(prefs,arts))return nil;
 NSMutableDictionary *m=[NSMutableDictionary new];NSArray *keys=prefs.allKeys;
 for(U i=0;i<keys.count;i++){S k=keys[i];U h=14695981039346656037UL,nodes=0;if(!dualHashValue(prefs[k],&h,0,&nodes,'q'))return nil;m[fmt(@"P:%@",k)]=fmt(@"%016lx",h);}
 keys=arts.allKeys;for(U i=0;i<keys.count;i++){S k=keys[i];NSData *d=arts[k];if(![d isKindOfClass:[NSData class]]||!d.bytes||!d.length)return nil;U h=14695981039346656037UL;const unsigned char *b=d.bytes;for(U j=0;j<d.length;j++){h^=b[j];h*=1099511628211UL;}m[fmt(@"A:%@",k)]=fmt(@"%lu/%016lx",d.length,h);}
 return m;
}
// Old archives used the platform type tag. Accept only an exact stored
// digest of the same preference under a supported integer representation.
static S slotPrefs143(NSMutableDictionary *prefs,NSMutableDictionary *arts,NSMutableDictionary *stored){
 if(!slotPrivateDictionary(stored))return @"R04 奏折校验清单格式异常";
 NSMutableDictionary *pm=dualPrivateManifest(prefs,arts);
 if(!pm)return @"R05 奏折设置或附属文件格式异常";
 if([pm isEqual:stored])return nil;
 NSArray *keys=pm.allKeys;
 if(keys.count!=stored.allKeys.count)return @"R06 奏折校验项数量不同";
 for(U i=0;i<keys.count;i++){
  S key=keys[i],expected=stored[key];
  if(![expected isKindOfClass:[NSString class]])return @"R07 奏折校验项缺失";
  if([pm[key]isEqual:expected])continue;
  if(![key hasPrefix:@"P:"])return @"R08 奏折附属文件内容不匹配";
  id value=prefs[[key substringFromIndex:2]];BOOL matched=NO;
  const int formats[]={0,'i','I','Q'};
  for(U j=0;j<sizeof(formats)/sizeof(formats[0]);j++){
   U h=14695981039346656037UL,nodes=0;
   if(!dualHashValue(value,&h,0,&nodes,formats[j]))return @"R09 奏折设置无法核验";
   if([expected isEqual:fmt(@"%016lx",h)]){matched=YES;break;}
  }
  if(!matched)return @"R10 奏折设置内容与原记录不匹配";
 }
 return nil;
}
// Exact native pending report queue, not the persistent per-person history archive.
// Native person.addhistory adds Int32[] to dns.allhistory (+0x50); savegame1/savelog
// only flush saveinfohistory (+0x78). loadbreak/varinit does not replace allhistory.
@interface NSData(ZZSlotReport)
+(instancetype)dataWithBytes:(const void*)bytes length:(U)length;
@end
static BOOL slotLabModern(NSArray *a){
 return (a.count==14&&[a[0]isEqual:@"ZZSlot3"])||(a.count==15&&[a[0]isEqual:@"ZZSlot4"]);
}
static P slotReportList(void){
 P a=field("allhistory"),b=field("saveinfohistory");
 if(!a||!b||a==b||fault)return 0;
 P cls=object_get_class(a);const char *name=cls?class_get_name(cls):0;
 return name&&!strcmp(name,"List\x60""1")&&object_get_class(b)==cls?a:0;
}
static NSArray *slotReportRows(P list){
 if(!list||array_object_header_size()!=32)return nil;
 int n=val(list,"get_Count");if(fault||n<0||n>8192)return nil;
 NSMutableArray *rows=[NSMutableArray new];U bytes=0;
 for(int j=0;j<n;j++){
  P a=invoke(list,"get_Item",1,(P[]){&j});int *p=ints(a,4);
  unsigned k=a?array_length(a):0;
  if(!p||fault||k>512||bytes>4194304UL-4UL*k)return nil;
  NSData *d=[NSData dataWithBytes:p length:4UL*k];if(!d||d.length!=4UL*k)return nil;
  [rows addObject:d];bytes+=4UL*k;
 }
 return !fault&&val(list,"get_Count")==n&&!fault?[rows copy]:nil;
}
static S slotReportDigest(NSArray *rows){
 if(![rows isKindOfClass:[NSArray class]]||rows.count>8192)return nil;
 U h=saveTraceMix(14695981039346656037UL,rows.count),bytes=0;
 for(U i=0;i<rows.count;i++){
  NSData *d=rows[i];if(![d isKindOfClass:[NSData class]]||d.length<16||d.length>2048||d.length%4||!d.bytes||bytes>4194304UL-d.length)return nil;
  h=saveTraceMix(h,d.length);const unsigned char *b=d.bytes;
  for(U j=0;j<d.length;j++){h^=b[j];h*=1099511628211UL;}
  bytes+=d.length;
 }
 return fmt(@"%lu/%lu/%016lx",rows.count,bytes,h);
}
static NSArray *slotReportPack(void){
 P list=slotReportList();NSArray *rows=slotReportRows(list);S digest=slotReportDigest(rows);
 return list&&digest&&field("allhistory")==list&&!fault?@[rows,digest]:nil;
}
static BOOL slotReportRecord(NSArray *record){
 if(record.count!=15||![record[0]isEqual:@"ZZSlot4"]||![record[14]isKindOfClass:[NSArray class]]||[record[14]count]!=2)return NO;
 S digest=slotReportDigest(record[14][0]);return digest&&[digest isEqual:record[14][1]];
}
static BOOL slotReportEquals(NSArray *record){
 return record.count!=15||(slotReportRecord(record)&&[slotReportPack()isEqual:record[14]]);
}
static BOOL slotReportIdentity(P r,NSArray *record){
 return r&&r==field("root0")&&inGame()&&campaign==[record[4]unsignedLongValue]&&king()==[record[6]intValue]&&
  val(r,"get_year")==[record[1]intValue]&&val(r,"get_month")==[record[2]intValue]&&!busy(r)&&!logList()&&!fault;
}
static NSArray *slotReportOldRows(NSArray *rows,int y,int m){
 // Legacy archives lacked the transient queue. Keep any ambiguous/same-month
 // row, drop only validated date fields strictly newer than saved date.
 NSMutableArray *out=[NSMutableArray new];
 for(U i=0;i<rows.count;i++){
  NSData *d=rows[i];int a[3];memcpy(a,d.bytes,sizeof(a));
  BOOL valid=a[1]>=1&&a[2]>=1&&a[2]<=12;
  if(valid&&(a[1]>y||(a[1]==y&&a[2]>m)))continue;
  [out addObject:d];
 }
 return out;
}
static BOOL slotReportRestore(P r,NSArray *record){
 if(!slotLabModern(record)||!slotReportIdentity(r,record))return NO;
 if(record.count==15&&!slotReportRecord(record))return NO;
 P old=slotReportList();NSArray *before=slotReportRows(old);
 if(!old||!slotReportDigest(before)||fault)return NO;
 NSArray *want=record.count==15?record[14][0]:slotReportOldRows(before,[record[1]intValue],[record[2]intValue]);
 if([before isEqual:want])return slotReportIdentity(r,record)&&field("allhistory")==old&&!fault;
 // Exact exported IL2CPP static setter takes the reference object directly,
 // verified on the original framework (c7e704 -> cdbef8 -> cdb5d0, mode 0).
 void (*setStatic)(P,P)=dlsym(handle,"il2cpp_field_static_set_value");
 P fld=class_get_field_from_name(dns,"allhistory");
 if(!setStatic||!fld)return NO;
 unsigned oh=gchandle_new(old,0),nh=0;if(!oh)return NO;
 BOOL ok=NO,installed=NO;
 @try{
  P fresh=object_new(object_get_class(old));
  if(!fresh||fault||!(nh=gchandle_new(fresh,0)))return NO;
  invoke(fresh,".ctor",0,0);if(fault||val(fresh,"get_Count")!=0||fault)return NO;
  for(U i=0;i<want.count;i++){
   NSData *d=want[i];U n=d.length/4;P a=array_new(intClass,n);int *p=ints(a,(int)n);
   if(!p||fault||array_length(a)!=n)return NO;
   memcpy(p,d.bytes,d.length);
   unsigned ah=gchandle_new(a,0);if(!ah)return NO;
   invoke(fresh,"Add",1,(P[]){a});gchandle_free(ah);if(fault)return NO;
  }
  // No mutation before the complete detached queue and unchanged source
  // are proven. The old object and new list stay strongly held over commit.
  old=gchandle_get_target(oh);fresh=gchandle_get_target(nh);
  if(![slotReportRows(fresh)isEqual:want]||!slotReportIdentity(r,record)||field("allhistory")!=old||
     ![slotReportRows(old)isEqual:before]||field("allhistory")!=old||fault)return NO;
  installed=YES;setStatic(fld,fresh);
  ok=field("allhistory")==fresh&&[slotReportRows(fresh)isEqual:want]&&slotReportIdentity(r,record)&&!fault;
  return ok;
 }@finally{
  if(installed&&!ok){
   fault=0;P current=field("allhistory"),fresh=gchandle_get_target(nh);old=gchandle_get_target(oh);
   // Do not overwrite another owner's queue on unexpected intervention.
   if(current==fresh&&old&&r==field("root0")){
    setStatic(fld,old);
    if(field("allhistory")!=old||![slotReportRows(old)isEqual:before]||fault)fault=6;
   }else if(current!=old)fault=6;
  }
  if(nh)gchandle_free(nh);gchandle_free(oh);
 }
}

static BOOL dualVerifyBranch(S gen,NSArray *record){
 if(!slotPrivateGenValid(gen)||!slotLabModern(record))return NO;
 NSMutableDictionary *prefs=privateRead(gen);S dir=slotPrivateBranchDir(gen);
 NSArray *files=[NSFileManager.defaultManager contentsOfDirectoryAtPath:dir error:0];
 NSMutableDictionary *arts=[NSMutableDictionary new];U total=0;
 if(!prefs||!files||![files containsObject:@"private-prefs.plist"]||files.count!=[record[10]allKeys].count+1)return NO;
 for(U i=0;i<files.count;i++){S n=files[i];if([n isEqual:@"private-prefs.plist"])continue;if(!slotPrivateFileValid(n))return NO;NSMutableDictionary *a=slotLabReadFiles(dir,@[n],&total);if(!a)return NO;arts[n]=a[n];}
 return [prefs isEqual:record[9]]&&[arts isEqual:record[10]]&&!slotPrefs143(prefs,arts,record[13]);
}
static BOOL dualGlobalLines(NSArray *rows,BOOL apply){
 if(!rows.count)return YES;P af=field("af");if(!af||fault)return NO;
 for(U i=0;i<rows.count;i++){NSArray *r=rows[i];if(r.count!=3)return NO;S now=readLine(af,r[0]);if(fault||(![now isEqual:r[1]]&&![now isEqual:r[2]]))return NO;}
 for(U i=0;i<rows.count;i++){NSArray *r=rows[i];S want=r[apply?2:1];if(![readLine(af,r[0])isEqual:want]&&!writeLine(af,r[0],want))return NO;if(fault||![readLine(af,r[0])isEqual:want])return NO;}
 return YES;
}
static BOOL dualClearRecoveryLines(NSArray *x,NSArray *y){
 NSMutableDictionary *original=[NSMutableDictionary new],*variants=[NSMutableDictionary new];NSArray *lists=@[x?:@[],y?:@[]];
 for(U k=0;k<lists.count;k++){NSArray *rows=lists[k];for(U i=0;i<rows.count;i++){NSArray *r=rows[i];if(r.count!=3)return NO;S key=r[0];if(original[key]&&![original[key]isEqual:r[1]])return NO;original[key]=r[1];NSMutableArray *v=variants[key]?:[NSMutableArray new];[v addObject:r[2]];variants[key]=v;}}
 NSArray *keys=original.allKeys;if(!keys.count)return YES;P af=field("af");if(!af||fault)return NO;
 for(U i=0;i<keys.count;i++){S k=keys[i],v=readLine(af,k);if(fault||(![v isEqual:original[k]]&&![variants[k]containsObject:v]))return NO;}
 for(U i=0;i<keys.count;i++){S k=keys[i];if(![readLine(af,k)isEqual:original[k]]&&!writeLine(af,k,original[k]))return NO;if(fault||![readLine(af,k)isEqual:original[k]])return NO;}
 return YES;
}
static NSArray *slotLabGet(int n){
 if(!slotLabEnabled()||n<1||n>3)return nil;
 NSArray *p=slotLabReadArray(slotLabIndex(n));
 if(p.count!=1)return nil;S name=p[0];
 if(!slotLabLeaf(name)||![name hasPrefix:fmt(@"slot-%d-gen-",n)]||![name hasSuffix:@".plist"])return nil;
 NSArray *a=slotLabReadArray(fmt(@"%@/%@",slotLabRoot(),name));
 return ((a.count==12&&[a[0]isEqual:@"ZZSlotLab1"])||(a.count==13&&[a[0]isEqual:@"ZZSlotLab2"])||slotLabModern(a))&&[a[5]length]<=80?a:nil;
}

// Experimental arbitrary-slot staging, private to the exact disposable lab ID.
// Native SnapshotTransaction and root.copysavewithname are used with unique
// non-.sa suffixes. No code here overwrites live .sa or directly deletes backup files.
@interface NSData(ZZSlotStage)
-(BOOL)writeToFile:(S)path atomically:(BOOL)atomic;
@end
static BOOL slotLabBackupEquals(NSArray *a,S dir);

#include "commit147.h"
static S slotLabRollbackPath,rescueStage147;
static BOOL worldMatches(P r,NSArray *record);
static NSMutableDictionary *slotLabManifest(NSMutableDictionary *native){
 if(!native)return nil;NSArray *names=native.allKeys;if(names.count>4096)return nil;
 NSArray *fixed=slotLabFixed(),*core=slotLabCore();
 for(U i=0;i<fixed.count;i++)if(!native[fmt(@"%@.sa",fixed[i])])return nil;
 for(U i=0;i<core.count;i++)if(![(NSData*)native[fmt(@"%@.sa",core[i])] length])return nil;
 NSMutableDictionary *manifest=[NSMutableDictionary new];U total=0;
 for(U i=0;i<names.count;i++){
  S n=names[i];if(!slotLabLeaf(n)||saveTraceKind(n)!=0)return nil;
  NSData *d=native[n];U size=d.length;if(size>33554432UL||total>33554432UL-size)return nil;
  const unsigned char *b=d.bytes;if(size&&!b)return nil;
  U h=14695981039346656037UL;
  for(U j=0;j<size;j++){h^=b[j];h*=1099511628211UL;}
  manifest[n]=fmt(@"%lu/%016lx",size,h);total+=size;
 }
 return manifest;
}
static S slotCheck143(NSArray *a){
 if(!slotLabModern(a))return @"R01 归档格式不支持";
 if(!slotPrivateDictionary(a[8])||!slotPrivateDictionary(a[12]))return @"R02 原版文件清单格式异常";
 NSMutableDictionary *m=slotLabManifest(a[8]);
 if(!m)return @"R02 原版文件组缺少必要文件或超出限制";
 if(![m isEqual:a[12]])return @"R03 原版文件内容不匹配";
 S why=slotPrefs143(a[9],a[10],a[13]);if(why)return why;
 if(a.count==15&&!slotReportRecord(a))return @"R11 密报队列内容不匹配";
 return nil;
}
#include "portable148.inc"
static BOOL slotLabKnownRecord(NSArray *a,BOOL modern){
 if(!a||a.count<12)return NO;
 if(slotLabModern(a))return !slotCheck143(a);
 NSMutableDictionary *m=slotLabManifest(a[8]);if(!m)return NO;
 if(a.count==13&&[a[0]isEqual:@"ZZSlotLab2"])return [m isEqual:a[12]];
 return !modern&&a.count==12&&[a[0]isEqual:@"ZZSlotLab1"];
}
static NSArray *slotLabSuffixNames(S dir,S suffix){
 NSArray *all=[NSFileManager.defaultManager contentsOfDirectoryAtPath:dir error:0];
 if(!all||all.count>4096||!suffix.length)return nil;
 NSMutableArray *names=[NSMutableArray new];
 for(U i=0;i<all.count;i++){
  S n=all[i];if(![n hasSuffix:suffix])continue;
  if(!slotLabLeaf(n)||n.length<=suffix.length)return nil;
  S base=fmt(@"%@.sa",[n substringToIndex:n.length-suffix.length]);
  if(saveTraceKind(base)!=0)return nil;
  [names addObject:n];
 }
 return [names sortedArrayUsingSelector:@selector(compare:)];
}
static NSMutableDictionary *slotLabReadSuffix(S dir,S suffix){
 NSArray *names=slotLabSuffixNames(dir,suffix);U size=0;
 NSMutableDictionary *d=slotLabReadFiles(dir,names,&size);
 if(!d)return nil;NSMutableDictionary *out=[NSMutableDictionary new];
 for(U i=0;i<names.count;i++){S n=names[i];out[fmt(@"%@.sa",[n substringToIndex:n.length-suffix.length])]=d[n];}
 return out;
}
static BOOL slotLabSuffixEquals(S dir,S suffix,NSMutableDictionary *native){
 NSMutableDictionary *read=slotLabReadSuffix(dir,suffix);
 return read&&[read isEqual:native];
}
static P slotLabSnapshotClass(void){
 U count=0;P *a=domain_get_assemblies(domain_get(),&count);
 if(!a||count>1024)return 0;
 for(U i=0;i<count;i++){P im=assembly_get_image(a[i]);const char *n=im?image_get_name(im):0;
  if(n&&!strcmp(n,"Assembly-CSharp.dll"))return class_from_name(im,"","SaveSnapshotTransaction");
 }
 return 0;
}
static BOOL slotLabStageWrite(S dir,S suffix,NSMutableDictionary *native){
 if(!slotLabEnabled()||!slotLabManifest(native)||!slotLabLeaf(suffix)||![suffix hasPrefix:@"_zzlab_"]||![suffix hasSuffix:@".zzsnapshot"])return NO;
 NSArray *old=slotLabSuffixNames(dir,suffix);if(!old||old.count)return NO;
 P tx=slotLabSnapshotClass(),fixed=field("files"),need=0,groups0=0;
 P f=class_get_field_from_name(game,"requiredSaveFiles"),g=class_get_field_from_name(game,"requiredSaveFileGroups");
 if(!tx||!fixed||!f||!g||fault)return NO;
 field_static_get_value(f,&need);field_static_get_value(g,&groups0);
 if(!need||!groups0||array_length(fixed)!=21||array_length(need)!=10||array_length(groups0)!=2)return NO;
 P p=string_new(dir.UTF8String),s=string_new(suffix.UTF8String);if(!p||!s)return NO;
 call(tx,0,"BeginSnapshotWrite",2,(P[]){p,s});if(fault)return NO;
 NSArray *names=native.allKeys;
 for(U i=0;i<names.count;i++){
  S n=names[i];S file=fmt(@"%@/%@%@",dir,[n substringToIndex:n.length-3],suffix);
  if([NSFileManager.defaultManager fileExistsAtPath:file]||![(NSData*)native[n] writeToFile:file atomically:YES])return NO;
 }
 if(!slotLabSuffixEquals(dir,suffix,native))return NO;
 call(tx,0,"CommitSnapshot",5,(P[]){string_new(dir.UTF8String),fixed,need,groups0,string_new(suffix.UTF8String)});if(fault)return NO;
 return slotLabSuffixEquals(dir,suffix,native);
}
static BOOL slotLabCopyNative(P r,S src,S dst){
 if(!slotLabEnabled()||!r||!slotLabLeaf(src)||!slotLabLeaf(dst)||[src isEqual:dst])return NO;
 BOOL srcStage=[src hasPrefix:@"_zzlab_"]&&[src hasSuffix:@".zzsnapshot"];
 BOOL dstStage=[dst hasPrefix:@"_zzlab_"]&&[dst hasSuffix:@".zzsnapshot"];
 if(!((srcStage&&[dst isEqual:@"_backup.sa"])||([src isEqual:@"_backup.sa"]&&dstStage)))return NO;
 // original CopySnapshot verifies source, marks destination incomplete, durably
 // copies and verifies target, then removes the marker on success.
 invoke(r,"copysavewithname",2,(P[]){string_new(src.UTF8String),string_new(dst.UTF8String)});
 return !fault;
}
static BOOL slotLabStageTarget(P r,NSArray *a,S dir,BOOL stage){
 if(!prodTrialStartAllowed()||slotLabStageBlocked||!slotLabKnownRecord(a,stage)||!r||!dir.length)return NO;
 int beforeY=val(r,"get_year"),beforeM=val(r,"get_month"),beforeKing=king();U beforeRun=campaign;
 if(fault||beforeY<1||beforeM<1||beforeM>12||beforeKing<1||beforeRun==0)return NO;
 NSMutableDictionary *target=a[8];NSArray *curNames=slotLabNames(dir);
 NSArray *backupNames=slotLabSuffixNames(dir,@"_backup.sa"),*backup1Names=slotLabSuffixNames(dir,@"_backup1.sa");
 if(!curNames||!backupNames||!backup1Names||!slotLabDirectory())return NO;
 U total=0;NSMutableDictionary *current=slotLabReadFiles(dir,curNames,&total),*bkFiles=slotLabReadFiles(dir,backupNames,&total),*bk1Files=slotLabReadFiles(dir,backup1Names,&total);
 NSMutableDictionary *prior=slotLabReadSuffix(dir,@"_backup.sa"),*prior1=slotLabReadSuffix(dir,@"_backup1.sa");
 if(!current||!bkFiles||!bk1Files||!prior||!prior1||!slotLabManifest(current))return NO;
 BOOL emptyPrior=!backupNames.count&&!prior.allKeys.count;
 if(!emptyPrior&&!slotLabManifest(prior)){slotLabStatus=@"原版备用档不完整，未覆盖。";return NO;}
 NSArray *all=[NSFileManager.defaultManager contentsOfDirectoryAtPath:dir error:0];
 if(!all)return NO;
 for(U i=0;i<all.count;i++){S n=all[i];if(saveTraceKind(n)==5||saveTraceKind(n)==6)return NO;}
 U dup=0;
 if(![current isEqual:slotLabReadFiles(dir,curNames,&dup)]||![bkFiles isEqual:slotLabReadFiles(dir,backupNames,&dup)]||![bk1Files isEqual:slotLabReadFiles(dir,backup1Names,&dup)]||dup!=total||
    ![curNames isEqual:slotLabNames(dir)]||![backupNames isEqual:slotLabSuffixNames(dir,@"_backup.sa")]||![backup1Names isEqual:slotLabSuffixNames(dir,@"_backup1.sa")])return NO;
 // Confirm the rollback plist and the old-stage source are the same bytes, not two observations of different backups.
 if(prior.allKeys.count!=backupNames.count||prior1.allKeys.count!=backup1Names.count)return NO;
 for(U i=0;i<backupNames.count;i++){S n=backupNames[i],key=fmt(@"%@.sa",[n substringToIndex:n.length-10]);if(![bkFiles[n]isEqual:prior[key]])return NO;}
 for(U i=0;i<backup1Names.count;i++){S n=backup1Names[i],key=fmt(@"%@.sa",[n substringToIndex:n.length-11]);if(![bk1Files[n]isEqual:prior1[key]])return NO;}
 if(!slotLabSuffixEquals(dir,@"_backup.sa",prior)||!slotLabSuffixEquals(dir,@"_backup1.sa",prior1))return NO;
 if(field("root0")!=r||!inGame()||campaign!=beforeRun||king()!=beforeKing||val(r,"get_year")!=beforeY||val(r,"get_month")!=beforeM||busy(r)||saveTraceFlag(r,"onparty")!=0||fault)return NO;
 U gen=(U)([NSDate.date timeIntervalSinceReferenceDate]*1000000.0);
 S targetSuffix=fmt(@"_zzlab_%lu_target.zzsnapshot",gen),oldSuffix=fmt(@"_zzlab_%lu_old.zzsnapshot",gen);
 S rollback=fmt(@"%@/restore-%lu-rollback.plist",slotLabRoot(),gen);
 if(!slotLabModern(dualBefore)||!slotLabModern(dualTarget)||!slotReportEquals(dualBefore)||![current isEqual:dualBefore[8]]||![slotLabPrefs()isEqual:dualBefore[9]]||!slotLabKnownRecord(dualBefore,YES)||!slotLabKnownRecord(dualTarget,YES))return NO;
 U artBytes=0;NSArray *artNames=slotLabArts();if(!artNames||![dualBefore[10]isEqual:slotLabReadFiles(privateRoot(),artNames,&artBytes)])return NO;
 NSArray *archive=@[@"ZZRestoreRollback2",targetSuffix,oldSuffix,current,bkFiles,bk1Files,dualBefore,dualTarget,privateGeneration?:@"",dualGen];
 if([NSFileManager.defaultManager fileExistsAtPath:rollback]||![archive writeToFile:rollback atomically:YES]||![archive isEqual:slotLabReadArray(rollback)]){slotLabStatus=@"完整回退归档写入/读回失败或超过64MiB，未触发原生替换。";return NO;}
 slotLabRollbackPath=rollback;
 if(!prodTrialSync(rollback)||!prodTrialSync(slotLabRoot())||!prodTrialBegin(@"slot-read",[rollback substringFromIndex:slotLabRoot().length+1]))return NO;
 // The original backup has not changed until both independently verified
 // staging snapshots are complete. A failure locks this lab run.
 slotLabStageBlocked=YES;
 // Disk synchronization may take time. Confirm captured identity, files and clean private state once more before invoking any original transaction.
 U finalRead=0;NSArray *privateArts=slotLabArts();
 if(field("root0")!=r||!inGame()||campaign!=beforeRun||king()!=beforeKing||val(r,"get_year")!=beforeY||val(r,"get_month")!=beforeM||busy(r)||saveTraceFlag(r,"onparty")!=0||fault||
    !privateArts||!slotReportEquals(dualBefore)||![slotLabPrefs()isEqual:dualBefore[9]]||![dualBefore[10]isEqual:slotLabReadFiles(privateRoot(),privateArts,&finalRead)]||
    ![curNames isEqual:slotLabNames(dir)]||![current isEqual:slotLabReadFiles(dir,curNames,&finalRead)]||
    !slotLabSuffixEquals(dir,@"_backup.sa",prior)||!slotLabSuffixEquals(dir,@"_backup1.sa",prior1)){
  slotLabStatus=@"持久保护建立后，原档/备份/身份再次核验失败；未触发原生复制或读档。中断标记与回退副本保留。";return NO;
 }
 if(!stage)return slotLabBackupEquals(a,dir);
 if(emptyPrior){
  if(!slotLabStageWrite(dir,oldSuffix,current)||!slotLabSuffixEquals(dir,oldSuffix,current))return NO;
 }else if(!slotLabCopyNative(r,@"_backup.sa",oldSuffix)||!slotLabSuffixEquals(dir,oldSuffix,prior))return NO;
 if(!slotLabStageWrite(dir,targetSuffix,target))return NO;
 fault=0;
 BOOL copied=slotLabCopyNative(r,targetSuffix,@"_backup.sa");
 // Validate target exactly, refuse any change to live .sa and next backup.
 fault=0;U verify=0;
 BOOL targetOK=copied&&slotLabSuffixEquals(dir,@"_backup.sa",target)&&slotLabBackupEquals(a,dir)&&
   [curNames isEqual:slotLabNames(dir)]&&[current isEqual:slotLabReadFiles(dir,curNames,&verify)]&&
   [backup1Names isEqual:slotLabSuffixNames(dir,@"_backup1.sa")]&&[bk1Files isEqual:slotLabReadFiles(dir,backup1Names,&verify)];
 if(!targetOK){
  fault=0;BOOL restored=!emptyPrior&&slotLabCopyNative(r,oldSuffix,@"_backup.sa")&&slotLabSuffixEquals(dir,@"_backup.sa",prior);
  slotLabStatus=restored?@"目标备用档校验失败，原备用档已逐字节恢复；独立回退文件保留，本次操作锁定。":@"目标备份或回退校验未通过；独立回退文件保留，本次操作锁定，勿再保存。";
  return NO;
 }
 // Keep both verified .zzsnapshot stages and independent rollback plist as evidence.
 // No temp deletion and no claim of restore until original loadbreak validates.
 return YES;
}

static void slotLabFail(S msg){
 dssBoundaryAbort();
 if(dualPhase>=2){dualBlocked=YES;slotLabLoading=YES;slotLabObserved=YES;}else if(dualPhase==1){dualPhase=0;dualTarget=nil;}slotLabArm=slotLabPhase=0;slotLabAuto=slotLabClickSent=NO;slotLabStatus=msg;
}
// Only the original registered Unity Button.onClick is invoked; no raw savegame1
// call, no direct dirty-flag mutation, and no second press/retry.
static BOOL slotLabButton(const char *path){
 if(!slotLabEnabled())return NO;
 P obj=find(path);
 if(!obj||fault||!boolean(invoke(obj,"get_activeInHierarchy",0,0)))return NO;
 P b=component(obj,"Button");
 if(!b||fault||!boolean(invoke(b,"get_interactable",0,0))||!boolean(invoke(b,"get_enabled",0,0)))return NO;
 P ev=invoke(b,"get_onClick",0,0);
 if(!ev||fault)return NO;
 invoke(ev,"Invoke",0,0);
 return !fault;
}
static BOOL slotLabCloseOwnConfig(P r){
 if(!slotLabEnabled()||!slotLabOwnedConfig)return YES;
 if(!r||saveTraceFlag(r,"onConfigSave")!=0||saveTraceFlag(r,"onsave")!=0||saveTraceFlag(r,"onskip")!=0||saveTraceFlag(r,"onparty")!=0)return NO;
 if(!find("Canvas1/config"))return !fault;
 if(fault||!slotLabButton("Canvas1/config/bts/backbt"))return NO;
 return !find("Canvas1/config")&&!fault;
}
static BOOL slotLabCapture(P r,int y,int m){
 if(!slotLabEnabled()||!slotLabArm||campaign!=slotLabCampaign||y!=slotLabYear||m!=slotLabMonth||king()!=slotLabKing||fault)return NO;
 slotLabReason=nil;
 NSArray *names=slotLabNames(slotLabDir);if(!names)return NO;
 S snap=slotLabStamp(slotLabDir,names);
 if(!snap.length){slotLabReason=@"提交后原生文件元数据读取失败";return NO;}
 if([snap isEqual:slotLabInitial]){slotLabReason=@"未观察到本次原版快照变化";return NO;}
 BOOL post=slotLabArm==5&&dualPhase==3&&dualVerifyBranch(dualGen,dualTarget);
 if(slotLabArm==5&&!post){slotLabReason=@"后置原版提交的私有目标分支尚未验证";return NO;}
 NSArray *arts=post?[[dualTarget[10]allKeys]sortedArrayUsingSelector:@selector(compare:)]:slotLabArts();
 S lib=post?slotPrivateBranchDir(dualGen):privateRoot();
 S artStamp=slotLabStamp(lib,arts);
 if(!artStamp){slotLabReason=@"奏折附属文件读取失败";return NO;}
 if(!slotLabDirectory()){slotLabReason=@"独立归档目录不可用";return NO;}
 U total=0;NSMutableDictionary *native=slotLabReadFiles(slotLabDir,names,&total),*modArt=slotLabReadFiles(lib,arts,&total),*prefs=post?privateRead(dualGen):slotLabPrefs();
 NSArray *living=[ids() sortedArrayUsingSelector:@selector(compare:)];long long gold=amount(invoke(r,"get_money",0,0));
 NSArray *reports=slotReportPack();
 if(!reports){slotLabReason=@"ZZ-LOG-S01 待显示密报队列无法完整采样，未归档。";return NO;}
 if(!native||!modArt||!prefs||!living||fault||gold<0){slotLabReason=@"读取原生或奏折附属内容失败/超出操作内存上限";return NO;}
 // Double content read and metadata/set scan, rejecting every mismatch.
 U again=0;
 if(![native isEqual:slotLabReadFiles(slotLabDir,names,&again)]||![modArt isEqual:slotLabReadFiles(lib,arts,&again)]||
    ![prefs isEqual:post?privateRead(dualGen):slotLabPrefs()]||![names isEqual:slotLabNames(slotLabDir)]||(!post&&![arts isEqual:slotLabArts()])||(post&&!dualVerifyBranch(dualGen,dualTarget))||
    ![snap isEqual:slotLabStamp(slotLabDir,names)]||![artStamp isEqual:slotLabStamp(lib,arts)]||again!=total||![reports isEqual:slotReportPack()]||fault){slotLabReason=@"两次读取的文件/设置/元数据不一致，未归档";return NO;}
 if(saveTraceFlag(r,"onsave")!=0||saveTraceFlag(r,"onConfigSave")!=0||saveTraceFlag(r,"onskip")!=0||saveTraceFlag(r,"onparty")!=0)return NO;
 // Protect previous archive: write new generation, read back, then atomically switch its tiny index.
 S stamp=NSDate.date.description;
 S name=fmt(@"slot-%d-gen-%lu.plist",slotLabArm,(U)([NSDate.date timeIntervalSinceReferenceDate]*1000000.0));
 S path=fmt(@"%@/%@",slotLabRoot(),name);
 if([NSFileManager.defaultManager fileExistsAtPath:path])return NO;
 NSMutableDictionary *manifest=slotLabManifest(native);if(!manifest){slotLabReason=@"当前文件组摘要校验失败";return NO;}
 NSMutableDictionary *pm=dualPrivateManifest(prefs,modArt);if(!pm){slotLabReason=@"私有数据摘要或类型未通过";return NO;}
 NSArray *record=@[@"ZZSlot4",@(y),@(m),stamp,@(campaign),slotLabNote?:@"",@(slotLabKing),fmt(@"%lld",gold),native,prefs,modArt,living,manifest,pm,reports];
 if(slotLabArm==6){
  S tmp=fmt(@"%@/tmp/Nvdi189-%d-%02d-%lu.plist",NSHomeDirectory(),y,m,(U)([NSDate.date timeIntervalSinceReferenceDate]*1000000.0));
  if([NSFileManager.defaultManager fileExistsAtPath:tmp])return NO;
  temp146=tmp;
  if(![record writeToFile:tmp atomically:YES]||![record isEqual:slotLabReadArray(tmp)]||slotCheck143(slotLabReadArray(tmp))){discardTemp146();slotLabReason=@"EX01 临时备份校验未通过";return NO;}
  slotLabArm=slotLabPhase=0;return YES;
 }
 if(slotLabArm==4||slotLabArm==5){dualCapture=record;slotLabArm=slotLabPhase=0;return YES;}
 if(!prodTrialRecord(path,record)){slotLabReason=@"新代归档写入或回读校验失败，旧代保留";return NO;}
 @autoreleasepool{
  NSArray *disk=slotLabReadArray(path);
  S why=slotCheck143(disk);
  if(why||![record isEqual:disk]){slotLabReason=fmt(@"%@，旧槽未替换",why?:@"R12 归档再次读回不同");return NO;}
 }
 NSArray *index=@[name];S p=slotLabIndex(slotLabArm);
 if(!prodTrialRecord(p,index)){slotLabReason=@"索引切换未能确认；新旧归档代保留，停止操作";return NO;}
 dssBoundaryCaptureFinal(r,slotLabArm,index,record);
 slotLabStatus=fmt(@"槽位%d已归档：%d年%d月；原生%lu文件、附属%lu文件，双读与归档读回一致。尚未执行槽位读档。",slotLabArm,y,m,native.allKeys.count,modArt.allKeys.count);
 slotLabArm=slotLabPhase=0;return YES;
}
static void slotLabTickInner140(void){
 if(!slotLabEnabled()||!slotLabArm)return;
 int old=fault;fault=0;
 @try{
  double now=[NSDate.date timeIntervalSinceReferenceDate];
  if(now<slotLabAt||now-slotLabAt>120){slotLabFail(@"观察超时，未替换既有槽位。");return;}
  if(now<slotLabNext)return;slotLabNext=now+.5;
  P r=field("root0");
  if(!r||!inGame()||campaign!=slotLabCampaign||king()!=slotLabKing||val(r,"get_year")!=slotLabYear||val(r,"get_month")!=slotLabMonth||fault){slotLabFail(@"已离开同一年月/身份，未归档。");return;}
  int cfg=saveTraceFlag(r,"onConfigSave");
  if(saveTraceFlag(r,"onskip")!=0||saveTraceFlag(r,"onparty")!=0||cfg<0){slotLabFail(@"非安全原版手动保存状态，未归档。");return;}
  if(slotLabAuto&&!slotLabClickSent){
   if(now-slotLabAt<4&&(!find("Canvas1/config")||cfg||saveTraceFlag(r,"onsave")!=0))return;
   if(cfg!=0||saveTraceFlag(r,"onsave")!=0||!find("Canvas1/config")||fault||!boolean(invoke(r,"canSaveFromConfig",0,0))||fault){
    slotLabFail(@"原版设置或手动存档条件未满足，未触发保存；可退出设置后重试。");return;
   }
   slotLabClickSent=YES; // set before invoking native listener: never fire twice.
   if(!slotLabButton("Canvas1/config/content/savebt")){
    slotLabFail(@"原版保存按钮不可用或调用异常，未再次触发，请检查原版设置。");return;
   }
   int after=saveTraceFlag(r,"onConfigSave");
   if(after==1)slotLabPhase=1;
   else if(after<0){slotLabFail(@"原版提交状态不可读，未归档。");return;}
   return;
  }
  if(cfg==1){slotLabPhase=1;return;}
  if(!slotLabPhase&&cfg==0&&slotLabClickSent&&saveTraceFlag(r,"onsave")==0){
   S stamp=slotLabStamp(slotLabDir,slotLabNames(slotLabDir));
   if(stamp.length&&![stamp isEqual:slotLabInitial]){slotLabPhase=2;return;}
  }
  if(slotLabPhase&&cfg==0){
   if(saveTraceFlag(r,"onsave")!=0)return;
   if(!find("Canvas1/config")||fault){slotLabFail(@"未确认原设置页内提交完成。");return;}
   int mode=slotLabArm;
   if(!slotLabCapture(r,slotLabYear,slotLabMonth)){
    slotLabFail(fmt(@"归档失败：%@。原版保存可能已正常完成；未直接修改原版存档。",slotLabReason?:@"身份或稳定状态已变化"));return;
   }
   BOOL closeOK=slotLabCloseOwnConfig(r);
   slotLabAuto=slotLabClickSent=slotLabOwnedConfig=NO;
   if(mode==6){if(closeOK&&!fault)pick146(NO);else fileError146(@"EX05 游戏设置尚未关闭。");return;}
   if(mode>=4){if(closeOK&&!fault)dualAfterSave(mode);else slotLabFail(@"请退出原版设置，再核对当前进度。");return;}
   if(closeOK&&!fault)slotLabPage();
   else slotLabStatus=fmt(@"%@ 已保留新槽；原设置未自动关闭，可手动返回。",slotLabStatus?:@"归档成功。");
  }
 }@catch(id e){slotLabFail(@"存档异常；原版保存可能已触发，未主动重试，请核对原版状态。");}
 @finally{fault=old;}
}
static void slotLabTick(void){
 int mode=slotLabArm;slotLabTickInner140();
 if(mode==6&&!slotLabArm&&!picker146&&!panel&&slotLabStatus)slotLabPage();
 if(mode>=4&&mode<=5&&!slotLabArm&&!panel&&slotLabStatus&&(dualBlocked||(!dualPhase&&!slotLabResumePending)))slotLabPage();
}
static void slotLabStart(int n,S desc){
 BOOL post=n==5&&dualPhase==3&&slotLabLoading&&prodTrialPending();
 if(!slotLabEnabled()||(!post&&slotLabLoading)||slotLabStageBlocked||slotLabArm||revLabFailed()||(!post&&prodTrialPending())||prodTrialWriteFault||(!post&&privateFault))return;
 if(startWearInFlight()){slotLabStatus=@"原版创角衣饰操作尚未结束或恢复未确认，请先完成创角或重启游戏。";slotLabPage();return;}
 if(n>=1&&n<=3)dssBoundaryBeginCapture(n);
 int old=fault;fault=0;
 @try{
  slotLabReason=nil;
  if(n<1||n>6||(n==4&&dualPhase!=1)||(n==5&&!post)||desc.length>80){slotLabFail(@"槽位或备注长度不合法，未归档。");slotLabPage();return;}
  P r=field("root0");
  if(!inGame()||!r||fault){slotLabFail(@"游戏未进入稳定进度，无法取得 root。");slotLabPage();return;}
  if(!campaign){slotLabFail(@"新局代次未建立（campaign=0），未归档；不使用无代次旧键。");slotLabPage();return;}
  int y=val(r,"get_year"),m=val(r,"get_month"),k=king();
  if(fault||y<1||m<1||m>12||k<1){slotLabFail(fmt(@"原版年月/君主读取未就绪（年月=%d/%d，君主=%d，读取状态=%d）",y,m,k,fault));slotLabPage();return;}
  int cfg=saveTraceFlag(r,"onConfigSave"),save=saveTraceFlag(r,"onsave"),skip=saveTraceFlag(r,"onskip"),party=saveTraceFlag(r,"onparty");
  if(cfg!=0||save!=0||skip!=0||party!=0){slotLabFail(fmt(@"原版流程忙或不可读（configSave=%d，save=%d，skip=%d，party=%d）",cfg,save,skip,party));slotLabPage();return;}
  S dir=saveTracePath();if(!dir.length||fault){slotLabFail(@"原生持久化目录不可读或不在游戏沙盒内，未归档。");slotLabPage();return;}
  NSArray *names=slotLabNames(dir);S stamp=slotLabStamp(dir,names);
  if(!stamp.length){slotLabFail(fmt(@"当前文件未就绪：%@",slotLabReason?:@"文件名或修改时间/类型读取异常"));slotLabPage();return;}
  slotLabArm=n;slotLabPhase=0;slotLabAt=[NSDate.date timeIntervalSinceReferenceDate];slotLabNext=slotLabAt;
  slotLabYear=y;slotLabMonth=m;slotLabKing=k;slotLabCampaign=campaign;slotLabDir=dir;slotLabInitial=stamp;slotLabNote=desc?:@"";
  fault=0;BOOL main=find("Canvas/sysbt")!=0;BOOL cfgVisible=find("Canvas1/config")!=0;
  BOOL bad=logList()!=0||find("Canvas1/info")!=0||find("Canvas/infotoface")!=0;
  if(!main||bad||fault||tutor()!=0||fault||studio||artPick){slotLabFail(@"请返回无教学、无密报、无人物详情的原版主界面，再进行一键保存。");slotLabPage();return;}
  slotLabAuto=YES;slotLabClickSent=NO;slotLabOwnedConfig=!cfgVisible;
  slotLabStatus=n==4?@"正在先提交当前世界，保留完整回退。":n==5?@"正在提交目标世界，尚未切换私有状态。":@"正在一键调用原版手动保存并归档，请等待，不必再手动按原版保存。";
  fold();fault=0;
  if(slotLabOwnedConfig)invoke(r,"showconfig",0,0);
  if(fault){slotLabFail(@"原版设置未能打开，未触发保存。");slotLabPage();return;}
 }@catch(id e){slotLabFail(@"无法开始存档。");slotLabPage();}
 @finally{fault=old;}
}
static BOOL slotLabBackupEquals(NSArray *a,S dir){
 if(!slotLabKnownRecord(a,NO)||!dir.length)return NO;
 NSMutableDictionary *native=a[8];NSArray *all=[NSFileManager.defaultManager contentsOfDirectoryAtPath:dir error:0];
 if(!native||!all||all.count>4096)return NO;
 NSMutableArray *backup=[NSMutableArray new];
 for(U i=0;i<all.count;i++){
  S n=all[i];int k=saveTraceKind(n);
  if(k==5||k==6)return NO;
  if(k==1)[backup addObject:n];
 }
 NSArray *names=native.allKeys;if(backup.count!=names.count)return NO;
 for(U i=0;i<names.count;i++){S n=names[i];if(!slotLabLeaf(n)||saveTraceKind(n)!=0||n.length<=3)return NO;
  S b=fmt(@"%@_backup.sa",[n substringToIndex:n.length-3]);if(![backup containsObject:b])return NO;
  U total=0;NSMutableDictionary *d=slotLabReadFiles(dir,@[b],&total);
  if(!d||![native[n]isEqual:d[b]])return NO;
 }
 return YES;
}
static void slotLabWatchLoadInner140(void){
 if(!slotLabEnabled()||!slotLabLoading||slotLabObserved)return;
 int old=fault;fault=0;
 @try{
  double now=[NSDate.date timeIntervalSinceReferenceDate];
  if(now<slotLabAt||now-slotLabAt>120){
   dualBlocked=YES;slotLabStatus=@"ZZ-LOAD-02 读档未匹配，请核对当前进度。";slotLabObserved=YES;return;
  }
  if(now<slotLabNext)return;slotLabNext=now+.5;
  P r=field("root0");
  if(!r||!inGame()||saveTraceFlag(r,"onsave")!=0||saveTraceFlag(r,"onConfigSave")!=0||saveTraceFlag(r,"onskip")!=0||saveTraceFlag(r,"onparty")!=0){slotLabWaitEqual=0;slotLabSeenRoot=0;return;}
  int y=val(r,"get_year"),m=val(r,"get_month"),k=king();long long gold=amount(invoke(r,"get_money",0,0));
  NSArray *living=[ids() sortedArrayUsingSelector:@selector(compare:)];
  BOOL equal=!fault&&campaign==slotLabCampaign&&y==slotLabYear&&m==slotLabMonth&&k==slotLabKing&&gold==(long long)slotLabExpectedMoney&&
    living.count==slotLabExpectedIDs.count&&[living isEqual:slotLabExpectedIDs]&&find("Canvas/sysbt")&&!fault;
  if(equal&&find("Canvas1/config")==0&&find("Canvas1/startgame/content")==0&&tutor()==0&&!fault){
   if(slotLabSeenRoot!=r){slotLabSeenRoot=r;slotLabWaitEqual=0;}
   if(++slotLabWaitEqual>=2){
    slotLabResetTransient();
    // Reset must not change the reloaded world or identity. Recheck the same
    // root, owner/campaign/date/list after releasing old view handles.
    fault=0;P again=field("root0");
    NSArray *againIDs=[ids() sortedArrayUsingSelector:@selector(compare:)];
    if(again!=r||!inGame()||campaign!=slotLabCampaign||king()!=slotLabKing||val(r,"get_year")!=slotLabYear||
       val(r,"get_month")!=slotLabMonth||amount(invoke(r,"get_money",0,0))!=(long long)slotLabExpectedMoney||
       ![againIDs isEqual:slotLabExpectedIDs]||busy(r)||fault){
     slotLabSeenRoot=0;slotLabWaitEqual=0;return;
    }
    if(!slotReportRestore(r,dualTarget)){dualBlocked=YES;slotLabObserved=YES;slotLabStatus=@"ZZ-LOG-L01 待显示密报恢复未通过核验；独立回退副本保留，暂停后续提交。";return;}
     clearLogs();logOwner=0;fault=0;
     slotLabObserved=YES;dualPhase=3;dualCapture=nil;slotLabStart(5,@"读回后的原版提交");
    if(!slotLabArm){dualBlocked=YES;slotLabStatus=@"目标内存已读回，但原生持久提交未启动；保留回退，暂停。";}
   }
  }else{slotLabWaitEqual=0;slotLabSeenRoot=0;}
 }@catch(id e){dualBlocked=YES;slotLabObserved=YES;slotLabStatus=@"原生读回操作状态采样异常，停止自动修改。";}
 @finally{fault=old;}
}
static void slotLabWatchLoad(void){
 slotLabWatchLoadInner140();
 if(dualBlocked&&slotLabObserved&&!panel&&slotLabStatus)slotLabPage();
}
static BOOL dualStable(P r){
 return r&&inGame()&&campaign&&val(r,"get_year")>=1&&king()>0&&!fault&&
 saveTraceFlag(r,"onskip")==0&&saveTraceFlag(r,"onsave")==0&&saveTraceFlag(r,"onConfigSave")==0&&saveTraceFlag(r,"onparty")==0&&
 find("Canvas/sysbt")&&!find("Canvas1/config")&&!find("Canvas1/info")&&!find("Canvas/infotoface")&&!logList()&&!tutor()&&!fault&&!studio&&!artPick;
}
static void dualFail(S reason){dssBoundaryAbort();slotLabStatus=reason;slotLabArm=slotLabPhase=0;slotLabAuto=slotLabClickSent=NO;if(dualPhase<=1&&!prodTrialPending()&&!slotLabStageBlocked&&!prodTrialWriteFault){dualBlocked=NO;slotLabLoading=NO;dualPhase=0;dualBefore=dualTarget=dualCapture=nil;dualGen=nil;}else {dualBlocked=YES;slotLabLoading=YES;slotLabObserved=YES;}slotLabPage();}
static void dualLoadTarget(BOOL recovering){
 rescueStage147=nil;
 P r=field("root0");S dir=saveTracePath();fault=0;
 if(!dualStable(r)||!dir.length||![dualTarget[4]isEqual:@(campaign)]||!slotLabKnownRecord(dualTarget,YES)){dualFail(@"目标或当前主界面核验失败，保留回退。");return;}
 dualGen=fmt(@"%lu",(U)([NSDate.date timeIntervalSinceReferenceDate]*1000000.0));
 if(!slotPrivateStage(dualGen,dualTarget[9],dualTarget[10])||!dualVerifyBranch(dualGen,dualTarget)){dualFail(@"私有分支准备失败，未替换原生备用档。");return;}
 if(!recovering){
  BOOL stage=!slotLabBackupEquals(dualTarget,dir);
  slotLabStatus=nil;
  if(!slotLabStageTarget(r,dualTarget,dir,stage)){dualFail(slotLabStatus?:@"读档准备未通过，未继续加载。请核对当前进度及备份。");return;}
  if(!slotLabBackupEquals(dualTarget,dir)){dualFail(@"备用档与目标槽核验不一致，未继续加载，独立回退已保留。");return;}
 }else{
  S stage=fmt(@"_zzlab_%@_recover.zzsnapshot",dualGen);
  rescueStage147=stage;
  if(!slotLabStageWrite(dir,stage,dualTarget[8])||(!slotLabBackupEquals(dualTarget,dir)&&!slotLabCopyNative(r,stage,@"_backup.sa"))||!slotLabSuffixEquals(dir,@"_backup.sa",dualTarget[8])){dualFail(@"回退原生备用档准备失败，原始回退副本仍保留。");return;}
 }
 if(!slotLabSuffixEquals(dir,@"_backup.sa",dualTarget[8])||fault){dualFail(@"原生目标备用档最终校验失败。");return;}
 if(!(recovering?dualClearRecoveryLines(dualTarget[9][setting(@"ZZLines189")],dualOtherLines):dualGlobalLines(lineEdits(),NO))){dualFail(@"当前原生全局台词与记录不一致，禁止读档。");return;}
 slotLabExpectedIDs=dualTarget[11];slotLabYear=[dualTarget[1]intValue];slotLabMonth=[dualTarget[2]intValue];slotLabKing=[dualTarget[6]intValue];slotLabExpectedMoney=(U)[dualTarget[7]longLongValue];slotLabCampaign=campaign;
 recoveryTried=NO;dualPhase=2;slotLabAt=[NSDate.date timeIntervalSinceReferenceDate];slotLabNext=slotLabAt;slotLabWaitEqual=0;slotLabSeenRoot=0;slotLabResumePending=NO;slotLabObserved=NO;slotLabLoading=YES;slotLabStageBlocked=NO;dualBlocked=NO;
 slotLabStatus=@"正在读回原生目标；奏折暂停，稍候提交目标。";
 slotLabResetTransient();fault=0;
 int bb=0;invoke(r,"loadbreak",2,(P[]){&bb,string_new("")});if(fault)dualFail(@"原版读回调用异常，保留独立回退。");
}
static void dualAfterSave(int mode){

 if(mode==4){
  if(importStep148)importStep148=4;
  dualBefore=dualCapture;dualCapture=nil;
  if(!slotLabModern(dualBefore)||!slotLabKnownRecord(dualBefore,YES)){dualFail(@"当前世界未能完整提交。");return;}
  dualLoadTarget(NO);return;
 }
 if(mode!=5||dualPhase!=3||!slotLabKnownRecord(dualCapture,YES)||!slotLabKnownRecord(dualTarget,YES)){dualFail(@"读回后的持久提交记录不完整。");return;}
 // The original post-load save may resynchronize file content. Require the exact
 // staged target AND the exact observed post-save file set in that case.
 NSArray *proof145=slotLabRollbackPath?slotLabReadArray(slotLabRollbackPath):nil;
 if(![dualCapture[8]isEqual:dualTarget[8]]&&!slotLabBackupEquals(dualTarget,slotLabDir)&&
    !(rescueStage147&&slotLabSuffixEquals(slotLabDir,rescueStage147,dualTarget[8]))&&
    !(proof145.count==10&&[proof145[7]isEqual:dualTarget]&&[proof145[1]isKindOfClass:[NSString class]]&&slotLabLeaf(proof145[1])&&[proof145[1]hasPrefix:@"_zzlab_"]&&[proof145[1]hasSuffix:@"_target.zzsnapshot"]&&slotLabSuffixEquals(slotLabDir,proof145[1],dualTarget[8]))){
  dualFail(@"ZZ-LOAD-03 游戏重新保存后文件有变化，无法验证原目标副本。");return;
 }
 if(dualTarget.count==15&&(![dualCapture[14]isEqual:dualTarget[14]]||!slotReportEquals(dualTarget))){dualFail(@"ZZ-LOG-L02 重新保存后的密报队列与归档不一致，暂停后续提交。");return;}
 if(![dualCapture[1]isEqual:dualTarget[1]]||![dualCapture[2]isEqual:dualTarget[2]]||![dualCapture[6]isEqual:dualTarget[6]]||![dualCapture[7]isEqual:dualTarget[7]]||![dualCapture[11]isEqual:dualTarget[11]]||!dualVerifyBranch(dualGen,dualTarget)){
  dualFail(@"目标提交身份或私有分支校验未通过。");return;
 }
 // Confirmation precedes loading. Finish the private switch in the exact
 // post-save callback, while the verified world and owner still match.
 P live147=field("root0");
 BOOL sameRoot147=!fault&&live147&&live147==slotLabSeenRoot;
 BOOL sameWorld147=sameRoot147&&worldMatches(live147,dualTarget)&&!fault;
 BOOL own147=trialFenceMode()==ZZ_FENCE_OWNED;
 BOOL read147=own147&&[prodTrialToken[1]isEqual:@"slot-read"];
 BOOL pending147=read147&&[prodTrialToken isEqual:boundedTrialMarker(prodTrialPendingPath())];
 if(!canFinish147(mode,dualPhase,sameRoot147,sameWorld147,own147,read147,pending147,fault)){
  dualFail(@"ZZ-LOAD-147 提交时目标或事务已变化，保留完整副本。");return;
 }
 if(!slotPrivateCommit(dualGen)){dualFail(@"私有分支指针未确认，回退保留。");return;}
 privateSelect();if(privateFault||![privateGeneration isEqual:dualGen]||![slotLabPrefs()isEqual:dualTarget[9]]||!dualVerifyBranch(dualGen,dualTarget)||!dualGlobalLines(lineEdits(),YES)){
  dualFail(@"目标私有分支或全局台词未通过最终读回。");return;
 }
 double x=privateDouble(setting(@"ZDx")),y=privateDouble(setting(@"ZDy"));fx=x>=1&&x<=2?x-1:.98;fy=y>=1&&y<=2?y-1:.56;
 if(!prodTrialResolve()){dualFail(@"持久事务未确认，禁止后续写入。");return;}
 dssBoundaryRestoreFinal();
 BOOL exactReport=dualTarget.count==15;
 BOOL imported148=importStep148!=0;importStep148=0;failure148=nil;rescueStage147=nil;trialHoldReason=nil;slotLabExpectedIDs=nil;paused=NO;
 dualBlocked=NO;slotLabLoading=NO;slotLabObserved=YES;slotLabResumePending=YES;slotLabSeenRoot=0;dualPhase=0;dualBefore=dualTarget=dualCapture=dualOtherLines=nil;dualGen=nil;
 slotLabResetTransient();
 slotLabStatus=imported148&&exactReport?fmt(@"已导入并应用 %d 年 %d 月的进度。三个槽位保持不变。",slotLabYear,slotLabMonth):exactReport?@"读档完成，密报时间线与奏折已恢复。":@"旧槽读档完成，已移除日期明确晚于归档的密报；同月队列未记录，无法精确恢复。重新存档将支持完整密报回档。";fold();
}
static void slotLabRestore(NSArray *a,int slot,NSArray *source){
 if(!prodTrialStartAllowed()||slotLabLoading||slotLabStageBlocked||slotLabArm||revLabFailed()||privateFault||dualBlocked){
  slotLabStatus=fmt(@"读档未启动，保护 %d，加载 %d，暂存 %d，任务 %d，恢复 %d，设置 %d，回退 %d",!prodTrialStartAllowed(),slotLabLoading,slotLabStageBlocked,slotLabArm,revLabFailed(),privateFault,dualBlocked);
  slotLabPage();return;
 }
 if(startWearInFlight()){slotLabStatus=@"请先结束创角操作。";slotLabPage();return;}
 int old=fault;fault=0;
 @try{
 P r=field("root0");if(!dualStable(r)){slotLabStatus=@"读档需要稳定主界面，请先关闭游戏设置、人物详情或密报。";slotLabPage();return;}
 if(!slotLabModern(a)||![a[4]isEqual:@(campaign)]){slotLabStatus=@"归档转换未通过。";slotLabPage();return;}
 S issue143=slotCheck143(a);if(issue143){slotLabStatus=fmt(@"槽 %d · %@，未写入。",slot,issue143);slotLabPage();return;}
 if((slot!=0&&![source isEqual:slotLabGet(slot)])||![a isEqual:archive147(source)]){slotLabStatus=@"确认期间槽位已变化，请重新选择。";slotLabPage();return;}
 dualTarget=a;dualPhase=1;dualCapture=nil;slotLabStart(4,@"读档前当前世界回退");
 if(!slotLabArm){dualPhase=0;dualTarget=nil;if(failure148)return;if(!slotLabStatus)slotLabStatus=@"读档未启动，请检查当前页面。";slotLabPage();}
 }@catch(id e){dualFail(@"读档准备异常，未继续。");} @finally{fault=old;}
}
static void dualRollback(void){
 dssBoundaryAbort();
 if(!slotLabEnabled()||slotLabArm||!prodTrialPending()||prodTrialWriteFault)return;
 int old=fault;fault=0;
 @try{
 NSArray *token=slotLabReadArray(prodTrialPendingPath());if(!prodTrialTokenValid(token)||![token[1]isEqual:@"slot-read"]){dualFail(@"未能识别存档恢复事务。");return;}
 NSArray *a=slotLabReadArray(fmt(@"%@/%@",slotLabRoot(),token[3]));if(a.count!=10||![a[0]isEqual:@"ZZRestoreRollback2"]||!slotLabKnownRecord(a[6],YES)||![a[6][4]isEqual:@(campaign)]||![a[3]isEqual:a[6][8]]){dualFail(@"原始回退文件损坏、格式不同或开局不匹配；副本保留，不猜测恢复。");return;}
 if(!dualStable(field("root0"))){dualFail(@"请先从原版进入同一局稳定主界面，再尝试回退。");return;}
 prodTrialToken=token;dualBefore=a[6];dualTarget=a[6];dualOtherLines=a[7][9][setting(@"ZZLines189")];dualLoadTarget(YES);
 }@catch(id e){dualFail(@"读取原始回退异常，保留副本。");} @finally{fault=old;}
}


static void resumeMenu(void){
 dssBoundaryAbort();
 slotLabArm=slotLabPhase=dualPhase=0;
 slotLabAuto=slotLabClickSent=slotLabOwnedConfig=slotLabStageBlocked=slotLabLoading=dualBlocked=slotLabObserved=NO;
 dualBefore=dualTarget=dualCapture=dualOtherLines=nil;dualGen=nil;
 slotLabResumePending=YES;slotLabSeenRoot=0;slotLabExpectedIDs=nil;recoveryTried=NO;
}
static __attribute__((noinline)) BOOL shouldRecover(int arm,BOOL blocked,BOOL staged,BOOL loading,BOOL observed){
 return !arm&&(blocked||staged||(loading&&observed));
}
static BOOL interruptedRead(void){
 return shouldRecover(slotLabArm,dualBlocked,slotLabStageBlocked,slotLabLoading,slotLabObserved);
}
static BOOL endRead(NSArray *token){
 if(!prodTrialTokenValid(token)||![token[1]isEqual:@"slot-read"]||![token isEqual:slotLabReadArray(prodTrialPendingPath())])return NO;
 prodTrialToken=token;
 if(!prodTrialResolve())return NO;
 prodTrialWriteFault=NO;return YES;
}
static BOOL worldMatches(P r,NSArray *record){
 return [record[4]isEqual:@(campaign)]&&king()==[record[6]intValue]&&val(r,"get_year")==[record[1]intValue]&&val(r,"get_month")==[record[2]intValue]&&
 amount(invoke(r,"get_money",0,0))==[record[7]longLongValue]&&[[ids() sortedArrayUsingSelector:@selector(compare:)]isEqual:record[11]]&&!fault;
}
// Keep the running game untouched. A matching checkpoint can finish the private
// switch. Otherwise only an explicit choice can leave the load unfinished.
static __attribute__((noinline)) BOOL canContinue(BOOL keep,BOOL target,BOOL before){
 return keep||((target!=0)!=(before!=0));
}
static BOOL reconcileRead(BOOL keep){
 dssBoundaryAbort();
 fault=0;@try{
 if(!interruptedRead()||privateFault||revLabFailed())return NO;
 P r=field("root0");if(!dualStable(r)||fault)return NO;
 NSArray *t=slotLabReadArray(prodTrialPendingPath());
 if(!prodTrialPending()){if(dualPhase>1||prodTrialWriteFault)return NO;resumeMenu();return YES;}
 if(!prodTrialTokenValid(t)||![t[1]isEqual:@"slot-read"])return NO;
 NSArray *a=slotLabReadArray(fmt(@"%@/%@",slotLabRoot(),t[3]));
 if(a.count!=10||![a[0]isEqual:@"ZZRestoreRollback2"]||!slotLabKnownRecord(a[6],YES)||!slotLabKnownRecord(a[7],YES)||![a[3]isEqual:a[6][8]]||![a[6][4]isEqual:@(campaign)]||![a[7][4]isEqual:@(campaign)])return NO;
 S dir=saveTracePath();if(!dir.length)return NO;
 NSArray *names=slotLabNames(dir);U total=0,again=0;
 NSMutableDictionary *files=slotLabReadFiles(dir,names,&total);
 if(!slotLabManifest(files)||![names isEqual:slotLabNames(dir)]||![files isEqual:slotLabReadFiles(dir,names,&again)]||total!=again||!dualStable(r)||fault)return NO;
 BOOL target=[files isEqual:a[7][8]]&&worldMatches(r,a[7]);
 BOOL before=[files isEqual:a[6][8]]&&worldMatches(r,a[6]);
 if(!canContinue(keep,target,before))return NO;
 if(!keep){
 NSArray *chosen=target?a[7]:a[6];
 S gen=target?a[9]:a[8];
 if(gen.length){if(!dualVerifyBranch(gen,chosen))return NO;}
 else {U size=0;if(privateGeneration||![slotLabPrefs()isEqual:chosen[9]]||![slotLabReadFiles(privateRoot(),slotLabArts(),&size)isEqual:chosen[10]])return NO;}
 if(!dualClearRecoveryLines(a[6][9][setting(@"ZZLines189")],a[7][9][setting(@"ZZLines189")]))return NO;
 if(gen.length&&!slotPrivateCommit(gen))return NO;
 privateSelect();if(privateFault||![slotLabPrefs()isEqual:chosen[9]]||!dualGlobalLines(lineEdits(),YES)||!worldMatches(r,chosen))return NO;
 if(!slotReportRestore(r,chosen)){slotLabStatus=@"ZZ-LOG-L03 恢复所选世界的待显示密报未通过核验，保留回退。";return NO;}
 }else if(!dualGlobalLines(lineEdits(),YES))return NO;
 if(fault||r!=field("root0")||!dualStable(r)||fault||!endRead(t))return NO;
 slotLabResetTransient();resumeMenu();
 slotLabStatus=keep?@"已保留当前游戏和当前奏折设置，未再次读取槽位。":target?@"目标进度与奏折设置已核实，已恢复操作。":@"当前仍为读档前进度，已恢复操作。";
 return YES;
 }@catch(id e){return NO;}@finally{fault=0;}
}
static void recoverPage(void){
 Box b=box(@"恢复奏折",slotLabStatus?:@"上次读档未完成。请回到游戏主界面，再选择如何继续。");
 item(b,@"重新核对当前进度",^{if(reconcileRead(NO))home();else note(@"无法唯一匹配完整存档。可保留当前游戏，或恢复读档前的副本。",^{recoverPage();});});
 item(b,@"保留当前进度，恢复操作",^{
 Box c=box(@"保留当前游戏",@"结束上次读档，沿用当前画面中的游戏进度和当前奏折设置。两者可能来自不同时间。不会再次加载槽位或写入原版存档。回退文件保留。");
 item(c,@"确认保留当前进度",^{if(reconcileRead(YES))home();else note(@"ZZ-LOAD-07 请关掉原版弹窗并返回主界面。若记录仍不完整，请保留存档并查看诊断。",^{recoverPage();});});
 item(c,@"取消",^{recoverPage();});finish();});
 if(prodTrialPending())item(b,@"恢复读档前的副本",^{Box c=box(@"确认回退",@"将载入读档前的完整进度，之后的操作会丢失。");item(c,@"确认回退",^{dualRollback();});item(c,@"取消",^{recoverPage();});finish();});
 item(b,@"诊断与反馈",^{diagnose();});closeBox(b,@"收起");
}

static void continueRead148(Box progress,int slot,NSArray *index,NSArray *file,U run,S branch,int waits){
 if(!progress||panel!=progress){if(!slotLabArm&&!dualPhase)importStep148=0;return;}
 @try{
  fault=0;
  if(UIApplication.sharedApplication.applicationState||trialUIBlocked()||run!=campaign||![branch isEqual:(privateGeneration?:@"")]){
   slotLabStatus=@"前台、开局或保护状态已变化，请重新选择。";slotLabPage();return;
  }
  if(!slot){
   UIViewController *vc=window().rootViewController;
   if(!vc||vc.presentedViewController||!dualStable(field("root0"))||fault){
    if(waits>0){[NSTimer scheduledTimerWithTimeInterval:.12 repeats:NO block:^(NSTimer *t){continueRead148(progress,slot,index,file,run,branch,waits-1);}];return;}
    slotLabStatus=@"文件窗口未关闭或游戏主画面尚未就绪。请关闭设置、人物和密报再导入。";slotLabPage();return;
   }
   importStep148=2;
  }
  NSArray *source=slot?slotLabGet(slot):file;
  if(!source||!transferIdle146()||(slot&&![index isEqual:slotLabReadArray(slotLabIndex(slot))])){
   slotLabStatus=@"归档或运行状态已变化，未读取。";slotLabPage();return;
  }
  DSSlotKey dssChoice={0};BOOL dssPrepared=NO;
  if(slot)dssBoundaryPrepareRead(slot,index,source,&dssChoice,&dssPrepared);else dssBoundaryAbort();
  NSArray *record=archive147(source);
  if(!record){dssBoundaryAbort();slotLabStatus=@"归档或选秀配置核验失败，未读取。";slotLabPage();return;}
  if(!slot)importStep148=3;
  slotLabRestore(record,slot,source);
  if(slot){
   if(slotLabArm==4&&dualPhase==1&&dualTarget==record)dssBoundaryReadStarted(dssChoice,dssPrepared,record);else dssBoundaryAbort();
  }
 }@catch(id ex){if(!slotLabArm){dssBoundaryAbort();slotLabStatus=@"读档核验异常，已停止。";slotLabPage();}}
}
static void beginRead148(int slot,NSArray *index,NSArray *file,U run,S branch){
 if(slotLabArm||slotLabLoading||dualPhase){slotLabStatus=@"已有存读档正在进行，请先等待完成。";slotLabPage();return;}
 failure148=nil;slotLabStatus=nil;importStep148=slot?0:1;
 Box progress=box(slot?@"正在读取存档":@"正在导入存档",slot?fmt(@"槽 %d · 正在核验归档和当前进度，请保持游戏在前台。",slot):fmt(@"目标 %@ 年 %@ 月。正在核验文件，请保持游戏在前台。",file[1],file[2]));
 if(!progress){slotLabStatus=@"无法显示读档进度，未启动。";slotLabPage();return;}
 disabled(progress,@"核验完成后将先保留当前进度的回退副本。");finish();
 dispatch_async(&_dispatch_main_q,^{continueRead148(progress,slot,index,file,run,branch,16);});
}
static void slotLabPage(void){
 if(importStep148&&!slotLabArm&&!slotLabLoading&&!prodTrialPending()){
  failure148=fmt(@"IMP-%02d · %@",importStep148,slotLabStatus?:@"未开始读入，请检查游戏当前页面。");importStep148=0;
 }
 if(failure148&&!prodTrialPending()&&!slotLabLoading&&!slotLabArm){
  S msg=failure148;Box error=box(@"导入未完成",msg);
  item(error,@"复制原因",^{UIPasteboard.generalPasteboard.string=msg;});
  item(error,@"返回存档管理",^{failure148=nil;slotLabPage();});finish();return;
 }
 if(interruptedRead()){if(prodTrialPending())return;recoverPage();return;}
 if(!slotLabEnabled())return;
 Box b=box(@"存档 / 读档",slotLabStatus?:@"三个槽位可跨局读取。请在稳定的游戏主界面操作。存档会同时执行原版手动保存。");
 if(revLabFailed()||((prodTrialPending()||prodTrialWriteFault)&&!slotLabLoading&&!slotLabStageBlocked)){disabled(b,@"存在未解决的操作中断或回退异常。禁止继续归档或读档；保留回退副本，请不要保存异常档。");}
 else if(slotLabLoading||slotLabStageBlocked){
  disabled(b,@"读档核验期间暂停自动功能。请保持前台，若出现错误请复制状态。");
  item(b,@"复制读档状态",^{UIPasteboard.generalPasteboard.string=slotLabStatus?:@"";slotLabPage();});
  item(b,@"刷新观察状态",^{slotLabPage();});
 }else if(slotLabArm){
  if(slotLabClickSent)disabled(b,@"原版保存已触发，等待提交，不能再次点保存。");
  else item(b,@"取消存档",^{slotLabFail(@"已取消，旧槽保留。");slotLabPage();});
 }else{
  pairRow(@"导入存档",^{pick146(YES);},@"导出存档",^{startExport146();});
  item(b,@"检查所有槽位（只读）",^{
   S result=@"只读检查，不加载存档";
   for(int n=1;n<=3;n++){@autoreleasepool{
    S why=nil;
    @try{NSArray *rec=slotLabGet(n);
     if(!rec)why=[NSFileManager.defaultManager fileExistsAtPath:slotLabIndex(n)]?@"索引或文件不可读":@"空";
     else if(![rec[4]isEqual:@(campaign)])why=archive147(rec)?@"跨局校验通过":@"跨局校验失败";
     else why=slotCheck143(rec)?:@"内容校验通过";
    }@catch(id e){why=@"R13 格式异常";}
    result=fmt(@"%@\n槽 %d · %@",result,n,why);
   }}
   note(result,^{slotLabPage();});
  });
  for(int n=1;n<=3;n++){@autoreleasepool{
   int slot=n;NSArray *a=slotLabGet(n),*index=slotLabReadArray(slotLabIndex(n));
   BOOL used=a!=nil,modern=slotLabModern(a),same=modern;
   S title=used?fmt(@"槽 %d　%@年%@月 · %@　%@",n,a[1],a[2],a[3],a[5]):fmt(@"槽 %d　空",n);
   disabled(b,title);
   double half=(span-6)*.5;
   rowButton(@"存档",0,half,^{
    Action take=^{
     ask(fmt(@"槽 %d · 存档备注",slot),@"备注可留空，最多 80 字。将先执行原版保存。",@"",NO,^(S text){
      NSArray *check=slotLabReadArray(slotLabIndex(slot));
      if((index||check)&&![index isEqual:check]){slotLabStatus=@"槽位已变化，请重新选择。";slotLabPage();return;}
      slotLabStart(slot,text);
     });
    };
    if(used||index){Box c=box(@"确认覆盖存档",title);
     item(c,@"取消",^{slotLabPage();});item(c,@"继续填写备注",^{take();});finish();}
    else take();
   });
   rowButton(@"读档",half+6,half,^{
    if(!same){
     slotLabStatus=!used?@"此槽位还没有存档。":!modern?@"旧格式缺少完整数据，请重新存档。":@"归档不完整。";
     slotLabPage();return;
    }
    Box c=box(@"确认读取存档",fmt(@"%@\n将先保存当前进度并保留回退副本，再恢复此槽。选秀设置、名单及奏折数据均使用目标档，读回后自动应用。读档期间请保持前台。%@",title,a.count==15?@"":@"\n旧槽未记录同月密报，只移除日期明确晚于归档的事件。"));
    item(c,@"取消",^{slotLabPage();});
    item(c,@"确认读档并应用",^{
     beginRead148(slot,index,nil,campaign,privateGeneration?:@"");
    });finish();
   });y+=50;

  }}
 }
 item(b,@"返回奏折",^{home();});closeBox(b,@"关闭");
}

static void startWearRequest(void);static void startWearStartIfIdle(void);static BOOL startWearLab(void);static S startWearStatus;
static void nraManualDiagnostic(void);
static void nrqManualDiagnostic(void);
static void nakManualDiagnostic(void);
static void ndpManualDiagnostic(void);
static void pbgPage(void);
static void nnManualDiagnostic(void);
static void vlManualDiagnostic(void);
static void nrrManualDiagnostic(void);
static void nbeManualChat(void);
static void nbeManualFlirt(void);
static void nmManualDiagnostic(void);
static BOOL nmObservationActive(void);
static void vsManualDiagnostic(void);static S vsLatestResult(void);
static void ulManualDiagnostic(void);static BOOL ulDiagnosticActive(void);static S ulDiagnosticResult(void);
static void nldManualDiagnostic(void);static BOOL nldDiagnosticActive(void);static S nldDiagnosticResult(void);
static BOOL ulPickerCancelled(id picker);static BOOL ulPickerChosen(id picker,NSArray* urls);
static BOOL pmObservationActive(void);
static BOOL pmMonthOwned(void);
static BOOL pmMonthOwnerMatches(void);
static BOOL vsObservationActive(void);
static BOOL pbgNarrationOwns(void);
static void npaManualRank6(void);
static void npaManualRank19(void);
static int npaObservationRank(void);
static void diagnosePage(BOOL more);
static void diagnose(void){diagnosePage(NO);}
#include "native_event_trace.inc"
static void diagnosePage(BOOL more){
 NSArray *recent=[NSUserDefaults.standardUserDefaults arrayForKey:@"ZZErrors"]?:@[];
 S status=@"ZZ-BOOT-002　游戏环境未就绪";
 if(ready&&thread_current()&&inGame()){
 fault=0;
 int state=tutor();
 S why=state<0?@"读取失败":tutorialReason==0?@"教学关闭或已跳过":tutorialReason==1?@"教学进度已完成":tutorialReason==2?@"未显示引导层":@"正在显示引导层";
 status=fmt(@"模块已加载　%@",why);fault=0;
 }
 status=info(status);
 S msg=fmt(@"%@\n\n最近一次提示\n%@",status,recent.firstObject?:@"暂无");
 Box b=box(more?@"其他":@"诊断与反馈",msg);
 if(!more){
  item(b,@"复制反馈信息",^{UIPasteboard.generalPasteboard.string=msg;note(@"已复制最近提示",^{diagnose();});});
 if(slotLabEnabled()&&prodTrialPending()&&(dualBlocked||slotLabObserved))item(b,@"恢复本次读档前的完整回退",^{Box c=box(@"确认回退",@"只读入持久事务记录中的当前局回退快照，放弃中断的目标。原副本保留。");item(c,@"确认回退",^{dualRollback();});closeBox(c,@"取消");});
  item(b,@"其他",^{diagnosePage(YES);});
  item(b,@"清空记录",^{Box c=box(@"清空诊断记录？",@"仅清除最近的错误提示。");item(c,@"确认清空",^{[NSUserDefaults.standardUserDefaults setObject:@[] forKey:@"ZZErrors"];diagnose();});item(c,@"取消",^{diagnose();});finish();});
  item(b,@"返回奏折",^{home();});closeBox(b,@"关闭");return;
 }
 item(b,@"返回诊断与反馈",^{diagnose();});

 S sceneResult=vsLatestResult();if(sceneResult)item(b,@"复制独立场景最后状态（不重试）",^{UIPasteboard.generalPasteboard.string=sceneResult;});
 S newNativeResult=nldDiagnosticResult();if(newNativeResult)item(b,@"复制原生地点最后回执",^{UIPasteboard.generalPasteboard.string=newNativeResult;});
 if(nldDiagnosticActive()){item(b,@"原生新增地点验收（查看状态或取消未点击）",^{nldManualDiagnostic();});closeBox(b,@"关闭");return;}
 S localSceneResult=ulDiagnosticResult();if(localSceneResult)item(b,@"复制局部新地点最后状态（不重试）",^{UIPasteboard.generalPasteboard.string=localSceneResult;});
 if(ulDiagnosticActive()){item(b,@"局部新地点验收（取消当前试演）",^{ulManualDiagnostic();});closeBox(b,@"关闭");return;}

 if(nmObservationActive()&&!pmMonthOwned()){item(b,@"原版月切换验收（继续或取消）",^{nmManualDiagnostic();});disabled(b,@"请先完成或取消月切换验收，再执行其他诊断。");closeBox(b,@"关闭");return;}
 if(vsObservationActive()){item(b,@"独立场景试演验收（继续或取消）",^{vsManualDiagnostic();});closeBox(b,@"关闭");return;}
 if(pbgNarrationOwns()){item(b,@"原生积木JSON预览（继续或取消）",^{pbgPage();});closeBox(b,@"关闭");return;}
 if(npaObservationRank()){item(b,@"原生入宫验收（继续）",^{if(npaObservationRank()==6)npaManualRank6();else npaManualRank19();});closeBox(b,@"关闭");return;}
 item(b,@"原版月切换验收（先打开下月确认框）",^{nmManualDiagnostic();});
 item(b,@"复制诊断和最近记录",^{UIPasteboard.generalPasteboard.string=fmt(@"%@\n%@",status,[recent componentsJoinedByString:@"\n"]);note(@"已复制诊断记录",^{diagnosePage(YES);});});
 item(b,@"菜单槽位收据验收（只读）",^{dssBoundaryDiagnostic();});
 item(b,@"地点读取 + 随机人物池诊断（只读）",^{nraManualDiagnostic();});
 item(b,@"原生入宫请求资格检查（只读）",^{nrqManualDiagnostic();});
 item(b,@"原生纳为侍衣验收（可选，会真实改变身份）",^{npaManualRank6();});
 item(b,@"原生纳为贵君验收（可选，会真实改变身份）",^{npaManualRank19();});
 item(b,@"原版人物识别条件诊断（分组只读）",^{nakManualDiagnostic();});
 item(b,@"原生对白验收（再次进入可查看结果）",^{ndpManualDiagnostic();});
 item(b,@"原生积木JSON预览（剪贴板）",^{pbgPage();});
 item(b,@"原生旁白验收（点击旁白关闭后再次查看）",^{nnManualDiagnostic();});
 item(b,@"独立地点按钮验收（先打开原版移动列表）",^{vlManualDiagnostic();});
 item(b,@"独立场景试演验收（先打开移动列表）",^{vsManualDiagnostic();});
 item(b,@"原生新增地点验收（先在御书房打开移动列表）",^{nldManualDiagnostic();});
 item(b,@"原生月末密报验收",^{nrrManualDiagnostic();});
 item(b,@"原生聊天事件验收（点击聊天后再回来）",^{nbeManualChat();});
 item(b,@"原生调情事件验收（请手动点击后再进入）",^{nbeManualFlirt();});
 item(b,generalTraceArmed?@"停止并复制通用采样":@"开始通用采样（含彻查诊断）",^{if(generalTraceArmed){UIPasteboard.generalPasteboard.string=generalTraceCopy();note(@"已复制通用诊断。",^{diagnosePage(YES);});}else{generalTraceBegin();diagnosePage(YES);}});
 if(generalTraceArmed)disabled(b,@"已开始。收起奏折，复现问题后停止并复制。连续记录最多10分钟。");
 if(!generalTraceArmed)item(b,@"复制最近通用采样",^{UIPasteboard.generalPasteboard.string=generalTraceCopy();note(@"已复制通用诊断。",^{diagnosePage(YES);});});
 item(b,@"开始主控头像闪烁采样（10分钟）",^{crownTraceBegin();diagnosePage(YES);});
 if(crownTraceArmed)disabled(b,@"收起奏折，复现闪烁后返回诊断；仅观察，不修改人物或图像。");
 if(crownTraceStates.count||crownTraceCount)item(b,@"停止并复制最近主控头像采样",^{UIPasteboard.generalPasteboard.string=crownTraceCopy();note(@"已复制此次只读头像诊断。",^{diagnosePage(YES);});});
 item(b,mailTraceArmed?@"重新开始来信和宫宴入口诊断":@"开始来信和宫宴入口诊断",^{mailTraceBegin();diagnosePage(YES);});
 if(mailTraceArmed||mailTraceLines.count)item(b,@"停止并复制来信和宫宴诊断",^{UIPasteboard.generalPasteboard.string=mailTraceCopy();note(@"已复制入口分段诊断。",^{diagnosePage(YES);});});
 item(b,wearTraceArmed?@"取消下一次服饰只读采样":@"开启下一次服饰只读采样",^{wearTraceArmed=!wearTraceArmed;if(wearTraceArmed)wearTraceText=nil;diagnosePage(YES);});
 if(wearTraceArmed)disabled(b,@"已待命：返回，打开任一人物的奏折捏脸；不会额外触发渲染。");
 if(wearTraceText)item(b,@"复制最近服饰采样",^{UIPasteboard.generalPasteboard.string=wearStatus?fmt(@"%@\n%@",wearTraceText?:@"",wearStatus):wearTraceText;note(@"已复制，只含技术采样",^{diagnosePage(YES);});});
 item(b,saveTraceArmed?@"结束存档只读观察":@"开始存档只读观察（120秒）",^{saveTraceToggle();});
 if(saveTraceArmed)disabled(b,@"请收起奏折，执行原版手动保存或推进月份。只观察，不改存档。");
 if(saveTraceRows.count)item(b,@"复制存档只读观察记录",^{UIPasteboard.generalPasteboard.string=saveTraceReport();note(@"已复制：仅技术元数据，非存档内容。",^{diagnosePage(YES);});});
 item(b,@"采样原版创角当前画面 · 只读",^{startTraceCapture();diagnosePage(YES);});
 if(startWearStatus)disabled(b,startWearStatus);
 if(startTraceLines.count){item(b,@"复制原版创角采样",^{UIPasteboard.generalPasteboard.string=[startTraceLines componentsJoinedByString:@"\n\n"];note(@"已复制技术采样，不含姓名和存档内容",^{diagnosePage(YES);});});item(b,@"重置创角采样",^{startTraceReset();diagnosePage(YES);});}
 closeBox(b,@"关闭");
}
static S palaceName(int pos){
 NSArray *names=@[@"栖梧宫",@"凤憩宫",@"傲雪殿",@"清幽殿",@"崇雅殿",@"凌霜殿",@"慈宁宫",@"御花园"];
 return pos>=0&&pos<8?names[pos]:pos==99?@"御书房":nil;
}
static int palaceNow(P root,P *out){
 *out=0;if(!root||fault)return -1;
 P base=component(find("Canvas/bgimage"),"Image");if(!base||fault)return -1;
 P src=invoke(base,"get_sprite",0,0);if(!src||fault)return -1;
 S bg=asText(invoke(src,"get_name",0,0));if(fault)return -1;
 if(!find("Canvas/move")){
 if([bg isEqual:@"bg0"]&&find("Canvas/top")){*out=base;return 99;}return -1;
 }
 int pos=rootInt(root,"nowpos");
 P label=component(find("Canvas/move/bts/posimg/Text"),"Text");
 if(label){S title=asText(invoke(label,"get_text",0,0));if(!fault&&[title containsString:@"御书房"]){*out=base;return 99;}}
 fault=0;
 if(pos==99&&[bg isEqual:@"bg0"]){*out=base;return 99;}
 if(!palaceName(pos))return -1;
 P arr=field("movebg");int *ids0=ints(arr,pos+1);if(!ids0||fault)return -1;
 P img=component(find("Canvas/bgimage"),"Image");if(!img)return -1;
 P sprite=invoke(img,"get_sprite",0,0);if(!sprite)return -1;
 S name=asText(invoke(sprite,"get_name",0,0));
 if(fault||![name isEqual:fmt(@"bg%d",ids0[pos])])return -1;
 *out=img;return pos;
}
static S sceneryPath(int pos){return campaign?fmt(@"%@/ZZRun%lu-Palace-%d.plist",privateRoot(),campaign,pos):fmt(@"%@/Library/ZZPalace-%d.plist",NSHomeDirectory(),pos);}
static NSArray *savedScenery(int pos){return [NSArray arrayWithContentsOfFile:sceneryPath(pos)]?:@[];}
static unsigned bgImageRef,bgTextureRef,bgSpriteRef;
static int bgPos=-1;
static void resetScenery(void){
 fault=0;P img=managed(bgImageRef);
 if(bgSpriteRef&&existsUnity(img))invoke(img,"set_overrideSprite",1,(P[]){0});
 if(bgImageRef)gchandle_free(bgImageRef);
 disposeArt(bgSpriteRef);disposeArt(bgTextureRef);
 bgPos=-1;bgImageRef=bgTextureRef=bgSpriteRef=0;fault=0;
}
static __attribute__((noinline)) Frame4 cropScenery(int w,int h,float tw,float th){
 Frame4 rect={0,0,w,h};if(tw<1||th<1||w<1||h<1)return rect;
 if(w*th>h*tw){rect.w=h*tw/th;rect.x=(w-rect.w)*.5f;}
 else{rect.h=w*th/tw;rect.y=(h-rect.h)*.5f;}
 return rect;
}
static BOOL putScenery(int pos,P img,NSData *data){
 if(!img||!spriteClass||pos<0)return NO;
 P tr=invoke(img,"get_transform",0,0);
 P boxed=unbox(invoke(tr,"get_rect",0,0),"Rect");if(!boxed||fault)return NO;
 Frame4 target=*(Frame4*)boxed;
 P tex=decodePNG(data,YES);if(!tex||fault)return NO;
 unsigned t=gchandle_new(tex,0);
 int w=val(tex,"get_width"),h=val(tex,"get_height");
 Frame4 rect=cropScenery(w,h,target.w,target.h);
 XY mid={.5f,.5f};float ppu=100;
 P sprite=call(spriteClass,0,"Create",4,(P[]){tex,&rect,&mid,&ppu});
 if(!sprite||fault){disposeArt(t);return NO;}
 unsigned next=gchandle_new(sprite,0);
 invoke(img,"set_overrideSprite",1,(P[]){sprite});
 if(fault){disposeArt(next);disposeArt(t);return NO;}
 if(bgImageRef)gchandle_free(bgImageRef);
 disposeArt(bgSpriteRef);disposeArt(bgTextureRef);
 bgImageRef=gchandle_new(img,0);bgTextureRef=t;bgSpriteRef=next;bgPos=pos;
 return YES;
}
static void followScenery(P root){
 static double next;double now=[NSDate.date timeIntervalSinceReferenceDate];
 if(now<next)return;next=now+.18;
 fault=0;P img=0;int pos=palaceNow(root,&img);
 if(pos==bgPos&&img==managed(bgImageRef)){fault=0;return;}
 resetScenery();if(pos<0||!img)return;
 NSArray *saved=savedScenery(pos);
 if(!saved.count||!putScenery(pos,img,saved[0])){
 fault=0;bgPos=pos;bgImageRef=gchandle_new(img,0);
 }
}
static void scenery(void);
static void changeScenery(int pos,NSData *d,BOOL selected){
 P r=permit();if(!r)return;
 P img=0;int here=palaceNow(r,&img);if(!palaceName(pos)||(!selected&&(pos!=here||fault))){report(@"ZZ-BG-001",@"地点已变动，请回到目标地点再操作");return;}
 d=photoPNG(d);
 if(!d){report(@"ZZ-BG-002",@"系统未能读取图片，请确认原图已下载且文件完整。");return;}
 if(selected&&(pos!=here||fault||!img)){
 fault=0;
 if(![@[d]writeToFile:sceneryPath(pos) atomically:YES]){report(@"ZZ-BG-003",@"保存背景失败，请检查剩余空间");return;}
 note(fmt(@"%@背景已保存，进入该地点时显示。",palaceName(pos)),^{scenery();});return;
 }
 if(!putScenery(pos,img,d)){fault=0;report(@"ZZ-BG-005",@"图片已解码，当前背景未能更新，请重新进入地点。");return;}
 if(![@[d]writeToFile:sceneryPath(pos) atomically:YES]){
 resetScenery();report(@"ZZ-BG-003",@"保存背景失败，请检查剩余空间");return;}
 fold();
}
static void chooseScenery(int pos,BOOL selected){
 UIViewController *vc=window().rootViewController;
 if(!vc||vc.presentedViewController){report(@"ZZ-BG-004",@"请先关闭其他系统窗口");return;}
 UIDocumentPickerViewController *picker=[[UIDocumentPickerViewController alloc]initWithDocumentTypes:@[@"public.image"] inMode:0];
 if(!picker){report(@"ZZ-BG-004",@"未能打开文件选择器");return;}
 long ticket=generation;U run=campaign;artPick=^(NSData *data){if(ticket==generation&&campaign==run)changeScenery(pos,data,selected);};
 picker.delegate=controller;[vc presentViewController:picker animated:YES completion:nil];
}
static void scenery(void){
 P r=permit();if(!r)return;P img=0;int pos=palaceNow(r,&img);fault=0;
 S msg=pos>=0?fmt(@"当前 · %@\n照片会自动转格式、缩放和居中裁切。保留原版背景动画设置。",palaceName(pos)):@"可直接选择地点预设背景，进入时生效。";
 Box b=box(@"地点背景",msg);
 item(b,@"选择地点 · 预设背景",^{
 if(!permit())return;
 Box locations=box(@"选择地点",@"可提前设置，进入对应地点时显示。恢复原图请回上一页。");
 for(int i=0;i<9;i++){
 int target=i==8?99:i;
 item(locations,fmt(@"%@　%@",palaceName(target),savedScenery(target).count?@"已自定义":@"原图"),^{
 Box c=box(palaceName(target),@"选取图片会替换此地点的自定义背景。");
 item(c,@"从文件选图",^{chooseScenery(target,YES);});
 item(c,@"使用剪贴板图片",^{changeScenery(target,pastePhoto(),YES);});
 item(c,@"取消",^{scenery();});finish();});
 }
 item(locations,@"返回地点背景",^{scenery();});finish();});
 if(pos>=0){
 item(b,@"从「文件」选择照片或图片",^{chooseScenery(pos,NO);});
 item(b,@"从剪贴板导入背景",^{changeScenery(pos,pastePhoto(),NO);});
 }
 for(int i=0;i<9;i++){
 int p=i==8?99:i;
 if(!savedScenery(p).count)continue;
 item(b,fmt(@"恢复原图 · %@",palaceName(p)),^{
 Box c=box(@"恢复原图",fmt(@"仅移除%@的自定义背景。",palaceName(p)));
 item(c,@"取消",^{scenery();});
 item(c,@"确认恢复",^{
 if(!permit())return;
 if(![@[]writeToFile:sceneryPath(p) atomically:YES]){report(@"ZZ-BG-003",@"清除自定义背景失败");return;}
 if(bgPos==p)resetScenery();scenery();
 });finish();
 });
 }
 item(b,@"重新识别地点",^{scenery();});item(b,@"返回奏折",^{home();});finish();
}
static NSMutableDictionary *birthRoster;
static int censusMonth,censusCount,censusKing;
static S lastInherited;
static BOOL inheritEnabled(void){return privateDouble(setting(@"ZZBirthArt"))==1;}
static void clearCensus(void){
 birthRoster=nil;censusMonth=censusCount=censusKing=0;lastInherited=nil;
}
static __attribute__((noinline)) int uniqueSource(int child,int a,int b){
 if(child<0||a<0||b<0||a==b)return 0;
 return child==a?1:child==b?2:0;
}
static NSArray *pendingBirths(void){return privateArray(setting(@"ZZWaitingFaces"))?:@[];}
static S waitingPath(S key){return [stylePath(key) stringByAppendingString:@".waiting"];}
static BOOL deferFace(int pid,S key,NSArray *layers,NSArray *names){
 NSMutableArray *all=[NSMutableArray arrayWithArray:pendingBirths()];
 for(U i=0;i<all.count;i++){NSArray *r=all[i];if([r[1]isEqual:key])return NO;}
 if(![@[key,layers]writeToFile:waitingPath(key) atomically:YES]){report(@"ZZ-ART-013",@"遗传贴图未能记录，请检查设备空间");return NO;}
 [all addObject:@[@(pid),key,[names componentsJoinedByString:@"、"]]];
 privateSet(setting(@"ZZWaitingFaces"),all);return YES;
}
static void renameWaiting(int pid,S old,S now){
 NSMutableArray *all=[NSMutableArray arrayWithArray:pendingBirths()];
 for(U i=0;i<all.count;i++){
 NSArray *r=all[i];if(![r[1]isEqual:old]||[r[0]intValue]!=pid)continue;
 NSArray *d=[NSArray arrayWithContentsOfFile:waitingPath(old)];
 if(d.count==2&&[d[0]isEqual:old]&&[@[now,d[1]]writeToFile:waitingPath(now) atomically:YES]){
 [all removeObjectAtIndex:i];[all addObject:@[@(pid),now,r[2]]];privateSet(setting(@"ZZWaitingFaces"),all);}
 break;
 }
 NSMutableArray *pills=[NSMutableArray arrayWithArray:pillList()];NSArray *token=@[@(pid),old];
 if([pills containsObject:token]){[pills removeObject:token];[pills addObject:@[@(pid),now]];privateSet(setting(@"ZZPrevent"),pills);}
}
__attribute__((noinline,used)) int releaseFace(int age,int match,int manual){
 if(age<18||!match)return 0;
 return manual?2:1;
}
static void matureFaces(BOOL force){
 static double next;double now=[NSDate.date timeIntervalSinceReferenceDate];
 if(studio||(!force&&now<next))return;next=now+3;
 NSArray *all=pendingBirths();if(!all.count)return;
 NSMutableArray *keep=[NSMutableArray arrayWithArray:all];
 for(U i=0;i<all.count;i++){@autoreleasepool{
 NSArray *r=all[i];int pid=[r[0]intValue];S key=r[1];fault=0;
 P p=person(pid);if(!p||fault)continue;
 int age=val(p,"get_age");if(age<18||fault)continue;
 BOOL match=[key isEqual:speechKey(pid)];if(!match||fault)continue;
 int action=releaseFace(age,match,layersOf(key).count!=0);
 if(!action)continue;
 if(action==1){
 NSArray *entry=[NSArray arrayWithContentsOfFile:waitingPath(key)];
 if(entry.count!=2||![entry[0]isEqual:key]||![entry[1]count]||!persistStyle(key,entry[1]))continue;
 }
 [keep removeObject:r];
 }}
 fault=0;
 if(keep.count!=all.count)privateSet(setting(@"ZZWaitingFaces"),keep);
}
static void inheritancePanel(void);
static void waitingPage(int page){
 if(!permit())return;
 NSArray *a=pendingBirths();int idx=page*8<a.count?page:0;
 Box b=box(@"待成年贴图",fmt(@"共 %lu 份 · 满 18 岁且身份匹配后显示。手动贴图优先。",a.count));
 for(U i=idx*8;i<a.count&&i<idx*8+8;i++){
 NSArray *r=a[i];int pid=[r[0]intValue];fault=0;
 P p=person(pid);BOOL same=p&&[r[1]isEqual:speechKey(pid)]&&!fault;
 S line0=same?fmt(@"%@ · %d 岁 · %@",identity(pid),val(p,"get_age"),r[2]):fmt(@"#%d · 未匹配 · %@",pid,r[2]);
 fault=0;item(b,line0,^{
 Box z=box(@"遗传记录",line0);
 if(same)item(z,@"查看人物",^{if([r[1]isEqual:speechKey(pid)])card(pid);});
 item(z,@"取消这份待显示记录",^{
 NSMutableArray *next=[NSMutableArray arrayWithArray:pendingBirths()];
 [next removeObject:r];privateSet(setting(@"ZZWaitingFaces"),next);waitingPage(idx);
 });item(z,@"返回",^{waitingPage(idx);});finish();});
 }
 if(idx)item(b,@"上一页",^{waitingPage(idx-1);});
 if((idx+1)*8<a.count)item(b,@"下一页",^{waitingPage(idx+1);});
 item(b,@"返回遗传设置",^{inheritancePanel();});finish();
}

static void inheritParts(int pid){
 P p=person(pid);if(!p||val(p,"get_age")!=0||fault)return;
 int a=val(p,"get_fa0"),b=val(p,"get_mo0");
 if(a==-1)a=val(p,"get_fa");if(b==-1)b=val(p,"get_mo");
 if(a<=0||b<=0||a==b||pid==a||pid==b||fault||!person(a)||!person(b))return;
 S key=speechKey(pid),ak=speechKey(a),bk=speechKey(b);
 if(!key||!ak||!bk||fault||layersOf(key).count)return;
 NSArray *first=layersOf(ak),*second=layersOf(bk);
 if(!first.count&&!second.count)return;
 int *c=ints(faceOf(pid),19),*f=ints(faceOf(a),19),*m=ints(faceOf(b),19);
 if(!c||!f||!m||fault)return;
 NSMutableArray *next=[NSMutableArray new],*names=[NSMutableArray new];
 U pixels=0;
 for(int j=0;j<4;j++){
 int i=slots[j],which=uniqueSource(c[i],f[i],m[i]);if(!which)continue;
 NSArray *src=which==1?first:second;
 for(int h=(int)src.count-1;h>=0;h--){
 NSArray *row=src[h];if(!visibleLayer(row)||nativePart(row[0])!=(1<<j))continue;
 NSData *d=row[1];if(!validPNG(d.bytes,d.length))break;
 const unsigned char *q=d.bytes;U size=(q[18]*256+q[19])*(q[22]*256+q[23]);
 if(pixels+size>6291456)break;
 pixels+=size;[next addObject:row];[names addObject:row[0]];break;
 }}
 if(!next.count||fault||![key isEqual:speechKey(pid)]||layersOf(key).count||fault)return;
 if(deferFace(pid,key,next,names))lastInherited=fmt(@"%@ · %@",identity(pid),[names componentsJoinedByString:@"、"]);
}
static void watchBirths(P r){
 if(studio||!inheritEnabled())return;
 int month=val(r,"get_month"),year=val(r,"get_year"),who=king();
 P live=field("liveperson");int n=val(live,"get_Count");
 if(month<1||month>12||year<0||year>100000||n<=0||who<=0||fault)return;
 int now=year*12+month;
 if(birthRoster&&who==censusKing&&now==censusMonth&&n==censusCount)return;
 NSArray *a=ids();if(!a.count||fault)return;
 BOOL apply=birthRoster&&who==censusKing&&now>=censusMonth&&now-censusMonth<=1;
 NSMutableDictionary *roster=[NSMutableDictionary new];
 for(U i=0;i<a.count;i++){
 NSNumber *num=a[i];roster[num]=num;
 if(apply&&!birthRoster[num]){fault=0;inheritParts([num intValue]);fault=0;}
 }
 birthRoster=roster;censusKing=who;censusMonth=now;censusCount=n;
}
static void inheritancePanel(void){
 if(!permit())return;
 BOOL enabled=inheritEnabled();
 S desc=@"只处理开启后在本局出生的孩子。脸型、眉、眼、嘴按原版编号分别匹配，两位在世亲代中只有一方匹配时，沿用该方可见 PNG 及其调色。已有贴图、来源不明或超出容量的部件跳过。";
 desc=[desc stringByAppendingString:@"出生时记录，满 18 岁再显示，童年使用原版外貌。原版随机生成前后发，鼻子无独立遗传编号。衣服与饰品也不参与。关闭开关只停止新增记录。"];
 if(lastInherited)desc=fmt(@"%@\n\n最近记录 · %@",desc,lastInherited);
 Box b=box(@"新生儿贴图遗传",desc);
 item(b,fmt(@"待成年贴图 · %lu 份",pendingBirths().count),^{waitingPage(0);});
 item(b,enabled?@"已开启 · 点此关闭":@"已关闭 · 点此开启",^{
 P r=permit();if(!r)return;clearCensus();
 privateSet(setting(@"ZZBirthArt"),@(enabled?0:1));
 if(!enabled)watchBirths(r);inheritancePanel();
 });
 item(b,@"返回奏折",^{home();});finish();
}

static int pregnancyPhase(P p){
 P flags=dataOf(p,"flags");if(!flags){fault=0;return 0;}
 int phase=0;
 for(int i=10;i<=20;i++)if(boolean(invoke(flags,"Contains",1,(P[]){&i}))){
 if(phase)return 0;phase=i;}
 if(fault){fault=0;return 0;}
 return phase;
}
static __attribute__((noinline)) int monthsLeft(int phase){
 return phase>=10&&phase<=19?19-phase:-1;
}
static BOOL soonOnly;
static void pregnancyBoardFiltered(int page,BOOL royal,S filter){
 P root=permit();if(!root)return;
 int e=king(),year=val(root,"get_year"),month=val(root,"get_month");
 NSArray *all=ids();NSMutableArray *people=[NSMutableArray new];int soon=0;
 for(U j=0;j<all.count&&!fault;j++){
 int pid=[all[j]intValue];P p=person(pid);if(!p||!expecting(p))continue;
 int other=val(p,"get_pregnancyOtherParentId");if(fault)break;if(royal&&other!=e)continue;
 S label=nameOf(pid);if(fault)break;
 if(filter.length&&![label containsString:filter]&&![fmt(@"%d",pid)isEqual:filter]&&![fmt(@"#%d",pid)isEqual:filter])continue;
 int left=monthsLeft(pregnancyPhase(p));
 if(left>=0&&left<=2)soon++;else if(soonOnly)continue;
 U k=people.count;
 while(k&&left>=0){NSArray *prior=people[k-1];int t=[prior[1]intValue];if(t>=0&&t<=left)break;k--;}
 [people insertObject:@[@(pid),@(left),@(other)] atIndex:k];
 }
 if(fault){report(@"ZZ-FAM-005",@"未能完整读取孕期记录");return;}
 int idx=(U)page*5<people.count?page:0;
 remember(^{pregnancyBoardFiltered(idx,royal,filter);},e);
 Box b=box(@"孕期看板",fmt(@"%@ · %lu 人　%d 人两月内临产\n按预产先后排列，孕周按每月 30 天估算。",royal?@"女帝相关":@"全部",people.count,soon));
 item(b,filter.length?fmt(@"搜索 · %@",filter):@"搜索姓名或编号",^{ask(@"查找孕期人物",@"输入姓名或编号；留空恢复全部",filter?:@"",NO,^(S q){pregnancyBoardFiltered(0,royal,q?:@"");});});
 if(filter.length)item(b,@"清除搜索",^{pregnancyBoardFiltered(0,royal,@"");});
 double half=(span-5)*.5;
 rowButton(royal?@"所有人":@"女帝相关",0,half,^{pregnancyBoardFiltered(0,!royal,filter);});
 rowButton(soonOnly?@"全部孕期":@"两月内临产",half+5,half,^{soonOnly=!soonOnly;pregnancyBoardFiltered(0,royal,filter);});y+=49;
 for(U j=idx*5;j<people.count&&j<idx*5+5;j++){
 NSArray *x=people[j];int pid=[x[0]intValue],left=[x[1]intValue],other=[x[2]intValue];
 S parent=other==e?@"女帝":other>0&&alive(other)?nameOf(other):@"未确认";
 item(b,fmt(@"%@　·　另一方 %@",identity(pid),parent),^{card(pid);});
 S time=@"特殊孕期 · 无可核实月数",due=@"等待原版更新";
 if(left>=0){
 int m=9-left;
 time=fmt(@"孕 %d 月　约第 %d–%d 周",m+1,m*30/7+1,((m+1)*30+6)/7);
 due=left?fmt(@"预计还需 %d 个月",left):@"已临产 · 等待原版结算";
 if(left&&month>0&&month<=12&&year>=0){
 int t=month-1+left;
 due=fmt(@"约余 %d 月 · 预计第 %d 年 %d 月",left,year+t/12,t%12+1);
 }}
 caption(rows,time,(Rect){0,y-4,span,25},16,0xffdb91);
 caption(rows,due,(Rect){0,y+21,span,24},15,left>=0&&left<=2?0xffb89a:0xffe6bc);y+=56;
 }
 if(idx)item(b,@"上一页",^{pregnancyBoardFiltered(idx-1,royal,filter);});
 if((U)(idx+1)*5<people.count)item(b,@"下一页",^{pregnancyBoardFiltered(idx+1,royal,filter);});
 item(b,@"刷新",^{pregnancyBoardFiltered(idx,royal,filter);});item(b,@"返回奏折",^{home();});finish();
}


static void pregnancyBoard(int page,BOOL royal){pregnancyBoardFiltered(page,royal,@"");}

// 生辰日历：只读取原版生辰和在世名册，不推演不存在的当前日。
static __attribute__((noinline,used)) int calendarSlot(int month,int date){
 return month>=1&&month<=12&&date>=1&&date<=28?month:13;
}

static void youngLocks(void){
 if(!permit())return;
 ask(@"一键驻颜",@"输入年龄上限（18–64，含上限）。从 18 岁起，跳过主控、已驻颜者和无法核实成人立绘的人物。",@"30",YES,^(S text){
 int hi=number(text,18,64);
 if(hi<18){note(@"请输入 18 至 64。高龄人物请单独核对寿终保护。",^{youngLocks();});return;}
 P r=permit();if(!r)return;U run=campaign;int now=val(r,"get_year")*12+val(r,"get_month");
 NSArray *people=ids();NSMutableArray *batch=[NSMutableArray new];int skip=0;
 if(!people||fault){report(@"ZZ-YOUNG-01",@"在世名单无法核实");return;}
 for(U i=0;i<people.count;i++){@autoreleasepool{
 int pid=[people[i]intValue];if(locks[@(pid)])continue;
 fault=0;P p=person(pid);if(!lockAlive(p))continue;int age=val(p,"get_age");if(age<18||age>hi)continue;
 int sex=0;NSArray *face=lockFaceValues(pid,&sex);S k=speechKey(pid);
 if(!k||!face||fault||wearCat(pid)!=sex||fault){skip++;continue;}
 [batch addObject:@[@(pid),@(age),k,@((U)p),@(now),@(sex),face]];
 }}
 fault=0;Box b=box(@"确认一键驻颜",fmt(@"18–%d 岁 · 新增 %lu 人，另有 %d 人无法核实。\n锁住当前年龄和外貌。保留已有驻颜，可在个人捏脸页逐个解除。",hi,batch.count,skip));
 item(b,@"取消",^{home();});
 if(batch.count){item(b,@"确认驻颜",^{
 if(permit()!=r||run!=campaign||val(r,"get_year")*12+val(r,"get_month")!=now||fault){report(@"ZZ-YOUNG-02",@"当前档或月份已变化");return;}
 NSMutableArray *out=[NSMutableArray new];NSMutableDictionary *map=[NSMutableDictionary new];
 for(U i=0;i<batch.count;i++){
 NSArray *v=batch[i];int pid=[v[0]intValue],sex=0;P p=person(pid);
 if(pid==king()||!lockAlive(p)||locks[v[0]]||(U)p!=[v[3]unsignedLongValue]||val(p,"get_age")!=[v[1]intValue]||![v[2]isEqual:speechKey(pid)]||![v[6]isEqual:lockFaceValues(pid,&sex)]||sex!=[v[5]intValue]||wearCat(pid)!=sex||fault){report(@"ZZ-YOUNG-03",@"名单已变化，未执行");return;}
 map[v[0]]=v;[out addObject:@[v[0],v[1],v[2],v[4],v[5],v[6]]];
 }
 S key=setting(@"ZZPortraitLocks");NSArray *old=privateArray(key);
 for(U i=0;i<old.count;i++){NSArray *v=old[i];if(v.count>=4&&!map[v[0]])[out addObject:v];}
 privateSet(key,out);if(fault||![out isEqual:privateArray(key)]){report(@"ZZ-YOUNG-04",@"驻颜名单未能回读");return;}
 if(!locks)locks=[NSMutableDictionary new];lockRoot=r;
 for(U i=0;i<batch.count;i++){NSArray *v=batch[i];locks[v[0]]=@[v[1],v[2],v[3],v[4],v[5],v[6]];}
 note(fmt(@"已为 %lu 人驻颜",batch.count),^{home();});
 });}finish();
 });
}

// Ordinary gift availability from root.refreshinfoactbt (0xfd8b70):
// eligible live non-ruler, ongame, permitted pjob, no flag7, !isfori(true).
// pjob exclusion is the exact 40-byte original InitializeArray data (fieldRef 378).
static BOOL ordinaryGiftEligible(P p,int pid,int mo,int day,BOOL illness){
 if(!lockAlive(p)||pid==king()||fault)return NO;
 int pj=val(p,"get_pjob");if(fault)return NO;
 switch(pj){case 20:case 21:case 22:case 23:case 80:case 83:case 84:case 90:case 93:case 94:return NO;default:break;}
 unsigned char include=1;
 if(treated(p)||fault||boolean(invoke(p,"isfori",1,(P[]){&include}))||fault)return NO;
 if(illness)return has(p,17)&&!fault;
 int m=val(p,"get_birthm"),d=val(p,"get_birthd");
 return !fault&&calendarSlot(m,d)==mo&&(day<=0||day==d);
}
static BOOL giftContext(P r,U run,int now,long long balance){
 P active=0;
 if(fault||stateNow(&active)!=3||active!=r||campaign!=run||fault)return NO;
 return val(r,"get_year")*12+val(r,"get_month")==now&&!fault&&amount(invoke(r,"get_money",0,0))==balance&&!fault;
}
static void batchGift(NSArray *people,int mo,int day,BOOL illness,Action back){
 P r=permit();if(!r)return;U run=campaign;int now=val(r,"get_year")*12+val(r,"get_month");
 long long money=amount(invoke(r,"get_money",0,0));NSMutableArray *targets=[NSMutableArray new];
 if(fault||money<0){report(@"ZZ-GIFT-01",@"国库或赏赐资格未能核实");return;}
 for(U i=0;i<people.count&&!fault;i++){
 int pid=[people[i]intValue];P p=person(pid);
 if(!ordinaryGiftEligible(p,pid,mo,day,illness))continue;
 S k=speechKey(pid);if(!k||fault){if(!fault)fault=1;break;}
 [targets addObject:@[@(pid),k,@((U)p)]];
 }
 if(fault||!giftContext(r,run,now,money)){report(@"ZZ-GIFT-01",@"赏赐资格或当前档未能核实");return;}
 long long total=1000LL*targets.count;
 S scope=illness?@"患病名册":(people.count==1?identity([people[0]intValue]):fmt(@"%d 月 · 所选名单",mo));
 if(fault){report(@"ZZ-GIFT-01",@"人物身份未能核实");return;}
 Box b=box(illness?@"患病一键赏赐":@"生辰赏赐",fmt(@"%@ · 可赏 %lu 人，跳过 %lu 人（含已赏赐、原版不可联络或状态不符者）。\n普通赏赐每人 1,000 金，共 %lld 金。国库 %lld 金。按原版结算，送出后不可撤销。%@",scope,targets.count,people.count-targets.count,total,money,illness?@"\n不保证病愈，沿用原版按月判定。":@""));
 if(!b)return;
 item(b,@"取消",back);
 if(targets.count&&money>=total)item(b,@"确认送出 · 普通赏赐",^{
 if(!giftContext(r,run,now,money)){report(@"ZZ-GIFT-02",@"当前档、年月或余额已改变");return;}
 // Validate the whole confirmed list before spending; then check each recipient again.
 for(U i=0;i<targets.count;i++){
 NSArray *v=targets[i];int pid=[v[0]intValue];P p=person(pid);
 if((U)p!=[v[2]unsignedLongValue]||!ordinaryGiftEligible(p,pid,mo,day,illness)||![v[1]isEqual:speechKey(pid)]||fault){report(@"ZZ-GIFT-02",@"人物、病情或赏赐资格已变化，请重新确认");return;}
 }
 U done=0;
 for(;done<targets.count;done++){
 NSArray *v=targets[done];int pid=[v[0]intValue];long long before=money-1000LL*done;
 if(!giftContext(r,run,now,before))break;
 P p=person(pid);
 if((U)p!=[v[2]unsignedLongValue]||!ordinaryGiftEligible(p,pid,mo,day,illness)||![v[1]isEqual:speechKey(pid)]||fault)break;
 invoke(r,"gift",1,(P[]){&pid});
 if(fault||amount(invoke(r,"get_money",0,0))!=before-1000||!treated(p)||!giftContext(r,run,now,before-1000))break;
 }
 if(done<targets.count){report(@"ZZ-GIFT-03",fmt(@"已核实 %lu 人，停在 #%@。请核对该人及国库，未自动重试。",done,targets[done][0]));return;}
 note(fmt(@"已赏赐 %lu 人，共 %lld 金",done,total),back);
 });else disabled(b,targets.count?@"国库不足":@"暂无可赏赐人物");
 finish();
}
static void birthdayGift(NSArray *people,int mo,int day,Action back){
 batchGift(people,mo,day,NO,back);
}

static void birthdayCalendar(int month,int date,int page){
 P r=permit();if(!r)return;
 int year=val(r,"get_year"),current=val(r,"get_month"),emperor=king();
 if(fault||current<1||current>12||emperor<=0){report(@"ZZ-CAL-001",@"无法读取当前年月");return;}
 if(month==0)month=current;
 if(month<-1||month>13||date<-1||date>28||page<0)return;
 int monthCount[14]={0},dayCount[29]={0};
 NSMutableArray *selected=[NSMutableArray new];
 NSMutableDictionary *byDate=[NSMutableDictionary new];
 NSArray *all=ids();
 for(U i=0;i<all.count&&!fault;i++){
 int pid=[all[i]intValue];P p=person(pid);if(!p)continue;
 int m=val(p,"get_birthm"),d=val(p,"get_birthd");
 if(fault)break;int slot=calendarSlot(m,d);
 monthCount[slot]++;
 if(slot!=month)continue;
 if(slot==13){[selected addObject:@(pid)];continue;}
 dayCount[d]++;
 if(date==d)[selected addObject:@(pid)];
 else if(date==-1){NSMutableArray *bucket=byDate[@(d)];if(!bucket){bucket=[NSMutableArray new];byDate[@(d)]=bucket;}[bucket addObject:@(pid)];}
 }
 if(fault||!all){report(@"ZZ-CAL-002",@"未能完整读取在世人物生辰");return;}
 if(date==-1&&month>=1&&month<=12)for(int d=1;d<=28;d++){
 NSArray *bucket=byDate[@(d)];for(U i=0;i<bucket.count;i++)[selected addObject:bucket[i]];
 }
 // Preserve month/date/page values in the same existing overlay navigation lifecycle.
 int requested=month,day=date;
 if(month==-1){
 remember(^{birthdayCalendar(-1,0,0);},emperor);
 Box b=box(@"生辰日历 · 全年",fmt(@"第 %d 年 · 当前 %d 月\n点击月份查看在世 NPC 生辰；不含主控。",year,current));if(!b)return;
 double w=(span-10)/3;
 for(int m=1;m<=12;m++){
 int target=m;rowButton(fmt(@"%@%d月 · %d",m==current?@"今":@"",m,monthCount[m]),((m-1)%3)*(w+5),w,^{birthdayCalendar(target,0,0);});
 if(m%3==0)y+=49;
 }
 if(monthCount[13])item(b,fmt(@"超出日历范围 · %d 人",monthCount[13]),^{birthdayCalendar(13,0,0);});
 item(b,@"返回本月",^{birthdayCalendar(0,0,0);});
 item(b,@"返回奏折",^{home();});finish();return;
 }
 if(month<=12&&date==0){
 remember(^{birthdayCalendar(requested,0,0);},emperor);
 Box b=box(fmt(@"生辰日历 · %d 月",month),fmt(@"第 %d 年 · 当前 %d 月｜本页 %d 人\n原版按月推进；1–28 日为人物生辰记录，点击日期查看名单。",year,current,monthCount[month]));if(!b)return;
 double w=(span-15)/4;
 int previous=month==1?12:month-1,next=month==12?1:month+1;
 rowButton(@"上月",0,w,^{birthdayCalendar(previous,0,0);});
 rowButton(@"本月",w+5,w,^{birthdayCalendar(0,0,0);});
 rowButton(@"下月",2*(w+5),w,^{birthdayCalendar(next,0,0);});
 rowButton(@"全年",3*(w+5),w,^{birthdayCalendar(-1,0,0);});y+=49;
 for(int d=1;d<=28;d++){
 int target=d;rowButton(fmt(@"%d日·%d",d,dayCount[d]),((d-1)%4)*(w+5),w,^{birthdayCalendar(requested,target,0);});
 if(d%4==0)y+=49;
 }
 item(b,@"本月全部生辰",^{birthdayCalendar(requested,-1,0);});
 if(monthCount[13])item(b,fmt(@"超出日历范围 · %d 人",monthCount[13]),^{birthdayCalendar(13,0,0);});
 item(b,@"返回奏折",^{home();});finish();return;
 }
 // Re-read only visible rows and pin jump to the person's stable identity.
 int idx=(U)page*8<selected.count?page:0;
 NSMutableArray *labels=[NSMutableArray new],*keys0=[NSMutableArray new];
 for(U i=(U)idx*8;i<selected.count&&i<(U)idx*8+8;i++){
 int pid=[selected[i]intValue];P p=person(pid);S key=speechKey(pid);
 if(!p||!key||fault){report(@"ZZ-CAL-003",@"人物资料已变化，请刷新");return;}
 int m=val(p,"get_birthm"),d=val(p,"get_birthd"),age=val(p,"get_age");
 if(fault||calendarSlot(m,d)!=month||(month!=13&&date>0&&d!=date)){report(@"ZZ-CAL-003",@"人物生辰已变化，请刷新");return;}
 S label=fmt(@"%d月%d日 · %@ · %d岁",m,d,identity(pid),age);
 if(fault){report(@"ZZ-CAL-003",@"无法读取人物姓名");return;}
 [keys0 addObject:key];[labels addObject:label];
 }
 remember(^{birthdayCalendar(requested,day,idx);},emperor);
 S title=month==13?@"生辰 · 日历范围外":date==-1?fmt(@"%d 月 · 全部生辰",month):fmt(@"%d 月 %d 日 · 生辰",month,date);
 Box b=box(title,fmt(@"在世 NPC 共 %lu 人 · 第 %d 页\n点击人物直接前往原版人物详情。",selected.count,idx+1));if(!b)return;
 if(!labels.count)disabled(b,@"暂无生辰人物");
 Action back=^{birthdayCalendar(requested,day,idx);};
 if(selected.count&&requested<=12)item(b,fmt(@"一键赏赐 · 全部 %lu 人（含其他页）",selected.count),^{birthdayGift(selected,requested,day,back);});
 for(U j=0;j<labels.count;j++){
 int pid=[selected[(U)idx*8+j]intValue];S key=keys0[j];
 Action open44=^{
 if(permit()!=r||![key isEqual:speechKey(pid)]||fault){report(@"ZZ-CAL-004",@"人物或当前档已变化，请重新打开日历");return;}
 nativeInfo(pid,nil);
 };
 if(requested<=12){
 double w=smaller(75,span*.24);rowButton(labels[j],0,span-w-4,open44);
 rowButton(@"赏赐",span-w,w,^{if([key isEqual:speechKey(pid)]&&!fault)birthdayGift(@[@(pid)],requested,day,back);else report(@"ZZ-CAL-004",@"请刷新日历");});y+=49;
 }else item(b,labels[j],open44);
 }
 if(idx)item(b,@"上一页",^{birthdayCalendar(requested,day,idx-1);});
 if((U)(idx+1)*8<selected.count)item(b,@"下一页",^{birthdayCalendar(requested,day,idx+1);});
 item(b,@"返回月历",^{birthdayCalendar(requested==13?0:requested,0,0);});
 item(b,@"返回奏折",^{home();});finish();
}

static P deceased(int pid){
 if(pid<=0||pid==king()||fault)return 0;
 P d=field("persons");
 if(!boolean(invoke(d,"ContainsKey",1,(P[]){&pid})))return 0;
 P p=invoke(d,"get_Item",1,(P[]){&pid});
 if(!p||val(p,"get_id")!=pid||boolean(invoke(p,"get_live",0,0))||boolean(invoke(p,"get_leave",0,0))||val(p,"get_deadyear")<=0||fault)return 0;
 return p;
}
static void deadList(int page);
static S familyLine(int who){
 if(who<=0)return @"未记录";
 fault=0;P p=person(who);
 if(p&&!fault)return fmt(@"%@ · 在世",identity(who));
 fault=0;p=deceased(who);
 if(p&&!fault)return fmt(@"%@ · 已故",identity(who));
 fault=0;return fmt(@"#%d · 未载入或离开",who);
}

/* User-initiated evidence only. This does not revive, save, reload or mutate Unity. */
static P revivalRaw(int pid){
 if(pid<=0)return 0;
 P d=field("persons");
 if(!boolean(invoke(d,"ContainsKey",1,(P[]){&pid}))||fault)return 0;
 P p=invoke(d,"get_Item",1,(P[]){&pid});
 if(!p||val(p,"get_id")!=pid||fault){fault=4;return 0;}
 return p;
}
static S revivalMini(int pid){
 if(pid<=0)return @"未记录";
 int prior=fault;fault=0;P p=revivalRaw(pid);S text=nil;
 if(p&&!fault){
 BOOL live=boolean(invoke(p,"get_live",0,0)),leave=boolean(invoke(p,"get_leave",0,0)),oc=boolean(invoke(p,"get_oc",0,0));
 int age=val(p,"get_age"),year=val(p,"get_deadyear"),job0=val(p,"get_job"),jl=val(p,"get_jobl"),pj=val(p,"get_pjob"),pos=val(p,"get_pos"),temp=val(p,"get_tempjob");
 int fa=val(p,"get_fa"),mo=val(p,"get_mo"),par=val(p,"get_par"),wait=val(p,"get_waitm"),par0=val(p,"get_par0"),preg=val(p,"get_pregnancyOtherParentId");
 float pre=real(invoke(p,"get_pre",0,0));int bm=val(p,"get_birthm"),bd=val(p,"get_birthd");
 if(!fault)text=fmt(@"id=%d live=%d leave=%d oc=%d age=%d birth=%d/%d deadyear=%d job=%d jobl=%d pjob=%d pos=%d tempjob=%d fa=%d mo=%d par=%d wait=%d par0=%d pre=%.2f pregOther=%d",pid,live,leave,oc,age,bm,bd,year,job0,jl,pj,pos,temp,fa,mo,par,wait,par0,pre,preg);
 }
 if(!text)text=fmt(@"id=%d 无法完整读取或未载入",pid);
 fault=prior;return text;
}
static S revivalDictPresence(const char *name,int pid){
 int prior=fault;fault=0;P d=field(name);int n=val(d,"get_Count");
 BOOL has0=boolean(invoke(d,"ContainsKey",1,(P[]){&pid}));
 S line=fault?fmt(@"%s=未核实",name):fmt(@"%s count=%d target=%d",name,n,has0);
 fault=prior;return line;
}
static S revivalIndex(const char *name,int pid,int targetKey){
 int prior=fault;fault=0;P d=field(name);
 int n=val(d,"get_Count"),zero=0,keyCount=-1;
 NSMutableArray *refs0=[NSMutableArray new];
 if(!fault&&intClass&&n>=0&&n<=1000){
 if(n>0){
 P keys=invoke(d,"get_Keys",0,0),a=array_new(intClass,n);
 if(keys&&a&&!fault){
 invoke(keys,"CopyTo",2,(P[]){a,&zero});int *k=ints(a,n);
 if(k&&!fault&&val(d,"get_Count")==n){
 for(int j=0;j<n&&!fault;j++){
 int key=k[j];P bucket=invoke(d,"get_Item",1,(P[]){&key});
 if(!bucket||fault){fault=4;break;}
 BOOL has0=boolean(invoke(bucket,"Contains",1,(P[]){&pid}));
 if(has0)[refs0 addObject:fmt(@"%d",key)];
 if(key==targetKey)keyCount=val(bucket,"get_Count");
 }
 }else fault=4;
 }else fault=4;
 }
 }else fault=4;
 S line=fault?fmt(@"%s=未核实",name):fmt(@"%s keys=%d target memberships=[%@] storedSlot=%d bucketCount=%d",name,n,[refs0 componentsJoinedByString:@","],targetKey,keyCount);
 fault=prior;return line;
}
static S revivalEvidence(int pid){
 P r=permit();if(!r)return nil;P p=deceased(pid);if(!p||fault)return nil;
 int e=king(),yr=val(r,"get_year"),mo=val(r,"get_month"),job0=val(p,"get_job"),pj=val(p,"get_pjob"),pos=val(p,"get_pos"),par=val(p,"get_par"),par0=val(p,"get_par0"),fa=val(p,"get_fa"),mother=val(p,"get_mo");
 BOOL nativeLive=boolean(call(dns,0,"checklive",1,(P[]){&pid}));if(fault)return nil;
 S target=revivalMini(pid);
 NSMutableArray *lines=[NSMutableArray new];
 [lines addObject:fmt(@"ZZ-REV-TRACE-01 build=2K/46 campaign=%lu king=%d year=%d month=%d nativeChecklive=%d",campaign,e,yr,mo,nativeLive)];
 [lines addObject:target];[lines addObject:fmt(@"father %@",revivalMini(fa))];[lines addObject:fmt(@"mother %@",revivalMini(mother))];
 [lines addObject:fmt(@"partner %@",revivalMini(par))];if(par0!=par)[lines addObject:fmt(@"oldPartner %@",revivalMini(par0))];
 [lines addObject:revivalDictPresence("deadpersonstring",pid)];
 [lines addObject:revivalDictPresence("personsface",pid)];
 [lines addObject:revivalDictPresence("saveface",pid)];
 [lines addObject:revivalIndex("jobp",pid,job0)];
 [lines addObject:revivalIndex("pjobp",pid,pj)];
 [lines addObject:revivalIndex("posperson",pid,pos)];
 P live=field("liveperson");int n=val(live,"get_Count");
 if(fault||n<0||n>5000){
 fault=0;[lines addObject:fmt(@"liveperson=%d（数量过大/未知；不扫描）",n)];
 }else{
 NSMutableArray *kids=[NSMutableArray new];int hits=0,kidCount=0;
 for(int j=0;j<n&&!fault;j++){
 int id0=rel(live,"get_Item",j);if(id0==pid)hits++;
 P q=revivalRaw(id0);if(!q||fault){fault=4;break;}
 int f=val(q,"get_fa"),m=val(q,"get_mo");
 if(!fault&&(f==pid||m==pid)){kidCount++;if(kids.count<40)[kids addObject:fmt(@"%d",id0)];}
 }
 if(fault||val(live,"get_Count")!=n||fault){fault=0;[lines addObject:@"liveperson/childSnapshot=未完整核实"];}
 else{
 [lines addObject:fmt(@"liveperson count=%d targetOccurrences=%d childrenCount=%d childrenFirst40=[%@]",n,hits,kidCount,[kids componentsJoinedByString:@","])];
 }
 }
 if(field("root0")!=r||!deceased(pid)||fault)return nil;
 [lines addObject:@"只读采样。存档文件中的死档/活档实际成员关系须另用副本核验；不表示已实现复活。"];
 return [lines componentsJoinedByString:@"\n"];
}

/* Experimental memory-only revival. Never enabled on the production Bundle.
 * Do not call savegame/loadgame, invoke cliveperson or mutate archive/history.
 */
static BOOL revLabPoisoned;
static BOOL revLabFailed(void){return revLabPoisoned&&slotLabEnabled();}
static BOOL revLabEnabled(void){return prodTrialEnabled();}
static NSArray *revLabList(P l,int pid,int *hits){
 int n=val(l,"get_Count");if(fault||!l||n<0||n>5000)return nil;
 NSMutableArray *a=[NSMutableArray new];*hits=0;
 for(int j=0;j<n&&!fault;j++){int x=rel(l,"get_Item",j);if(x<=0){fault=4;break;}if(x==pid)(*hits)++;[a addObject:@(x)];}
 if(fault||val(l,"get_Count")!=n||fault)return nil;
 return a;
}
static NSArray *revLabKeys(P d,int limit){
 int n=val(d,"get_Count"),zero=0;
 if(!d||!intClass||fault||n<0||n>limit)return nil;
 NSMutableArray *out=[NSMutableArray new];if(!n)return out;
 P k=invoke(d,"get_Keys",0,0),a=array_new(intClass,n);if(!k||!a||fault)return nil;
 invoke(k,"CopyTo",2,(P[]){a,&zero});int *v=ints(a,n);
 if(!v||fault||val(d,"get_Count")!=n||fault)return nil;
 for(int i=0;i<n;i++)[out addObject:@(v[i])];
 return out;
}
static BOOL revLabIndex(const char *name,int pid,BOOL place,P *bucket){
 P d=field(name);NSArray *keys=revLabKeys(d,1000);if(!keys||fault)return NO;
 *bucket=0;
 for(U i=0;i<keys.count;i++){
 int key=[keys[i]intValue];P b=invoke(d,"get_Item",1,(P[]){&key});if(!b||fault)return NO;
 BOOL present=boolean(invoke(b,"Contains",1,(P[]){&pid}));if(fault)return NO;
 if(place&&key==0)*bucket=b;
 else if(present)return NO;
 }
 return !place||*bucket!=0;
}
/* P18: distinguish read failures from one stale civil-job membership.
 * Only HashSet<int>.Remove(target) / Add(target) are allowed. No office setter,
 * no job rebuild, no edits to other IDs. Full all-bucket snapshots around mutation.
 */
static S revLabJobWhy;
static NSArray *revLabJobRead(int pid,P *dict,P *stale,int *staleKey,BOOL snapshot){
 revLabJobWhy=nil;*dict=field("jobp");*stale=0;*staleKey=-1;
 if(!*dict||fault){revLabJobWhy=@"P18-A：官职字典不存在或读取失败";return nil;}
 int n=val(*dict,"get_Count"),zero=0;
 if(fault||!intClass||n<0||n>1000){revLabJobWhy=@"P18-B：官职字典键数读取失败或超限";return nil;}
 NSMutableArray *keys=[NSMutableArray new],*all=[NSMutableArray new];
 if(n){
 P k=invoke(*dict,"get_Keys",0,0),a=array_new(intClass,n);
 if(!k||!a||fault){revLabJobWhy=@"P18-C：官职字典Keys/数组创建失败";return nil;}
 invoke(k,"CopyTo",2,(P[]){a,&zero});
 int *v=ints(a,n);
 if(!v||fault||val(*dict,"get_Count")!=n||fault){revLabJobWhy=@"P18-D：官职字典Keys.CopyTo/数组回读失败";return nil;}
 for(int i=0;i<n;i++)[keys addObject:@(v[i])];
 }
 int total=0;
 for(U i=0;i<keys.count;i++){
 int key=[keys[i]intValue];P b=invoke(*dict,"get_Item",1,(P[]){&key});
 if(!b||fault){revLabJobWhy=fmt(@"P18-E：官职桶%d读取失败",key);return nil;}
 BOOL has0=boolean(invoke(b,"Contains",1,(P[]){&pid}));
 if(fault){revLabJobWhy=fmt(@"P18-F：官职桶%d Contains(%d) 调用失败",key,pid);return nil;}
 if(has0){
  if(*stale||key<1){revLabJobWhy=fmt(@"P18-G：%d存在多个原官职桶或非法桶%d，禁止修改",pid,key);return nil;}
  *stale=b;*staleKey=key;
 }
 if(!snapshot)continue;
 const char *name=class_get_name(object_get_class(b));
 int count=val(b,"get_Count");
 if(!name||strcmp(name,"HashSet`1")||fault||count<0||count>5000||total+count>20000){
 revLabJobWhy=fmt(@"P18-H：官职桶%d并非已核实HashSet<int>或数量异常",key);return nil;}
 total+=count;NSMutableArray *items=[NSMutableArray new];
 if(count){
 P a=array_new(intClass,count);if(!a||fault){revLabJobWhy=fmt(@"P18-I：桶%d快照数组创建失败",key);return nil;}
 // Explicit CopyTo(T[], int, int): no ambiguous overload by arity.
 invoke(b,"CopyTo",3,(P[]){a,&zero,&count});int *v=ints(a,count);
 if(!v||fault||val(b,"get_Count")!=count||fault){revLabJobWhy=fmt(@"P18-J：桶%d完整快照CopyTo/回读失败",key);return nil;}
 for(int j=0;j<count;j++){
 NSNumber *x=@(v[j]);if(v[j]<=0||[items containsObject:x]){revLabJobWhy=fmt(@"P18-K：桶%d含无效或重复成员",key);return nil;}[items addObject:x];
 }
 }
 if([items containsObject:@(pid)]!=has0){revLabJobWhy=fmt(@"P18-L：桶%d Contains与快照不一致",key);return nil;}
 [all addObject:@[@(key),items]];
 }
 if(val(*dict,"get_Count")!=n||fault){revLabJobWhy=@"P18-M：扫描期间官职字典变化";return nil;}
 return all;
}
static NSArray *revLabJobExpected(NSArray *before,int key,int pid){
 NSMutableArray *a=[NSMutableArray new];BOOL removed=NO;
 for(U i=0;i<before.count;i++){
 NSArray *entry=before[i];if([entry[0]intValue]!=key){[a addObject:entry];continue;}
 NSMutableArray *items=[NSMutableArray new];NSArray *old=entry[1];
 for(U j=0;j<old.count;j++){
 if([old[j]intValue]==pid){if(removed)return nil;removed=YES;continue;}
 [items addObject:old[j]];
 }[a addObject:@[@(key),items]];
 }
 return removed?a:nil;
}
static BOOL revLabJobMatch(int pid,P d,P b,int key,NSArray *want,BOOL present){
 P actual=0,hit=0;int k=-1;NSArray *now=revLabJobRead(pid,&actual,&hit,&k,YES);
 if(!now||fault||actual!=d||![now isEqual:want]||(present?(hit!=b||k!=key):hit!=0))return NO;
 return invoke(d,"get_Item",1,(P[]){&key})==b&&!fault;
}
static BOOL revLabJobUndo(int pid,P d,P b,int key,NSArray *before,NSArray *after){
 fault=0;if(revLabJobMatch(pid,d,b,key,before,YES))return YES;
 fault=0;if(!revLabJobMatch(pid,d,b,key,after,NO))return NO;
 BOOL added=boolean(invoke(b,"Add",1,(P[]){&pid}));
 return added&&!fault&&revLabJobMatch(pid,d,b,key,before,YES);
}

// Native cmarry D9D9C4 uses rank19 once ranks2–5 are occupied; DB00 assigns only the entrant's par to the ruler.
static BOOL revNoble(P p){
 if(!p||boolean(invoke(p,"get_leave",0,0))||val(p,"get_pjob")!=19||val(p,"get_job")!=0||val(p,"get_jobl")!=0||val(p,"get_tempjob")!=-1||val(p,"get_pos")!=0||val(p,"get_waitm")!=0||val(p,"get_par0")!=-1||fault)return NO;
 int e=king();if(e<=0||val(p,"get_par")!=e||!person(e)||!boolean(invoke(p,"ishougong",0,0))||fault)return NO;
 P flags=dataOf(p,"flags");if(!flags||fault)return NO;
 for(int f=26;f<=27;f++)if(boolean(invoke(flags,"Contains",1,(P[]){&f}))||fault)return NO;
 return !fault;
}
// Native king is jobp[1], and cpjobnum ignores pjob < 1. Preserve the actual
// non-palace pjob value; require original civil grade, verified vacancy, and no competing ID.
static BOOL revCivilLegal(P p,int pid){
 if(!p||pid<=0||pid==king()||fault)return NO;
 int j=val(p,"get_job"),jl=val(p,"get_jobl"),pj=val(p,"get_pjob");
 if(j<=1||jl<1||jl>5||(pj!=-1&&pj!=0)||val(p,"get_tempjob")!=-1||val(p,"get_pos")!=0||fault||!job(j).length)return NO;
 int grade=integer(call(dns,0,"getjobl",1,(P[]){&j}));
 if(fault||grade!=jl)return NO;
 P d=field("persons");NSArray *keys=revLabKeys(d,5000);if(!keys||fault)return NO;
 for(U i=0;i<keys.count;i++){
  int k=[keys[i]intValue];if(k==pid)continue;
  P q=revivalRaw(k);if(!q||fault)return NO;
  int qj=val(q,"get_job");BOOL qlive=boolean(invoke(q,"get_live",0,0)),qleave=boolean(invoke(q,"get_leave",0,0));
  if(fault)return NO;
  // Reserve even a living leave/returning holder; never assume a vacancy from an index alone.
  if(qj==j&&(qlive||qleave))return NO;
 }
 return field("persons")==d&&val(d,"get_Count")==keys.count&&!fault;
}
// A pregnancy record belongs to the carrier, not the other parent. No setters/clearpreg.
// A singleton native phase and authentic other parent's existing ID are necessary.
static BOOL revPregLegal(P p,int pid){
 int other=val(p,"get_pregnancyOtherParentId"),n=0;BOOL cool=NO,tag=has(p,18);P f=dataOf(p,"flags");
 if(!f||fault)return NO;
 for(int k=10;k<=20;k++){
   BOOL mark=boolean(invoke(f,"Contains",1,(P[]){&k}));if(fault)return NO;
   if(mark){if(k==20)cool=YES;else n++;}
 }
 if(!n&&!tag&&other==-1)return YES;
 if(n!=1||cool||other<=0||other==pid)return NO;
 P q=revivalRaw(other);if(!q||person(other)!=q||!alive(other)||fault)return NO;
 int qage=val(q,"get_age"),sex=val(p,"get_sex"),qsex=val(q,"get_sex");
 if(fault||qage<18||sex<3||sex>4||qsex<3||qsex>4)return NO;
 // Native checkpreg(1) covers all phases10..19 and tag18. No reconstruction of pregnancy.
 int strict=1;
 return boolean(invoke(p,"checkpreg",1,(P[]){&strict}))&&!fault;
}
static S revLabWhy;
static NSArray *revLabRelations(int pid,P target,int *stalePar){
 if(stalePar)*stalePar=-1;BOOL stale=NO;
 revLabWhy=@"REV-P23-A 父母记录缺失或自相矛盾";
 int fa=val(target,"get_fa"),mo=val(target,"get_mo"),par=val(target,"get_par");
 if(fault||fa==pid||mo==pid||par==pid||(fa>0&&fa==mo))return nil;
 if(fa>0&&!revivalRaw(fa))return nil;if(mo>0&&!revivalRaw(mo))return nil;
 revLabWhy=@"REV-P23-B 配偶记录不存在、尚有婚约或无法确认有效/失效关系";
 BOOL royal=val(target,"get_pjob")==19&&revNoble(target);if(fault)return nil;
 if(par>0){
   P q=revivalRaw(par);if(!q||fault)return nil;
   int back=val(q,"get_par"),qw=val(q,"get_waitm");if(fault||qw!=0)return nil;
   BOOL cv=boolean(call(dns,0,"checklive0",1,(P[]){&par}));if(fault)return nil;
   if(royal){
     if(!cv||par!=king()||person(par)!=q||fault)return nil;
     // The monarch may have a different primary spouse. Do not change that pointer or any other marriage.
     if(back>0&&back!=pid){P primary=revivalRaw(back);if(!primary||val(primary,"get_par")!=par||val(primary,"get_waitm")!=0||fault)return nil;
       if(!person(back)&&deceased(back)!=primary)return nil;if(fault)return nil;}
   }else if(back==pid){
     // Native canmarry checks checklive0 and permits widowhood. Preserve the existing historical pointer; never recreate a marriage.
     if(cv){if(person(par)!=q||fault)return nil;}
     else if(deceased(par)!=q||alive(par)||fault)return nil;
   }else{
     // Only establish a stale, one-sided old pointer when the former spouse has a positively verified living reciprocal NEW marriage.
     if(!cv||person(par)!=q||back<=0||back==par||back==pid||fault)return nil;
     P other=person(back);if(!other||val(other,"get_par")!=par||val(other,"get_waitm")!=0||!boolean(call(dns,0,"checklive0",1,(P[]){&back}))||fault)return nil;
     stale=YES;
   }
 }
 revLabWhy=@"REV-P23-C 人物索引无法完整读取";
 P d=field("persons");NSArray *keys=revLabKeys(d,5000);if(!keys||fault)return nil;
 NSMutableArray *r=[NSMutableArray new];BOOL found=NO;
 for(U i=0;i<keys.count;i++){
 int k=[keys[i]intValue];P q=revivalRaw(k);if(!q||fault)return nil;
 if(k==pid){found=q==target;continue;}
 int f=val(q,"get_fa"),m=val(q,"get_mo"),sp=val(q,"get_par"),wait=val(q,"get_waitm"),old=val(q,"get_par0");
 int j=val(q,"get_job"),jl=val(q,"get_jobl"),pj=val(q,"get_pjob"),pos=val(q,"get_pos");
 int live0=boolean(invoke(q,"get_live",0,0)),dead0=val(q,"get_deadyear");
 BOOL child=(f==pid||m==pid);
 if(fault||(sp==pid&&(k!=par||stale))||(k==par&&!stale&&!royal&&sp!=pid)||(child&&f==m)){revLabWhy=fmt(@"REV-P23-D 人物 #%d 的婚配或亲属记录异常",k);return nil;}
 if(child){int other=f==pid?m:f;if(other==k||other==pid||(other>0&&!revivalRaw(other))||fault){revLabWhy=fmt(@"REV-P23-E 子女 #%d 的另一位家长记录异常",k);return nil;}}
 [r addObject:fmt(@"%d:%d:%d:%d:%d:%d:%d:%d:%d:%d:%d:%d",k,f,m,sp,wait,old,j,jl,pj,pos,live0,dead0)];
 }
 if(found&&!fault&&stale&&stalePar)*stalePar=par;
 return found&&!fault?r:nil;
}

static BOOL revLabMatch(P list,NSArray *want,int pid);
static BOOL revLabRestoreList(P list,NSArray *orig,int pid,int hits);
typedef struct {P dict;int old,count,missing;} PlaceFix;
static __attribute__((noinline)) int placePlan(int live,int here,int elsewhere,int missing){
 if((unsigned)live>1||(unsigned)here>1||(unsigned)elsewhere>1||(missing&&here))return -1;
 return (!live)|((!here)<<1)|(elsewhere<<2)|(missing<<3);
}
static NSMutableDictionary *placeSnapshot(P d,P list,int pid,PlaceFix *out,P *zeroList,NSMutableDictionary *links,BOOL capture){
 PlaceFix x={.dict=d,.missing=1};*zeroList=0;
 NSArray *keys=d?revLabKeys(d,4096):nil;
 if(!keys||!list||fault||strcmp(class_get_name(object_get_class(list)),"List`1")){revLabWhy=@"REV-P20-A 地点索引读取失败";return nil;}
 NSMutableDictionary *all=[NSMutableDictionary new],*seen=[NSMutableDictionary new];int total=0;
 keys=[keys sortedArrayUsingSelector:@selector(compare:)];
 // Location zero wins even when a second map key refers to the same List.
 for(int pass=0;pass<2;pass++)for(U i=0;i<keys.count;i++){
  int key=[keys[i]intValue];if((key!=0)!=pass)continue;
  P b=invoke(d,"get_Item",1,(P[]){&key});
  if(!b||fault||b==list||object_get_class(b)!=object_get_class(list)){
   revLabWhy=fmt(@"REV-P20-B 地点 %d 的名单类型或引用异常",key);return nil;}
  NSNumber *ref=@((U)b);
  if(capture)links[@(key)]=ref;
  else if((key||links[@0])&&![ref isEqual:links[@(key)]]){revLabWhy=fmt(@"REV-P20-K 地点 %d 在核对期间更换了名单",key);return nil;}
  if(seen[ref])continue;
  seen[ref]=@(key);
  int n=0;NSArray *ids0=revLabList(b,pid,&n);
  if(!ids0||fault||(total+=(int)ids0.count)>40000){revLabWhy=fmt(@"REV-P20-C 地点 %d 成员读取失败",key);return nil;}
  all[@(key)]=ids0;
  if(key==0){*zeroList=b;x.missing=0;x.count=n;}
  else x.old+=n;
 }
 if(keys.count!=links.allKeys.count+(!x.missing&&!links[@0]?1:0)){revLabWhy=@"REV-P20-L 地点数量变化";return nil;}
 if(field("posperson")!=d||fault||val(d,"get_Count")!=(int)keys.count||fault){
  revLabWhy=@"REV-P20-E 地点索引已变化";return nil;}
 *out=x;return all;
}
static BOOL placeMethods(P list,PlaceFix f){
 P c=object_get_class(list),d=object_get_class(f.dict);
 return c&&d&&class_get_method_from_name(c,"Add",1)&&class_get_method_from_name(c,"RemoveAt",1)&&
 (!(f.old||f.count>1)||class_get_method_from_name(c,"Insert",2))&&
 (!f.missing||(class_get_method_from_name(c,".ctor",0)&&class_get_method_from_name(d,"Add",2)&&class_get_method_from_name(d,"Remove",1)));
}
static BOOL placeIdentity(PlaceFix f,P place){
 if(!f.dict||field("posperson")!=f.dict||fault)return NO;

 int z=0;BOOL present=boolean(invoke(f.dict,"ContainsKey",1,(P[]){&z}));
 if(fault)return NO;
 if(!present)return f.missing;
 return place&&invoke(f.dict,"get_Item",1,(P[]){&z})==place&&!fault;
}
static BOOL placeAddZero(PlaceFix f,P list,P *place){
 if(!f.missing)return *place!=0;
 int z=0;
 if(!placeIdentity(f,0))return NO;
 P c=object_get_class(list),b=object_new(c);if(!b||fault)return NO;
 invoke(b,".ctor",0,0);if(fault||val(b,"get_Count")||fault)return NO;
 *place=b;invoke(f.dict,"Add",2,(P[]){&z,b});
 return !fault&&invoke(f.dict,"get_Item",1,(P[]){&z})==b&&!fault;
}
// Remove only target occurrences, in reverse order, preserving the first at home.
static __attribute__((noinline)) int keepForLocation(int key,int hits){
 return key==0&&hits>0?1:0;
}
static NSArray *placeKept(NSArray *source,int pid,int keep){
 NSMutableArray *a=[NSMutableArray new];
 for(U i=0;i<source.count;i++){
  if([source[i]intValue]==pid){if(!keep)continue;keep--;}
  [a addObject:source[i]];
 }
 return a;
}
static P locationList(PlaceFix f,int key,P live){
 P l=invoke(f.dict,"get_Item",1,(P[]){&key});
 if(!l||l==live||fault||object_get_class(l)!=object_get_class(live))return 0;
 return l;
}
static BOOL trimMembership(P l,NSArray *a,NSArray *want,int pid){
 if(!l||!revLabMatch(l,a,pid)||want.count>a.count)return NO;
 int left=(int)(a.count-want.count);
 for(int j=(int)a.count-1;j>=0&&left;j--){
  if([a[j]intValue]!=pid)continue;
  if(rel(l,"get_Item",j)!=pid||fault)return NO;
  invoke(l,"RemoveAt",1,(P[]){&j});if(fault)return NO;left--;
 }
 return !left&&revLabMatch(l,want,pid);
}
static BOOL cleanPlaces(PlaceFix f,P live,int pid,NSMutableDictionary *prior,NSMutableDictionary *expected,NSMutableDictionary *links){
 NSArray *keys=prior.allKeys;
 for(U i=0;i<keys.count;i++){
  int key=[keys[i]intValue];NSArray *a=prior[keys[i]],*want=expected[keys[i]];
  if(a.count<=want.count)continue;
  P l=locationList(f,key,live);
  if(!l||![links[@(key)]isEqual:@((U)l)]||!trimMembership(l,a,want,pid))return NO;
 }
 return !fault;
}
static BOOL undoLocation(P l,NSArray *orig,int pid,int key){
 fault=0;int hits=0;NSArray *now=revLabList(l,pid,&hits);
 if(!now||fault)return NO;
 if([orig isEqual:now])return YES;
 if(!key&&![orig containsObject:@(pid)])return revLabRestoreList(l,orig,pid,0);
 if(now.count>=orig.count||hits<keepForLocation(key,[orig containsObject:@(pid)])||![now isEqual:placeKept(orig,pid,hits)])return NO;
 for(int j=0;j<(int)orig.count;j++){
  if([orig[j]intValue]!=pid)continue;
  if(hits){hits--;continue;}
  invoke(l,"Insert",2,(P[]){&j,&pid});if(fault)return NO;
 }
 return revLabMatch(l,orig,pid);
}
static BOOL placeUndo(PlaceFix f,P place,P list,int pid,NSMutableDictionary *prior,NSMutableDictionary *links){
 fault=0;if(!placeIdentity(f,place))return NO;
 NSArray *keys=prior.allKeys;BOOL ok=YES;
 for(U i=0;i<keys.count;i++){
  int key=[keys[i]intValue];NSArray *src=prior[keys[i]];
  if(key&&![src containsObject:@(pid)])continue;
  fault=0;P l=locationList(f,key,list);
  if(!l||![links[@(key)]isEqual:@((U)l)]||!undoLocation(l,src,pid,key)||fault)ok=NO;
 }
 int z=0;fault=0;
 if(f.missing&&boolean(invoke(f.dict,"ContainsKey",1,(P[]){&z}))){
  if(fault||!revLabRestoreList(place,@[],pid,0)||!boolean(invoke(f.dict,"Remove",1,(P[]){&z}))||fault)return NO;
 }
 PlaceFix probe={0};P zero=0;
 return ok&&!fault&&[placeSnapshot(f.dict,list,pid,&probe,&zero,links,NO)isEqual:prior]&&!fault;
}

typedef struct {P root,p,list,place,jobDict,jobSet;int pid,e,y,m,dead,oc,hits,jobKey;U run;PlaceFix loc;int stalePar;BOOL civil;int deathKind;} RevLabState;

static NSArray *officerMembers(P set){
 if(!set||fault||field("allofficer")!=set||fault)return nil;
 const char *c=class_get_name(object_get_class(set));if(!c||strcmp(c,"HashSet`1"))return nil;
 int n=val(set,"get_Count"),z=0;
 if(n<0||n>5000||fault||!intClass)return nil;
 if(!n)return @[];
 P a=array_new(intClass,n);if(!a||fault)return nil;
 invoke(set,"CopyTo",3,(P[]){a,&z,&n});int *raw=ints(a,n);
 if(!raw||fault||val(set,"get_Count")!=n||fault)return nil;
 NSMutableArray *v=[NSMutableArray new];
 for(int i=0;i<n;i++)[v addObject:@(raw[i])];
 return [v sortedArrayUsingSelector:@selector(compare:)];
}
static BOOL officerUndo(P set,int pid,NSArray *before,NSArray *after){
 fault=0;NSArray *actual=officerMembers(set);
 if([actual isEqual:before])return YES;
 if(![actual isEqual:after]||fault)return NO;
 return boolean(invoke(set,[before containsObject:@(pid)]?"Add":"Remove",1,(P[]){&pid}))&&!fault&&[officerMembers(set)isEqual:before]&&!fault;
}

// Read the exact native global list without calling history rendering or writing.
static NSArray *revDeathGlobal(int pid,int year){
 P list=field("allhistory");if(!list||fault)return nil;
 int count=val(list,"get_Count");if(fault||count<0||count>8192)return nil;
 // Use only the existing bounded accessor/copy path. Unproved large-list direct access is refused.
 NSArray *rows=slotReportRows(list);if(!rows||rows.count!=(U)count||fault)return nil;
 NSMutableArray *matches=[NSMutableArray new];
 for(U i=0;i<rows.count;i++){NSData *d=rows[i];if(d.length<16||d.length%4)return nil;const int *v=d.bytes;if(v[0]==pid&&v[1]==year)[matches addObject:d];}
 if(field("allhistory")!=list||fault||![slotReportRows(list)isEqual:rows]||field("allhistory")!=list||val(list,"get_Count")!=count||fault)return nil;
 return @[@((U)list),@0,@(count),@0,matches];
}
// Returns -2 for conflicting/malformed terminal evidence, -1 for genuinely unknown,
// 0 ordinary, 1 documented execution. Never infer a death reason from absence.
static int revDeathRowsKind(NSArray *rows,int pid,int year){
 int mask=0,lastMonth=0;BOOL unresolved=NO;
 for(U i=0;i<rows.count;i++){
  NSData *d=rows[i];const int *v=d.bytes;U n=d.length/4;if(n<4)return -2;
  if(v[0]!=pid||v[1]!=year)continue;if(v[2]<1||v[2]>12)return -2;
  int k=v[3],candidate=-3;
  if(k==97)candidate=(n==5&&v[4]==pid)?1:-2;
  if(k==332)candidate=(n==6&&v[5]==pid)?1:-2;
  if(k==589)candidate=-1;
  if(k==227||k==228||k==229||k==230||k==369||k==380||k==309||k==400||k==394)
   candidate=(n==6&&v[5]==pid)?0:-2;
  if(k==350||k==352||k==364||k==361||k==355||k==381)candidate=(n==7&&v[5]==pid)?0:-2;
  if(k==124&&n==10&&v[9]==3)candidate=v[5]==pid?0:-2;
  if(k==175&&n==10&&v[9]==6)candidate=v[5]==pid?0:-2;
  if(k==603&&n==8&&v[7]==2)candidate=v[5]==pid?0:-2;
  if(candidate==-3)continue;
  if(candidate==-2||v[2]<lastMonth)return -2;
  lastMonth=v[2];if(candidate==-1)unresolved=YES;else mask|=1<<candidate;
 }
 if(mask==3||(mask&&unresolved))return -2;
 return mask==1?0:mask==2?1:unresolved?-4:-1;
}
static NSArray *revDeathAudit(P p,int pid,int year){
 if(!p||pid<=0||year<=0||fault)return nil;
 P root=field("root0");U run=campaign;S branch=privateGeneration?:@"";int emperor=king();
 if(!root||!run||emperor<=0||pid==emperor||revivalRaw(pid)!=p||fault)return nil;
 int worldYear=val(root,"get_year"),worldMonth=val(root,"get_month");if(fault||worldYear<=0||worldMonth<1||worldMonth>12)return nil;
 P cls=object_get_class(p),f=cls?class_get_field_from_name(cls,"history"):0,local=0,again=0;
 if(!f||fault)return nil;field_get_value(p,f,&local);
 // A verified empty/absent original list is missing evidence, not a read failure.
 NSArray *personal=local?slotReportRows(local):@[],*global=revDeathGlobal(pid,year);
 field_get_value(p,f,&again);
 if(!personal||!global||fault||again!=local||(local&&![slotReportRows(local)isEqual:personal])||fault)return nil;
 // Copied personal records must belong to the selected identity; an unverifiable owner is not merely unknown cause.
 for(U i=0;i<personal.count;i++){NSData *d=personal[i];if(d.length<16||d.length%4)return nil;const int *v=d.bytes;if(v[0]!=pid)return nil;}
 if(revivalRaw(pid)!=p||field("root0")!=root||campaign!=run||![(privateGeneration?:@"")isEqual:branch]||king()!=emperor||val(root,"get_year")!=worldYear||val(root,"get_month")!=worldMonth||fault)return nil;
 int a=revDeathRowsKind(personal,pid,year),b=revDeathRowsKind(global[4],pid,year);
 if(a==-2||b==-2||(a>=0&&b>=0&&a!=b)||((a==-4||b==-4)&&(a>=0||b>=0)))a=-2;
 else if(a==-4||b==-4)a=-1;else if(a<0)a=b;
 return !fault?@[@(a),@(pid),@(year),@((U)p),@((U)local),personal,global,@[@((U)root),@(run),branch,@(emperor),@(worldYear),@(worldMonth)]]:nil;
}
static int revDeathResolve(NSArray *audit,int choice){
 if(!audit||audit.count!=8)return -2;
 int kind=[audit[0]intValue];
 if(kind==0||kind==1)return choice==kind?kind:-2;
 if(kind==-1&&(choice==0||choice==1))return choice;
 return -2;
}
static NSData *revCrimeRead(P p,P *ref){
 P a=dataOf(p,"ni");int *v=ints(a,53);if(!v||array_length(a)!=53||fault||v[16]!=val(p,"get_jobl")||v[17]!=val(p,"get_job")||v[18]!=val(p,"get_pjob")||v[32]!=val(p,"get_deadyear")||fault)return nil;
 if(ref)*ref=a;return [NSData dataWithBytes:v length:53*sizeof(int)];
}
static NSData *revCrimeExpected(NSData *before,BOOL living){
 if(before.length!=53*sizeof(int))return nil;int v[53];memcpy(v,before.bytes,sizeof(v));v[16]=0;v[17]=0;v[18]=-1;if(living)v[32]=-1;return [NSData dataWithBytes:v length:sizeof(v)];
}
static BOOL revCrimeChange(P p,P ref,NSData *before,NSData *after){
 P current=0;NSData *actual=revCrimeRead(p,&current);if(current!=ref||!actual||fault)return NO;
 if([actual isEqual:after])return YES;
 if(![actual isEqual:before])return NO;
 int *v=ints(ref,53);const int *want=after.bytes;if(!v||!want||array_length(ref)!=53||fault)return NO;
 v[16]=want[16];v[17]=want[17];v[18]=want[18];
 return [revCrimeRead(p,&current)isEqual:after]&&current==ref&&!fault;
}
// The native Canvas/apply is shared by people and petitions. Verify exact people back delegate.
static BOOL revFuneralPeopleOwner(P r,P page){
 P tr=page?invoke(page,"get_transform",0,0):0,back=tr?component(childObj(tr,"bts/backbt"),"Button"):0;
 if(!r||!back||fault)return NO;
 P e=invoke(back,"get_onClick",0,0),base=startTraceCore("UnityEngine.Events","UnityEventBase"),cls=startTraceCore("UnityEngine.Events","InvokableCallList");
 if(!e||!base||!cls||fault)return NO;
 P calls=startTraceField(base,e,"m_Calls"),runtime=startTraceField(cls,calls,"m_RuntimeCalls");
 if(!runtime||val(runtime,"get_Count")!=1||fault)return NO;
 int index=0;P one=invoke(runtime,"get_Item",1,(P[]){&index});
 if(!one||fault||strcmp(class_get_name(object_get_class(one)),"InvokableCall"))return NO;
 P dg=dataOf(one,"Delegate");if(!dg||fault||invoke(dg,"get_Target",0,0)!=r||fault)return NO;
 const char *expected="<showpeople>b__209_0";P method=class_get_method_from_name(object_get_class(r),expected,0);
 if(!method||fault)return NO;
 P f=class_get_field_from_name(object_get_class(dg),"method"),actual=0;
 if(f)field_get_value(dg,f,&actual);if(fault)return NO;
 if(actual==method)return YES;
 P reflected=invoke(dg,"get_Method",0,0);
 S name=reflected?asText(invoke(reflected,"get_Name",0,0)):nil;
 return !fault&&[name isEqual:fmt(@"%s",expected)];
}
static BOOL revFuneralPageClear(P root,int pid){
 P tr=root?invoke(root,"get_transform",0,0):0;if(!tr||fault)return NO;
 P a=childObj(tr,"apply"),d=childObj(tr,"applydetail");
 if(!a||!d||fault||bdMailActive(d)||fault)return NO;
 if(bdMailActive(a)&&!revFuneralPeopleOwner(root,a))return NO;
 if(fault)return NO;
 P info=find("Canvas1/info");return !fault&&(!info||infoID(root)==pid)&&!fault;
}
static BOOL revFuneralRefreshInfo(P root,P target,int pid,P originalInfo){
 if(!originalInfo)return YES;
 if(!root||!target||!permit()||field("root0")!=root||infoID(root)!=pid||find("Canvas1/info")!=originalInfo||person(pid)!=target||fault)return NO;
 invoke(root,"showinfo",1,(P[]){&pid});
 if(fault||infoID(root)!=pid||find("Canvas1/info")!=originalInfo||person(pid)!=target||val(target,"get_deadyear")!=-1||fault)return NO;
 P tr=invoke(originalInfo,"get_transform",0,0),status=tr?childObj(tr,"bg/content/text0/text0"):0,star=tr?childObj(tr,"bg/content/text0/starbt"):0;
 if(!status||!star||fault)return NO;
 return !bdMailActive(status)&&bdMailActive(star)&&!fault;
}
static BOOL revLabReject(S reason){revLabWhy=reason;return NO;}
static BOOL revLabPre(int pid,int choice,NSArray *expectedAudit,RevLabState *s,NSArray *__strong *ls,NSArray *__strong *ps,NSArray *__strong *rs,NSArray *__strong *jobs,NSMutableDictionary *__strong *spots,NSMutableDictionary *links,P *officers,NSArray *__strong *members){
 revLabWhy=nil;*jobs=nil;
 if(!prodTrialStartAllowed())return revLabReject(@"REV-P01：存档状态异常或上次操作中断");
 if(revLabPoisoned)return revLabReject(@"REV-P02：本次运行有未核实的回退");
 if(slotLabArm||slotLabLoading||slotLabStageBlocked||startWearInFlight())return revLabReject(@"REV-P03：存档或创角衣饰操作仍在进行/恢复未确认");
 P r=permit();if(!r||fault)return revLabReject(@"REV-P04：游戏未就绪或正在结算/保存");
 if(!revFuneralPageClear(r,pid))return revLabReject(@"REV-F06：原生批奏/葬礼详情仍打开、人物详情非本目标或页面归属未核实。请退出批奏或选择目标人物后再操作。");
 P p=deceased(pid);if(!p||fault)return revLabReject(@"REV-P05：已故对象不存在或死亡状态不完整");
 int age=val(p,"get_age"),job=val(p,"get_job"),jl=val(p,"get_jobl"),pj=val(p,"get_pjob"),temp=val(p,"get_tempjob"),pos=val(p,"get_pos"),wait=val(p,"get_waitm"),old=val(p,"get_par0");
 if(fault)return revLabReject(@"REV-P06：人物字段读取失败");
 NSMutableArray *problems=[NSMutableArray new];
 if(age<18){[problems addObject:fmt(@"REV-P07：当前仅支持成年NPC（年龄%d）",age)];fault=0;}
 NSArray *audit=revDeathAudit(p,pid,val(p,"get_deadyear"));
 int deathKind=revDeathResolve(audit,choice);
 if(fault||!audit||![audit isEqual:expectedAudit]||deathKind<0){fault=0;return revLabReject(@"REV-P27：本人/全局死因记录未稳定核实或已变化，未修改。");}
 BOOL criminal=deathKind==1;
 BOOL noble=!criminal&&pj==19&&revNoble(p);if(fault)noble=NO;
 BOOL civil=!criminal&&revCivilLegal(p,pid);if(fault)civil=NO;
 BOOL crimeLegal=criminal&&(pj==0||pj==-1)&&temp==-1&&((job==0&&jl==0)||(job>1&&jl>=1&&jl<=5&&revCrimeRead(p,0)!=nil));if(fault){crimeLegal=NO;fault=0;}
 if(criminal&&!crimeLegal)[problems addObject:@"REV-P27-C：处刑前身份未核实，暂不恢复或更改。"];
 if((job!=0||jl!=0||pj!=-1||temp!=-1)&&!noble&&!civil&&!crimeLegal){[problems addObject:fmt(@"REV-P08：原职位/身份（job=%d jobl=%d pjob=%d %@ tempjob=%d）未能确认无冲突恢复；仅支持核实原位空缺且原生品阶一致的官员及已核实同一女帝归属的贵君19，不抢现任或猜测原位。",job,jl,pj,pjob(pj),temp)];fault=0;}
 if(pos!=0){[problems addObject:fmt(@"REV-P09：当前地点%d不是已核实的地点0",pos)];fault=0;}
 if(wait!=0||old!=-1){[problems addObject:fmt(@"REV-P10：婚约/旧配偶状态待核实（wait=%d par0=%d）",wait,old)];fault=0;}
 BOOL pregOK=revPregLegal(p,pid);if(fault){pregOK=NO;fault=0;}
 if(!pregOK){[problems addObject:@"REV-P11：孕育另一方原记录或原孕育状态无法确认，保持原记录"];fault=0;}
 if(alive(pid)||fault){[problems addObject:@"REV-P12：原生存活判断不一致或无法读取"];fault=0;}
 int flag73=73;P flags=dataOf(p,"flags");
 if(!flags||fault){[problems addObject:@"REV-P13：无法读取原生状态集合"];fault=0;}
 if(flags&&(boolean(invoke(flags,"Contains",1,(P[]){&flag73}))||fault)){[problems addObject:@"REV-P14：返乡旗标73存在或无法核实"];fault=0;}
 // Birthend adds flag20 AFTER delivery and clears pregnancyOtherParentId; leave the postpartum cooldown untouched.
 // Original daily settlement removes it. Any stage 10–19 or pregnancy tag18 still fails closed.
 for(int phase=10;flags&&phase<=20;phase++){
   BOOL marked=boolean(invoke(flags,"Contains",1,(P[]){&phase}));
   if(fault||(phase<20&&marked&&!pregOK)){[problems addObject:fmt(@"REV-P15：孕期阶段%d存在或无法核实",phase)];fault=0;}
 }
 if((has(p,18)&&!pregOK)||fault){[problems addObject:@"REV-P15-T：怀孕特质18与原孕育记录不一致或无法核实"];fault=0;}
 if(!boolean(invoke(field("personsface"),"ContainsKey",1,(P[]){&pid}))||fault){[problems addObject:@"REV-P16：头像原生记录缺失或无法核实"];fault=0;}
 if(boolean(invoke(field("deadpersonstring"),"ContainsKey",1,(P[]){&pid}))||fault){[problems addObject:@"REV-P17：死档待写入队列仍包含该人或读取失败"];fault=0;}
 P none=0,place=0,list=field("liveperson");
 P jobDict=0,jobSet=0;int jobKey=-1;
 if(!revLabJobRead(pid,&jobDict,&jobSet,&jobKey,NO)||fault){[problems addObject:revLabJobWhy?:@"REV-P18：官职索引扫描失败"];fault=0;}
 else if(jobSet){
 P d2=0,b2=0;int key2=-1;*jobs=revLabJobRead(pid,&d2,&b2,&key2,YES);
 if(!*jobs||fault||d2!=jobDict||b2!=jobSet||key2!=jobKey){[problems addObject:revLabJobWhy?:@"REV-P18：原官职名单清理发生变化，未修改"];fault=0;}
 }
 if(civil){
  P d2=0,b2=0;int k2=-1;*jobs=revLabJobRead(pid,&d2,&b2,&k2,YES);
  int key=job;P bucket=invoke(jobDict,"get_Item",1,(P[]){&key});
  if(!*jobs||!bucket||d2!=jobDict||fault||(b2&&(b2!=bucket||k2!=job))||
     val(bucket,"get_Count")!=(b2?1:0)||fault||
     !class_get_method_from_name(object_get_class(bucket),"Add",1)||!class_get_method_from_name(object_get_class(bucket),"Remove",1)){
    [problems addObject:@"REV-P18-CIV：原官位桶缺失、非空或存在其他残余，未修改"];fault=0;
  }else {jobSet=bucket;jobKey=job;}
 }
 if(!revLabIndex("pjobp",pid,NO,&none)||fault){[problems addObject:@"REV-P19：原宫职索引仍有此人或读取失败"];fault=0;}
 PlaceFix loc={0};
 *spots=placeSnapshot(field("posperson"),list,pid,&loc,&place,links,YES);
 if(!*spots||fault){[problems addObject:revLabWhy?:@"REV-P20 地点核验未完成"];fault=0;}
 int a=0;*ls=revLabList(list,pid,&a);*ps=(*spots)[@0]?:@[];
 if(!*ls||fault){[problems addObject:@"REV-P21 在世名单无法读取"];fault=0;}
 if((a>1&&!class_get_method_from_name(object_get_class(list),"Insert",2))||placePlan(a!=0,loc.count!=0,loc.old!=0,loc.missing)<0){[problems addObject:@"REV-P22 在世或地点名单重复"];fault=0;}
 if(*spots&&list&&!placeMethods(list,loc)){[problems addObject:@"REV-P20-F 地点名单缺少可回退的方法"];fault=0;}
 int stalePar=-1;*rs=revLabRelations(pid,p,&stalePar);if(!*rs||fault){[problems addObject:revLabWhy?:@"REV-P23：父母、当前配偶、子女或其他人物记录未能完整核实"];fault=0;}
 if(stalePar>0)[problems addObject:@"REV-P23-P：原婚配指针已失效，保留原状态且未修改，请先核实关系冲突"];
 *officers=field("allofficer");*members=officerMembers(*officers);
 if(!*members||fault||(*officers==jobSet)||
   ((civil||[*members containsObject:@(pid)])&&(!class_get_method_from_name(object_get_class(*officers),"Remove",1)||!class_get_method_from_name(object_get_class(*officers),"Add",1)))){
  [problems addObject:@"REV-P26 官员总名单未能核实，未改动"];fault=0;
 }
 if(problems.count)return revLabReject([problems componentsJoinedByString:@"\n"]);
 *s=(RevLabState){r,p,list,place,jobDict,jobSet,pid,king(),val(r,"get_year"),val(r,"get_month"),val(p,"get_deadyear"),boolean(invoke(p,"get_oc",0,0)),a,jobKey,campaign,loc,stalePar,civil,deathKind};
 if(fault||s->dead<=0||s->e==pid||s->e<=0)return revLabReject(@"REV-P24：存档主控、时间或卒年未核实");
 return YES;
}
static NSArray *revLabExpected(NSArray *orig,int pid,int old){
 if(old)return orig;NSMutableArray *a=[NSMutableArray arrayWithArray:orig];[a addObject:@(pid)];return a;
}
static BOOL revLabMatch(P list,NSArray *want,int pid){
 int n=0;NSArray *actual=revLabList(list,pid,&n);return actual&&[actual isEqual:want]&&!fault;
}
static BOOL revLabRestoreList(P list,NSArray *orig,int pid,int hits){
 fault=0;if(revLabMatch(list,orig,pid))return YES;
 fault=0;if(hits||!revLabMatch(list,revLabExpected(orig,pid,0),pid))return NO;
 int at=(int)orig.count;invoke(list,"RemoveAt",1,(P[]){&at});
 return !fault&&revLabMatch(list,orig,pid);
}
// Read every pjobp bucket and its stable reference. Native cpjobnum uses Dictionary<int,List<int>>.
// Only rank19 can be changed; never invoke cpjobnum (it rewrites others' fields).
static NSMutableDictionary *nobleSnapshot(P d,P live,int pid,NSMutableDictionary *refs,BOOL capture,P newBucket,P *bucket){
 *bucket=0;if(!d||field("pjobp")!=d||!live||fault)return nil;
 NSArray *keys=revLabKeys(d,1000);if(!keys||fault)return nil;
 NSMutableDictionary *all=[NSMutableDictionary new],*allIDs=[NSMutableDictionary new],*allRefs=[NSMutableDictionary new];int total=0;
 for(U i=0;i<keys.count;i++){
  int k=[keys[i]intValue];NSNumber *key=@(k);if(k<1||all[key])return nil;
  P l=invoke(d,"get_Item",1,(P[]){&k});if(!l||l==live||object_get_class(l)!=object_get_class(live)||fault)return nil;
  NSNumber *ref=@((U)l);if(allRefs[ref])return nil;allRefs[ref]=key;
  if(capture)refs[key]=ref;else if(![refs[key]isEqual:ref]&&!(k==19&&!refs[key]&&newBucket==l))return nil;
  int hits=0;NSArray *rows=revLabList(l,pid,&hits);if(!rows||fault||(total+=(int)rows.count)>40000)return nil;
  for(U j=0;j<rows.count;j++){
   NSNumber *v=rows[j];if(allIDs[v])return nil;allIDs[v]=key;
   if(k==19){P p=person([v intValue]);if(!p||!revNoble(p)||fault)return nil;}
  }
  all[key]=rows;if(k==19)*bucket=l;
 }
 if(!capture&&keys.count!=refs.allKeys.count+(!refs[@19]&&*bucket?1:0))return nil;
 return field("pjobp")==d&&val(d,"get_Count")==keys.count&&!fault?all:nil;
}
static BOOL nobleAdd(P d,P live,int pid,P *bucket,NSMutableDictionary *before,NSMutableDictionary *refs){
 int k=19;P actual=0;
 if(![nobleSnapshot(d,live,pid,refs,NO,0,&actual)isEqual:before]||actual!=*bucket||fault)return NO;
 if(!*bucket){P b=object_new(object_get_class(live));if(!b||fault)return NO;
  invoke(b,".ctor",0,0);if(fault||val(b,"get_Count")!=0||fault)return NO;
  *bucket=b;invoke(d,"Add",2,(P[]){&k,b});if(fault||invoke(d,"get_Item",1,(P[]){&k})!=b||fault)return NO;
 }
 invoke(*bucket,"Add",1,(P[]){&pid});return !fault;
}
static BOOL nobleMatch(P d,P live,int pid,P b,NSMutableDictionary *want,NSMutableDictionary *refs){
 P actual=0;return [nobleSnapshot(d,live,pid,refs,NO,b,&actual)isEqual:want]&&actual==b&&!fault;
}
static BOOL nobleUndo(P d,P live,int pid,P b,NSMutableDictionary *before,NSMutableDictionary *after,NSMutableDictionary *refs){
 fault=0;P actual=0;NSMutableDictionary *now=nobleSnapshot(d,live,pid,refs,NO,b,&actual);
 if(!now||fault)return NO;if([now isEqual:before])return YES;
 if(actual!=b||!b)return NO;
 NSArray *orig=before[@19]?:@[];NSMutableDictionary *empty=[NSMutableDictionary new];NSArray *ks=before.allKeys;for(U i=0;i<ks.count;i++)empty[ks[i]]=before[ks[i]];empty[@19]=orig;
 if(![now isEqual:after]&&![now isEqual:empty])return NO;
 if(!revLabRestoreList(b,orig,pid,0)||fault)return NO;
 if(!before[@19]){int k=19;if(!boolean(invoke(d,"Remove",1,(P[]){&k}))||fault)return NO;}
 return nobleMatch(d,live,pid,before[@19]?b:0,before,refs);
}
static BOOL revLabSame(RevLabState s){
 if(!revLabEnabled()||slotLabArm||slotLabLoading||slotLabStageBlocked||startWearInFlight()||field("root0")!=s.root||campaign!=s.run||king()!=s.e||
 val(s.root,"get_year")!=s.y||val(s.root,"get_month")!=s.m||revivalRaw(s.pid)!=s.p||
 field("liveperson")!=s.list||field("jobp")!=s.jobDict||busy(s.root)||fault)return NO;
 return placeIdentity(s.loc,s.place);
}
static S revLabTarget(P p,BOOL clearPar,BOOL crime){
 int age=val(p,"get_age"),bm=val(p,"get_birthm"),bd=val(p,"get_birthd"),f=val(p,"get_fa"),m=val(p,"get_mo"),par=val(p,"get_par"),wait=val(p,"get_waitm"),old=val(p,"get_par0"),j=val(p,"get_job"),jl=val(p,"get_jobl"),pj=val(p,"get_pjob"),pos=val(p,"get_pos"),temp=val(p,"get_tempjob"),preg=val(p,"get_pregnancyOtherParentId"),sex=val(p,"get_sex");
 float pre=real(invoke(p,"get_pre",0,0));BOOL leave=boolean(invoke(p,"get_leave",0,0));
 int mask=0;P flags=dataOf(p,"flags");if(!flags||fault)return nil;
 for(int phase=10;phase<=20;phase++){if(boolean(invoke(flags,"Contains",1,(P[]){&phase})))mask|=1<<(phase-10);if(fault)return nil;}
 BOOL pregnant=has(p,18);
 return fault?nil:fmt(@"%d:%d:%d:%d:%d:%d:%d:%d:%d:%d:%d:%d:%d:%d:%d:%.9g:%d:%d:%d",age,bm,bd,f,m,clearPar?-1:par,wait,old,crime?0:j,crime?0:jl,crime?-1:pj,pos,temp,preg,sex,(double)pre,leave,mask,pregnant);
}
#include "revival_funeral.inc"
static S revLabTry(int pid,int choice,NSArray *expectedAudit){
 RevLabState s={0};NSArray *ls=nil,*ps=nil,*rs=nil,*jobs=nil;fault=0;
 NSMutableDictionary *spots=nil,*links=[NSMutableDictionary new];
 P officers=0;NSArray *members=nil;
 if(!revLabPre(pid,choice,expectedAudit,&s,&ls,&ps,&rs,&jobs,&spots,links,&officers,&members)){
 S why=revLabWhy?:@"REV-P00：未能确认前置条件";fault=0;return fmt(@"%@\n未修改任何内容。",why);}
 if(!revLabSame(s)){fault=0;return @"REV-P25：前置核验过程中游戏对象或日期已变化。未修改任何内容。";}
 S targetBefore=revLabTarget(s.p,NO,NO),targetExpected=revLabTarget(s.p,s.stalePar>0,s.deathKind==1);if(!targetBefore||!targetExpected||fault){fault=0;return @"操作人物字段不完整，未修改。";}
 int currentPjob=val(s.p,"get_pjob");BOOL criminal=s.deathKind==1;BOOL noble=!criminal&&currentPjob==19;if(fault||(noble&&!revNoble(s.p))||(!noble&&!s.civil&&currentPjob!=-1&&!(criminal&&currentPjob==0))||(s.civil&&!revCivilLegal(s.p,pid))||fault)return @"REV-P08：贵君归属重新核实失败";
 P crimeRef=0;NSData *crimeBefore=criminal?revCrimeRead(s.p,&crimeRef):nil,*crimeIntermediate=criminal?revCrimeExpected(crimeBefore,NO):nil,*crimeAfter=criminal?revCrimeExpected(crimeBefore,YES):nil;
 if(fault||![revDeathAudit(s.p,pid,s.dead)isEqual:expectedAudit]||revDeathResolve(expectedAudit,choice)!=s.deathKind||(criminal&&(!crimeBefore||!crimeIntermediate||!crimeAfter||!crimeRef)))return @"REV-P27：死亡原因或身份再次读取失败，未修改。";
 P palaceDict=0,palace=0;NSMutableDictionary *palaceRefs=[NSMutableDictionary new],*palaceBefore=nil,*palaceAfter=nil;
 if(noble){
  palaceDict=field("pjobp");palaceBefore=nobleSnapshot(palaceDict,s.list,pid,palaceRefs,YES,0,&palace);
  if(!palaceBefore||fault||!class_get_method_from_name(object_get_class(s.list),"Add",1)||!class_get_method_from_name(object_get_class(s.list),"RemoveAt",1)||
     (!palace&&(!palaceRefs.allKeys.count||!class_get_method_from_name(object_get_class(s.list),".ctor",0)||!class_get_method_from_name(object_get_class(palaceDict),"Add",2)||!class_get_method_from_name(object_get_class(palaceDict),"Remove",1))))return @"REV-P19-N：贵君名单类型/同宫归属/新桶入口无法核实，未修改";
  palaceAfter=[NSMutableDictionary new];NSArray *ks=palaceBefore.allKeys;for(U i=0;i<ks.count;i++)palaceAfter[ks[i]]=palaceBefore[ks[i]];
  if([palaceBefore[@19]containsObject:@(pid)])return @"REV-P19-N：目标贵君索引已残留，未修改";
  palaceAfter[@19]=revLabExpected(palaceBefore[@19]?:@[],pid,0);
 }
 BOOL hadOfficer=[members containsObject:@(pid)];NSArray *remaining=s.civil?[revLabExpected(members,pid,hadOfficer) sortedArrayUsingSelector:@selector(compare:)]:placeKept(members,pid,0);
 if(![officerMembers(officers)isEqual:members]||fault)return @"REV-P26 官员总名单已变化，未修改";
 NSArray *lnew=revLabExpected(placeKept(ls,pid,1),pid,s.hits),*pnew=revLabExpected(placeKept(ps,pid,1),pid,s.loc.count),*jnew=nil;
 NSMutableDictionary *expected=[NSMutableDictionary new];NSArray *keys=spots.allKeys;
 for(U i=0;i<keys.count;i++)expected[keys[i]]=placeKept(spots[keys[i]],pid,0);
 expected[@0]=pnew;
 PlaceFix probe={0};P zero=0;
 if(![placeSnapshot(s.loc.dict,s.list,pid,&probe,&zero,links,NO)isEqual:spots]||zero!=s.place||!revLabSame(s)||!revLabMatch(s.list,ls,pid)||fault)return @"REV-P20-H 地点或在世名单已变化，未修改";
 BOOL hadJob=NO;
 if(s.jobSet){
 if(s.civil){
   NSMutableArray *v=[NSMutableArray new];BOOL found=NO;
   for(U i=0;i<jobs.count;i++){NSArray *entry=jobs[i];if([entry[0]intValue]==s.jobKey){
     if(found)return @"REV-P18-CIV：重复官位桶，未修改";
     found=YES;NSArray *items=entry[1];hadJob=[items containsObject:@(pid)];
     if(items.count!=(hadJob?1:0))return @"REV-P18-CIV：原职位已占用，未修改";
     [v addObject:@[entry[0],revLabExpected(items,pid,hadJob)]];
   }else [v addObject:entry];}
   if(!found)return @"REV-P18-CIV：原职位缺失，未修改";
   jnew=v;
 }else {hadJob=YES;jnew=revLabJobExpected(jobs,s.jobKey,pid);}
 if(!jnew||!revLabJobMatch(pid,s.jobDict,s.jobSet,s.jobKey,jobs,hadJob)||fault||
 !class_get_method_from_name(object_get_class(s.jobSet),"Remove",1)||
 !class_get_method_from_name(object_get_class(s.jobSet),"Add",1)){
 fault=0;return @"REV-P18-N：确认存在原职残余，但完整前后快照或可回退方法未核实，未修改";}
 }
 unsigned char yes=1,no=0,oc=(unsigned char)s.oc;int liveyear=-1;
 // Resolve each native method before any mutation. Invocation uses established exception guard.
 if(!class_get_method_from_name(object_get_class(s.p),"set_deadyear",1)||
    !class_get_method_from_name(object_get_class(s.p),"set_live",1)||
    !class_get_method_from_name(object_get_class(s.p),"set_oc",1)||
    !placeMethods(s.list,s.loc)){
 fault=0;return @"操作入口未能解析原生方法，未修改任何内容。";}
 if(s.stalePar>0&&!class_get_method_from_name(object_get_class(s.p),"set_par",1))return @"REV-P23-F：失效婚配指针没有可核实的原生解除入口，未修改";
 int againPar=-1;
 if(![revLabRelations(pid,s.p,&againPar)isEqual:rs]||againPar!=s.stalePar||![revLabTarget(s.p,NO,NO)isEqual:targetBefore]||!revLabSame(s)||fault){fault=0;return @"REV-P23-G：婚姻或人物状态已变化，未修改";}
 if(noble&&(!revNoble(s.p)||!nobleMatch(palaceDict,s.list,pid,palace,palaceBefore,palaceRefs)||fault))return @"REV-P19-N：贵君索引已变化，未修改";
 if(s.civil&&(!revCivilLegal(s.p,pid)||!revLabJobMatch(pid,s.jobDict,s.jobSet,s.jobKey,jobs,hadJob)||fault))return @"REV-P08-CIV：原职位重新核验未通过，未修改";
 if(!revPregLegal(s.p,pid)||fault)return @"REV-P11/15：原孕育状态重新核验未通过，未修改";
 P funeralList=revFuneralList();NSArray *funeralBefore=revFuneralRows(funeralList),*funeralSelected=revFuneralSelect(funeralBefore,pid);NSMutableArray *funeralPins=[NSMutableArray new];
 NSArray *funeralAfter=nil;
 @try{
 funeralAfter=revFuneralPrepare(funeralList,funeralBefore,funeralSelected,funeralPins);
 if(!funeralAfter||fault||!revLabSame(s)||!revFuneralPageClear(s.root,pid))return @"REV-F02：原生葬礼待办无法核实，未修改。";
 if(![revDeathAudit(s.p,pid,s.dead)isEqual:expectedAudit]||fault)return @"REV-P27：原生死因记录已变化，未修改。";
 if(!prodTrialBegin(@"revival",@"")){fault=0;return @"持久中断保护未能确认，没有修改任何人物。";}
 @try{
 int plan=placePlan(s.hits!=0,s.loc.count!=0,s.loc.old!=0,s.loc.missing);
 if(plan<0||((plan&8)&&!placeAddZero(s.loc,s.list,&s.place)))fault=6;
 if(!fault&&((plan&4)||s.loc.count>1)&&!cleanPlaces(s.loc,s.list,pid,spots,expected,links))fault=6;
 if(!fault&&s.hits>1&&!trimMembership(s.list,ls,lnew,pid))fault=6;
 if(!fault&&s.jobSet){
 BOOL changed=YES;
 if(s.civil&&!hadJob)changed=boolean(invoke(s.jobSet,"Add",1,(P[]){&pid}));
 else if(!s.civil)changed=boolean(invoke(s.jobSet,"Remove",1,(P[]){&pid}));
 if(!changed||fault||!revLabJobMatch(pid,s.jobDict,s.jobSet,s.jobKey,jnew,s.civil))fault=6;
 }
 if(!fault&&(s.civil?!hadOfficer:hadOfficer)){
  if(!boolean(invoke(officers,s.civil?"Add":"Remove",1,(P[]){&pid}))||fault||![officerMembers(officers)isEqual:remaining])fault=6;
 }
 if(!fault&&s.stalePar>0){int nonePar=-1;if(val(s.p,"get_par")!=s.stalePar||fault)fault=6;
   else {invoke(s.p,"set_par",1,(P[]){&nonePar});if(fault||val(s.p,"get_par")!=-1||fault)fault=6;}}
 if(!fault&&!revFuneralApply(funeralList,funeralBefore,funeralAfter,funeralSelected,funeralPins))fault=6;
 if(!fault&&criminal&&!revCrimeChange(s.p,crimeRef,crimeBefore,crimeIntermediate))fault=6;
 if(!fault)invoke(s.p,"set_deadyear",1,(P[]){&liveyear});
 if(!fault)invoke(s.p,"set_live",1,(P[]){&yes});
 if(!fault&&(plan&1))invoke(s.list,"Add",1,(P[]){&pid});
 if(!fault&&(plan&2))invoke(s.place,"Add",1,(P[]){&pid});
 if(!fault&&noble&&(!revNoble(s.p)||!nobleAdd(palaceDict,s.list,pid,&palace,palaceBefore,palaceRefs)))fault=6;
 P none=0;
 NSArray *after=nil;
 BOOL valid=!fault&&revLabSame(s)&&(!criminal||[revCrimeRead(s.p,0)isEqual:crimeAfter])&&[revDeathAudit(s.p,pid,s.dead)isEqual:expectedAudit]&&[revFuneralRows(funeralList)isEqual:funeralAfter]&&[officerMembers(officers)isEqual:remaining]&&!fault&&val(s.p,"get_deadyear")==-1&&val(s.p,"get_id")==pid&&
  boolean(invoke(s.p,"get_live",0,0))&&!boolean(invoke(s.p,"get_leave",0,0))&&alive(pid)&&
  !boolean(invoke(field("deadpersonstring"),"ContainsKey",1,(P[]){&pid}))&&
  boolean(invoke(field("personsface"),"ContainsKey",1,(P[]){&pid}))&&!fault&&
  boolean(invoke(s.p,"get_oc",0,0))&&revLabMatch(s.list,lnew,pid)&&revLabMatch(s.place,pnew,pid)&&
  (!s.jobSet?revLabIndex("jobp",pid,NO,&none):revLabJobMatch(pid,s.jobDict,s.jobSet,s.jobKey,jnew,s.civil))&&(!s.civil||revCivilLegal(s.p,pid))&&revPregLegal(s.p,pid)&&(noble?nobleMatch(palaceDict,s.list,pid,palace,palaceAfter,palaceRefs):revLabIndex("pjobp",pid,NO,&none))&&[placeSnapshot(s.loc.dict,s.list,pid,&probe,&zero,links,NO)isEqual:expected]&&zero==s.place&&probe.count==1&&!probe.old&&
  (after=revLabRelations(pid,s.p,0))&&[after isEqual:rs]&&[targetExpected isEqual:revLabTarget(s.p,NO,NO)]&&!fault;
 if(valid&&!prodTrialResolve()){revLabPoisoned=YES;return @"内存结果已通过核对，但持久中断标记未完成，请勿保存或继续操作。";}
 if(valid)return fmt(@"人物已复活\n%@\n%@\n女帝赐珍贵药材；本次未写原生密报。\n已取消该人物原生待办葬礼 %lu 条\n原官职名单核对：%@\n名单 %lu→%lu 地点0 %lu→%lu，清理旧地点记录 %d 条；%@\n亲属与其他人职位均未变化。已核对在世、地点与官员总名单。未自动保存，重载后需核实。",revivalMini(pid),criminal?@"以罪人身份复活":@"原人物身份保留",funeralSelected.count,s.jobSet?fmt(s.civil?@"%d，原职位完整保留":@"%d，仅移除目标ID",s.jobKey):@"无",ls.count,lnew.count,ps.count,pnew.count,s.loc.old,noble?@"保持原贵君身份，仅补本人宫职名单；女帝现有婚配及其他宫位未修改。":s.stalePar>0?@"仅解除本人已失效的单向旧配偶指针；对方及其现婚配未修改。":@"婚配原记录保持；已故配偶仍按原生寡居处理。产后冷却标记不清除。");
 }@catch(id exc){fault=6;}
 @try{
 fault=0;BOOL ownerOK=revLabSame(s);
 if(!ownerOK){revLabPoisoned=YES;fault=0;return @"ZZ-REV-LAB-FAIL 当前存档状态已变化，不能确认回退。请停止操作，请勿保存。";}
 BOOL funeralBack=revFuneralUndo(funeralList,funeralBefore,funeralAfter,funeralSelected,funeralPins);
 BOOL officerBack=officerUndo(officers,pid,members,remaining);
 BOOL nobleBack=!noble||nobleUndo(palaceDict,s.list,pid,palace,palaceBefore,palaceAfter,palaceRefs);
 BOOL pback=placeUndo(s.loc,s.place,s.list,pid,spots,links),lback=undoLocation(s.list,ls,pid,0);
 BOOL jback=!s.jobSet;
 if(s.jobSet){
  if(!s.civil)jback=revLabJobUndo(pid,s.jobDict,s.jobSet,s.jobKey,jobs,jnew);
  else {
    fault=0;jback=revLabJobMatch(pid,s.jobDict,s.jobSet,s.jobKey,jobs,hadJob);
    if(!jback&&!hadJob){fault=0;
      if(revLabJobMatch(pid,s.jobDict,s.jobSet,s.jobKey,jnew,YES)&&!fault)
        jback=boolean(invoke(s.jobSet,"Remove",1,(P[]){&pid}))&&!fault&&revLabJobMatch(pid,s.jobDict,s.jobSet,s.jobKey,jobs,NO);
    }
  }
 }
 fault=0;invoke(s.p,"set_live",1,(P[]){&no});BOOL b1=!fault;
 fault=0;invoke(s.p,"set_deadyear",1,(P[]){&s.dead});BOOL b2=!fault;
 fault=0;BOOL crimeBack=!criminal||revCrimeChange(s.p,crimeRef,crimeIntermediate,crimeBefore);
 fault=0;BOOL parBack=YES;
 if(s.stalePar>0){int now=val(s.p,"get_par");parBack=!fault&&(now==s.stalePar||now==-1);
   if(parBack&&now==-1){invoke(s.p,"set_par",1,(P[]){&s.stalePar});parBack=!fault&&val(s.p,"get_par")==s.stalePar&&!fault;}}
 fault=0;invoke(s.p,"set_oc",1,(P[]){&oc});BOOL b3=!fault;
 fault=0;NSArray *back=nil;
 BOOL restored=crimeBack&&[revDeathAudit(s.p,pid,s.dead)isEqual:expectedAudit]&&funeralBack&&officerBack&&[officerMembers(officers)isEqual:members]&&pback&&lback&&jback&&b1&&b2&&b3&&parBack&&nobleBack&&deceased(pid)==s.p&&val(s.p,"get_deadyear")==s.dead&&
  boolean(invoke(s.p,"get_oc",0,0))==oc&&revLabMatch(s.list,ls,pid)&&[placeSnapshot(s.loc.dict,s.list,pid,&probe,&zero,links,NO)isEqual:spots]&&
  (back=revLabRelations(pid,s.p,0))&&[back isEqual:rs]&&[targetBefore isEqual:revLabTarget(s.p,NO,NO)]&&!fault;
 if(restored&&!prodTrialResolve())restored=NO;
 fault=0;if(!restored)revLabPoisoned=YES;
 return restored?@"ZZ-REV-LAB-FAIL 内存回读未通过；已核实字段和名单恢复。没有调用存档接口。":@"ZZ-REV-LAB-FAIL 无法确认内存回退，请停止操作、不要保存。";
 }@catch(id exc){revLabPoisoned=YES;fault=0;return @"ZZ-REV-LAB-FAIL 回退过程异常；禁止本次运行继续操作，请不要保存。";}
 }@finally{revFuneralRelease(funeralPins);}
}
static void deadList(int page);
static void deadInfo(int pid,int page){deadInfoFrom(pid,^{deadList(page);});}
static BOOL deadPageCurrent(P root,U owner,S branch,int emperor,int pid,P expected,int year,S title){
 P now=guard();if(!now)return NO;
 return now==root&&campaign==owner&&[(privateGeneration?:@"")isEqual:branch]&&king()==emperor&&expected&&deceased(pid)==expected&&val(expected,"get_deadyear")==year&&[identity(pid)isEqual:title]&&!fault;
}
static void deadInfoFrom(int pid,Action back){
 P root=guard();if(!root)return;
 U owner=campaign;S branch=privateGeneration?:@"";int emperor=king();
 P p=deceased(pid);if(!p){report(@"ZZ-REV-002",@"已故记录已变化，请重新查看");return;}
 int fa=val(p,"get_fa"),mo=val(p,"get_mo"),partner=val(p,"get_par"),remaining=val(p,"get_waitm"),year=val(p,"get_deadyear");
 int age=val(p,"get_age"),sex=val(p,"get_sex"),birthm=val(p,"get_birthm"),birthd=val(p,"get_birthd"),black=val(p,"get_blacknum");
 float politics=attr(p,0),military=attr(p,1),prestige=attr(p,2);
 S title=identity(pid),post=jobOf(p);
 if(fault){report(@"ZZ-REV-003",@"关系记录读取不完整");return;}
 S father=familyLine(fa),mother=familyLine(mo),mate=familyLine(partner);
 S label=partner>0&&remaining>0?fmt(@"婚约 · 余 %d 月",remaining):@"婚配记录";
 S desc=fmt(@"%@　已故 · %d 岁　%@\n卒于第 %d 年　生日 %d 月 %d 日\n政略 %.2f　军事 %.2f　声望 %.2f\n黑化值 %d\n父亲　%@\n母亲　%@\n%@　%@\n身故后记录　%@\n已故资料为只读，仅显示当前保留的记录。",title,age,sex==3?@"男性":sex==4?@"女性":@"未核实",year,birthm,birthd,politics,military,prestige,black,father,mother,label,mate,post);
 remember(^{if(deadPageCurrent(root,owner,branch,emperor,pid,p,year,title))deadInfoFrom(pid,back);else if(back)back();},emperor);
 Box b=box(@"已故 · 人物详情",desc);
 if(!b)return;
 // This addon detail replaces its previous panel; exiting it retains no visited ID.
 if(!paused&&prodTrialStartAllowed()&&!revLabPoisoned)item(b,@"复活此人",^{
 if(!deadPageCurrent(root,owner,branch,emperor,pid,p,year,title)){report(@"ZZ-REV-006",@"人物或存档已变化，请重新选择");return;}
 NSArray *deathAudit=revDeathAudit(p,pid,year);
 if(!deathAudit||fault){fault=0;report(@"REV-P27",@"本人或全局历史未能稳定读取，未修改。");return;}
 int kind=[deathAudit[0]intValue];
 if(kind==-2){report(@"REV-P27",@"同年终末死因证据冲突或原生处刑记录形状异常，不允许猜测。未修改。");return;}
 S explanation=kind==-1?@"原版未保留可确认的末次死因。请根据你实际看到的死因选择；不知道请取消。":kind==1?@"原版已核实处刑，只能以罪人身份复活。":@"原版已核实非处刑死亡，将按原身份规则复活。";
 Box c=box(@"确认复活",fmt(@"%@\n%@\n仅恢复符合条件的已故 NPC，仅复原已确认空缺的原职位，保留经核实的原孕育记录，不取回已接任的官位，不重建婚姻。操作后请先核对人物再手动保存。",title,explanation));
 void(^confirm)(int)=^(int confirmedKind){
 if(!permit())return;
 if(!deadPageCurrent(root,owner,branch,emperor,pid,p,year,title)||paused){report(@"ZZ-REV-006",@"人物记录已变化，请重新选择");return;}
 P originalInfo=find("Canvas1/info");if(fault){report(@"REV-F06",@"原生人物详情无法核实，未修改。");return;}
 S result=revLabTry(pid,confirmedKind,deathAudit);
 if(kind==-1&&person(pid)==p&&!fault)result=fmt(@"%@\n末次死因身份分流根据本人确认。",result);
 fault=0;if(originalInfo&&person(pid)==p&&!fault&&val(p,"get_deadyear")==-1&&!fault){
  if(!revLabPoisoned&&revFuneralRefreshInfo(root,p,pid,originalInfo))result=fmt(@"%@\n原生人物详情状态及按钮已核对更新。",result);
  else result=fmt(@"%@\nREV-F07：复活内容已写入内存，但原生详情刷新未核实，请关闭后重新查看；不要重复复活。",result);
  fault=0;
 }
 if(!revLabPoisoned&&!fault&&person(pid)==p&&val(p,"get_deadyear")==-1&&!fault){
  S status=o124revived(pid);if(status)result=fmt(@"%@\n%@",result,status);fault=0;
 }
 generalTraceCodes(result);Box q=box(@"复活结果",result);
 Action resultBack=^{if(back)back();else home();};
 item(q,@"复制结果",^{UIPasteboard.generalPasteboard.string=result;note(@"已复制结果",resultBack);});
 if(person(pid)==p&&!fault)item(q,@"查看复活后人物资料",^{if(permit()&&campaign==owner&&[(privateGeneration?:@"")isEqual:branch]&&field("root0")==root&&king()==emperor&&person(pid)==p&&[identity(pid)isEqual:title]&&!fault)card(pid);else report(@"ZZ-REV-006",@"人物或存档已变化，请重新选择");});
 item(q,@"返回名册",resultBack);item(q,@"返回奏折",^{home();});finish();};
 if(kind==-1){
  item(c,@"我确认普通死亡 · 恢复原职位和状态",^{confirm(0);});
  item(c,@"我确认直接处刑 · 以罪人身份复活",^{confirm(1);});
 }else item(c,kind==1?@"确认以罪人身份复活":@"确认恢复原职位和状态",^{confirm(kind);});
 item(c,@"取消",^{deadInfoFrom(pid,back);});finish();});
 else disabled(b,paused?@"当前仅供查看，暂时无法复活。":@"上次操作中断或回退未核实，暂时无法复活。");
 item(b,@"查看在世子女",^{
 if(!deadPageCurrent(root,owner,branch,emperor,pid,p,year,title))return;
 NSArray *all=ids();NSMutableArray *kids=[NSMutableArray new];
 for(U i=0;i<=all.count&&!fault;i++){
 int child=i==all.count?king():[all[i]intValue];P q=person(child);if(!q)continue;
 if(val(q,"get_fa")==pid||val(q,"get_mo")==pid)[kids addObject:@(child)];}
 if(fault){report(@"ZZ-REV-004",@"未能完整核对在世子女");return;}
 Box c=box(@"在世子女",fmt(@"%@ · %lu 人，按当前父母记录核对。",title,kids.count));
 for(U i=0;i<kids.count;i++){int child=[kids[i]intValue];S key=speechKey(child);
 item(c,identity(child),^{if(permit()&&[key isEqual:speechKey(child)])card(child);});}
 item(c,@"返回已故记录",^{deadInfoFrom(pid,back);});finish();});
 if(!paused)item(b,@"复制复活核验采样",^{if(!deadPageCurrent(root,owner,branch,emperor,pid,p,year,title))return;S sample=revivalEvidence(pid);if(!sample){report(@"ZZ-REV-TRACE-01",@"只读采样未完成，请重新打开已故资料");return;}UIPasteboard.generalPasteboard.string=sample;note(@"已复制技术采样，未修改任何人物或存档。",^{deadInfoFrom(pid,back);});});
 item(b,@"返回名册",^{if(back)back();else home();});item(b,@"返回奏折",^{home();});finish();
}
static NSArray *deceasedIDs(void){
 P d=field("persons");int n=val(d,"get_Count"),zero=0;
 if(!intClass||fault||n<1||n>50000){fault=5;return nil;}
 P keys=invoke(d,"get_Keys",0,0),arr=array_new(intClass,n);
 if(!keys||!arr||fault){fault=5;return nil;}
 invoke(keys,"CopyTo",2,(P[]){arr,&zero});
 int *a=ints(arr,n);NSMutableArray *list=[NSMutableArray new];
 if(a)for(int i=n-1;i>=0&&!fault;i--){int pid=a[i];if(deceased(pid))[list addObject:@(pid)];}
 if(!a||fault||field("persons")!=d||val(d,"get_Count")!=n||fault){fault=5;return nil;}
 return list;
}
static void deadList(int page){deadListFrom(page,^{home();});}
static void deadListFrom(int page,Action exit){
 P root=guard();if(!root)return;
 U owner=campaign;S branch=privateGeneration?:@"";int emperor=king();NSArray *list=deceasedIDs();
 if(!list||fault){report(@"ZZ-REV-001",@"人物索引不完整");return;}
 int k=page*8<list.count?page:0;
 NSMutableArray *labels=[NSMutableArray new],*snapshots=[NSMutableArray new];
 for(U i=k*8;i<list.count&&i<k*8+8;i++){int pid=[list[i]intValue];P p=deceased(pid);if(!p){fault=5;break;}
 S title=identity(pid);int year=val(p,"get_deadyear");
 [labels addObject:fmt(@"%@　卒于第 %d 年",title,year)];[snapshots addObject:@[@((U)p),@(year),title]];}
 if(fault){report(@"ZZ-REV-003",@"已故记录不完整");return;}
 remember(^{deadListFrom(k,exit);},emperor);
 Box b=box(@"已故人物名册",fmt(@"当前载入 %lu 名有卒年的已故人物。点选人物查看资料并确认复活。",list.count));
 item(b,@"清理已复活人物的遗留葬礼",^{ask(@"清理遗留葬礼",@"输入一位已复活人物的编号。仅取消此人的待办，不删历史。",@"",YES,^(S input){
  fault=0;int id0=0;for(U i=0;i<input.length;i++){ch c=[input characterAtIndex:i];if(c<48||c>57||id0>100000000){id0=0;break;}id0=id0*10+c-48;}P p=person(id0);int y=val(root,"get_year"),m=val(root,"get_month");
  if(![input isEqual:fmt(@"%d",id0)]||!revFuneralLiveScope(root,p,id0,owner,branch,emperor,y,m)){report(@"REV-F01",@"未确认指定在世人物，未修改。");return;}
  Box confirm=box(@"确认清理",fmt(@"%@ (#%d) 的遗留葬礼",identity(id0),id0));
  item(confirm,@"确认取消此人的待办",^{S result=revFuneralFixLive(root,p,id0,owner,branch,emperor,y,m);Box rb=box(@"清理结果",result);item(rb,@"返回已故名册",^{deadListFrom(k,exit);});finish();});
  item(confirm,@"取消",^{deadListFrom(k,exit);});finish();
 });});
 for(U j=0;j<labels.count;j++){int pid=[list[k*8+j]intValue];NSArray *row=snapshots[j];item(b,labels[j],^{if(!deadPageCurrent(root,owner,branch,emperor,pid,(P)[row[0]unsignedLongValue],[row[1]intValue],row[2])){report(@"ZZ-REV-006",@"人物或存档已变化，请重新选择");return;}deadInfoFrom(pid,^{deadListFrom(k,exit);});});}
 if(k)item(b,@"上一页",^{deadListFrom(k-1,exit);});if((k+1)*8<list.count)item(b,@"下一页",^{deadListFrom(k+1,exit);});
 item(b,@"返回上一级",^{if(exit)exit();else home();});item(b,@"返回奏折",^{home();});finish();
}

#include "native_validation_helpers.inc"
#include "native_world_identity.inc"


#include "native_menu_session_state.inc"
static BOOL nativeMenuDialogActive(void){return v4nDetail!=0;}
#include "scene_read.inc"
#include "global130.h"
static NSArray *o123rules(void);
static BOOL o123match(NSArray *x,int sex,int slot);
static BOOL pool130(Pool130 *p,NSArray *rules0,int sex,int slot,int max){
 if(!o124adult(sex)||slot<0||slot>=6||max<0||max>4096||privateFault||fault)return NO;
 *p=(Pool130){.max=max};
 for(U i=0;i<rules0.count;i++){
  NSArray *x=rules0[i];if(!o123match(x,sex,slot))continue;
  int part,mode;
  if(!storyInt(x[2],0,max,&part)||!storyInt(x[3],1,2,&mode)||!add130(p,part,mode))return NO;
 }
 return seal130(p);
}
// Existing-NPC pageant helpers are implemented after the read-only native adapters.
static NSArray *o124existingRows(StoryIdentity a,int target);
static BOOL o124existingValid(StoryIdentity a,NSArray *row);

#include "pageant136.h"
#include "native_menu_components.inc"
#include "allpersons.inc"
#include "general_trace.inc"
static void swControlPage(void);
#include "people123.inc"
#include "looks123.inc"
#include "selection123.inc"
static void resetSeason145(void){o124shown=nil;}
#include "data124.inc"
#include "batch148.inc"
static UIButton *auditBadge129;
static UIButton *hanlinBadge132;
static U hanlinPage132,hanlinList132,hanlinRun132;
static void detach129(void){
 [auditBadge129 removeFromSuperview];auditBadge129=nil;
 [hanlinBadge132 removeFromSuperview];hanlinBadge132=nil;
 hanlinPage132=hanlinList132=hanlinRun132=0;
}
#include "hanlin132.h"
static BOOL examField132(UIWindow *win,Rect *frame,U *pageID,U *listID){
 if(!win||panel||q129||feastQueue||bdMailQueue||studio||artPick||!ready||!thread_current()||!campaign||trialUIBlocked()||UIApplication.sharedApplication.applicationState)return NO;
 P r=field("root0");if(!r||fault)return NO;
 P page=examPage129(r);if(!page||fault||nativeMenuDialogActive()||!clear129()||fault)return NO;
 P tr=invoke(page,"get_transform",0,0);
 P content=tr?childObj(tr,"mask/content"):0;
 if(!bdMailActive(content)||fault)return NO;
 P list=list129(r,1);if(!list||fault||!valid129(0,val(list,"get_Count"),1)||fault)return NO;
 *pageID=(U)page;*listID=(U)list;
 return hanlinFrame132(win.bounds,win.safeAreaInsets,seal.frame,frame);
}
static BOOL frame129(UIWindow *win,Rect *frame){
 if(!win||panel||q129||feastQueue||bdMailQueue||studio||artPick||!ready||!thread_current()||nativeMenuDialogActive()||UIApplication.sharedApplication.applicationState)return NO;
 P r=field("root0"),page=bdMailVisiblePage(r);
 return page&&!fault&&requestMailFrame(page,win,frame,0)&&!fault;
}
static void watch129(void){
 int prior=fault;fault=0;UIWindow *win=window();Rect frame;
 U pageID=0,listID=0;
 if(examField132(win,&frame,&pageID,&listID)){
  if(hanlinBadge132.superview!=win||hanlinPage132!=pageID||hanlinList132!=listID||hanlinRun132!=campaign){
   detach129();hanlinPage132=pageID;hanlinList132=listID;hanlinRun132=campaign;
   hanlinBadge132=button(win,@"一键除为翰林",frame,@selector(hanlin132:));
   hanlinBadge132.titleLabel.font=[UIFont systemFontOfSize:14 weight:.24];
  }
  hanlinBadge132.frame=frame;[win bringSubviewToFront:hanlinBadge132];fault=prior;return;
 }
 if(hanlinBadge132)detach129();
 fault=0;
 if(!frame129(win,&frame)){detach129();fault=prior;return;}
 if(auditBadge129.superview!=win){
  detach129();auditBadge129=button(win,@"一键彻查",frame,@selector(investigateAll129:));
  auditBadge129.titleLabel.font=[UIFont systemFontOfSize:13 weight:.24];
 }
 auditBadge129.frame=frame;[win bringSubviewToFront:auditBadge129];fault=prior;
}
#include "fresh129.inc"
static void home(void){
 if(trialUIBlocked()){showTrialProtection();return;}
 if(nldDiagnosticActive()){diagnose();return;}
 if(privateFault&&slotLabEnabled()&&!slotLabArm){
  privateSelect();
  if(privateFault){Box b=box(@"奏折设置暂不可用",@"ZZ-LOAD-09 当前局的奏折设置无法完整读取，已保留原文件。");
   item(b,@"重新读取设置",^{home();});item(b,@"诊断与反馈",^{diagnose();});closeBox(b,@"收起");return;}
 }
 if(interruptedRead()){if(prodTrialPending())return;recoverPage();return;}
 if(slotLabLocked()){Box b=box(@"存读档进行中",slotLabStatus?:@"正在核对游戏进度，完成后自动恢复。");showingHome=YES;paused=YES;closeBox(b,@"收起");return;}
 if(studio)leaveStudio();
 logSheet=NO;resumePage=nil;pageOwner=0;editorPID=0;editorKey=nil;
 P r;int st=stateNow(&r);paused=st!=3;
 S desc=st==0?@"进入游戏后可查看政务和人物":st==1?@"流程进行中，暂缓读写":st==2?@"当前流程 · 仅供查看":@"";
 if(st==3){
 long long money=amount(invoke(r,"get_money",0,0));int hp=val(r,"get_hp"),m=val(r,"get_month"),yr=val(r,"get_year");
 desc=fault?@"资源暂不可用":fmt(@"第 %d 年　%d 月　·　国库 %lld 金　·　精力 %d",yr,m,money,hp);
 }
 if(energy)desc=fmt(@"%@\n结算后补至 %d　已补充 %d 次",desc,energyFloor>17?17:energyFloor,energyCount);
 Box b=box(@"奏折",desc);if(!b)return;showingHome=YES;
 BOOL logOpen=logList()!=0;homeHadLog=logOpen;fault=0;

 if(logOpen)item(b,@"原页筛选",^{fold();showFilter(visibleReport());startBar();});else if(recentLog.count)item(b,@"最近密报",^{reports(@"",0);});
 if(st>=2){
 if(!paused){
  int year0=val(r,"get_year"),month0=val(r,"get_month");NSArray *season=o123season(year0);
  BOOL due=season&&o123due([season[0]intValue],[season[1]intValue],[season[2]intValue],[season[3]intValue],year0,month0,[season[5]intValue]);
  pairRow(@"外貌黑白名单",^{o123list(3);},due?@"选秀 · 本月可选":[season[0]intValue]?@"选秀 · 开":@"选秀 · 关",^{o123seasonPage();});
 }
 if(!paused&&slotLabEnabled())pairRow(@"人物名册",^{browse(@"",nil,0,0);},@"存档 / 读档",^{slotLabPage();});
 else item(b,@"人物名册",^{browse(@"",nil,0,0);});
 pairRow(@"皇嗣与朝堂",^{court();},@"婚约与婚姻",^{unions(0,0);});
 }else{disabled(b,@"人物名册");disabled(b,@"皇嗣与朝堂");}
 if(!paused){
 // Native details can describe dead NPCs; openProfile intentionally ignores them.
 P deadInfoPage=find("Canvas1/info");int deadID=deadInfoPage?infoID(r):0;
 P deadCurrent=deadID>0&&!fault?deceased(deadID):0;
 if(deadCurrent&&!fault){
  U currentOwner=campaign;S currentBranch=privateGeneration?:@"";int currentKing=king(),currentYear=val(deadCurrent,"get_deadyear");S currentTitle=identity(deadID);
  if(!fault&&currentTitle)item(b,@"复活当前已故人物",^{
   if(find("Canvas1/info")!=deadInfoPage||infoID(r)!=deadID||fault||!deadPageCurrent(r,currentOwner,currentBranch,currentKing,deadID,deadCurrent,currentYear,currentTitle)){
    report(@"REV-F06",@"当前原生人物已变化，请重新打开详情。");return;
   }
   deadInfoFrom(deadID,^{home();});
  });
 }
 fault=0;caseEntry(b,r);
 sectionName(@"政务");
 pairRow(@"任命候选对比",^{jobQuery=nil;compareGroup=-1;candidates(0,0);},@"国库调整",^{treasury();});
 item(b,apEnabled?@"全部NPC可直接任命 · 开":@"全部NPC可直接任命 · 关",^{apSetToggle();});
 pairRow(@"一键满忠诚",^{full();},@"一键成年 · 预览",^{grow(0,NO);});
 pairRow(@"一键满政略",^{bulkSkill(0);},@"一键满军事",^{bulkSkill(1);});
 sectionName(@"人物与生育");
 pairRow(@"患病与赐药",^{careList(0,NO);},@"已故与复活",^{deadList(0);});
 pairRow(@"孕期看板",^{pregnancyBoard(0,NO);},@"避孕丹名册",^{pillRoster();});
 item(b,@"一键驻颜 · 年轻成年 NPC",^{youngLocks();});
 item(b,@"一键重返十八岁",^{age18Batch();});
 pairRow(@"生辰日历",^{birthdayCalendar(0,0,0);},@"贴图遗传",^{inheritancePanel();});
 sectionName(@"自定义与设置");
 pairRow(@"地点背景",^{scenery();},@"全局对话",^{globalDirectory();});

 item(b,energy?@"无限精力　开　·　点击关闭":@"无限精力　关　·　点击开启",^{
 if(energy){energy=NO;powerChoice(NO);home();return;}
 P root=permit();if(!root)return;
 owner=king();energyFloor=0;energyCount=0;sampledHP=-1;energy=YES;refill(root);powerChoice(energy);home();
 });
 }else{
 disabled(b,@"一键满忠诚");disabled(b,@"国库调整");
 disabled(b,@"一键满政略");disabled(b,@"一键满军事");
 if(energy)item(b,@"关闭无限精力",^{energy=NO;powerChoice(NO);home();});
 else if(st==1&&r&&!energyBusy(r)&&tutor()==0&&!fault)item(b,@"开启无限精力",^{
 P current=0;int status=stateNow(&current);
 if(!current||status==2||energyBusy(current)||tutor()!=0||fault){home();return;}
 owner=king();if(owner<=0||fault){home();return;}
 energyCount=0;energyFloor=0;sampledHP=-1;energy=YES;refill(current);powerChoice(energy);home();
 });
 else disabled(b,@"无限精力");
 }

 item(b,@"诊断与反馈",^{diagnose();});finish();
}
@implementation ZDController
-(void)inlineLog:(UIButton*)sender{if(trialUIBlocked()){showTrialProtection();return;}
 @try{if(!bar||!visibleReport())return;
 if(sender.tag==9){beginFullReport(queryBox.text?:@"");return;}
 
 if(sender.tag<0||sender.tag>=6)return;
 queryBox.text=@"";
 if(sender.tag)beginFullReport(fmt(@"分类·%@",filters()[sender.tag]));else selectLogs(@"");
 }@catch(id e){restoreRows();resetFullReport();currentWord=nil;inlineError=@"原页筛选未完成 · 重试";inlineStatus();}
}
-(void)replyBirthMail:(id)sender{if(trialUIBlocked()){showTrialProtection();return;}
 @try{bdMailStart(sender);}@catch(id e){bdMailStop(@"原版来信回复失败，未自动重试。",YES);}
}
-(void)hanlin132:(id)sender{
 if(!sender||sender!=hanlinBadge132)return;
 @try{
  fault=0;Rect frame;U pageID=0,listID=0;UIWindow *win=window();
  if(hanlinBadge132.superview!=win||!examField132(win,&frame,&pageID,&listID)||fault||
     !same132(hanlinPage132,hanlinList132,hanlinRun132,pageID,listID,campaign)){
   detach129();fault=0;return;
  }
  detach129();begin129(1);
 }@catch(id e){detach129();if(q129)end129(@"已停止，请核对新科进士名单。");fault=0;}
}
-(void)investigateAll129:(id)sender{
 if(trialUIBlocked()||sender!=auditBadge129)return;
 @try{
  fault=0;Rect frame;if(!frame129(window(),&frame)||!clear129()||fault){detach129();fault=0;return;}
  detach129();begin129(0);
 }@catch(id e){detach129();if(q129)end129(@"批量操作已停止，请核对弹劾列表。");fault=0;}
}
-(void)acceptAnnualFeast:(id)sender{if(trialUIBlocked()){showTrialProtection();return;}
 @try{feastStart(sender);}@catch(id e){feastStop(@"原版宫宴同意失败，未自动重试。",YES);}
}
-(void)openFilter:(id)sender{if(trialUIBlocked()){showTrialProtection();return;}
 @try{
 if(sender!=filterBadge||!visibleReport()){detachFilter();return;}
 if(bar)collapseBar();else startBar();
 }@catch(id error){if(filterBadge)[filterBadge setTitle:@"重试" forState:0];}
}
-(void)documentPickerWasCancelled:(id)picker{if(trialUIBlocked()){showTrialProtection();return;}if(received146(picker,nil))return;if(ulPickerCancelled(picker))return;artPick=nil;}
-(void)documentPicker:(id)picker didPickDocumentsAtURLs:(NSArray*)urls{if(trialUIBlocked()){showTrialProtection();return;}
 @try{
 if(received146(picker,urls))return;
 if(ulPickerChosen(picker,urls))return;
 void (^done)(NSData*)=artPick;artPick=nil;if(!done||!urls.count)return;
 NSData *d=[NSData dataWithContentsOfURL:urls[0] options:1 error:0];
 later(.36,^{fault=0;done(d);});
 }@catch(id err){artPick=nil;report(@"ZZ-ART-009",@"文件读取失败");}
}
-(void)apply145:(UIButton*)sender{if((sender==applyButton145||sender==beforeButton148)&&sender.superview==rows&&panel&&trialHoldLatched){before148=sender==beforeButton148;applyMenu145(YES);}}
-(void)toggle:(id)sender{if(trialUIBlocked()){showTrialProtection();return;}
 @try{if(panel){saveScroll();fold();}else{
 fault=0;if(ready&&thread_current()&&find("Canvas1/startgame/content")&&!fault){swControlPage();return;}fault=0;
 if(slotLabLocked()){home();return;}
 if(logList()){
 // The dedicated filter badge still controls filtering; the seal opens
 // normal home and its established state/permit gates, never native writes.
 if(bar)collapseBar();home();return;
 }
 P r=0;int st=stateNow(&r);
 if(editorPID&&(st!=3||!r||!find("Canvas1/info/bg/content/face")||infoID(r)!=editorPID||![speechKey(editorPID)isEqual:editorKey]||fault)){home();return;}
 int focused=st==3?openProfile(r):0;
 if(st==3&&resumePage&&pageOwner==king()&&!fault){
 __attribute__((objc_precise_lifetime)) Action page=resumePage;Point pos=rememberedOffset;
 if(focused&&focused!=selectedID){browse(@"",nil,0,0);}else{
 page();if(!panel){home();return;}if(rows&&pos.y>0)rows.contentOffset=(Point){0,smaller(pos.y,larger(0,rows.contentSize.h-rows.bounds.h))};
 }
 }else home();
 }}@catch(id ex){report(@"ZZ-UI-004",@"未能切换菜单");}
}
-(void)slideEnd:(UIButton*)b{slideEnded=YES;@try{[self selectRow:b];}@finally{slideEnded=NO;}}
-(void)selectRow:(UIButton*)b{if(trialUIBlocked()){showTrialProtection();return;}
 if(!panel||!b||b.tag<0||(U)b.tag>=actions.count)return;
 UIView *ancestor=b;while(ancestor&&ancestor!=panel)ancestor=ancestor.superview;
 if(ancestor!=panel)return;
 @try{generalTraceMenu(heading.text,b.tag);__attribute__((objc_precise_lifetime)) Action a=actions[b.tag];fault=0;a();}@catch(id ex){report(@"ZZ-UI-004",@"操作异常，已停止");}
}
-(void)moveStudio:(UIPanGestureRecognizer*)g{if(trialUIBlocked()){showTrialProtection();return;}
 UIWindow *w=window();if(!studio||!w||!panel||slotLabLocked())return;
 Point delta=[g translationInView:w];Rect r=panel.frame;
 editorOffset=(Point){r.x-editorHome.x+delta.x,r.y-editorHome.y+delta.y};
 [g setTranslation:(Point){0,0} inView:w];renderLayout();
}
-(void)drag:(UIPanGestureRecognizer*)g{if(trialUIBlocked()){showTrialProtection();return;}
 if(slotLabLocked())return;
 UIWindow *w=window();if(!w)return;
 Point delta=[g translationInView:w];Insets s=w.safeAreaInsets;
 fx=clamp(fx+delta.x/larger(1,w.bounds.w-s.left-s.right-64),0,1);
 fy=clamp(fy+delta.y/larger(1,w.bounds.h-s.top-s.bottom-56),0,1);
 [g setTranslation:(Point){0,0} inView:w];renderLayout();
 if(g.state>=3){
 privateSet(setting(@"ZDx"),@(fx+1));
 privateSet(setting(@"ZDy"),@(fy+1));
 }
}
-(void)press:(UILongPressGestureRecognizer*)g{if(trialUIBlocked()){showTrialProtection();return;}if(g==menuHoldGesture&&g.state==1&&!studio)diagnose();}
@end
static BOOL blockedSession(void){
 unsigned char flag=0;P f=class_get_field_from_name(dns,"ondb");
 if(f)field_static_get_value(f,&flag);return flag==1;
}
static __attribute__((noinline)) int setupTransition(int prior,int visible,int reliable){
 if(!reliable)return prior;
 return visible?(prior?1:2):0;
}
static void discardOutfit(void);
static void resetSeason145(void);
static void slotLabResetTransient(void){
 resetSeason145();
 if(apKind)apDetach();apRoot=0;apEnabled=NO;apNextTick=0;
 discardOutfit();
 if(!slotLabEnabled())return;
 fault=0;
 forgetAliases();clearProtection();clearAging();agingWarned=NO;clearCensus();if(panel||studio)fold();
 stopBar();detachFilter();clearLogs();logOwner=0;logSheet=logWasOpen=homeHadLog=NO;allSeen=YES;
 resetScenery();leaveLooks();locks=nil;lockRoot=0;artPick=nil;
 recentRosterClear();editorPID=pageOwner=selectedID=pinID=lastPage=0;lastChildren=0;listOffset146=(Point){0,0};
 editorKey=lastFilter=lastGroup=nil;resumePage=nil;lastFace=nil;groups=nil;expanded=-1;firstChoice=0;
 rememberedOffset=(Point){0,0};spPools=nil;spRules=nil;sceneIndex=rotations=lastBubble=nil;
 speaker=lastNode=globalScene=0;lastSpoken=rendered=nil;soonOnly=NO;compareGroup=-1;
 energy=NO;owner=energyYear=energyMonth=energyFloor=energyCount=0;sampledHP=sampledFrame=-1;sampledTime=0;
 resumedPower=NO;fault=0;
}
static void startFresh(void){
 dssBoundaryClear();
 discardOutfit();
 NSArray *old=lineEdits();fault=0;P af=old.count?field("af"):0;
 for(U j=0;j<old.count&&af;j++){
 fault=0;NSArray *a=old[j];
 if(a.count==3&&[readLine(af,a[0])isEqual:a[2]]&&!fault)writeLine(af,a[0],a[1]);
 }
 fault=0;
 forgetAliases();clearProtection();clearAging();agingWarned=NO;clearCensus();if(panel||studio)fold();
 stopBar();detachFilter();clearLogs();logOwner=0;logSheet=logWasOpen=homeHadLog=NO;allSeen=YES;
 resetScenery();leaveLooks();locks=nil;lockRoot=0;artPick=nil;
 recentRosterClear();editorPID=pageOwner=selectedID=pinID=lastPage=0;lastChildren=0;listOffset146=(Point){0,0};
 editorKey=lastFilter=lastGroup=nil;resumePage=nil;lastFace=nil;groups=nil;expanded=-1;firstChoice=0;
 rememberedOffset=(Point){0,0};spPools=nil;spRules=nil;sceneIndex=rotations=lastBubble=nil;
 speaker=lastNode=globalScene=0;lastSpoken=rendered=nil;soonOnly=NO;compareGroup=-1;
 energy=NO;owner=energyYear=energyMonth=energyFloor=energyCount=0;sampledHP=sampledFrame=-1;sampledTime=0;
 __attribute__((unused)) NSUserDefaults *ud=NSUserDefaults.standardUserDefaults;
 ++campaign;[ud setDouble:campaign forKey:@"ZZRun1N"];privateSelect();
 fx=.98;fy=.56;resumedPower=NO;fault=0;
}

#include "start_wear_native.h"
// Mutual exclusion limited to the disposable lab; preserve the original header and its native UI anchors.
static BOOL startWearInFlight(void){return startWearLab()&&(sw.active||sw.disabled);}
static void startWearStartIfIdle(void){
 if(!prodTrialStartAllowed()){note(@"存档状态异常或上次操作中断。",^{diagnose();});return;}
 if(slotLabArm||slotLabLoading||slotLabStageBlocked||revLabFailed()){note(@"存档操作仍未结束或复活回退未核实。请先结束操作；异常时重启游戏。",^{diagnose();});return;}
 startWearRequest();
}
static int wearAutoTicks;

static void swAutoOpen(BOOL setup){
 if(!setup){wearAutoTicks=0;return;}
 if(sw.active||sw.disabled||!startWearLab()||slotLabArm||slotLabLoading||slotLabStageBlocked||revLabFailed())return;
 if(++wearAutoTicks>32||!(wearAutoTicks==3||wearAutoTicks==8||wearAutoTicks==16||wearAutoTicks==32))return;
 if(prodTrialPending()||prodTrialWriteFault)return;
 fault=0;@try{
 startWearStatus=nil;swFinalFailure=nil;
 if(!swInstall()){
 if(sw.active){swCleanup();wearAutoTicks=33;}
 if(!startWearStatus)startWearStatus=@"ZZ-START-WEAR-01 请等女帝立绘完整显示，再点重新加载。";
 }
 else if(wearPageVisible&&panel)swControlPage();
 }@catch(id ex){if(sw.active)swCleanup();wearAutoTicks=33;startWearStatus=@"ZZ-START-WEAR-02 衣饰初始化未完成。";}fault=0;
}
static void swControlPage(void){
 fault=0;
 if(!find("Canvas1/startgame/content")||fault){fault=0;fold();return;}
 if(!sw.active){
 Box b=box(@"开局 · 服饰与发饰",startWearStatus?:@"请等女帝立绘载入。衣饰选项会自动添加到原版外貌区域下方。");
 wearPageVisible=YES;item(b,@"重新加载服饰与发饰",^{startWearStartIfIdle();});
 item(b,@"返回创角",^{fold();});finish();return;
 }
 if(!swOwner(YES)||!swOriginalEventStill()||fault){report(@"ZZ-START-WEAR-03",@"创角界面已变化，请收起后重试");return;}
 Box b=box(@"开局 · 服饰与发饰",@"展开调色可直接拖动预览。整件调色会同时改变图案。收起后使用原版确认。");
 wearPageVisible=YES;
 long ticket=generation;
 for(int group=0;group<2;group++){
 int style=sw.choice[group?5:1];S title=group?@"发饰":@"服饰";
 unsigned mask=wearMask(4,group,style);
 BOOL dye=mask!=0;
 disabled(b,fmt(@"%@ · %@　%@",title,style<0?@"未识别":fmt(@"%d",style),dye?((mask&(group?56:2))?@"局部调色":@"整件调色"):@"未识别当前部件"));
 double w=(span-6)*.5;
 for(int side=0;side<2;side++){
 int j=group*2+side;
 rowButton(side?@"下一款":@"上一款",side*(w+6),w,^{
 if(ticket!=generation||!sw.active||!swOwner(YES)||fault)return;
 swEvent(managed(sw.target[j]),swMethod);swControlPage();
 });}y+=49;
 if(!dye)continue;
 for(int k=group?3:0;k<(group?6:3);k++){
 int index=k>=3?k+3:k+2;
 S name=k%3==1?@"饱和度":k%3==2?@"明度":@"色相";
 UILabel *lab=caption(rows,fmt(@"%@　%d",name,sw.choice[index]),(Rect){0,y,span,23},15,0xffdb91);
 UISlider *sl=[UISlider new];sl.frame=(Rect){6,y+22,span-12,40};sl.minimumValue=0;sl.maximumValue=k%3==1?119:k%3==2?159:359;sl.continuous=YES;sl.value=sw.choice[index];
 sl.minimumTrackTintColor=ink(0xe9b56a,1);sl.thumbTintColor=ink(0xffe6bc,1);
 __weak UISlider *weak=sl;__weak UILabel *out=lab;
 Action action=^{
 UISlider *control=weak;if(!control||ticket!=generation||!sw.active||!swOwner(YES)||fault)return;
 int value=(int)(control.value+.5f);float raw=value;if(sw.choice[group?5:1]!=style)return;{P slider=managed(sw.slider[k]);
 if(!slider||sw.choice[group?5:1]!=style)return;
 invoke(slider,"SetValueWithoutNotify",1,(P[]){&raw});
 if(fault||(int)(real(invoke(slider,"get_value",0,0))+.5f)!=value||fault){report(@"ZZ-START-WEAR-04",@"调色滑条回读失败");return;}}
 out.text=fmt(@"%@　%d",name,value);
 if(value!=sw.choice[index]){sw.choice[index]=value;if(!swRender()){swCleanup();report(@"ZZ-START-WEAR-05",@"衣饰预览失败，已撤回本次调整");}}
 };
 sl.tag=actions.count;[actions addObject:[action copy]];
 [sl addTarget:controller action:@selector(selectRow:) forControlEvents:4096];[sl addTarget:controller action:@selector(slideEnd:) forControlEvents:448];[rows addSubview:sl];y+=66;
 }
 item(b,group?@"恢复发饰原色":@"恢复服饰原色",^{
 if(ticket!=generation||!sw.active||!swOwner(YES)||!swOriginalEventStill()||fault)return;
 for(int k=group?3:0;k<(group?6:3);k++){
 P slider=managed(sw.slider[k]);float v=k%3?100:0;
 if(slider)invoke(slider,"SetValueWithoutNotify",1,(P[]){&v});
 if(!slider||fault||real(invoke(slider,"get_value",0,0))!=v||fault){swCleanup();report(@"ZZ-START-WEAR-07",@"重置颜色未完成");return;}
 sw.choice[k>=3?k+3:k+2]=(int)v;
 }
 if(!swRender()){swCleanup();report(@"ZZ-START-WEAR-05",@"衣饰预览失败");return;}
 swControlPage();
 });
 }
 if(sw.label[2]){disabled(b,fmt(@"耳朵 · %@",earLabel(swEarChoice)));double w=(span-6)*.5;
 for(int side=0;side<2;side++){int j=4+side;rowButton(side?@"下一款":@"上一款",side*(w+6),w,^{if(ticket!=generation||!sw.active||!swOwner(YES)||fault)return;swEvent(managed(sw.target[j]),swMethod);swControlPage();});}y+=49;}
 item(b,@"返回原版创角",^{fold();});finish();
}

// Original showallhistory AND showpunish clear ongame while the exact same world
// and top portrait remain alive. Keep presentation based on actual identity, not
// ongame, a report visibility latch, a duration, or a particular modal name.
// Mode 1 is actual report (old age lifecycle); mode 2 is presentation only.
static int holdLooksInReport(void){
 if(!ready||!thread_current()){crownTraceEvent("HOLD.context",0,0,0);return 0;}
 P root=field("root0");int k=king();S key=speechKey(k);P actor=person(k);
 if(!root||k<=0||!key||!actor||fault){crownTraceEvent("HOLD.identity_unready",root,actor,k);return 0;}
 BOOL lookSame=looksRoot==root&&looksRun==campaign&&looksKing==k&&[looksKey isEqual:key];
 P tr=invoke(root,"get_transform",0,0),report=tr?childObj(tr,"alllog"):0;
 BOOL visible=report&&!fault&&boolean(invoke(report,"get_activeInHierarchy",0,0))&&!fault;
 if(fault){crownTraceEvent("HOLD.read_fault",root,report,k);return 0;}
 P img=component(find("Canvas/top/face/Image"),"Image"),boundImg=managed(crownImage),sprite=managed(crownSprite);
 if(fault){crownTraceEvent("HOLD.top_read_fault",root,img,k);return 0;}
 BOOL crownSame=boundImg&&crownActor==actor&&crownOwn(root,k,boundImg,key)&&(!img||img==boundImg)&&sprite&&existsUnity(boundImg)&&existsUnity(sprite)&&!fault;
 if(fault){crownTraceEvent("HOLD.sprite_read_fault",root,boundImg,k);return 0;}
 int mode=0;
 int nativePresentation=nativeReadOnlyPresentation(root);fault=0;
 if(visible&&lookSame){mode=1;crownTraceEvent("HOLD.report",root,report,k);}
 else if(nativePresentation==2&&lookSame){
  P infoPage=find("Canvas1/info");BOOL profile=infoPage&&boolean(invoke(infoPage,"get_activeInHierarchy",0,0))&&!fault&&infoID(root)>0&&!fault;
  mode=visible?1:(profile?3:2);
  crownTraceEvent(mode==1?"HOLD.report":mode==3?"HOLD.profile":"HOLD.punish",root,report,k);
 }else{
  if(!crownSame){crownTraceEvent("HOLD.crown_owner_mismatch",root,boundImg,k);return 0;}
  // Explicit new-game / end screens invalidate ownership. Other native role/punish,
  // settings or event modals are not an exit. If the existing top Image is hidden,
  // retain only its resources and resume on the identical Image, never write a new one.
  const char *exitNodes[]={"Canvas1/startgame","Canvas1/chooseking","Canvas1/gameend",0};
  for(int i=0;exitNodes[i]&&!fault;i++)if(find(exitNodes[i])){crownTraceEvent("HOLD.exit_screen",root,boundImg,i+1);return 0;}
  if(fault){crownTraceEvent("HOLD.exit_read_fault",root,boundImg,k);return 0;}
  mode=2;crownTraceEvent(img?"HOLD.same_owner":"HOLD.hidden_same_owner",root,boundImg,k);
 }
 if(img&&crownSame&&!fault){P raw=invoke(img,"get_sprite",0,0);if(raw&&!fault)crownOnFace(img,raw);}
 fault=0;static double nextAudit;double now=[NSDate.date timeIntervalSinceReferenceDate];
 if(mode==1&&now>=nextAudit){nextAudit=now+.28;P dict=field("faceCache");if(dict&&!fault)maintainBoundLooks(root,dict);fault=0;}
 return mode;
}
static U portraitTraceSessionID;
static P portraitTraceRoot;
static U portraitTraceRun;
static int portraitTraceYear,portraitTraceMonth;
static BOOL portraitTraceSawMonthChange,portraitTraceSawNextMonth;
static S portraitTraceBranch;
static NSMutableDictionary *portraitTraceVisits[2];
static S portraitTraceLastKey[2];
static P portraitTraceLastImage[2];
static void portraitTraceEndView(int j){portraitTraceLastKey[j]=nil;portraitTraceLastImage[j]=0;}
static void portraitTraceReset(void){
 portraitTraceRoot=0;portraitTraceRun=0;portraitTraceYear=portraitTraceMonth=0;portraitTraceSawMonthChange=portraitTraceSawNextMonth=NO;portraitTraceBranch=nil;
 for(int j=0;j<2;j++){portraitTraceVisits[j]=nil;portraitTraceEndView(j);}
}
static void portraitMenuEvidence(void){
 if(!generalTraceArmed){if(portraitTraceRoot)portraitTraceReset();portraitTraceSessionID=0;return;}
 if(portraitTraceSessionID!=generalTraceSessionID){portraitTraceReset();portraitTraceSessionID=generalTraceSessionID;}
 if(!ready||!thread_current()||UIApplication.sharedApplication.applicationState){portraitTraceEndView(0);portraitTraceEndView(1);return;}
 static double next=0;double now=[NSDate.date timeIntervalSinceReferenceDate];if(now<next&&now>next-1)return;next=now+.20;
 int saved=fault;fault=0;
 @try{
 P r=field("root0");if(!r||fault){portraitTraceReset();return;}
 int traceYear=val(r,"get_year"),traceMonth=val(r,"get_month");
 BOOL validMonth=!fault&&traceYear>0&&traceMonth>=1&&traceMonth<=12&&campaign!=0;fault=0;
 S traceBranch=privateGeneration?:@"";
 BOOL sameTraceWorld=portraitTraceRoot==r&&portraitTraceRun==campaign&&[portraitTraceBranch isEqual:traceBranch];
 if(!validMonth){portraitTraceReset();}
 else if(!sameTraceWorld||portraitTraceYear!=traceYear||portraitTraceMonth!=traceMonth){
  BOOL rollover=sameTraceWorld&&portraitTraceYear>0;
  BOOL nextMonth=rollover&&((traceYear==portraitTraceYear&&traceMonth==portraitTraceMonth+1)||(portraitTraceMonth==12&&traceMonth==1&&traceYear==portraitTraceYear+1));
  portraitTraceReset();portraitTraceRoot=r;portraitTraceRun=campaign;portraitTraceBranch=traceBranch;portraitTraceYear=traceYear;portraitTraceMonth=traceMonth;portraitTraceSawMonthChange=rollover;portraitTraceSawNextMonth=nextMonth;
  portraitTraceVisits[0]=[NSMutableDictionary new];portraitTraceVisits[1]=[NSMutableDictionary new];
 }
 BOOL report=visibleReport()!=0;fault=0;BOOL punish=find("Canvas1/punish")!=0;fault=0;
 if(report||punish){P sr=0;int st=stateNow(&sr);int err=fault;fault=0;
 generalTraceNote(@"menu.context",fmt(@"report=%d punish=%d state=%d game=%d busy=%d fault=%d",report,punish,st,inGame(),busy(r),err));}
 for(int j=0;j<2;j++){fault=0;P page=find(j?"Canvas/infotoface":"Canvas1/info");
 if(!page||fault){portraitTraceEndView(j);continue;}
 int pid=j?rootInt(r,"tofaceid"):infoID(r);
 P img=component(find(j?"Canvas/infotoface/face/Image":"Canvas1/info/bg/content/face"),"Image");
 if(pid<=0||!img||fault){portraitTraceEndView(j);continue;}
 S key=speechKey(pid);BOOL custom=key.length&&thumbStyle(pid,key);if(fault||!custom){portraitTraceEndView(j);continue;}
 // Only observed appearances during an armed diagnostic session are counted.
 int visit=-1;BOOL newObservedView=NO;
 if(validMonth&&portraitTraceVisits[j]){
  newObservedView=portraitTraceLastImage[j]!=img||![portraitTraceLastKey[j]isEqual:key];
  NSNumber *prior=portraitTraceVisits[j][key];
  if(newObservedView&&(prior||portraitTraceVisits[j].allKeys.count<4096)){
   int count=prior?prior.intValue:0;if(count<2147483647)count++;
   portraitTraceVisits[j][key]=@(count);
  }
  NSNumber *observed=portraitTraceVisits[j][key];visit=observed?observed.intValue:-1;
  portraitTraceLastImage[j]=img;portraitTraceLastKey[j]=key;
 }
 P source=invoke(img,"get_sprite",0,0),active=invoke(img,"get_overrideSprite",0,0),cr=invoke(img,"get_canvasRenderer",0,0);
 float alpha=cr?real(invoke(cr,"GetAlpha",0,0)):-1;
 BOOL mapped=thumbOwner(r,pid,img,key);P native=0;
 if(mapped&&!fault)native=thumbCache(field("faceCache"),pid);
 int masked=0;float maskLeft=0;for(int k=0;k<160;k++)if(masks[k].img&&managed(masks[k].img)==img){masked=1;maskLeft=(float)larger(0,masks[k].until-now);break;}
 int cameraBusy=-1;if(j){P fc=movementCamera(r,pid,img);if(fc&&!fault){unsigned char running=0;if(wearTraceField(fc,"onshow",&running)&&!fault)cameraBusy=running?1:0;}fault=0;}
 P appliedSprite=managed(viewApplied[j]);BOOL applied=appliedSprite&&active==appliedSprite&&!fault;
 generalTraceNote(j?@"portrait.move.gate":@"portrait.detail.gate",fmt(@"report=%d game=%d busy=%d year=%d month=%d observedVisit=%d firstObserved=%d newObservedView=%d observedMonthChange=%d observedNextMonth=%d request=%d native=%d src=%d override=%d alpha=%.2f mask=%d maskLeft=%.2f applied=%d cameraBusy=%d needs=%d blocked=%d waiting=%d fault=%d",report,inGame(),busy(r),validMonth?traceYear:0,validMonth?traceMonth:0,visit,visit==1,newObservedView,portraitTraceSawMonthChange,portraitTraceSawNextMonth,mapped,native&&native==source,source!=0,active&&active!=source,alpha,masked,maskLeft,applied,cameraBusy,viewNeeds[j],viewBlocked[j],j?movementWaiting:0,fault));
 }
 }@catch(id ex){}@finally{fault=saved;}
}
#include "review148.inc"
static void trialHoldTick(void){
 if(UIApplication.sharedApplication.applicationState)return;
 UIWindow *w=window();if(!w)return;
 static BOOL shown;BOOL rebuild=!shown||w!=seal.superview||menuHoldGesture;
 if(!controller)controller=[ZDController new];
 if(rebuild){releaseMenuHold();rebuilding=YES;fold();rebuilding=NO;[seal removeFromSuperview];
  seal=button(w,@"奏折",(Rect){0,0,54,46},@selector(toggle:));renderLayout();shown=YES;}
}
static void tick(void){
 if(slotLabLoading||slotLabArm||dualBlocked||privateFault)resetFresh129();
 ZZFenceMode fence=trialFenceMode();
 if(q129||fence==ZZ_FENCE_HOLD||fence==ZZ_FENCE_OWNED||nldDiagnosticActive())detach129();
 if(q129){if(fence==ZZ_FENCE_HOLD||fence==ZZ_FENCE_OWNED||nldDiagnosticActive()||UIApplication.sharedApplication.applicationState){q129=nil;branch129=nil;}else{@try{step129();}@catch(id e){end129(@"B04 执行异常，未重试。");}return;}}
 if(fence==ZZ_FENCE_HOLD){trialHoldTick();return;}
 if(fence==ZZ_FENCE_OWNED){
  // Only the already-authorized in-process slot load may continue its existing state machine.
  // Ordinary UI callbacks, timers and all other periodic routes stay blocked.
  if([prodTrialToken[1]isEqual:@"slot-read"]&&!dualBlocked&&!slotLabStageBlocked&&(slotLabArm||(slotLabLoading&&!slotLabObserved))){
   if(!UIApplication.sharedApplication.applicationState){if(slotLabArm)slotLabTick();else slotLabWatchLoad();}return;
  }
  latchTrialFence(fmt(@"REV-REC-02 %@",slotLabStatus?:@"读档未完成最终核验，奏折已暂停。"));trialHoldTick();return;
 }
 // Suspend all add-on automation during the explicitly armed native-location diagnostic only.
 // The independent receipt timer and ordinary original native UI remain active.
 if(nldDiagnosticActive()){generalTraceTick();return;}
o124tick();
 generalTraceTick();crownTraceSample();maskPump();portraitMenuEvidence();if(ready&&thread_current())apTick();
 if(UIApplication.sharedApplication.applicationState){clearPortraitMasks();detachFilter();bdMailDetach();if(bdMailQueue)bdMailStop(nil,NO);detach129();feastDetach();if(feastQueue)feastStop(nil,NO);return;}
 if(artPick&&seal.superview&&((UIWindow*)seal.superview).rootViewController.presentedViewController)return;
 UIWindow *w=window();if(!w){releaseMenuHold();return;}
 if(!controller){
 controller=[ZDController new];
 campaign=(U)[NSUserDefaults.standardUserDefaults doubleForKey:@"ZZRun1N"];privateSelect();
 /* Persistent unresolved markers are classified before ordinary initialization. */
 double x=privateDouble(setting(@"ZDx")),y0=privateDouble(setting(@"ZDy"));
 if(x>=1&&x<=2)fx=x-1;if(y0>=1&&y0<=2)fy=y0-1;
 }
 if(w!=seal.superview||menuHoldWindow!=w||!menuHoldGesture){detachFilter();bdMailDetach();if(bdMailQueue)bdMailStop(nil,NO);detach129();feastDetach();if(feastQueue)feastStop(nil,NO);
 releaseMenuHold();fold();[seal removeFromSuperview];
 seal=button(w,@"奏折",(Rect){0,0,54,46},@selector(toggle:));
 line(seal,0xe5b36b,13);seal.backgroundColor=ink(0x601b1c,.96);
 [seal addGestureRecognizer:[[UIPanGestureRecognizer alloc]initWithTarget:controller action:@selector(drag:)]];
 UILongPressGestureRecognizer *hold=[[UILongPressGestureRecognizer alloc]initWithTarget:controller action:@selector(press:)];
 hold.numberOfTouchesRequired=3;hold.minimumPressDuration=1.5;hold.cancelsTouchesInView=NO;hold.delaysTouchesBegan=NO;hold.delaysTouchesEnded=NO;[w addGestureRecognizer:hold];menuHoldWindow=w;menuHoldGesture=hold;
 }
 if(panel&&(lastWidth!=w.bounds.w||lastHeight!=w.bounds.h)){
 if(wearPageVisible){swControlPage();}else if(studio){painted=NO;appearance(studio,nil,nil);}else if(editorPID){home();}else if(resumePage&&ready&&inGame()){
 __attribute__((objc_precise_lifetime)) Action page=resumePage;
 Point old=rows.contentOffset;page();if(rows)rows.contentOffset=old;
 }else home();
 }
 lastWidth=w.bounds.w;lastHeight=w.bounds.h;
 if(panel)[w bringSubviewToFront:panel];renderLayout();
 if(!bindAPI()||!thread_current())return;
 fault=0;
 static int checked,setup;static BOOL nativeMenuWasPresented;
 if(slotLabResumePending&&slotLabEnabled()){discardOutfit();checked=setup=0;slotLabResumePending=NO;}
 P creation=find("Canvas1/startgame/content");
 int edge=setupTransition(setup,creation!=0,!fault);
 setup=edge!=0;
 if(edge==2){
  if(slotLabEnabled()&&(slotLabArm||slotLabLoading||dualBlocked||slotLabStageBlocked)){
   static P seen;static double since;double now=[NSDate.date timeIntervalSinceReferenceDate];
   if(creation!=seen||now<since||now-since>4){seen=creation;since=now;}
   if(now-since<.6){setup=0;return;}seen=0;
  }
  if(sw.active)swCleanup();
  if(slotLabEnabled()){
   if(trialUIBlocked()){setup=0;showTrialProtection();return;}
   resumeMenu();slotLabResumePending=NO;slotLabStatus=nil;wearAutoTicks=0;
  }
  resetFresh129();startFresh();checked=0;
 }
 if(slotLabArm&&slotLabEnabled()){bdMailDetach();if(bdMailQueue)bdMailStop(nil,NO);detach129();feastDetach();if(feastQueue)feastStop(nil,NO);slotLabTick();return;}
 // Interrupted transactions never auto-reconcile at startup.
 if(panel&&showingHome&&interruptedRead()){bdMailDetach();if(bdMailQueue)bdMailStop(nil,NO);detach129();feastDetach();if(feastQueue)feastStop(nil,NO);recoverPage();return;}
 if((slotLabStageBlocked||privateFault||dualBlocked)&&slotLabEnabled()){bdMailDetach();if(bdMailQueue)bdMailStop(nil,NO);detach129();feastDetach();if(feastQueue)feastStop(nil,NO);return;}
 if(slotLabLoading&&slotLabEnabled()){bdMailDetach();if(bdMailQueue)bdMailStop(nil,NO);detach129();feastDetach();if(feastQueue)feastStop(nil,NO);slotLabWatchLoad();return;}
 if(saveTraceArmed)saveTraceObserve();
 fault=0;
 if(!setup&&wearPageVisible&&panel)fold();
 if(!setup){bdMailWatch();feastWatch();watch129();}else{bdMailDetach();if(bdMailQueue)bdMailStop(nil,NO);detach129();feastDetach();if(feastQueue)feastStop(nil,NO);}
 fault=0;
 swAutoOpen(setup);
 if(sw.active||pendingOutfit)startWearTick(setup);
 if(setup){fault=0;return;}
 fault=0;watchLog();fault=0;
 BOOL nativeGame=inGame();
 if(!nativeGame){
  P presentationRoot=field("root0");BOOL presentation=!fault&&nativeReadOnlyPresentation(presentationRoot)==2&&!fault;fault=0;
  int held=holdLooksInReport();crownTraceEvent(held==1?"TICK.report":held==2?"TICK.settlement":held==3?"TICK.profile":"TICK.exit",0,0,held);
  if(held&&presentation){
   P profile=find("Canvas1/info");BOOL active=profile&&boolean(invoke(profile,"get_activeInHierarchy",0,0))&&!fault;
   P root=field("root0");int pid=active?infoID(root):0;P img=active?component(find("Canvas1/info/bg/content/face"),"Image"):0;
   S key=pid>0?speechKey(pid):nil;
   if(pid>0&&img&&viewOwner(0,root,pid,img,key)&&!fault)syncBoundView(0,root,pid,img,NO);
   fault=0;
  }
  BOOL holdAge=held==1&&hasRejuvenationLocks()&&agingRoot==lockRoot&&agingRoot==looksRoot&&agingCampaign==campaign&&agingKing==looksKing;fault=0;
  BOOL keepRoster=presentation&&rosterScopeCurrent(presentationRoot);fault=0;
  if(panel&&rosterVisible&&!keepRoster){fold();recentRosterClear();}
  else if(!keepRoster&&panel&&presentation&&!paused){if(showingHome)home();else fold();}
  else if(!presentation&&nativeMenuWasPresented&&panel){fold();}
  nativeMenuWasPresented=presentation;
  if(studio)fold();if(bgImageRef)resetScenery();forgetAliases();clearCensus();clearProtection();if(!holdAge){clearAging();agingWarned=NO;}resumedPower=NO;if(!logWasOpen){clearLogs();logOwner=0;}editorPID=0;editorKey=nil;artPick=nil;speaker=0;lastNode=0;lastSpoken=nil;rendered=nil;energy=NO;
  if(!held){if(locks||styles||stills||styledIDs||crownImage)leaveLooks();clearLooksOwner();}if(!holdAge)locks=nil;checked=0;lastFace=nil;sceneIndex=nil;lastBubble=nil;
  fault=0;
  if(keepRoster){refreshRosterProjection(presentationRoot,YES);keepRoster=rosterScopeCurrent(presentationRoot);fault=0;}
  if(!keepRoster){resumePage=nil;pageOwner=0;groups=nil;selectedID=0;pinID=0;lastFilter=nil;lastGroup=nil;lastPage=lastChildren=0;recentRosterClear();}
  return;}
 nativeMenuWasPresented=NO;
 P r=field("root0");if(!r||fault){clearAging();return;}if(agingRoot&&r!=agingRoot)clearAging();if(energyBusy(r)){crownTraceEvent("TICK.busy",r,0,0);holdLooksInReport();fault=0;return;}
 if(studio&&(infoID(r)!=studio||!find("Canvas1/info/bg/content/face")||![speechKey(studio)isEqual:studioKey]||fault)){fold();return;}
 if(!tutor()&&!fault&&king()>0&&!fault&&bindAdditions()){
 static double aliasRetry;static int aliasAttempts;
 double now=[NSDate.date timeIntervalSinceReferenceDate];
 if(aliasRoot!=r){aliasAttempts=0;aliasRetry=0;}
 if(aliasRoot!=r||(aliasAttempts<3&&now>=aliasRetry&&aliasCount<(int)aliasList().count)){
 refreshAliases(r);aliasAttempts++;aliasRetry=now+2;}}fault=0;
 if(!tutor()&&!fault)syncPills(r,NO);fault=0;
 if(!tutor()&&!fault)followScenery(r);fault=0;
 if(!checked&&tutor()==0&&!fault&&king()>0&&!fault){restoreEdits();if(!fault)resumePeople(r);checked=!fault;}
 if(panel&&showingHome&&paused&&!busy(r)){P rr=0;if(stateNow(&rr)==3)home();fault=0;}
 if(panel&&rosterVisible&&!busy(r)&&!fault){P menuRoot=0;int menuState=stateNow(&menuRoot);if(menuState>=2&&menuRoot==r)refreshRosterProjection(r,menuState!=3);else{fold();recentRosterClear();}fault=0;}
 if(!fault){if(!speechTimer){if(!panel&&find("Canvas/infotoface")&&!fault&&!tutor()&&!fault){spWarm(r);if(!fault)spPrepare122();}else if(!fault)spUndo122();}if(!fault)watchSpeech(r);if(!fault)spStart(r);}
 fault=0;if(locks)checkLocks(r);else clearAging();
 fault=0;if(!busy(r)&&!tutor()&&!fault){watchBirths(r);fault=0;matureFaces(NO);fault=0;renderStyles(r,NO);}
 fault=0;@try{if(checked)freshTick129(r);}@catch(id e){stopFresh129=YES;}fault=0;watchBubbles(r);
 fault=0;
 if(!resumedPower&&!energy&&!studio&&!busy(r)&&!tutor()&&!fault&&king()>0&&!fault){
 resumedPower=YES;
 if(privateDouble(setting(@"ZZPower1M"))==1){
 owner=king();energyFloor=0;energyCount=0;sampledHP=-1;energy=YES;
 if(showingHome)home();
 }}
 if(!energy||fault||tutor()||fault)return;
 if(king()!=owner||fault){energy=NO;return;}
 if(blockedSession()){
 energy=NO;powerChoice(NO);if(showingHome)home();report(@"ZZ-HP-004",@"本次运行已出现互动结算异常。请彻底退出游戏再打开，随后重新开启无限精力。");return;}
 int prior=energyCount;refill(r);
 if(showingHome&&energy&&summaryLabel&&prior!=energyCount){
 int hp=val(r,"get_hp"),mo=val(r,"get_month"),yr=val(r,"get_year");
 long long money=amount(invoke(r,"get_money",0,0));
 if(!fault)summaryLabel.text=fmt(@"第 %d 年　%d 月　·　国库 %lld 金　·　精力 %d\n结算后补至 %d　已补充 %d 次",yr,mo,money,hp,energyFloor>17?17:energyFloor,energyCount);
 }
}
__attribute__((constructor)) static void start(void){
 dispatch_async(&_dispatch_main_q,^{
 if(menuTickTimer)return;menuTickTimer=[NSTimer scheduledTimerWithTimeInterval:.15 repeats:YES block:^(NSTimer*tm){
 @autoreleasepool { @try {tick();} @catch(id exc){energy=NO;static BOOL logged;if(!logged){logged=YES;report(@"ZZ-BOOT-001",@"菜单初始化异常");}} }
 }];
 });
}

#include "native_readonly_adapter.inc"
#include "native_slot_receipt_verify.inc"
#include "native_slot_receipt_boundary.inc"
#include "native_harem_readonly.inc"
#include "native_existing_npc_selection.inc"
#include "native_request_preflight.inc"
#include "pbridge_native.inc"
#include "pbridge_json_native.inc"
#include "native_readonly_diagnostic.inc"
#include "native_request_preflight_diagnostic.inc"

// Same direction as the roster: this NPC's affection towards the ruler.
#include "pageant137.h"
static BOOL eligible136(StoryIdentity owner,int pid){
 if(pid<=0||pid==owner.king)return NO;
 P q=person(pid);BOOL plain=NO;
 if(!q||fault||!nrasMatches(q,pid,NRAS_PLAIN_COMMONER,&plain)||!plain||fault)return NO;
 int age=val(q,"get_age"),sex=val(q,"get_sex");
 if(fault||age<18||sex!=3)return NO;
 int affection=rel(q,"getlove",owner.king);
 return !fault&&pageant136CoreEligible(1,plain,age,sex,1,affection);
}
static NSArray *o124existingRows(StoryIdentity owner,int target){
 int saved=fault;fault=0;
 @try{
  if(target<6||target>100||!storyCheck(owner,privateGeneration)||person(owner.king)!=owner.actor||fault)return nil;
  int hits=0;P lives=field("liveperson");
  NSArray *snapshot=lives?revLabList(lives,-1,&hits):nil;
  if(!snapshot||fault)return nil;
  NSMutableArray *eligible=[NSMutableArray new];NSMutableDictionary *seen=[NSMutableDictionary new];
  for(U i=0;i<snapshot.count;i++){
   int pid=[snapshot[i]intValue];if(pid<=0||pid==owner.king||seen[@(pid)])continue;
   seen[@(pid)]=@1;BOOL ok=eligible136(owner,pid);if(fault)return nil;if(!ok)continue;
   S key=speechKey(pid);if(!key||fault)return nil;NSArray *row=@[@(pid),key];
   if(v7rowValid(row,YES)){[eligible addObject:row];}if(fault)return nil;
  }
  if(field("liveperson")!=lives||![snapshot isEqual:revLabList(lives,-1,&hits)]||!storyCheck(owner,privateGeneration)||fault)return nil;
  // Uniform deterministic sample without replacement: select at most floor(target/2) eligible NPCs by season rank.
  NSMutableArray *pool=[NSMutableArray new];for(U i=0;i<eligible.count;i++){
   unsigned pid=(unsigned)[eligible[i][0]intValue];unsigned rank=rank137((unsigned)owner.run,(unsigned)owner.king,(unsigned)owner.year,(unsigned)owner.month,pid);
   [pool addObject:@[@((U)rank),eligible[i]]];
  }
  NSMutableArray *selected=[NSMutableArray new];unsigned cap=existingCap137((unsigned)target);if(cap>pool.count)cap=(unsigned)pool.count;
  while(selected.count<cap&&pool.count){
   U best=0;unsigned bestRank=(unsigned)[pool[0][0]unsignedLongValue];
   for(U i=1;i<pool.count;i++){unsigned rank=(unsigned)[pool[i][0]unsignedLongValue];if(rank<bestRank){best=i;bestRank=rank;}}
   NSArray *row=pool[best][1];[pool removeObjectAtIndex:best];int pid=[row[0]intValue];
   if(joins137((unsigned)owner.run,(unsigned)owner.king,(unsigned)owner.year,(unsigned)owner.month,(unsigned)pid))[selected addObject:row];
  }
  return [selected copy];
 }@catch(id ex){return nil;}@finally{fault=saved;}
}
static BOOL o124existingValid(StoryIdentity owner,NSArray *row){
 if(!storyArray(row,2,2)||!storyCheck(owner,privateGeneration)||fault)return NO;
 int pid=[row[0]intValue];P lives=field("liveperson");
 return lives&&boolean(invoke(lives,"Contains",1,(P[]){&pid}))&&!fault&&eligible136(owner,pid)&&v7rowValid(row,YES)&&!fault;
}

#include "native_dialogue_adapter.inc"
#include "native_dialogue_diagnostic.inc"

#include "native_narration_adapter.inc"
#include "native_role_name_resolver.inc"

#include "private_arbitrary_graph.inc"
#include "native_narration_diagnostic.inc"

#include "virtual_location_click.inc"
#include "native_location_registry.h"
#include "native_location_scope_api.h"
#include "native_history_label_api.h"
#include "native_location_host_api.h"
#include "native_location_minimal_diagnostic.inc"
#include "native_monthly_report_adapter.inc"
#include "native_role_name_report_bridge.inc"

#include "native_event_sentinel.inc"
#include "native_month_observer.inc"
#include "native_chat_event_diagnostic.inc"
#include "native_admission_receipt.inc"
#include "native_admission_manual_event.inc"
#include "native_request_observer_readonly.inc"

#include "native_recognition_adapter.inc"
#include "native_recognition_selection.inc"
#include "native_recognition_diagnostic.inc"

#include "virtual_scene_preview.inc"
#include "virtual_scene_walk_receipts.inc"
#include "local_panel_scene.inc"

/* No private multiflow preview can own a session or month. */
static BOOL pmObservationActive(void){return NO;}
static BOOL pmMonthOwned(void){return NO;}
static BOOL pmMonthOwnerMatches(void){return NO;}

static BOOL vsObservationActive(void){return vsLeaseMode!=0||vsEntryOwned||vsRootH||vsSentinelH;}

static int npaObservationRank(void){return npaManualWaiting?npaManualRank:0;}
