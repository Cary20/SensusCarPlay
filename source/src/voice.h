#pragma once
// The car's loudspeakers and microphone for the phone. After sound.c and mic.c of
// SensusAndroidAutoPlus by aaayd (GPL-3.0): how a program asks the car for its sound, which
// device it gets, and how the streams are mixed. Runs in the app, because the car gives its
// sound to an app only. The samples come from and go to the receiver through shared.h.
namespace voice {
using shared::area; using shared::Sound;
struct Format { WORD tag,channels; DWORD rate,bytes; WORD block,bits,extra; };
struct Header { char *data; DWORD length,recorded,user,flags,loops; Header *next; DWORD reserved; };
enum : unsigned { Done=1, Frames=480, Buffers=6, MicSamples=320, MicBuffers=6 };
static HANDLE core;
template<class F> static bool take(F &f,HANDLE dll,const wchar_t *name) { *(void**)&f=dll ? (void*)GetProcAddressW(dll,name) : 0; if(!f) ihu_log(L"[sound] missing %s",name); return f!=0; }
// ---- whose the sound is
using Member=unsigned char (*)(void*);                    // a bool member function: only the low byte counts
static void *resources,*media;
static Member ask,stopped,askInfo,giveInfo,askMic,giveMic,askMicInfo,giveMicInfo,cancelNoise;
static unsigned char (*deviceId)(void*,int,DWORD*),(*mute)(void*,int);
static volatile int ours,infoOurs,micOurs,micInfoOurs;
// AbstractQVICIFResourceStatCallBack: a destructor and 13 calls, each with one answer
#define CALL(n,does) static void call##n(void*,int a) { a&=255; does; }
CALL(0,(void)a) CALL(1,infoOurs=a) CALL(2,infoOurs=0) CALL(3,infoOurs=a) CALL(4,ours=a) CALL(5,ours=0)
CALL(6,if(a!=ours) ihu_log(L"[sound] the car: its sound is %s",a ? L"ours" : L"another's"); ours=a)
CALL(7,micInfoOurs=a) CALL(8,micInfoOurs=0) CALL(9,micInfoOurs=a) CALL(10,micOurs=a) CALL(11,micOurs=0) CALL(12,micOurs=a) CALL(13,(void)a)
#undef CALL
static void *const calls[14]={(void*)call0,(void*)call1,(void*)call2,(void*)call3,(void*)call4,(void*)call5,(void*)call6,(void*)call7,(void*)call8,(void*)call9,(void*)call10,(void*)call11,(void*)call12,(void*)call13};
static const void *const listener[1]={calls};
static bool findOwner() {
    HANDLE q=LoadLibraryW(L"QtVictoriaIF.dll");
    void *(*stat)(),*(*med)(); unsigned char (*listen)(void*,const void*); int (*priority)(void*);
    bool ok=take(stat,q,L"?GetInstance@QVICIFResourceStat@@SAPAV1@XZ")&take(med,q,L"?GetInstance@QVICIFMedia@@SAPAV1@XZ")
        &take(listen,q,L"?SetOnEventCallback@QVICIFResourceStat@@QAA_NPAVAbstractQVICIFResourceStatCallBack@@@Z")
        &take(ask,q,L"?RequestAudioOutputEntertainment@QVICIFResourceStat@@QBA_NXZ")&take(stopped,q,L"?ReportStoppedOutEntertainment@QVICIFResourceStat@@QBA_NXZ")
        &take(deviceId,q,L"?GetWaveDeviceId@QVICIFMedia@@QBA_NW4QVICIF_SOUND_WAVE_DEVICE_TYPE@1@PAK@Z")&take(mute,q,L"?RequestSetMuteStatus@QVICIFMedia@@QAA_N_N@Z");
    take(askInfo,q,L"?RequestAudioOutputInfotainment@QVICIFResourceStat@@QBA_NXZ"); take(giveInfo,q,L"?ReleaseAudioOutputInfotainment@QVICIFResourceStat@@QBA_NXZ");
    take(askMic,q,L"?RequestAudioInputEntertainment@QVICIFResourceStat@@QBA_NXZ"); take(giveMic,q,L"?ReleaseAudioInputEntertainment@QVICIFResourceStat@@QBA_NXZ");
    take(askMicInfo,q,L"?RequestAudioInputInfotainment@QVICIFResourceStat@@QBA_NXZ"); take(giveMicInfo,q,L"?ReleaseAudioInputInfotainment@QVICIFResourceStat@@QBA_NXZ");
    take(cancelNoise,q,L"?RequestStartNoiseCanceler@QVICIFMedia@@QAA_NXZ"); take(priority,q,L"?GetAudioPriority@QVICIFResourceStat@@QBA?AW4QVICIF_AUDIO_PRIORITY@QtVictoriaIF_Common@@XZ");
    if(!ok || !(resources=stat()) || !(media=med())) return false;
    const int heard=listen(resources,listener)&255;
    ihu_log(L"[sound] audio priority %d (0 is media), the car's answers are heard: %d",priority ? priority(resources) : -1,heard);
    return heard!=0;
}
static DWORD device(int type) { DWORD d=~0u; const int ok=deviceId(media,type,&d)&255; ihu_log(L"[sound] device of type %d: %d %d",type,ok,(int)d); return ok ? d : ~0u; }
static bool wait(volatile int &what,unsigned ms) { for(unsigned i=0;i<ms/25 && !what;i++) Sleep(25); return what!=0; }
// ---- conversations. In the car (0.4.1) the assistant heard us, its answer went to the output
// without a gap, and nobody heard it: it seems the car silences the music output while we hold
// its microphone. How to have both is not known, so each of the first four conversations goes
// another way, the log says which, and from the fifth on it is the first way again.
enum Way { Turns=1,    // the microphone is given back while the phone speaks
           Held,       // held all the time, without the noise canceler
           Unasked,    // opened without asking the car
           Second };   // the car's second output with its second microphone
static volatile int way,micOpen;
static volatile unsigned loudAt;                          // when the phone last said something that can be heard
static unsigned scanned,loudest,turnSeen,talkAt;
static bool asideFailed;
static bool speaking() { return loudAt && (int)(GetTickCount()-loudAt)<600; }
static bool aside() { const Sound &s=area->sound[0]; return way==Second && s.kind==2 && s.on && !asideFailed; }
// Looks at what has come, before it is played
static void scan() {
    Sound &s=area->sound[0];
    const unsigned in=__atomic_load_n(&s.in,__ATOMIC_ACQUIRE);
    if(s.kind!=2) { scanned=in; return; }
    if(in-scanned>Sound::Size) scanned=in-Sound::Size;
    for(;scanned!=in;scanned+=s.channels ? s.channels : 1) {
        if((int)(in-scanned)<=0) { scanned=in; break; }
        const int v=s.data[scanned%Sound::Size],a=v<0 ? -v : v;
        if((unsigned)a>loudest) loudest=a;
        if(a>400) { const unsigned t=GetTickCount(); loudAt=t ? t : 1; }
    }
}
// ---- mixing
struct Play { unsigned turn,pos,in,came; bool on; };
static Play plays[2];
static int level=256;
static unsigned waiting(int i) { Sound &s=area->sound[i]; return (__atomic_load_n(&s.in,__ATOMIC_ACQUIRE)-s.out)/(s.channels ? s.channels : 1); }
static void drop(int i) { Sound &s=area->sound[i]; __atomic_store_n(&s.out,__atomic_load_n(&s.in,__ATOMIC_ACQUIRE),__ATOMIC_RELEASE); plays[i].on=false; }
// Adds a stream to the mix, brought to the output's rate. It starts with 80 ms in hand, and again after a gap.
static bool add(int i,int *mix,unsigned rate,int loud) {
    Sound &s=area->sound[i]; Play &p=plays[i];
    if(p.turn!=s.turn) { p.turn=s.turn; p.on=false; p.pos=0; }
    const unsigned c=s.channels,from=s.rate;
    unsigned have=waiting(i);
    if(p.in!=s.in) { p.in=s.in; p.came=GetTickCount(); }
    // The last sample waits for a next one; it is not something to play.
    if(!c || c>2 || from<8000 || from>48000 || have<2) { p.on=false; return false; }
    if(!p.on) { if(have<from*8/100 && s.on && GetTickCount()-p.came<100) return false; p.on=true; p.pos=0; }
    // The phone's clock runs faster, or something held us up. Speech is never cut.
    if(s.kind==1 && have>from/2) { const unsigned cut=have-from*15/100; s.out+=cut*c; have-=cut; ++area->cuts; }
    const unsigned step=(from<<16)/rate;
    for(unsigned k=0;k<Frames;k++) {
        if(have<2) { p.on=false; if(s.on) ++area->gaps; break; }
        const unsigned at=s.out; const int f=(int)(p.pos>>8);
        const int a=s.data[at%Sound::Size],b=s.data[(at+c)%Sound::Size],left=a+((b-a)*f>>8);
        int right=left;
        if(c==2) { const int x=s.data[(at+1)%Sound::Size],y=s.data[(at+3)%Sound::Size]; right=x+((y-x)*f>>8); }
        mix[2*k]+=left*loud>>8; mix[2*k+1]+=right*loud>>8;
        p.pos+=step;
        unsigned whole=p.pos>>16;
        p.pos&=0xffff;
        if(whole>have) whole=have;
        __atomic_store_n(&s.out,at+whole*c,__ATOMIC_RELEASE); have-=whole;
    }
    return true;
}
static void fill(short *out,unsigned rate) {
    static int mix[Frames*2];
    memset(mix,0,sizeof mix);
    const bool voice=add(1,mix,rate,256);
    const int low=area->sound[0].kind==1 ? 90 : 256;      // music is softer while somebody speaks
    if(voice) level=level>low+16 ? level-16 : low; else level=level<252 ? level+4 : 256;
    // Taking turns: the answer waits until the microphone is given back, a second at most.
    if(!(way==Turns && area->sound[0].kind==2 && micOpen && speaking() && waiting(0)<area->sound[0].rate)) add(0,mix,rate,level);
    for(unsigned i=0;i<Frames*2;i++) out[i]=(short)(mix[i]>32767 ? 32767 : mix[i]<-32768 ? -32768 : mix[i]);
}
// ---- playing
static int (*wOpen)(HANDLE*,unsigned,const Format*,DWORD,DWORD,DWORD),(*wPrepare)(HANDLE,Header*,unsigned),(*wUnprepare)(HANDLE,Header*,unsigned),(*wWrite)(HANDLE,Header*,unsigned),(*wReset)(HANDLE),(*wClose)(HANDLE);
static bool wanted;                                       // the phone plays, and the car's sound was not taken away
static void look() {
    Sound &s=area->sound[0];
    if(s.turn!=turnSeen) {
        if(s.kind==2) {
            // One that broke off at once does not count.
            if(!area->talks || area->talkLong) ++area->talks;
            area->talkLong=0; talkAt=GetTickCount(); loudAt=0; loudest=0; scanned=s.in; asideFailed=false;
            way=area->talks>4 ? Turns : (int)area->talks;
            ihu_log(L"[talk] conversation %u goes way %d",area->talks,way);
        }
        __atomic_store_n(&turnSeen,s.turn,__ATOMIC_RELEASE); wanted=true; ihu_log(L"[sound] the phone plays: kind %u, %u Hz, %u channels",s.kind,s.rate,s.channels); }
    scan();
    if(s.on && s.kind==2 && GetTickCount()-talkAt>4000) area->talkLong=1;
    if(!s.on && wanted) { wanted=false; if(s.kind==2) ihu_log(L"[talk] over; the loudest from the phone %u",loudest); ihu_log(L"[sound] the phone stops; gaps %u, cuts %u",area->gaps,area->cuts); }
}
// On the car's main output, or on the one for spoken directions over the radio. False: it does not work.
static bool playOn(bool main) {
    static short samples[Buffers][Frames*2]; static Header header[Buffers];
    static const DWORD tries[]={48000,44100};
    HANDLE out=0; int e=0; unsigned k=0,written=0,asked=GetTickCount(),idle=asked; bool good=true;
    const DWORD d=device(main ? 4 : 3);
    for(;k<2;k++) { const Format f={1,2,tries[k],tries[k]*4,4,16,0}; e=wOpen(&out,d,&f,0,0,0); ihu_log(L"[sound] output %d at %u Hz: %d (0 is good)",(int)d,tries[k],e); if(!e) break; }
    if(e) return false;
    for(unsigned i=0;i<Buffers;i++) { header[i]=Header{}; header[i].data=(char*)samples[i]; header[i].length=Frames*4; if((e=wPrepare(out,&header[i],sizeof(Header)))) { ihu_log(L"[sound] buffer: %d",e); wClose(out); return false; } header[i].flags|=Done; }
    if(main) mute(media,0);
    for(unsigned i=0;;i=(i+1)%Buffers) {
        volatile DWORD *flags=&header[i].flags;
        const unsigned t=GetTickCount();
        while(!(*flags&Done) && (main ? ours : infoOurs)) { if(GetTickCount()-t>3000) { ihu_log(L"[sound] the output has stopped taking anything"); good=false; goto done; } Sleep(3); }
        look();
        if(main) {
            if(aside()) break;
            if(!ours) break;                              // asking now would take it back from whoever has just got it
            if(GetTickCount()-asked>1000) { ask(resources); asked=GetTickCount(); if(!ours) break; }
        } else {
            if(!infoOurs || (!aside() && (ours || wanted))) break;
            if(aside() || waiting(1)>1) idle=GetTickCount();
            if(GetTickCount()-idle>1500) break;
        }
        fill(samples[i],tries[k]);
        *flags&=~(DWORD)Done;
        if((e=wWrite(out,&header[i],sizeof(Header)))) { ihu_log(L"[sound] writing: %d",e); good=false; break; }
        ++written;
    }
done:
    wReset(out);
    for(auto &h:header) wUnprepare(out,&h,sizeof(Header));
    wClose(out);
    ihu_log(L"[sound] output closed after %u ms",written*10);
    return good;
}
static DWORD run(void*) {
    Sleep(1200);
    core=LoadLibraryW(L"coredll.dll");
    const bool can=(take(wOpen,core,L"waveOutOpen")&take(wClose,core,L"waveOutClose")&take(wPrepare,core,L"waveOutPrepareHeader")&take(wUnprepare,core,L"waveOutUnprepareHeader")&take(wWrite,core,L"waveOutWrite")&take(wReset,core,L"waveOutReset")) && findOwner();
    if(!can) { ihu_log(L"[sound] no way to the car's sound"); area->soundError=1; return 0; }
    unsigned failed=0,asks=0,askedAt=0;
    __atomic_store_n(&area->soundReady,1u,__ATOMIC_RELEASE);
    for(;;) {
        Sleep(20);
        const unsigned before=turnSeen;
        look();
        if(before!=turnSeen) asks=0;
        if(failed>5) { drop(0); drop(1); area->soundError=2; Sleep(500); continue; }
        if(wanted && !ours && asks<5 && (!asks || GetTickCount()-askedAt>2000)) { ++asks; askedAt=GetTickCount(); const int r=ask(resources)&255; const bool got=wait(ours,500); ihu_log(L"[sound] asked the car for its sound: %d, it is %s",r,got ? L"ours" : L"another's"); }
        if(aside() && askInfo) {
            const int r=askInfo(resources)&255; const bool got=wait(infoOurs,300);
            ihu_log(L"[talk] asked for the second output: %d, it is %s",r,got ? L"ours" : L"not ours");
            if(!got || !playOn(false)) asideFailed=true;
            if(infoOurs && giveInfo) giveInfo(resources);
            infoOurs=0;
        } else if(ours && (wanted || waiting(1)>1)) {
            failed=playOn(true) ? 0 : failed+1;
            if(!ours) { stopped(resources); if(wanted) { wanted=false; __atomic_store_n(&area->taken,area->taken+1,__ATOMIC_RELEASE); ihu_log(L"[sound] another source has the car's sound"); } }
        } else if(!ours && waiting(1)>1 && askInfo) {
            const int r=askInfo(resources)&255; const bool got=wait(infoOurs,300);
            ihu_log(L"[sound] asked for the second output: %d, it is %s",r,got ? L"ours" : L"not ours");
            if(got) { failed=playOn(false) ? 0 : failed+1; if(infoOurs && giveInfo) giveInfo(resources); infoOurs=0; } else { Sleep(200); drop(1); }
        }
        if(!ours) { if(!wanted) drop(0); }
        if(failed) Sleep(500);
    }
}
// ---- the microphone, 16 kHz, for as long as the phone wants it
static void put(const short *p,unsigned n) {
    static unsigned pos; static int before;
    const unsigned rate=area->micRate; unsigned in=area->micIn;
    if(rate<8000 || rate>48000) return;
    const unsigned step=(16000u<<16)/rate;
    for(unsigned i=0;i<n;i++) { for(;pos<65536;pos+=step) area->mic[in++%shared::Area::MicSize]=(short)(before+((p[i]-before)*(int)(pos>>8)>>8)); pos-=65536; before=p[i]; }
    __atomic_store_n(&area->micIn,in,__ATOMIC_RELEASE);
}
static void silence(unsigned ms) {
    static const short none[320]={};
    if(ms>200) ms=200;
    for(unsigned n=ms*16;n;) { const unsigned k=n<320 ? n : 320; put(none,k); n-=k; }
}
static struct {
    int (*open)(HANDLE*,unsigned,const Format*,DWORD,DWORD,DWORD),(*prepare)(HANDLE,Header*,unsigned),(*unprepare)(HANDLE,Header*,unsigned),(*add)(HANDLE,Header*,unsigned),(*start)(HANDLE),(*reset)(HANDLE),(*close)(HANDLE);
} mic;
// Until the phone has heard enough, or it is its turn to speak. False: the microphone does not work.
static bool hear() {
    static short samples[MicBuffers][MicSamples]; static Header header[MicBuffers];
    const int how=way;
    const bool second=how==Second && askMicInfo;
    volatile int &mine=second ? micInfoOurs : micOurs;
    const Member want=second ? askMicInfo : askMic,give=second ? giveMicInfo : giveMic;
    const unsigned begun=GetTickCount();
    bool asked=false,good=true;
    micOpen=1;
    if(how!=Unasked && want) { want(resources); asked=wait(mine,500); if(asked && how==Turns && cancelNoise) cancelNoise(media); }
    const Format f={1,1,16000,32000,2,16,0};
    HANDLE in=0; int e=mic.open(&in,device(0),&f,0,0,0);
    if(e) e=mic.open(&in,~0u,&f,0,0,0);
    ihu_log(L"[mic] way %d, ours %u, opened: %d (0 is good), after %u ms",how,asked,e,GetTickCount()-begun);
    if(how==Held || how==Second) mute(media,0);
    unsigned sent=0,last=GetTickCount(); int peak=0;
    if(!e) {
        for(unsigned i=0;i<MicBuffers;i++) { header[i]=Header{}; header[i].data=(char*)samples[i]; header[i].length=MicSamples*2; mic.prepare(in,&header[i],sizeof(Header)); mic.add(in,&header[i],sizeof(Header)); }
        mic.start(in);
        for(unsigned i=0;area->micRate && (!asked || mine) && way==how && !(how==Turns && speaking());) {
            if(!(*(volatile DWORD*)&header[i].flags&Done)) { if(GetTickCount()-last>3000) { ihu_log(L"[mic] nothing comes"); good=false; break; } Sleep(4); continue; }
            last=GetTickCount();
            unsigned n=header[i].recorded/2; if(n>MicSamples) n=MicSamples;
            for(unsigned k=0;k<n;k+=7) { const int v=samples[i][k]<0 ? -samples[i][k] : samples[i][k]; if(v>peak) peak=v; }
            put(samples[i],n); sent+=n;
            *(volatile DWORD*)&header[i].flags&=~(DWORD)Done; header[i].recorded=0;
            if(mic.add(in,&header[i],sizeof(Header))) { good=false; break; }
            i=(i+1)%MicBuffers;
        }
        mic.reset(in); for(auto &h:header) mic.unprepare(in,&h,sizeof(Header)); mic.close(in);
    } else good=false;
    if(how!=Unasked && give) give(resources);
    mine=0;
    if(how==Turns && ours) mute(media,0);
    micOpen=0;
    ihu_log(L"[mic] closed after %u samples, the loudest %d%s",sent,peak,area->micRate && speaking() ? L", the phone speaks" : L"");
    return good;
}
static DWORD listen(void*) {
    while(!core) Sleep(200);
    const bool can=take(mic.open,core,L"waveInOpen")&take(mic.close,core,L"waveInClose")&take(mic.prepare,core,L"waveInPrepareHeader")&take(mic.unprepare,core,L"waveInUnprepareHeader")&take(mic.add,core,L"waveInAddBuffer")&take(mic.start,core,L"waveInStart")&take(mic.reset,core,L"waveInReset");
    unsigned fed=GetTickCount(),bad=0;
    for(;;) {
        Sleep(20);
        const unsigned t=GetTickCount(),turn=__atomic_load_n(&turnSeen,__ATOMIC_ACQUIRE);
        if(!area->micRate) { fed=t; continue; }
        // The phone wants something without a break: silence when the microphone is closed.
        silence(t-fed); fed=t;
        if(!can || !area->soundReady || turn!=area->sound[0].turn || turn==bad || (way==Turns && speaking())) continue;
        if(!hear()) bad=turn;
        fed=GetTickCount();
    }
}
static void begin() {
    DWORD (*const work[])(void*)={run,listen};
    for(auto f:work) {
        HANDLE h=CreateThread(0,0,f,0,0,0);
        auto set=(BOOL(*)(HANDLE,int))GetProcAddressW(LoadLibraryW(L"coredll.dll"),L"CeSetThreadPriority");
        if(h && set) set(h,235);
        if(h) CloseHandle(h); else ihu_log(L"[sound] no thread, error %u",GetLastError());
    }
}
}
