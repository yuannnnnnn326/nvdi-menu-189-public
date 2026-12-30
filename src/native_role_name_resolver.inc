/* Generic current-session role name resolver. No dns.rename (may write names),
 * no native action, no save, no logging of names or text. Actual original font
 * asset checks use native HasCharacter(int), never add glyphs/initialize font.
 */
#include "role_name_template.h"
enum{NRN_DIALOGUE=1,NRN_NARRATION,NRN_REPORT};
typedef BOOL(*NRNExtraScope)(void*);
typedef struct {P root;U run;int king,year,month,target;NRNExtraScope extra;void*extraContext;} NRNWorld;
typedef struct {NRNWorld world;const RNTKey*keys;const NRAContext*roles;int count;P prefab,tmpLabel,font,fontMethod;} NRNHost;
static P nrnExact(P cls,const char*name,int argc,U rva,const unsigned char*prefix,int len){
 unsigned char*b=nraBase();P(*methods)(P,P*)=dlsym(handle,"il2cpp_class_get_methods");const char*(*nm)(P)=dlsym(handle,"il2cpp_method_get_name");unsigned(*cnt)(P)=dlsym(handle,"il2cpp_method_get_param_count");
 if(!b||!cls||!methods||!nm||!cnt||fault)return 0;P it=0,m=0,match=0;while((m=methods(cls,&it))){const char*n=nm(m);if(n&&!strcmp(n,name)&&cnt(m)==(unsigned)argc&&*(P*)m==b+rva){if(match)return 0;match=m;}}
 if(!match||fault)return 0;for(int i=0;i<len;i++)if(b[rva+i]!=prefix[i])return 0;return match;
}
static BOOL nrnWorld(NRNWorld w){
 if(!ready||!thread_current()||panel||studio||artPick||slotLabLocked()||UIApplication.sharedApplication.applicationState||!w.root||field("root0")!=w.root||campaign!=w.run||king()!=w.king||val(w.root,"get_year")!=w.year||val(w.root,"get_month")!=w.month||!nraBaseIdentity()||busy(w.root)||fault)return NO;
 if(w.target==NRN_REPORT)return !inGame()&&w.extra&&w.extra(w.extraContext)&&!fault;
 if(w.target!=NRN_DIALOGUE&&w.target!=NRN_NARRATION)return NO;P r=0;return stateNow(&r)==3&&r==w.root&&!fault;
}
static BOOL nrnRole(NRNWorld w,NRAContext a){
 if(!nrnWorld(w)||!a.actor||a.root!=w.root||a.run!=w.run||a.king!=w.king||a.year!=w.year||a.month!=w.month||a.pid<=0||person(a.pid)!=a.actor||fault)return NO;
 return nraMethod(object_get_class(a.actor),"person","get_id",0)&&val(a.actor,"get_id")==a.pid&&nraMethod(object_get_class(a.actor),"person","get_live",0)&&!fault;
}
static BOOL nrnInt(P obj,P m,BOOL isBool,int*out){P v=wearInvoke(m,obj,0);if(!v||fault||strcmp(class_get_name(object_get_class(v)),isBool?"Boolean":"Int32"))return NO;*out=isBool?(boolean(v)?1:0):integer(v);return !fault;}
static S nrnArray(const char*key,int index){P a=field(key);if(!a||fault||array_object_header_size()!=32||strcmp(class_get_name(object_get_class(a)),"String[]")||index<0||(U)index>=array_length(a))return nil;return asText(((P*)((char*)a+32))[index]);}
static S nrnHelp(S key){
 static const unsigned char pfx[]={NV189_VERIFY_049};
 P helps=field("helps"),cls=helps?object_get_class(helps):0;if(!cls||strcmp(class_get_name(cls),"mydicstring")||fault)return nil;
 P m=nrnExact(cls,"get_Item",1,0xee4914,pfx,16),dict=dataOf(helps,"re"),k=string_new(key.UTF8String);
 if(!m||!dict||!k||strcmp(class_get_name(object_get_class(dict)),"Dictionary`2")||!boolean(invoke(dict,"ContainsKey",1,(P[]){k}))||fault)return nil;
 return asText(wearInvoke(m,helps,(P[]){k}));
}
/* Original dns.rename @da7090 valid-data branches: concatenate surname from
 * namel or helps.hnamel, given name from namef3/4 or helps.hnamef<index>.
 * Original setter/RNG fallback on invalid indexes is intentionally not called. */
