
#ifndef PBRIDGE_JSON_H
#define PBRIDGE_JSON_H
/* Strict inspection graph parser: no allocation, IO, arbitrary native calls or
 * execution. Caller owns input buffer and scratch/output for entire session.
 * Canonical key/id/variable names use literal UTF-8, not JSON escapes; content
 * text remains a validated JSON string slice for a future UI decoder. */
#include "pbridge_core.h"
#define PJ_MAX_BYTES 1048576
#define PJ_MAX_TOKENS 65536
#define PJ_MAX_DEPTH 24
typedef struct {int kind,start,len,end,count;} PJTok;
typedef struct {const unsigned char*s;int n,p,nt,err;PJTok tok[PJ_MAX_TOKENS];} PJParse;
typedef struct {int at,len;} PJSlice;
typedef struct {PBPlan plan;PBNode nodes[PB_MAX_NODES];PJSlice ids[PB_MAX_NODES],roles[PB_MAX_ROLES],keys[64],vars[PB_MAX_VARS],text[PB_MAX_NODES],choiceIDs[PB_MAX_NODES][8],choiceLabels[PB_MAX_NODES][8];const unsigned char*source;int size;} PJGraph;
enum{PJ_OBJ=1,PJ_ARR,PJ_STR,PJ_NUM,PJ_TRUE,PJ_FALSE};
static int pjEq(PJParse*p,int ti,const char*s){if(ti<0||p->tok[ti].kind!=PJ_STR)return 0;PJTok*t=&p->tok[ti];int i=0;while(s[i]&&i<t->len&&p->s[t->start+i]==(unsigned char)s[i])i++;return i==t->len&&!s[i];}
static int pjSame(PJParse*p,int a,int b){if(a<0||b<0)return 0;PJTok*x=&p->tok[a],*y=&p->tok[b];if(x->kind!=PJ_STR||y->kind!=PJ_STR||x->len!=y->len)return 0;for(int i=0;i<x->len;i++)if(p->s[x->start+i]!=p->s[y->start+i])return 0;return 1;}
static void pjWs(PJParse*p){while(p->p<p->n&&(p->s[p->p]==' '||p->s[p->p]=='\r'||p->s[p->p]=='\n'||p->s[p->p]=='\t'))p->p++;}
static int pjTake(PJParse*p,int c){pjWs(p);if(p->p>=p->n||p->s[p->p]!=c)return 0;p->p++;return 1;}
static int pjHex(unsigned char c){return c>='0'&&c<='9'?c-'0':c>='a'&&c<='f'?c-'a'+10:c>='A'&&c<='F'?c-'A'+10:-1;}
static int pjU4(PJParse*p){int v=0;for(int i=0;i<4;i++){if(p->p>=p->n)return -1;int x=pjHex(p->s[p->p++]);if(x<0)return -1;v=(v<<4)|x;}return v;}
static int pjUTF8(PJParse*p,unsigned c){int n=c>=0xc2&&c<=0xdf?1:c>=0xe0&&c<=0xef?2:c>=0xf0&&c<=0xf4?3:0;if(!n||p->p+n>p->n)return 0;unsigned u=p->s[p->p];if((c==0xe0&&u<0xa0)||(c==0xed&&u>=0xa0)||(c==0xf0&&u<0x90)||(c==0xf4&&u>=0x90))return 0;for(int i=0;i<n;i++)if((p->s[p->p++]&0xc0)!=0x80)return 0;return 1;}
static int pjString(PJParse*p,PJTok*t){t->kind=PJ_STR;t->start=++p->p;while(p->p<p->n){unsigned c=p->s[p->p++];if(c=='"'){t->len=p->p-1-t->start;return 1;}if(c<32)return 0;if(c=='\\'){if(p->p>=p->n)return 0;c=p->s[p->p++];if(c=='u'){int u=pjU4(p);if(u<=0||(u>=0xdc00&&u<=0xdfff))return 0;if(u>=0xd800&&u<=0xdbff){if(p->p+2>p->n||p->s[p->p++]!='\\'||p->s[p->p++]!='u')return 0;int v=pjU4(p);if(v<0xdc00||v>0xdfff)return 0;}}else if(c!='"'&&c!='\\'&&c!='/'&&c!='b'&&c!='f'&&c!='n'&&c!='r'&&c!='t')return 0;}else if(c>=128&&!pjUTF8(p,c))return 0;}return 0;}
static int pjLiteral(PJParse*p,const char*s){for(int i=0;s[i];i++)if(p->p>=p->n||p->s[p->p++]!=(unsigned char)s[i])return 0;return 1;}
static int pjDigit(PJParse*p){return p->p<p->n&&p->s[p->p]>='0'&&p->s[p->p]<='9';}
static int pjNumber(PJParse*p,PJTok*t){t->kind=PJ_NUM;t->start=p->p;if(p->s[p->p]=='-')p->p++;if(!pjDigit(p))return 0;if(p->s[p->p]=='0')p->p++;else while(pjDigit(p))p->p++;if(p->p<p->n&&p->s[p->p]=='.'){p->p++;if(!pjDigit(p))return 0;while(pjDigit(p))p->p++;}if(p->p<p->n&&(p->s[p->p]=='e'||p->s[p->p]=='E')){p->p++;if(p->p<p->n&&(p->s[p->p]=='+'||p->s[p->p]=='-'))p->p++;if(!pjDigit(p))return 0;while(pjDigit(p))p->p++;}t->len=p->p-t->start;return t->len<=64;}
static int pjBare(PJParse*p,int i,int max){if(i<0||p->tok[i].kind!=PJ_STR||p->tok[i].len<1||p->tok[i].len>max)return 0;PJTok*t=&p->tok[i];for(int j=0;j<t->len;j++)if(p->s[t->start+j]=='\\')return 0;return 1;}
static int pjValue(PJParse*p,int depth){pjWs(p);if(depth>PJ_MAX_DEPTH||p->p>=p->n||p->nt>=PJ_MAX_TOKENS)return -1;int i=p->nt++;PJTok*t=&p->tok[i];*t=(PJTok){0};unsigned c=p->s[p->p];
 if(c=='{'||c=='['){int end=c=='{'?'}':']';t->kind=c=='{'?PJ_OBJ:PJ_ARR;p->p++;if(!pjTake(p,end)){for(;;){int k=pjValue(p,depth+1);if(k<0)return -1;if(c=='{'){if(!pjBare(p,k,128))return -1;for(int j=i+1;j<k;){if(pjSame(p,j,k))return -1;j=p->tok[j+1].end;}if(!pjTake(p,':')||pjValue(p,depth+1)<0)return -1;}if(++t->count>PB_MAX_NODES)return -1;if(pjTake(p,end))break;if(!pjTake(p,','))return -1;}}}
 else if(c=='"'){if(!pjString(p,t))return -1;}
 else if(c=='t'||c=='f'){t->kind=c=='t'?PJ_TRUE:PJ_FALSE;if(!pjLiteral(p,c=='t'?"true":"false"))return -1;}
 else if(c=='-'||(c>='0'&&c<='9')){if(!pjNumber(p,t))return -1;}
 else return -1;t->end=p->nt;return i;}
