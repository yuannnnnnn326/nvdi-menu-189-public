/* Ephemeral private trial registry only: native registration is not a save contract. */
static NSArray *nlRegRows;
static P nlRegRoot;
static U nlRegRun;
static S nlRegBranch;
static BOOL nlRegAllowed(int n,int tpl);
static BOOL nlRegDefinition(int n,int tpl,S project,S key,S title);
static BOOL nlRegMap(P map);
static BOOL nlRegReady(void);
static BOOL nlRegKey(id x){
 if(![x isKindOfClass:[NSString class]]||![x length]||[x length]>64)return NO;
 for(U j=0;j<[x length];j++){unsigned short c=[x characterAtIndex:j];if(!((c>='a'&&c<='z')||(c>='A'&&c<='Z')||(c>='0'&&c<='9')||c=='_'||c=='-'))return NO;}return YES;
}
static BOOL nlRegReady(void){return nlRegRows.count&&nlRegRoot&&nlRegRoot==field("root0")&&nlRegRun==campaign&&storySameBranch(nlRegBranch,privateGeneration)&&!fault;}
static BOOL nlRegAllowed(int n,int tpl){
 if(!nlRegReady()||n<8||n>97||tpl>7)return NO;
 for(U j=0;j<nlRegRows.count;j++){NSArray *a=nlRegRows[j];if([a[0]intValue]==n)return tpl<0||[a[4]intValue]==tpl;}return NO;
}
static BOOL nlRegDefinition(int n,int tpl,S project,S key,S title){
 if(!nlRegAllowed(n,tpl))return NO;
 for(U j=0;j<nlRegRows.count;j++){NSArray *a=nlRegRows[j];if([a[0]intValue]==n)return [a[1]isEqual:project]&&[a[2]isEqual:key]&&[a[3]isEqual:title];}return NO;
}
