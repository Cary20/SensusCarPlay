#pragma once
// Why does the phone not come in? Reads, and changes nothing: the rules of the firewall, what
// it has turned away, and the connections at our doors and at the factory receiver's. Only
// ports and numbers are written down, no addresses. On a thread of its own.
namespace probe {
struct Event {                                            // FWPM_NET_EVENT0
    unsigned time[2],flags,version; unsigned char protocol,pad[3],own[16],far[16];
    unsigned short ownPort,farPort; unsigned scope,appSize; const void *app,*user; unsigned type; const void *what;
};
struct Drop { unsigned filter[2]; unsigned short layer; };
#if __SIZEOF_POINTER__==4
static_assert(sizeof(Event)==80 && __builtin_offsetof(Event,ownPort)==52 && __builtin_offsetof(Event,type)==72,"as in fwpmtypes.h");
#endif
static struct {
    DWORD (*filters)(HANDLE,const void*,HANDLE*);
    DWORD (*nextFilters)(HANDLE,HANDLE,unsigned,wall::Filter***,unsigned*);
    DWORD (*endFilters)(HANDLE,HANDLE);
    DWORD (*events)(HANDLE,const void*,HANDLE*);
    DWORD (*nextEvents)(HANDLE,HANDLE,unsigned,Event***,unsigned*);
    DWORD (*endEvents)(HANDLE,HANDLE);
    DWORD (*option)(HANDLE,unsigned,wall::Value**);
    void (*release)(void**);
    DWORD (*table)(void*,DWORD*,BOOL,DWORD,int,DWORD);
} api;
static volatile unsigned stop,scope;                      // scope: the number of the phone's card
static bool ours(unsigned port) { return port==7000 || (port>=session::port[0] && port<session::port[0]+session::Doors); }
static void load() {
    HANDLE f=LoadLibraryW(L"fwpuclnt.dll"),t=LoadLibraryW(L"iphlpapi.dll");
    const struct { void **to; HANDLE from; const wchar_t *name; } want[]={
        {(void**)&api.filters,f,L"FwpmFilterCreateEnumHandle0"},{(void**)&api.nextFilters,f,L"FwpmFilterEnum0"},{(void**)&api.endFilters,f,L"FwpmFilterDestroyEnumHandle0"},
        {(void**)&api.events,f,L"FwpmNetEventCreateEnumHandle0"},{(void**)&api.nextEvents,f,L"FwpmNetEventEnum0"},{(void**)&api.endEvents,f,L"FwpmNetEventDestroyEnumHandle0"},
        {(void**)&api.option,f,L"FwpmEngineGetOption0"},{(void**)&api.release,f,L"FwpmFreeMemory0"},{(void**)&api.table,t,L"GetExtendedTcpTable"}};
    for(auto &w:want) if(!w.from || !(*w.to=GetProcAddressW(w.from,w.name))) ihu_log(L"[probe] the radio has no %s",w.name);
}
static void rules() {
    if(!api.filters || !api.nextFilters || !api.endFilters || !api.release) return;
    HANDLE h=0;
    unsigned e=api.filters(wall::engine,0,&h),all=0,shown=0;
    if(e) { ihu_log(L"[rules] %x",e); return; }
    for(;;) {
        wall::Filter **list=0; unsigned n=0;
        if((e=api.nextFilters(wall::engine,h,16,&list,&n)) || !n) { if(list) api.release((void**)&list); break; }
        for(unsigned i=0;i<n;i++) {
            const wall::Filter &f=*list[i];
            ++all;
            if(!memcmp(&f.sublayer,&wall::ours,16) || shown>=150) continue;   // our own are known
            ++shown;
            static wchar_t line[400]; wchar_t name[41]; unsigned k=0;
            for(;f.name && k<40 && f.name[k];k++) name[k]=f.name[k];
            name[k]=0;
            int at=wsprintfW(line,L"%u layer %x sub %x flags %x does %x:",f.rest[11],f.layer.a,f.sublayer.a,f.flags,f.action);
            for(unsigned c=0;c<f.count && c<6;c++) {
                const wall::Condition &w=f.conditions[c];
                const bool number=w.value.type>=1 && w.value.type<=2;
                const wchar_t *what=!memcmp(&w.field,&wall::Protocol,16) ? L"protocol" : !memcmp(&w.field,&wall::LocalPort,16) ? L"own" : !memcmp(&w.field,&wall::RemotePort,16) ? L"far" : 0;
                if(what && number) at+=wsprintfW(line+at,L" %s %u",what,w.value.type==1 ? w.value.u&255 : w.value.u&65535);
                else at+=wsprintfW(line+at,L" %x type %u match %u",w.field.a,w.value.type,w.match);
            }
            ihu_log(L"[rules] %s \"%s\"",line,name);
        }
        api.release((void**)&list);
    }
    api.endFilters(wall::engine,h);
    ihu_log(L"[rules] %u in all, end %x",all,e);
}
static struct Seen { unsigned protocol,own,far,filter,layer,version,times; } seen[60];
static unsigned kinds,last[2],failed;
static bool later(const unsigned *a,const unsigned *b) { return a[1]!=b[1] ? a[1]>b[1] : a[0]>b[0]; }
// first: only take note of the time of the newest
static void drops(bool first) {
    if(failed || !api.events || !api.nextEvents || !api.endEvents || !api.release) return;
    HANDLE h=0;
    unsigned newest[2]={last[0],last[1]},e=api.events(wall::engine,0,&h);
    if(e) { failed=1; ihu_log(L"[drops] %x",e); return; }
    for(;;) {
        Event **list=0; unsigned n=0;
        if((e=api.nextEvents(wall::engine,h,32,&list,&n)) || !n) { if(list) api.release((void**)&list); break; }
        for(unsigned i=0;i<n;i++) {
            const Event &v=*list[i];
            if(!later(v.time,last)) continue;
            if(later(v.time,newest)) { newest[0]=v.time[0]; newest[1]=v.time[1]; }
            if(first || v.type!=3 || !v.what) continue;
            const bool door=(v.flags&8) && ours(v.ownPort);
            if(!door && !(v.version==1 && scope && (v.flags&0x80) && v.scope==scope)) continue;
            const Drop &d=*(const Drop*)v.what;
            // The phone goes out by a new port each time: one line for all of them.
            const Seen now={(v.flags&1)?v.protocol:0u,(v.flags&8)?v.ownPort:0u,door || !(v.flags&16)?0u:v.farPort,d.filter[0],d.layer,v.version,0};
            unsigned k=0;
            while(k<kinds && memcmp(&seen[k],&now,24)) k++;
            if(k==60) continue;
            if(k==kinds) { seen[kinds++]=now; ihu_log(L"[drops] protocol %u, own port %u, far port %u, IPv%u: by rule %u in layer %u",now.protocol,now.own,now.far,now.version?6u:4u,now.filter,now.layer); }
            ++seen[k].times;
        }
        api.release((void**)&list);
    }
    api.endEvents(wall::engine,h);
    if(e) { failed=1; ihu_log(L"[drops] reading: %x",e); }
    last[0]=newest[0]; last[1]=newest[1];
}
struct Line { unsigned six,own,far,state,owner; };
static Line lines[40]; static unsigned count,refused,told;
alignas(8) static unsigned char room[65536];
static unsigned word(const unsigned char *p) { return p[0]|(unsigned)p[1]<<8|(unsigned)p[2]<<16|(unsigned)p[3]<<24; }
static void connections() {
    if(refused || !api.table) return;
    static Line now[40]; unsigned n=0;
    for(unsigned six=0;six<2;six++) {
        DWORD size=sizeof room;
        const unsigned e=api.table(room,&size,0,six?23:2,5,0);
        if(e) { refused=1; ihu_log(L"[tcp] %u",e); return; }
        const unsigned row=six?56:24,all=word(room);
        for(unsigned i=0;i<all && 4+(i+1)*row<=sizeof room && n<40;i++) {
            const unsigned char *r=room+4+i*row,*own=r+(six?20:8),*far=r+(six?44:16);
            const unsigned port=(unsigned)own[0]<<8|own[1],state=word(r+(six?48:0));
            if(ours(port)) now[n++]={six,port,state==2?0u:(unsigned)far[0]<<8|far[1],state,word(r+row-4)};
        }
    }
    for(unsigned i=0;i<n && told<200;i++) {
        unsigned k=0;
        while(k<count && memcmp(&lines[k],&now[i],sizeof(Line))) k++;
        if(k==count) { ++told; ihu_log(L"[tcp] IPv%u, own port %u, far port %u, state %u, owner %x",now[i].six?6u:4u,now[i].own,now[i].far,now[i].state,now[i].owner); }
    }
    memcpy(lines,now,sizeof lines); count=n;
}
static DWORD run(void*) {
    load();
    if(!wall::engine) { while(!stop) { connections(); Sleep(300); } return 0; }
    wall::Value *v=0;
    if(api.option && api.release) { const unsigned e=api.option(wall::engine,0,&v); ihu_log(L"[drops] the radio keeps them: %x, %u",e,!e && v ? v->u : 0); if(v) api.release((void**)&v); }
    rules();
    drops(true);
    for(unsigned turn=0;!stop;turn++) { connections(); if(turn%10==9) drops(false); Sleep(300); }
    drops(false);
    for(unsigned i=0;i<kinds;i++) ihu_log(L"[drops] own port %u, far port %u, rule %u: %u times",seen[i].own,seen[i].far,seen[i].filter,seen[i].times);
    return 0;
}
}
