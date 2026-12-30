/* Unity class lookup and verified boolean property setter. */
static P v4cType(const char *assembly,const char *ns,const char *name){
 U n=0;P *as=domain_get_assemblies(domain_get(),&n);if(!as||n>1024)return 0;
 for(U i=0;i<n;i++){P im=assembly_get_image(as[i]);const char *x=im?image_get_name(im):0;if(x&&!strcmp(x,assembly))return class_from_name(im,ns,name);}return 0;
}
static BOOL v4cBoolSet(P o,const char *setter,const char *getter,BOOL b){
 if(!o||fault)return NO;unsigned char x=b;invoke(o,setter,1,(P[]){&x});return !fault&&boolean(invoke(o,getter,0,0))==b&&!fault;
}
