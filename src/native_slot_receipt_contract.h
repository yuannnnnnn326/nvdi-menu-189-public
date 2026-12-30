#ifndef NATIVE_SLOT_RECEIPT_CONTRACT_H
#define NATIVE_SLOT_RECEIPT_CONTRACT_H
/* In-memory verification token for the existing menu save-slot diagnostic.
 * No original save/load invocation, disk write, gameplay write, hook, or runtime attachment.
 * Caller MUST be the trusted existing successful slot transaction boundary.
 * Never deserialize receipt/flags from authored or imported JSON. */
typedef unsigned long long DSU64;
typedef struct {unsigned char bytes[32];} DSHash;
enum {DS_SLOT_CAPTURE=1,DS_SLOT_RESTORE=2};
enum {DS_SOURCE_UNTRUSTED=0,DS_SOURCE_SLOT_CAPTURE_FINAL=1,DS_SOURCE_DUAL_RESTORE_FINAL=2};
enum {DS_ORIGINAL_OK=1,DS_INDEX_EXACT=2,DS_NATIVE_EXACT=4,DS_ARCHIVE_EXACT=8,DS_CAMPAIGN_EXACT=16,DS_WORLD_EXACT=32,DS_IDLE=64,DS_PRIVATE_COMMIT=128,DS_JOURNAL_RESOLVED=256,DS_REPORT_EXACT=512};
#define DS_COMMON (DS_ORIGINAL_OK|DS_INDEX_EXACT|DS_NATIVE_EXACT|DS_ARCHIVE_EXACT|DS_CAMPAIGN_EXACT|DS_WORLD_EXACT|DS_IDLE)
#define DS_RESTORE_REQUIRED (DS_COMMON|DS_PRIVATE_COMMIT|DS_JOURNAL_RESOLVED|DS_REPORT_EXACT)
typedef struct {
 DSU64 campaign;int slot;char generation[25];
 DSHash install_namespace,native_content,archive_record;
 int king,year,month;
} DSSlotKey;
typedef struct {int operation,source;unsigned verified;DSSlotKey key;} DSVerifiedBoundary;
typedef struct {int valid,operation;DSSlotKey key;} DSSlotReceipt;
static int dsHashValid(DSHash h){unsigned any=0;for(int i=0;i<32;i++)any|=h.bytes[i];return any!=0;}
static int dsHashEqual(DSHash a,DSHash b){unsigned x=0;for(int i=0;i<32;i++)x|=a.bytes[i]^b.bytes[i];return x==0;}
static int dsGenerationValid(const char*g){
 for(int i=0;i<25;i++){if(!g[i])return i>0;if(g[i]<'0'||g[i]>'9')return 0;}return 0;
}
static int dsGenerationEqual(const char*a,const char*b){
 if(!dsGenerationValid(a)||!dsGenerationValid(b))return 0;
 for(int i=0;i<25;i++){if(a[i]!=b[i])return 0;if(!a[i])return 1;}return 0;
}
static int dsKeyValid(DSSlotKey k){return k.campaign>0&&k.slot>=1&&k.slot<=3&&dsGenerationValid(k.generation)&&dsHashValid(k.install_namespace)&&dsHashValid(k.native_content)&&dsHashValid(k.archive_record)&&k.king>0&&k.year>0&&k.month>=1&&k.month<=12;}
static int dsKeyEqual(DSSlotKey a,DSSlotKey b){
 return dsKeyValid(a)&&dsKeyValid(b)&&a.campaign==b.campaign&&a.slot==b.slot&&dsGenerationEqual(a.generation,b.generation)&&
 dsHashEqual(a.install_namespace,b.install_namespace)&&dsHashEqual(a.native_content,b.native_content)&&dsHashEqual(a.archive_record,b.archive_record)&&a.king==b.king&&a.year==b.year&&a.month==b.month;
}
static int dsReceipt(DSVerifiedBoundary b,DSSlotReceipt*out){
 if(!out)return 0;*out=(DSSlotReceipt){0};
 if(!dsKeyValid(b.key))return 0;
 if(b.operation==DS_SLOT_CAPTURE){if(b.source!=DS_SOURCE_SLOT_CAPTURE_FINAL||b.verified!=DS_COMMON)return 0;}
 else if(b.operation==DS_SLOT_RESTORE){if(b.source!=DS_SOURCE_DUAL_RESTORE_FINAL||b.verified!=DS_RESTORE_REQUIRED)return 0;}
 else return 0;
 *out=(DSSlotReceipt){1,b.operation,b.key};return 1;
}
#endif