static int pjField(PJParse*p,int obj,const char*name){if(obj<0||p->tok[obj].kind!=PJ_OBJ)return -1;for(int j=obj+1;j<p->tok[obj].end;j=p->tok[j+1].end)if(pjEq(p,j,name))return j+1;return -1;}
static int pjExact(PJParse*p,int o,const char*const*names,int n){if(o<0||p->tok[o].kind!=PJ_OBJ||p->tok[o].count!=n)return 0;for(int i=0;i<n;i++)if(pjField(p,o,names[i])<0)return 0;return 1;}
static int pjID(PJParse*p,int i){if(!pjBare(p,i,64))return 0;if(pjEq(p,i,"@end"))return 1;PJTok*t=&p->tok[i];for(int j=0;j<t->len;j++){unsigned c=p->s[t->start+j];if(!((c>='a'&&c<='z')||(c>='A'&&c<='Z')||(c>='0'&&c<='9')||c=='_'||c=='-'))return 0;}return 1;}
static PJSlice pjSlice(PJParse*p,int i){return i<0?(PJSlice){0,0}:(PJSlice){p->tok[i].start,p->tok[i].len};}
static int pjFind(PJParse*p,PJSlice*rows,int count,int i){if(i<0||p->tok[i].kind!=PJ_STR)return -1;PJSlice a=pjSlice(p,i);for(int j=0;j<count;j++){if(rows[j].len!=a.len)continue;int k=0;while(k<a.len&&p->s[a.at+k]==p->s[rows[j].at+k])k++;if(k==a.len)return j;}return -1;}
static int pjValueNum(PJParse*p,int i,int kind,double*out){if(i<0||!out)return 0;PJTok*t=&p->tok[i];if(kind==PB_BOOL){if(t->kind!=PJ_TRUE&&t->kind!=PJ_FALSE)return 0;*out=t->kind==PJ_TRUE;return 1;}if(t->kind!=PJ_NUM)return 0;
 /* Decimal finite values only, no exponent in portable canonical graph. */
 int j=0,neg=0,frac=0;double digits=0,scale=1;if(p->s[t->start]=='-'){neg=1;j++;}
 for(;j<t->len;j++){unsigned c=p->s[t->start+j];if(c=='.'&&kind==PB_FLOAT&&!frac){frac=1;continue;}if(c<'0'||c>'9')return 0;if(digits>900719925474098.0)return 0;digits=digits*10+c-'0';if(frac){if(scale>=1000000000000000.0)return 0;scale*=10;}}
 double value=digits/scale;*out=neg?-value:value;return pbValue(kind,*out);}