static S nrnName(NRNWorld w,NRAContext a){
 static const unsigned char ip[]={NV189_VERIFY_050};
 static const unsigned char bp[]={NV189_VERIFY_051};
 if(!nrnRole(w,a))return nil;
 P cls=object_get_class(a.actor),l=nrnExact(cls,"get_namel",0,0xf3b148,ip,16),f=nrnExact(cls,"get_namef",0,0xf3b1a8,ip,16),ls=nrnExact(cls,"get_namels",0,0xf3b208,bp,16),fs=nrnExact(cls,"get_namefs",0,0xf3b268,bp,16),sex=nrnExact(cls,"get_sex",0,0xf3bae0,ip,16);int li,fi,bl,bf,sx;
 if(!l||!f||!ls||!fs||!sex||!nrnInt(a.actor,l,NO,&li)||!nrnInt(a.actor,f,NO,&fi)||!nrnInt(a.actor,ls,YES,&bl)||!nrnInt(a.actor,fs,YES,&bf)||!nrnInt(a.actor,sex,NO,&sx)||li<0||fi<0||sx<1||sx>4||fault)return nil;
 S first=bl?nrnHelp(@"hnamel"):nrnArray("namel",li),last=bf?nrnHelp(fmt(@"hnamef%d",fi)):nrnArray(sx==3?"namef3":"namef4",fi);
 if(!first||!last||!first.UTF8String||!last.UTF8String||first.length>RNT_MAX_NAME||last.length>RNT_MAX_NAME||first.length+last.length>RNT_MAX_NAME||!nrnRole(w,a)||fault)return nil;
 S result=[first stringByAppendingString:last];return result.length?result:nil;
}
static P nrnAssembly(const char*name,const char*ns,const char*cls){U n=0;P*a=domain_get_assemblies(domain_get(),&n);if(!a||n>1024||fault)return 0;for(U i=0;i<n;i++){P im=assembly_get_image(a[i]);const char*s=im?image_get_name(im):0;if(s&&!strcmp(s,name))return class_from_name(im,ns,cls);}return 0;}
static BOOL nrnFont(NRNHost*h){
 static const unsigned char loadP[]={NV189_VERIFY_052};
 static const unsigned char fontP[]={0x00,0x7c,0x40,0xf9,0xc0,0x03,0x5f,0xd6};
 if(!h||!nrnWorld(h->world)||!tmpImage)return NO;
 P resources=nrnAssembly("UnityEngine.CoreModule.dll","UnityEngine","Resources"),method=nrnExact(resources,"Load",2,0x28bd248,loadP,16);
 P path=string_new(h->world.target==NRN_REPORT?"infoevent0":"text0"),type=type_get_object(class_get_type(go));
 P prefab=method&&path&&type?wearInvoke(method,0,(P[]){path,type}):0;
 if(!prefab||object_get_class(prefab)!=go||fault)return NO;
 P body=h->world.target==NRN_REPORT?childObj(v4nTr(prefab),"text1"):prefab,cls=class_from_name(tmpImage,"TMPro","TextMeshProUGUI"),txt=body&&cls?typed(body,cls):0;
 P text=class_from_name(tmpImage,"TMPro","TMP_Text"),get=nrnExact(text,"get_font",0,0x284ffe0,fontP,8),font=txt&&get?wearInvoke(get,txt,0):0;
 P fc=class_from_name(tmpImage,"TMPro","TMP_FontAsset"),has=nrnExact(fc,"HasCharacter",1,0x2837618,loadP,16);
 if(!font||!fc||object_get_class(font)!=fc||!has||wearNativeMethod(fc,"HasCharacter",1,8,0)!=has||fault||!nrnWorld(h->world))return NO;
 h->prefab=prefab;h->tmpLabel=txt;h->font=font;h->fontMethod=has;return YES;
}
static int nrnReadName(void*raw,int role,RNTUnit*out,int*n){NRNHost*h=raw;if(!h||!out||!n||*n!=RNT_MAX_NAME||role<0||role>=h->count)return 0;S name=nrnName(h->world,h->roles[role]);if(!name||name.length<1||name.length>RNT_MAX_NAME||fault)return 0;*n=(int)name.length;for(int i=0;i<*n;i++)out[i]=[name characterAtIndex:(U)i];return !fault;}
static int nrnGlyph(void*raw,unsigned cp){NRNHost*h=raw;if(!h||!h->font||!h->fontMethod||cp>0x10ffff||fault)return 0;int c=(int)cp;P v=wearInvoke(h->fontMethod,h->font,(P[]){&c});return v&&!strcmp(class_get_name(object_get_class(v)),"Boolean")&&boolean(v)&&!fault;}
static BOOL nrnPreflight(S text,const RNTKey*keys,int n,int*refs){
 if(!text||!text.UTF8String||!text.length||text.length>RNT_MAX_TEMPLATE)return NO;RNTUnit buf[RNT_MAX_TEMPLATE];for(U i=0;i<text.length;i++)buf[i]=[text characterAtIndex:i];return rntResolve(buf,(int)text.length,keys,n,1,0,0,0,0,0,refs)==RNT_OK;
}
/* Only references are new behavior; unchanged plain text stays under existing
 * native literal guards. Font proof resolves original prefab, not an arbitrary
 * game object or user-provided font. Names are never passed to logs or exported. */
