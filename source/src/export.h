#pragma once
// Copies the report to the first stick. 1 done, 2 no stick, 3 failed.
namespace stick {
static bool copy(const wchar_t *from,const wchar_t *to) {
    static unsigned char block[16384];
    HANDLE in=CreateFileW(from,GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_WRITE,0,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,0);
    if(in==INVALID_HANDLE_VALUE) return false;
    HANDLE out=CreateFileW(to,GENERIC_WRITE,0,0,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,0);
    bool ok=out!=INVALID_HANDLE_VALUE;
    DWORD n=0,put=0;
    while(ok) { if(!ReadFile(in,block,sizeof block,&n,0)) ok=false; else if(!n) break; else ok=WriteFile(out,block,n,&put,0) && put==n; }
    if(out!=INVALID_HANDLE_VALUE) { ok=FlushFileBuffers(out) && ok; CloseHandle(out); }
    CloseHandle(in);
    return ok;
}
static unsigned run(const wchar_t *base) {
    WIN32_FIND_DATAW entry;
    wchar_t folder[300]={},from[320],to[340];
    HANDLE h=FindFirstFileW(L"\\UH*",&entry);
    if(h==INVALID_HANDLE_VALUE) return 2;
    do {
        const wchar_t *s=entry.cFileName+2;
        bool good=(entry.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY) && *s;
        for(;*s;s++) good&=*s>='0' && *s<='9';
        if(good) wsprintfW(folder,L"\\%s\\SensusCarPlay",entry.cFileName);
    } while(!folder[0] && FindNextFileW(h,&entry));
    FindClose(h);
    if(!folder[0]) return 2;
    CreateDirectoryW(folder,0);
    const wchar_t *names[]={L"odbiornik.txt",L"view.log",L"mapa.h264"};
    unsigned good=0;
    for(const wchar_t *name:names) { wsprintfW(from,L"%sdata\\%s",base,name); wsprintfW(to,L"%s\\%s",folder,name); if(copy(from,to)) ++good; }
    return good ? 1 : 3;
}
}
