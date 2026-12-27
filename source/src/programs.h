#pragma once
// Who draws into the place of our map, and with which code? For looking at it at home: the
// parts that the radio's navigation has loaded, copies of those that draw, and the navigation
// as it stands in memory, where its window for the driver display can be found. Only read,
// nothing is changed. The copies stay on the owner's stick.
namespace programs {
struct Process { DWORD size,usage,id,heap,module,threads,parent; int priority; DWORD flags; wchar_t exe[260]; DWORD base,key; };
struct Module { DWORD size,module,process,globalUsage,processUsage; DWORD base,bytes; HANDLE handle; wchar_t name[260],path[260]; DWORD flags; };
static struct {
    HANDLE (*snapshot)(DWORD,DWORD); BOOL (*close)(HANDLE);
    BOOL (*processFirst)(HANDLE,void*); BOOL (*processNext)(HANDLE,void*); BOOL (*moduleFirst)(HANDLE,void*); BOOL (*moduleNext)(HANDLE,void*);
    BOOL (*read)(DWORD,const void*,void*,DWORD,DWORD*);
} tool;
static unsigned char block[65536+16];
static const wchar_t *folder;
static void (*tick)();
static unsigned total;
static bool same(const wchar_t *a,const wchar_t *b) { while(*a && (*a|32)==(*b|32)) ++a,++b; return !*a && !*b; }
static unsigned size(const wchar_t *name) {
    HANDLE f=CreateFileW(name,GENERIC_READ,FILE_SHARE_READ,0,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,0);
    if(f==INVALID_HANDLE_VALUE) return 0;
    const DWORD n=GetFileSize(f,0);
    CloseHandle(f);
    return n==0xffffffffu ? 0 : n;
}
// Does the file speak of the planes or of finished frames?
static bool draws(const wchar_t *name) {
    static const char *const words[]={"NGFX_","eglSwapBuffers"};
    HANDLE f=CreateFileW(name,GENERIC_READ,FILE_SHARE_READ,0,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,0);
    if(f==INVALID_HANDLE_VALUE) return false;
    bool found=false; DWORD got=0; unsigned kept=0;
    while(!found && ReadFile(f,block+kept,65536,&got,0) && got) {
        const unsigned n=kept+got;
        for(unsigned i=0;i+14<=n && !found;i++) if(block[i]=='N' || block[i]=='e') for(const char *w:words) if(!memcmp(block+i,w,strlen(w))) found=true;
        kept=n<13 ? n : 13;
        memmove(block,block+n-kept,kept);
        tick();
    }
    CloseHandle(f);
    return found;
}
static void copy(const wchar_t *from,const wchar_t *name) {
    static wchar_t to[340];
    const unsigned n=size(from);
    wsprintfW(to,L"%s\\%s",folder,name);
    if(!n || total+n>150u<<20 || size(to)==n) { ihu_log(L"[programs] %s: %u bytes, not copied",name,n); return; }
    HANDLE in=CreateFileW(from,GENERIC_READ,FILE_SHARE_READ,0,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,0),out=CreateFileW(to,GENERIC_WRITE,0,0,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,0);
    unsigned done=0; DWORD got=0,put=0;
    while(in!=INVALID_HANDLE_VALUE && out!=INVALID_HANDLE_VALUE && ReadFile(in,block,65536,&got,0) && got && WriteFile(out,block,got,&put,0) && put==got) { done+=got; tick(); }
    if(out!=INVALID_HANDLE_VALUE) { FlushFileBuffers(out); CloseHandle(out); }
    if(in!=INVALID_HANDLE_VALUE) CloseHandle(in);
    total+=done;
    ihu_log(L"[programs] %s: %u of %u bytes copied",name,done,n);
}
static unsigned word(const unsigned char *p) { return p[0]|p[1]<<8|p[2]<<16|(unsigned)p[3]<<24; }
// The program with its data, page by page. Pages that cannot be read become zeros.
static void memory(DWORD id,DWORD base) {
    DWORD got=0,put=0;
    if(!base || !tool.read(id,(const void*)(size_t)base,block,4096,&got) || got!=4096 || block[0]!='M' || block[1]!='Z') { ihu_log(L"[programs] nothing at %x",base); return; }
    const unsigned at=word(block+0x3c),bytes=at<4096-0x54 ? word(block+at+0x50) : 0;
    if(!bytes || total+bytes>150u<<20) { ihu_log(L"[programs] an image of %u bytes",bytes); return; }
    static wchar_t to[340];
    wsprintfW(to,L"%s\\Navi-pamiec.bin",folder);
    HANDLE out=CreateFileW(to,GENERIC_WRITE,0,0,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,0);
    if(out==INVALID_HANDLE_VALUE) return;
    unsigned bad=0,places=0;
    for(unsigned i=0;i<bytes;i+=4096) {
        const unsigned n=bytes-i<4096 ? bytes-i : 4096;
        if(!tool.read(id,(const void*)(size_t)(base+i),block,n,&got) || got!=n) { memset(block,0,n); ++bad; }
        // Its window for the driver display begins with 640 and 480.
        for(unsigned k=0;k+16<=n;k+=4) if(word(block+k)==640 && word(block+k+4)==480 && places++<20) ihu_log(L"[programs] 640 x 480 at %x: %x %x",base+i+k,word(block+k+8),word(block+k+12));
        if(!WriteFile(out,block,n,&put,0) || put!=n) break;
        if(!(i&0x3ffff)) tick();
    }
    FlushFileBuffers(out); CloseHandle(out);
    ihu_log(L"[programs] Navi.exe in memory: %u bytes from %x, unread pages %u",bytes,base,bad);
}
static void save(const wchar_t *to,void (*beat)()) {
    folder=to; tick=beat; total=0;
    HANDLE lib=LoadLibraryW(L"toolhelp.dll");
    const struct { void **to; const wchar_t *name; } want[]={{(void**)&tool.snapshot,L"CreateToolhelp32Snapshot"},{(void**)&tool.close,L"CloseToolhelp32Snapshot"},{(void**)&tool.processFirst,L"Process32First"},
        {(void**)&tool.processNext,L"Process32Next"},{(void**)&tool.moduleFirst,L"Module32First"},{(void**)&tool.moduleNext,L"Module32Next"},{(void**)&tool.read,L"Toolhelp32ReadProcessMemory"}};
    bool can=lib!=0;
    for(auto &w:want) if(can && !(*w.to=GetProcAddressW(lib,w.name))) { ihu_log(L"[programs] missing %s",w.name); can=false; }
    static wchar_t path[320];
    static const wchar_t *const places[]={L"\\APL",L"\\SD2\\APL",L"\\Windows",L"\\SD2\\APL\\NAVI",L"\\APL\\NAVI"};
    auto find=[&](const wchar_t *name) { for(const wchar_t *p:places) { wsprintfW(path,L"%s\\%s",p,name); if(size(path)) return true; } return false; };
    if(find(L"GraphicsLib.dll")) copy(path,L"GraphicsLib.dll"); else ihu_log(L"[programs] GraphicsLib.dll is not a file");
    if(find(L"Navi.exe")) copy(path,L"Navi.exe"); else ihu_log(L"[programs] Navi.exe is not where it was looked for");
    if(!can) return;
    static Process p; DWORD id=0,base=0;
    HANDLE h=tool.snapshot(0x40000002,0);
    if(h && h!=INVALID_HANDLE_VALUE) { p.size=sizeof p; if(tool.processFirst(h,&p)) do { if(same(p.exe,L"Navi.exe")) { id=p.id; base=p.base; } p.size=sizeof p; } while(!id && tool.processNext(h,&p)); tool.close(h); }
    ihu_log(L"[programs] Navi.exe: number %x, base %x",id,base);
    if(!id) return;
    h=tool.snapshot(0x40000008,id);
    if(h && h!=INVALID_HANDLE_VALUE) {
        static Module m;
        m.size=sizeof m;
        if(tool.moduleFirst(h,&m)) do {
            // The path as told, or a file of this name in the usual places
            const bool here=size(m.path) ? (wsprintfW(path,L"%s",m.path),true) : find(m.name);
            const bool one=here && !same(m.name,L"GraphicsLib.dll") && !same(m.name,L"Navi.exe") && draws(path);
            ihu_log(L"[programs] part %s, %x, %u bytes%s",m.name,m.base,m.bytes,!here ? L", no file" : one ? L", draws" : L"");
            if(one) copy(path,m.name);
            m.size=sizeof m;
        } while(tool.moduleNext(h,&m));
        tool.close(h);
    }
    memory(id,base ? base : 0x10000);
}
}