static __attribute__((used)) S nrnResolve(NRNWorld world,const RNTKey*keys,const NRAContext*roles,int n,S authored,S*why){
 if(!why)return nil;*why=@"RN01 invalid template";if(![authored containsString:@"{"]&&![authored containsString:@"}"])return ndpLiteral(authored)?authored:nil;int refs=0;if(!nrnPreflight(authored,keys,n,&refs))return nil;
 if(!refs)return ndpLiteral(authored)?authored:nil;
 int saved=fault;fault=0;@try{
  *why=@"RN02 binding scope";if(!roles||!nrnWorld(world))return nil;for(int i=0;i<n;i++)if(!nrnRole(world,roles[i]))return nil;
  NRNHost h={.world=world,.keys=keys,.roles=roles,.count=n};*why=@"RN03 original font unreadable";if(!nrnFont(&h))return nil;
  RNTUnit input[RNT_MAX_TEMPLATE],out[RNT_MAX_OUTPUT];int len=0;for(U i=0;i<authored.length;i++)input[i]=[authored characterAtIndex:i];
  int result=rntResolve(input,(int)authored.length,keys,n,0,nrnReadName,nrnGlyph,&h,out,&len,&refs);if(result!=RNT_OK){*why=fmt(@"RN04 reject code=%d (name/glyph/length/readback)",result);return nil;}
  *why=@"RN05 scope changed";if(fault||!nrnWorld(world))return nil;S text=[NSString stringWithCharacters:out length:(U)len];if(!ndpLiteral(text))return nil;
  P originalFont=h.font,originalLabel=h.tmpLabel;if(!nrnFont(&h)||h.font!=originalFont||h.tmpLabel!=originalLabel||!nrnWorld(world)||fault)return nil;
  *why=@"RN00 references resolved against current original font";return text;
 }@finally{fault=saved;}
}
