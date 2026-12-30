// Only the elective page uses the registration step shared by approved requests.
// The game-owned root.takewife dialogue and result handling remain native.
static int rosterHits146(int pid){
 P list=call(dns,0,"getallwife",0,0);int n=list?val(list,"get_Count"):-1;
 if(n<0||n>5000||fault)return -1;
 int hits=0;for(int i=0;i<n&&!fault;i++)if(rel(list,"get_Item",i)==pid)hits++;
 return !fault&&val(list,"get_Count")==n&&!fault?hits:-1;
}
static int rankHits146(int rank,int pid){
 P dict=field("pjobp");if(!dict||fault)return -1;
 if(!boolean(invoke(dict,"ContainsKey",1,(P[]){&rank})))return fault?-1:0;
 P list=invoke(dict,"get_Item",1,(P[]){&rank});int count=0;
 return list&&revLabList(list,pid,&count)&&!fault?count:-1;
}
static BOOL registered146(StoryIdentity a,int pid,int rank){
 P p=person(pid);
 return p&&!fault&&field("root0")==a.root&&king()==a.king&&val(p,"get_par")==a.king&&val(p,"get_pjob")==rank&&
  val(p,"get_job")==0&&val(p,"get_waitm")==0&&rankHits146(rank,pid)==1&&rosterHits146(pid)==1&&!fault;
}
static BOOL vacant146(StoryIdentity a,NSArray *row){
 int pid=[row[0]intValue];P p=person(pid);
 return p&&pid>0&&pid!=a.king&&v7rowValid(row,YES)&&boolean(call(dns,0,"checklive0",1,(P[]){&pid}))&&
  rankHits146(6,pid)==0&&rankHits146(19,pid)==0&&rosterHits146(pid)==0&&!fault;
}
static BOOL readyAdmission146(StoryIdentity a,NSArray *v){
 S path=o124journalPath();if(o124readyAt(path))return YES;
 NSArray *j=slotLabReadArray(path);
 if(!storyArray(j,7,7)||![j[0]isEqual:@"ZZDLC-NATIVE7"]||![j[1]isEqual:@"pending"]||
 ![j[2]isEqual:@(a.run)]||![j[3]isEqual:@"selection124"]||![j[4]isEqual:fmt(@"%d/%d",a.year,a.month)]||
 ![j[6]isEqual:@"admit"]||!storyArray(j[5],1,1))return NO;
 NSArray *row=j[5][0];if(!storyArray(row,2,2)||(![v[6]containsObject:row]&&![v[7]containsObject:row])||!v7rowValid(row,NO))return NO;
 int pid=[row[0]intValue],rank=val(person(pid),"get_pjob");
 BOOL present=(rank==6||rank==19)&&registered146(a,pid,rank);
 if((!present&&!vacant146(a,row))||fault||![j isEqual:slotLabReadArray(path)])return NO;
 return v7journal(@"complete",a,@[j[3]],@[j[4]],j[5],present?@"verified":@"not-admitted");
}
static BOOL canChoose146(StoryIdentity a,NSArray *row,int rank){
 if(!dns||(rank!=6&&rank!=19)||!class_get_method_from_name(dns,"takewife0",2)||!vacant146(a,row)||fault)return NO;
 int pid=[row[0]intValue];P p=person(pid);
 int f=val(p,"get_fa"),m=val(p,"get_mo"),kf=val(a.actor,"get_fa"),km=val(a.actor,"get_mo");
 return !fault&&val(p,"get_sex")==3&&f!=a.king&&m!=a.king&&pid!=kf&&pid!=km&&
 !(f>0&&f==kf)&&!(m>0&&m==km)&&!fault;
}
static BOOL choose146(StoryIdentity a,NSArray *row,int rank,S __strong *why){
 int pid=[row[0]intValue];
 if(!canChoose146(a,row,rank)||field("root0")!=a.root||king()!=a.king||fault){*why=@"SEL-A01 候选资格已变化，未执行";return NO;}
 call(dns,0,"takewife0",2,(P[]){&rank,&pid});
 int cf=fault;fault=0;
 BOOL ok=registered146(a,pid,rank);int postFault=fault;fault=0;
 if(!ok||cf||postFault)*why=fmt(@"SEL-A02 ID=%d 位份=%d 调用=%d 读回=%d 配偶=%d 身份=%d 索引=%d 后宫=%d",pid,rank,cf,postFault,val(person(pid),"get_par"),val(person(pid),"get_pjob"),rankHits146(rank,pid),rosterHits146(pid));
 return ok&&!cf&&!postFault&&!fault;
}