static int pjEnum(PJParse*p,int i,const char*const*names,int n){for(int j=0;j<n;j++)if(pjEq(p,i,names[j]))return j;return -1;}
static int pjKeyKind(PJParse*p,int i){
 const char*const keys[]={"attribute:age","attribute:sex","attribute:personality","attribute:job","attribute:pjob","attribute:position","attribute:partner","attribute:love","attribute:loyalty","attribute:politics","attribute:military","attribute:alive","attribute:leave","attribute:harem"};int k=pjEnum(p,i,keys,14);return k<0?0:k==13||k<=8?PB_INT:k<=10?PB_FLOAT:PB_BOOL;
}
static int pjIntern(PJParse*p,PJSlice*rows,int*count,int max,int i){if(!pjBare(p,i,128))return -1;int k=pjFind(p,rows,*count,i);if(k>=0)return k;if(*count>=max)return -1;rows[*count]=pjSlice(p,i);return (*count)++;}
static int pjText(PJParse*p,PJSlice*out,int i,int max){if(i<0||p->tok[i].kind!=PJ_STR||p->tok[i].len<1||p->tok[i].len>max)return 0;*out=pjSlice(p,i);return 1;}
static int pjAcyclic(PJGraph*g){/* Kahn topological check; edges are bounded. */int indeg[PB_MAX_NODES]={0},queue[PB_MAX_NODES],n=g->plan.count,head=0,tail=0;
 for(int i=0;i<n;i++){PBNode*x=&g->nodes[i];if(x->op==PB_FINISH)continue;if(x->op==PB_CHOICE){for(int j=0;j<x->nchoices;j++)indeg[x->choices[j]]++;}else if(x->op==PB_TEST_NATIVE||x->op==PB_TEST_STATE){indeg[x->yes]++;indeg[x->no]++;}else indeg[x->next]++;}
 for(int i=0;i<n;i++)if(!indeg[i])queue[tail++]=i;while(head<tail){PBNode*x=&g->nodes[queue[head++]];if(x->op==PB_FINISH)continue;if(x->op==PB_CHOICE){for(int j=0;j<x->nchoices;j++)if(--indeg[x->choices[j]]==0)queue[tail++]=x->choices[j];}else if(x->op==PB_TEST_NATIVE||x->op==PB_TEST_STATE){if(--indeg[x->yes]==0)queue[tail++]=x->yes;if(--indeg[x->no]==0)queue[tail++]=x->no;}else if(--indeg[x->next]==0)queue[tail++]=x->next;}
 return tail==n;}
