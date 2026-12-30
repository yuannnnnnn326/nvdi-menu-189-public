// Only exact global rules on meeting keys plus shared chat/travel keys for unscoped global edits. No actor's private text
// belongs in the shared dictionary. This overlay never changes saved edits.
static P spTable122;
static NSArray *spRows122,*spSet122;
static NSMutableDictionary *spOutputs122;
static void spUndo122(void){
 if(!spTable122)return;
 P af=field("af");if(!af||fault)return;
 if(af==spTable122)for(U i=0;i<spRows122.count;i++){
  NSArray *row=spRows122[i];S now=readLine(af,row[0]);if(fault)return;
  if([now isEqual:row[2]]&&!writeLine(af,row[0],row[1]))return;
 }
 spTable122=0;spRows122=spSet122=nil;spOutputs122=nil;
}
static void spPrepare122(void){
 NSArray *all=rules();if(!all.count&&!spTable122)return;
 P af=field("af");if(!af||fault)return;
 if(af==spTable122&&[spSet122 isEqual:all])return;
 spUndo122();if(spTable122||fault||!all.count)return;
 NSMutableDictionary *fixed=[NSMutableDictionary new],*local=[NSMutableDictionary new];
 for(U i=0;i<all.count;i++){
  NSArray *row=all[i];if(row.count!=4&&row.count!=5)continue;
  if(!plain(row[2])||!plain(row[3]))continue;
  if([row[1]count]||![row[0]isEqual:@"全局"])local[row[2]]=@1;
  else fixed[row[2]]=row;
 }
 NSMutableArray *undo=[NSMutableArray new];spRows122=undo;spSet122=[all copy];spTable122=af;
 spOutputs122=[NSMutableDictionary new];
 if(!fixed.allKeys.count)return;
 if(!sceneIndex)indexLines();
 if(fault){spSet122=nil;return;}
 NSMutableDictionary *idx=sceneIndex;
 for(U j=0;j<sizeof(entries)/sizeof(entries[0]);j++){
  int mask=entries[j].mask;if(mask!=1&&mask!=16&&mask!=9)continue;
  S k=asText(string_new(entries[j].key));S old=readLine(af,k);
  if(fault){spSet122=nil;return;}if(!old)continue;
  NSArray *row=fixed[old];if(!row||[old isEqual:row[3]])continue;
  int scene=row.count==5?[row[4]intValue]:0;
  if(!matches(scene,mask)||!direct148(mask,scene,local[old]!=nil,fixed[row[3]]!=nil||local[row[3]]!=nil,savedEdit(k)!=nil))continue;
  [undo addObject:@[k,old,row[3]]];
  if(!writeLine(af,k,row[3])){spSet122=nil;spUndo122();return;}
  spOutputs122[row[3]]=@1;
 }
 sceneIndex=idx;
}
