/* Appearance slots shared by selection and generation. */
static NSArray *v7partNames(void){return @[@"body",@"brows",@"eyes",@"mouth",@"front_hair",@"back_hair"];}
static int v7part(id s,int *value){
 if(!storyString(s,3,32))return -1;
 NSArray *xs=[s componentsSeparatedByString:@":"];if(xs.count!=2)return -1;
 int ix=-1;NSArray *names=v7partNames();for(U i=0;i<names.count;i++)if([xs[0]isEqual:names[i]])ix=(int)i;
 if([xs[0]isEqual:@"fhair"])ix=4;if([xs[0]isEqual:@"bhair"])ix=5;if([xs[0]isEqual:@"face"])ix=0;
 int n=[xs[1]intValue];if(ix<0||n<0||n>512||![xs[1]isEqual:fmt(@"%d",n)])return -1;*value=n;return ix;
}
