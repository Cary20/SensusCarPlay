#pragma once
// The authentication chip, through the radio's driver IPD1:. A register is chosen
// with one control code and then read or written. The orders are those of the
// factory DiPOAdapter.dll, without its reset. The certificate and the signature stay
// in memory: only their sizes are written down.
namespace chip {
enum : unsigned { Choose=0x42808, Tries=50 };
enum Register : unsigned char { Version=0, Control=0x10, SignatureSize=0x11, Signature=0x12, Challenge=0x20, CertificateSize=0x30, Certificate=0x31 };
using Control_t=BOOL(*)(HANDLE,DWORD,void*,DWORD,void*,DWORD,DWORD*,void*);
static Control_t control;
static HANDLE port;
static unsigned failure;
static bool choose(unsigned char reg) {
    DWORD got=0;
    SetLastError(0);
    if(control(port,Choose,&reg,1,0,0,&got,0)) return true;
    failure=GetLastError();
    return false;
}
static bool get(unsigned char reg,void *to,unsigned size) {
    if(!choose(reg)) return false;
    for(unsigned i=0;i<Tries;i++) {
        DWORD got=0;
        SetLastError(0);
        if(ReadFile(port,to,size,&got,0)) return true;
        failure=GetLastError();
        Sleep(10);
    }
    return false;
}
static bool put(unsigned char reg,const void *from,unsigned size) {
    if(!choose(reg)) return false;
    for(unsigned i=0;i<Tries;i++) {
        DWORD done=0;
        SetLastError(0);
        if(WriteFile(port,from,size,&done,0)) return true;
        failure=GetLastError();
        Sleep(10);
    }
    return false;
}
static bool open() {
    HANDLE core=LoadLibraryW(L"coredll.dll");
    control=core ? (Control_t)GetProcAddressW(core,L"DeviceIoControl") : 0;
    SetLastError(0);
    port=control ? CreateFileW(L"IPD1:",GENERIC_READ|GENERIC_WRITE,0,0,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,0) : INVALID_HANDLE_VALUE;
    if(port==INVALID_HANDLE_VALUE) { failure=GetLastError(); ihu_log(L"[chip] closed, error %u",failure); return false; }
    return true;
}
// The size of the certificate, read once. 0: the chip is silent.
static unsigned certificate(const unsigned char *&at) {
    static unsigned char room[2048];
    static unsigned size;
    unsigned char two[2]={};
    at=room;
    if(size) return size;
    if(!open()) return 0;
    const unsigned n=get(CertificateSize,two,2) ? two[0]<<8|two[1] : 0;
    if(n>=128 && n<=sizeof room && get(Certificate,room,n) && room[0]==0x30) size=n;
    CloseHandle(port);
    ihu_log(L"[chip] certificate %u bytes, error %u",size,size?0:failure);
    return size;
}
// The factory CarPlay uses the chip too. A signature that fails is asked for once more.
static unsigned sign(const unsigned char digest[20],unsigned char *to,unsigned room) {
    for(int again=0;again<2;again++) {
        unsigned char two[2]={},challenge[22]={0,20},status=1;
        memcpy(challenge+2,digest,20);
        if(!open()) return 0;
        unsigned n=0;
        if(put(Challenge,challenge,sizeof challenge) && put(Control,&status,1)) {
            for(int i=0;i<20 && !n;i++) {
                Sleep(50);
                if(!get(Control,&status,1)) break;
                if(status&0x80) { failure=status; break; }
                if((status&0x70)==0x10 && get(SignatureSize,two,2)) { n=two[0]<<8|two[1]; break; }
            }
            if(n>room || !n || !get(Signature,to,n)) n=0;
        }
        CloseHandle(port);
        if(n) return n;
        ihu_log(L"[chip] no signature, error %u",failure);
        Sleep(200);
    }
    return 0;
}
}
