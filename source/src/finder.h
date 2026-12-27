#pragma once
// Bonjour. Tells the phone of our receiver, looks for the phone's CarPlay service and asks
// it over HTTP to connect to us, as the factory receiver does. On a thread of its own.
namespace finder {
using Ref=void*;
static struct {
    int (*announce)(Ref*,DWORD,DWORD,const char*,const char*,const char*,const char*,unsigned short,unsigned short,const void*,void*,void*);
    int (*browse)(Ref*,DWORD,DWORD,const char*,const char*,void*,void*);
    int (*resolve)(Ref*,DWORD,DWORD,const char*,const char*,const char*,void*,void*);
    int (*address)(Ref*,DWORD,DWORD,DWORD,const char*,void*,void*);
    int (*socket)(Ref);
    int (*process)(Ref);
    void (*close)(Ref);
} api;
enum : unsigned { FirstPort=52280, Ports=16 };            // by which we go out to the phone
static check::Status *status;
static volatile unsigned stop,joined;
static unsigned door;                                     // of our receiver
static Ref ref[4];                                        // announced, looking, the phone's port, its address
static char name[300],kind[100],domain[300],host[300];
static DWORD card;
static unsigned farPort,stage;                            // 0 no phone, 1 its name, 2 its port asked, 3 known, 4 address asked, 5 all known
static sock::Address phone;
static void copy(char *to,const char *s,unsigned room) { unsigned i=0; for(;s && s[i] && i+1<room;i++) to[i]=s[i]; to[i]=0; }
static void drop(int i) { if(ref[i]) api.close(ref[i]); ref[i]=0; }
static void onAnnounce(Ref,DWORD,int e,const char*,const char*,const char*,void*) { status->shown=e ? 0x10000u|(unsigned)(e&0xffff) : 1; ihu_log(L"[bonjour] our receiver: %d",e); }
static void onFound(Ref,DWORD flags,DWORD at,int e,const char *n,const char *k,const char *d,void*) {
    if(e) { ihu_log(L"[bonjour] looking for the phone: %d",e); return; }
    ihu_log(L"[bonjour] the phone %s, card %u",flags&2?L"appears":L"goes",(unsigned)at);
    if(!(flags&2)) { if(at==card) stage=0; return; }
    copy(name,n,sizeof name); copy(kind,k,sizeof kind); copy(domain,d,sizeof domain);
    card=at; stage=1; status->phone=1;
}
static void onPort(Ref,DWORD,DWORD,int e,const char*,const char *h,unsigned short port,unsigned short,const unsigned char*,void*) {
    if(e) { ihu_log(L"[bonjour] the phone's port: %d",e); stage=1; return; }
    copy(host,h,sizeof host);
    farPort=(unsigned)(port&255)<<8|port>>8;
    if(stage==2) stage=3;
}
static void onAddress(Ref,DWORD,DWORD,int e,const char*,const unsigned char *a,DWORD,void*) {
    if(e || !a || a[0]!=23) { if(e) ihu_log(L"[bonjour] the phone's address: %d",e); return; }
    if(stage>=5 && phone.b[8]==0xfe) return;              // the one on the cable itself is the best
    phone=sock::any();
    memcpy(phone.b+8,a+8,16);
    sock::setPort(phone,farPort);
    // Bonjour adds ten millions to the number of a card that has IPv6 only.
    const unsigned scope=card>=10000000u ? card-10000000u : card;
    if(phone.b[8]==0xfe) memcpy(phone.b+24,&scope,4);
    stage=5;
}
static bool load() {
    HANDLE d=LoadLibraryW(L"dnssd.dll");
    const struct { void **to; const wchar_t *name; } want[]={
        {(void**)&api.announce,L"DNSServiceRegister"},{(void**)&api.browse,L"DNSServiceBrowse"},{(void**)&api.resolve,L"DNSServiceResolve"},
        {(void**)&api.address,L"DNSServiceGetAddrInfo"},{(void**)&api.socket,L"DNSServiceRefSockFD"},{(void**)&api.process,L"DNSServiceProcessResult"},
        {(void**)&api.close,L"DNSServiceRefDeallocate"}};
    for(auto &f:want) if(!d || !(*f.to=GetProcAddressW(d,f.name))) { ihu_log(L"[bonjour] dnssd.dll has no %s",f.name); return false; }
    return true;
}
static unsigned record(unsigned char *to) {
    char pk[65],line[120];
    unsigned at=0;
    pairing::hex(pk,pairing::me.pk,32);
    auto add=[&](const char *key,const char *value) {
        unsigned n=0;
        while(*key) line[n++]=*key++;
        while(*value) line[n++]=*value++;
        to[at++]=(unsigned char)n; memcpy(to+at,line,n); at+=n;
    };
    add("deviceid=",session::macText); add("features=","0x44540380,0x61"); add("flags=","0x4"); add("model=",session::Name);
    add("srcvers=",session::Version); add("protovers=","1.1"); add("pi=",pairing::me.id); add("pk=",pk);
    return at;
}
// "Connect to the receiver with this number." Its answer is a line of HTTP.
static bool ask() {
    static unsigned turn;
    static char text[400];
    unsigned at=0;
    auto add=[&](const char *s) { while(*s) text[at++]=*s++; };
    unsigned long long v=0;
    for(unsigned char b:pairing::me.mac) v=v<<8|b;
    char d[20]; unsigned k=0;
    do { unsigned rest=0; unsigned long long q=0; for(int i=47;i>=0;i--) { rest=rest<<1|((unsigned)(v>>i)&1); if(rest>=10) { rest-=10; q|=1ull<<i; } } d[k++]=(char)('0'+rest); v=q; } while(v);
    add("GET /ctrl-int/1/connect HTTP/1.1\r\nHost: "); 
    for(const char *h=host;*h && at<300;) text[at++]=*h++;
    add("\r\nUser-Agent: AirPlay/"); add(session::Version); add("\r\nAirPlay-Receiver-Device-ID: ");
    while(k) text[at++]=d[--k];
    add("\r\nConnection: close\r\n\r\n");
    const sock::S s=sock::connect(phone,FirstPort+turn++%Ports,3000);
    if(s==sock::None) return false;
    unsigned code=0;
    if(sock::putAll(s,text,at)) {
        unsigned char ready=0;
        if(sock::wait(&s,1,&ready,3000)>0) {
            const int n=sock::receive(s,text,sizeof text);
            if(n>=12 && !memcmp(text,"HTTP/1.",7)) code=(unsigned)(text[9]-'0')*100+(unsigned)(text[10]-'0')*10+(unsigned)(text[11]-'0');
        }
    }
    sock::close(s);
    const bool good=code>=200 && code<300;
    // A yes stays, whatever comes later.
    if(good || status->asked<200 || status->asked>=300) status->asked=code ? code : 1;
    ihu_log(L"[bonjour] asked the phone to connect: %u",code);
    return good;
}
static DWORD run(void*) {
    static unsigned char txt[600];
    if(!load()) { status->problem=4; return 0; }
    const unsigned n=record(txt);
    int e=api.announce(&ref[0],0,0,session::Name,"_airplay._tcp",0,0,(unsigned short)(door>>8|(door&255)<<8),(unsigned short)n,txt,(void*)onAnnounce,0);
    if(e) { ref[0]=0; onAnnounce(0,0,e,0,0,0,0); }
    if((e=api.browse(&ref[1],0,0,"_carplay-ctrl._tcp",0,(void*)onFound,0))) { ref[1]=0; ihu_log(L"[bonjour] looking: %d",e); status->problem=4; }
    unsigned asked=0,tries=0,stopped=0,pause=0;
    while(!stop) {
        sock::S list[4]; unsigned char ready[4];
        for(int i=0;i<4;i++) list[i]=ref[i] ? (sock::S)api.socket(ref[i]) : sock::None;
        if(sock::wait(list,4,ready,100)>0) for(int i=0;i<4;i++) if(ready[i] && ref[i] && (e=api.process(ref[i]))) { ihu_log(L"[bonjour] line %d ends: %d",i,e); drop(i); }
        if(stage==0) { drop(2); drop(3); tries=0; asked=0; memset(&phone,0,sizeof phone); }
        if(stage==1) { drop(2); drop(3); stage=2; if((e=api.resolve(&ref[2],0,card,name,kind,domain,(void*)onPort,0))) { ref[2]=0; ihu_log(L"[bonjour] port: %d",e); stage=1; Sleep(500); } }
        if(stage==3) {
            stage=4;
            // The factory receiver may not call the phone to itself while we are at it.
            if(stopped!=farPort && wall::engine) { stopped=farPort; wall::rule(wall::Out6,6,false,farPort,1,false); }
            if((e=api.address(&ref[3],0,card,2,host,(void*)onAddress,0))) { ref[3]=0; ihu_log(L"[bonjour] address: %d",e); stage=3; Sleep(500); }
        }
        if(stage==5 && !joined && tries<40 && (!tries || GetTickCount()-asked>pause)) { ++tries; pause=ask() ? 8000 : 1500; asked=GetTickCount(); }
    }
    for(int i=0;i<4;i++) drop(i);
    return 0;
}
}
