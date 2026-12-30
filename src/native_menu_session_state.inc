/* Dialog state shared by ordinary menu sessions. */
static S v4uiReason,swSelfReason;
static unsigned v4nDetail;
static Box v4nToken;
static NSMutableArray *v4nDialogButtons;
static NSMutableArray *v4nFaces;
static StoryIdentity v4nOwner;
static S v4nBranch;
static U v4nSerial;
typedef BOOL (*NativeMenuScope)(StoryIdentity,S);
static NativeMenuScope v4nScope;
static BOOL v4nReady;
