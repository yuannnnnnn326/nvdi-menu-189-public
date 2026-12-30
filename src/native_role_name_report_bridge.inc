/* Caller owns a verified NRR page and CURRENT-month confirmed role tickets.
 * Previous-month ticket dates must be explicitly updated by trusted scheduler
 * after a genuine month receipt, never by author JSON/name matching. */
static BOOL nrnReportGate(void*raw){NRRContext*a=raw;return a&&!nrrCount&&nrrPage(*a,0,YES);}
static __attribute__((used)) NSArray*nrnResolveReportRows(NRRContext page,const RNTKey*keys,const NRAContext*roles,int n,NSArray*authored,S*why){
 if(!why)return nil;*why=@"RN06 report template/scope";if(!nrnReportGate(&page)||!storyArray(authored,1,10)||!rntKeys(keys,n))return nil;
 NRNWorld world={.root=page.s.root,.run=page.s.run,.king=page.king0,.year=page.gameYear,.month=page.gameMonth,.target=NRN_REPORT,.extra=nrnReportGate,.extraContext=&page};
 NSMutableArray*out=[NSMutableArray new];for(U i=0;i<authored.count;i++){if(![authored[i]isKindOfClass:[NSString class]])return nil;S row=nrnResolve(world,keys,roles,n,authored[i],why);if(!row||!nrnReportGate(&page))return nil;[out addObject:row];}
 if(!nrnReportGate(&page)||fault)return nil;*why=@"RN00 complete report rows resolved in memory";return out;
}
