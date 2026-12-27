// SensusCarPlayReceiver.exe. No Qt. An own CarPlay receiver next to the radio's: version
// 0.2.0 goes as far as the pictures of both screens and writes down how far it came. Changes
// no files or settings of the radio; its rules in the firewall end with it.
// Based on LIVI by Lasse Heitgres (https://github.com/f-io/LIVI), GPL-3.0-or-later.
#include <ihu/ihu.h>
static unsigned begun;
// Every line of the report with its time in ms
#define ihu_log(text,...) ihu_log(L"%u " text,GetTickCount()-begun,##__VA_ARGS__)
#include "session.h"
#include "chip.h"
#include "wall.h"
#include "finder.h"
#include "probe.h"
#include "export.h"
using namespace check;
static Status status;
static wchar_t base[260];
extern "C" int cr_random(void *out,unsigned n) {
    static BOOL (*make)(DWORD,BYTE*);
    if(!make) { HANDLE core=LoadLibraryW(L"coredll.dll"); if(core) *(void**)&make=GetProcAddressW(core,L"CeGenRandom"); }
    return make && make(n,(BYTE*)out);
}
namespace pairing {
static void name(wchar_t *to,const char *s) { unsigned i=0; for(;s[i] && i<31;i++) to[i]=(wchar_t)s[i]; to[i]=0; }
bool load(const char *file,void *to,unsigned n) { wchar_t w[32]; name(w,file); return check::readFile(base,w,to,n); }
void save(const char *file,const void *from,unsigned n) { wchar_t w[32]; name(w,file); check::writeFile(base,w,from,n); }
unsigned certificate(const u8 *&at) { return chip::certificate(at); }
unsigned sign(const u8 digest[20],u8 *to,unsigned room) { return chip::sign(digest,to,room); }
}
// The radio gives a thread its stack page by page, and only in order.
__attribute__((noinline)) static void touchStack(int pages) {
    char page[3800];
    page[0]=page[3799]=(char)pages;
    __asm__ volatile("" : : "r"(page) : "memory");
    if(pages>1) touchStack(pages-1);
    __asm__ volatile("" : : "r"(page) : "memory");
}
// The same sums as at home? An example of RFC 8032, both ways.
static bool selfTest() {
    static const u8 seed[32]={0x4c,0xcd,0x08,0x9b,0x28,0xff,0x96,0xda,0x9d,0xb6,0xc3,0x46,0xec,0x11,0x4e,0x0f,0x5b,0x8a,0x31,0x9f,0x35,0xab,0xa6,0x24,0xda,0x8c,0xf6,0xed,0x4f,0xb8,0xa6,0xfb},
        pk[32]={0x3d,0x40,0x17,0xc3,0xe8,0x43,0x89,0x5a,0x92,0xb7,0x0a,0xa7,0x4d,0x1b,0x7e,0xbc,0x9c,0x98,0x2c,0xcf,0x2e,0xc4,0x96,0x8c,0xc0,0xcd,0x55,0xf1,0x2a,0xf4,0x66,0x0c},
        first[4]={0x92,0xa0,0x09,0xa9},text=0x72;
    static cr_srp srp;
    u8 own[32],sig[64];
    const unsigned t=GetTickCount();
    const cr_part m={&text,1};
    cr_ed_public(own,seed); cr_ed_sign(sig,&m,1,seed,own);
    const unsigned signedAt=GetTickCount();
    const bool good=!memcmp(own,pk,32) && !memcmp(sig,first,4) && cr_ed_verify(sig,&m,1,pk);
    const bool started=cr_srp_start(&srp,"Pair-Setup","3939");
    ihu_log(L"[receiver] sums %u, signature %u ms, pairing key %u, all %u ms",good,signedAt-t,started,GetTickCount()-t);
    return good && started;
}
static unsigned openWall() {
    unsigned e=wall::open();
    if(e) return e;
    auto add=[&](const wall::Guid &layer,unsigned protocol,bool local,unsigned first,unsigned count,bool allow) { const unsigned now=wall::rule(layer,protocol,local,first,count,allow); if(!e) e=now; };
    const unsigned first=session::port[0];
    add(wall::In6,6,true,first,session::Clock,true);
    add(wall::In6,17,true,first+session::Clock,session::Doors-session::Clock,true);
    add(wall::Out6,17,true,first+session::Clock,session::Doors-session::Clock,true);
    add(wall::Out6,6,true,finder::FirstPort,finder::Ports,true);
    wall::lets=!e;
    if(!wall::lets) return e;                             // or we would only shut ourselves out
    add(wall::In6,6,true,7000,1,false);
    add(wall::In4,6,true,7000,1,false);
    return e;
}
extern "C" int ihu_main(void) {
    static wchar_t file[320];
    touchStack(10);
    int n=(int)GetModuleFileNameW(0,base,260);
    for(int level=0;level<2;level++) { if(level) n--; while(n>0 && base[n-1]!=L'\\') n--; }
    base[n]=0;
    SetLastError(0);
    CreateMutexW(0,FALSE,L"SensusCarPlayReceiverRun");
    if(GetLastError()==183) return 1;
    path(file,base,L"mapa.h264");
    DeleteFileW(file);
    path(file,base,L"odbiornik.txt");
    DeleteFileW(file);
    ihu_log_to_file(file);
    begun=GetTickCount();
    ihu_log(L"[receiver] SensusCarPlay 0.2.2");
    status.magic=Magic; status.run=begun; status.step=StepStart;
    save(base,status);
    if(!sock::start()) status.problem=1;
    else if(!pairing::begin() || !selfTest()) status.problem=2;
    else if(!session::openDoors()) status.problem=3;
    HANDLE thread=0,watch=0;
    if(!status.problem) {
        const u8 *at=0;
        pairing::certificate(at);
        const unsigned e=openWall();
        status.wall=e ? e : 1;
        session::begin(status);
        finder::status=&status; finder::door=session::port[session::Control];
        thread=CreateThread(0,0,finder::run,0,0,0);
        watch=CreateThread(0,0,probe::run,0,0,0);
        unsigned saved=0,liveAt=0,mapAt=0;
        for(;;) {
            session::step(100);
            probe::scope=finder::card>=10000000u ? finder::card-10000000u : finder::card;
            const unsigned ms=GetTickCount()-begun;
            finder::joined=session::lines[0].line!=sock::None || session::lines[1].line!=sock::None || session::lines[2].line!=sock::None;
            if(status.live && !liveAt) liveAt=ms;
            if(status.map && !mapAt) mapAt=ms;
            status.step=status.live ? StepLive : status.joined ? StepJoined : status.phone ? StepPhone : StepWait;
            status.ms=ms;
            if(ms-saved>=1000) { saved=ms; save(base,status); }
            // Both screens for a while, or enough waiting for the second one.
            if(ms>=Seconds*1000u || (mapAt && status.main && ms-mapAt>15000) || (liveAt && ms-liveAt>50000)) break;
        }
        finder::stop=probe::stop=1;
        session::finish();
        WaitForSingleObject(thread,8000);
        WaitForSingleObject(watch,8000);
        CloseHandle(thread);
        CloseHandle(watch);
        wall::close();
        const unsigned kept=session::sampled<=session::Sample ? session::sampled : session::Sample;
        if(kept) writeFile(base,L"mapa.h264",session::sample,kept);
    }
    ihu_log(L"[receiver] end: problem %u, wall %x, shown %x, phone %u, asked %u, joined %u, paired %u, verified %u, chip %x",
            status.problem,status.wall,status.shown,status.phone,status.asked,status.joined,status.paired,status.verified,status.chip);
    ihu_log(L"[receiver] sessions %u, second screen %u, live %u, events %u, main %u (%u x %u), map %u (%u x %u), broken %u, sound %u",
            status.session,status.offers,status.live,status.events,status.main,status.mainWidth,status.mainHeight,status.map,status.mapWidth,status.mapHeight,status.broken,status.audio);
    status.exported=stick::run(base);
    status.step=StepDone;
    save(base,status);
    return 0;
}
