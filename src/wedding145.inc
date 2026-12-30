#include "policy145.h"
static void unions(int page,int kind);
static void wedding145(int a,int b,int page,int kind){
 P root=permit(),p=person(a),q=person(b);if(!root||!p||!q||fault)return;
 int x=val(p,"get_waitm"),z=val(q,"get_waitm"),yr=val(root,"get_year"),mo=val(root,"get_month");U run=campaign;
 if(x<1||z<1||weddingPending(p)||weddingPending(q)||fault){unions(page,kind);return;}
 ask(@"修改婚期",@"双方同步调整。输入距离成婚的剩余月数，至少 1 个月。",fmt(@"%d",x),YES,^(S text){
 int v=number(text,1,2147483647);
 if(!weddingAllowed145(x,z,0,v)){note(@"请输入正整数月份。",^{unions(page,kind);});return;}
 if(permit()!=root||run!=campaign||person(a)!=p||person(b)!=q||val(root,"get_year")!=yr||val(root,"get_month")!=mo||
    val(p,"get_par")!=b||val(q,"get_par")!=a||val(p,"get_waitm")!=x||val(q,"get_waitm")!=z||weddingPending(p)||weddingPending(q)||fault){
    note(@"婚约或进度已变化，未写入。",^{unions(page,kind);});return;}
 int months=v,prevA=x,prevB=z;
 invoke(p,"set_waitm",1,(P[]){&months});if(!fault)invoke(q,"set_waitm",1,(P[]){&months});
 if(fault||val(p,"get_waitm")!=v||val(q,"get_waitm")!=v||fault){
  fault=0;invoke(p,"set_waitm",1,(P[]){&prevA});int err=fault;fault=0;invoke(q,"set_waitm",1,(P[]){&prevB});
  BOOL ok=!err&&!fault&&val(p,"get_waitm")==x&&val(q,"get_waitm")==z&&!fault;fault=0;
  note(ok?@"未能同步修改，已恢复双方婚期。":@"婚期恢复未确认，请勿保存。",^{unions(page,kind);});return;
 }
 unions(page,kind);
 });
}