static int pjGraph(PJParse*p,PJGraph*g,const unsigned char*text,int size){
 if(!p||!g||!text||size<1||size>PJ_MAX_BYTES)return 0;g->plan=(PBPlan){0};p->s=text;p->n=size;p->p=p->nt=0;g->source=text;g->size=size;
 int root=pjValue(p,0);pjWs(p);if(root!=0||p->p!=size)return 0;
 const char*const top[]={"format","status","phone_export","project_id","flow_id","entry","nodes","roles"};
 if(!pjExact(p,root,top,8)||!pjEq(p,pjField(p,root,"format"),"NV189_PORTABLE_READONLY_GRAPH1")||!pjEq(p,pjField(p,root,"status"),"NOT_PHONE_EXPORT")||p->tok[pjField(p,root,"phone_export")].kind!=PJ_FALSE||!pjID(p,pjField(p,root,"project_id"))||!pjID(p,pjField(p,root,"flow_id")))return 0;
 int roles=pjField(p,root,"roles"),nodes=pjField(p,root,"nodes");if(p->tok[roles].kind!=PJ_ARR||p->tok[roles].count>PB_MAX_ROLES||p->tok[nodes].kind!=PJ_OBJ||p->tok[nodes].count<1||p->tok[nodes].count>PB_MAX_NODES)return 0;
 int rn=0,nn=0,kn=0,vn=0;for(int i=roles+1;i<p->tok[roles].end;i=p->tok[i].end){if(!pjID(p,i)||pjEq(p,i,"@end")||pjFind(p,g->roles,rn,i)>=0)return 0;g->roles[rn++]=pjSlice(p,i);}
 for(int i=nodes+1;i<p->tok[nodes].end;i=p->tok[i+1].end){if(!pjID(p,i)||!pjSame(p,i,pjField(p,i+1,"id")))return 0;g->ids[nn++]=pjSlice(p,i);}
 int entry=pjFind(p,g->ids,nn,pjField(p,root,"entry"));if(entry<0)return 0;
 int row=0;const char*const ops[]={"finish","narration","dialogue","choice","state","state_condition","condition"};const char*const cmps[]={"eq","ne","gt","ge","lt","le"};const char*const kinds[]={"int","float","bool"};
 for(int i=nodes+1;i<p->tok[nodes].end;i=p->tok[i+1].end,row++){int o=i+1,op=pjEnum(p,pjField(p,o,"op"),ops,7);if(op<0)return 0;PBNode*x=&g->nodes[row];*x=(PBNode){.op=op,.next=-1,.yes=-1,.no=-1,.role=-1,.key=-1,.var=-1};g->text[row]=(PJSlice){0,0};
  if(op==PB_FINISH){if(pjExact(p,o,(const char*[]){"id","op"},2)){if(!pjEq(p,i,"@end"))return 0;}else if(!pjExact(p,o,(const char*[]){"id","op","next"},3)||pjFind(p,g->ids,nn,pjField(p,o,"next"))<0)return 0;continue;}
  x->next=pjFind(p,g->ids,nn,pjField(p,o,"next"));if(x->next<0)return 0;
  if(op==PB_NARRATE||op==PB_DIALOGUE){if(!(op==PB_NARRATE?pjExact(p,o,(const char*[]){"id","op","next","text"},4):pjExact(p,o,(const char*[]){"id","op","next","text","role"},5))||!pjText(p,&g->text[row],pjField(p,o,"text"),6000))return 0;if(op==PB_DIALOGUE&&((x->role=pjFind(p,g->roles,rn,pjField(p,o,"role")))<0||pjEq(p,pjField(p,o,"role"),"emperor")))return 0;}
  else if(op==PB_CHOICE){if(!pjExact(p,o,(const char*[]){"id","op","next","prompt","choices"},5)||p->tok[pjField(p,o,"prompt")].kind!=PJ_STR||p->tok[pjField(p,o,"prompt")].len>6000)return 0;g->text[row]=pjSlice(p,pjField(p,o,"prompt"));int c=pjField(p,o,"choices");if(p->tok[c].kind!=PJ_ARR||p->tok[c].count<1||p->tok[c].count>8)return 0;
   for(int j=c+1;j<p->tok[c].end;j=p->tok[j].end){int k=x->nchoices,id=pjField(p,j,"id");if(!pjExact(p,j,(const char*[]){"id","label","next"},3)||!pjID(p,id)||pjFind(p,g->choiceIDs[row],k,id)>=0||!pjText(p,&g->choiceLabels[row][k],pjField(p,j,"label"),6000)||(x->choices[k]=pjFind(p,g->ids,nn,pjField(p,j,"next")))<0)return 0;g->choiceIDs[row][k]=pjSlice(p,id);x->nchoices++;}}
  else if(op==PB_SET||op==PB_TEST_STATE){if(!(op==PB_SET?pjExact(p,o,(const char*[]){"id","op","next","key","value"},5):pjExact(p,o,(const char*[]){"id","op","next","key","value","compare","yes","no"},8))||(x->var=pjIntern(p,g->vars,&vn,PB_MAX_VARS,pjField(p,o,"key")))<0||!pjValueNum(p,pjField(p,o,"value"),PB_INT,&x->expected))return 0;}
  else if(op==PB_TEST_NATIVE){if(!pjExact(p,o,(const char*[]){"id","op","next","key","value_kind","role","compare","expected","yes","no"},10))return 0;int key=pjField(p,o,"key");x->kind=pjEnum(p,pjField(p,o,"value_kind"),kinds,3)+1;if(!x->kind||x->kind!=pjKeyKind(p,key)||(x->key=pjIntern(p,g->keys,&kn,64,key))<0||(x->role=pjFind(p,g->roles,rn,pjField(p,o,"role")))<0||!pjValueNum(p,pjField(p,o,"expected"),x->kind,&x->expected))return 0;int ruler=pjEq(p,pjField(p,o,"role"),"emperor"),harem=pjEq(p,key,"attribute:harem");if(ruler!=harem||(harem&&(x->expected<0||x->expected>5000)))return 0;}
  if(op==PB_TEST_STATE||op==PB_TEST_NATIVE){x->cmp=pjEnum(p,pjField(p,o,"compare"),cmps,6);x->yes=pjFind(p,g->ids,nn,pjField(p,o,"yes"));x->no=pjFind(p,g->ids,nn,pjField(p,o,"no"));if(x->cmp<0||x->yes<0||x->no<0)return 0;}
 }
 PBPlan plan={g->nodes,nn,entry,rn,kn,vn};if(!pbPlanValid(&plan))return 0;g->plan=plan;
 if(!pjAcyclic(g)){g->plan=(PBPlan){0};return 0;}return 1;
}
#endif
