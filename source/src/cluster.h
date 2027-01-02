#pragma once
// What the driver display shows of the phone's map and song, as chosen in VPlay settings.
// Resolution is locked to 1200x900 (the tuned high-DPI small-arrow layout from dim35).
namespace cluster {
enum : unsigned { View=0, Side=1, Eta=2, Size=3, Zoom=4, Song=5, Silent=3, Count=6, Middle=5 };
static const unsigned char Most[Count]={2,3,1,0,10,3},Usual[Count]={0,1,0,0,Middle,1};
static unsigned char now[Count]={0,1,0,0,Middle,1};
static const wchar_t *home;
static const wchar_t *file() { static wchar_t w[340]; wsprintfW(w,L"%sdata\\map-view",home); return w; }
static bool usual() { for(unsigned i=0;i<Song;i++) if(now[i]!=Usual[i]) return false; return true; }
static void load(unsigned char (&to)[Count]) {
    for(unsigned i=0;i<Count;i++) to[i]=Usual[i];
    if(!home) return;
    HANDLE h=CreateFileW(file(),GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_WRITE,0,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,0);
    if(h==INVALID_HANDLE_VALUE) return;
    unsigned char got[Count]; DWORD n=0;
    const bool ok=ReadFile(h,got,Count,&n,0) && n>=Song;
    CloseHandle(h);
    for(unsigned i=0;ok && i<n;i++) if(got[i]>='A' && got[i]-'A'<=(int)Most[i]) to[i]=(unsigned char)(got[i]-'A');
    if(to[Song]==2) to[Song]=1;
}
static void read() { load(now); }
static unsigned one(unsigned what) { unsigned char v[Count]; load(v); return v[what]; }
static bool set(unsigned what,unsigned value) {
    if(!home || what>=Count || value>Most[what] || (what==Song && value==2)) return false;
    read();
    unsigned char all[Count]; DWORD n=0;
    for(unsigned i=0;i<Count;i++) all[i]=(unsigned char)('A'+(i==what ? value : now[i]));
    HANDLE h=CreateFileW(file(),GENERIC_WRITE,0,0,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,0);
    if(h==INVALID_HANDLE_VALUE) return false;
    const bool ok=WriteFile(h,all,Count,&n,0) && n==Count && FlushFileBuffers(h);
    CloseHandle(h);
    if(ok) now[what]=(unsigned char)value;
    return ok;
}
static const char *url() {
    static char all[160];
    static const char *const view[]={"","/map","/instructioncard"},*const side[]={"","&maneuverLayout=leftAligned","&maneuverLayout=rightAligned","&maneuverLayout=topAligned"};
    unsigned n=0;
    const char *const parts[]={"maps:/car/instrumentcluster",view[now[View]],"?showCompass=no&showETA=",now[Eta] ? "yes" : "no","&showSpeedLimit=user",now[View] ? "" : side[now[Side]]};
    for(const char *part:parts) while(*part) all[n++]=*part++;
    all[n]=0;
    return all;
}
enum : unsigned { First=6000, Pace=600 };
static unsigned begun,lastStep,steps;
static bool asked;
static void restart() { begun=steps=0; asked=false; }
static unsigned due(unsigned pictures,unsigned t) {
    if(!pictures) return 0;
    if(!begun) begun=t|1;
    if(!asked) { asked=true; if(!usual()) return 1; }
    const unsigned all=now[Zoom]>Middle ? now[Zoom]-Middle : Middle-now[Zoom];
    if(steps>=all || (int)(t-begun)<(int)First || (steps && (int)(t-lastStep)<(int)Pace)) return 0;
    lastStep=t; ++steps;
    return now[Zoom]>Middle ? 2 : 3;
}
static bool isDark() {
    if(!home) return true;
    wchar_t init[340],flag[340];
    wsprintfW(init,L"%sdata\\dark-map-init",home);
    wsprintfW(flag,L"%sdata\\dark-map",home);
    if(GetFileAttributesW(init)==INVALID_FILE_ATTRIBUTES) {
        HANDLE h=CreateFileW(init,GENERIC_WRITE,0,0,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,0);
        if(h!=INVALID_HANDLE_VALUE) CloseHandle(h);
        HANDLE f=CreateFileW(flag,GENERIC_WRITE,0,0,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,0);
        if(f!=INVALID_HANDLE_VALUE) CloseHandle(f);
    }
    return GetFileAttributesW(flag)!=INVALID_FILE_ATTRIBUTES;
}
static bool setDark(bool on) {
    if(!home) return false;
    isDark();
    wchar_t flag[340];
    wsprintfW(flag,L"%sdata\\dark-map",home);
    if(on) {
        HANDLE f=CreateFileW(flag,GENERIC_WRITE,0,0,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,0);
        if(f==INVALID_HANDLE_VALUE) return false;
        CloseHandle(f);
        return true;
    }
    return DeleteFileW(flag) || GetLastError()==2;
}
}
