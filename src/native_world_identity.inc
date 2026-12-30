// Read only stable game root / king / person object / date and existing storage branch.
typedef struct {P root,actor,config;U run;int king,year,month;} StoryIdentity;
// Shared native page resolver: root0 owns the main Canvas; other verified canvas roots are separate.
// Always resolve relative to the real native Transform, never invent a scene or use the MOD hierarchy.

static BOOL storySettingsStable(P r,P cfg){
 // Native root.canSaveFromConfig verifies current original config+game flags; no saving or Unity mutation.
 if(!r||!bdMailActive(cfg)||!class_get_method_from_name(object_get_class(r),"canSaveFromConfig",0)||!boolean(invoke(r,"canSaveFromConfig",0,0))||fault)return NO;
 const char *no[]={"Canvas1/startgame","Canvas1/chooseking","Canvas1/gameend","Canvas1/punish","Canvas1/info","Canvas/infotoface","Canvas1/yesorno","Canvas1/yesornowithrect","Canvas1/yesornowithbt","Canvas1/enterwithrect","Canvas1/enterwithbt","Canvas1/enterwithchild","Canvas1/map","Canvas1/movelist",0};
 for(int i=0;no[i]&&!fault;i++)if(find(no[i]))return NO;return !fault&&!logList()&&!fault;
}
static S storyContextReason;
static StoryIdentity storyIdentityMode(BOOL config){
 StoryIdentity x={0};storyContextReason=@"I01 运行时/存档未就绪";if(!ready||!thread_current()||privateFault||!campaign||slotLabLocked()||artPick||studio||UIApplication.sharedApplication.applicationState)return x;
 P r=0;int state=stateNow(&r);storyContextReason=fmt(@"I02 当前游戏状态=%d fault=%d",state,fault);if(state!=3||fault)return x;
 P cfg=config?storyNativePage(r,"Canvas1","config"):0;
 if(config){storyContextReason=@"I03 原版设置未就绪";if(!storySettingsStable(r,cfg)||fault)return x;}
 else{storyContextReason=@"I04 当前画面不满足管理条件，请查看移动状态";if(!storyStable(r)||fault)return x;}
 int k=king(),y0=val(r,"get_year"),m=val(r,"get_month");P p=person(k);
 storyContextReason=fmt(@"I05 人物/日期不可读 fault=%d",fault);if(!p||fault||y0<1||m<1||m>12)return x;storyContextReason=@"I00 就绪";return (StoryIdentity){r,p,cfg,campaign,k,y0,m};
}
static StoryIdentity storyIdentity(void){return storyIdentityMode(NO);}
static BOOL storySame(StoryIdentity a,StoryIdentity b){return a.root&&a.root==b.root&&a.actor&&a.actor==b.actor&&a.config==b.config&&a.run==b.run&&a.king==b.king&&a.year==b.year&&a.month==b.month;}
static BOOL storyCheck(StoryIdentity a,S branch){return storySameBranch(branch,privateGeneration)&&storySame(a,storyIdentityMode(a.config!=0));}
