// The whole receiver against a pretended radio: Bonjour, firewall, chip, and a phone that calls back. Time runs ten times faster.
#include "../src/receiver.cpp"
#undef ihu_log
static bool refuse; static int first0;
#include <sys/socket.h>
#include <sys/select.h>
#include <netinet/in.h>
#include <unistd.h>
#include <errno.h>
#include <signal.h>
#include <fstream>
#include <iterator>
using Bytes=std::vector<unsigned char>;
static std::recursive_mutex m; static std::string said,dir; static thread_local DWORD last; static std::map<std::wstring,Bytes> disk; static const std::wstring Data=L"\\HDD3\\Qt\\0x000000E9\\data\\";
static const auto zero=std::chrono::steady_clock::now(); enum { Fast=10 };
DWORD GetTickCount() { return 1000+(DWORD)(std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now()-zero).count()*Fast/1000); }
void Sleep(DWORD ms) { std::this_thread::sleep_for(std::chrono::microseconds(ms*1000/Fast)); }
DWORD GetLastError() { return last; } void SetLastError(DWORD e) { last=e; }
static std::wstring format(const wchar_t *f,va_list v) { std::wstring o; for(;*f;f++) { if(*f!='%') { o+=*f; continue; } switch(*++f) { case 's': o+=va_arg(v,const wchar_t*); break; case 'u': o+=std::to_wstring(va_arg(v,unsigned)); break; case 'd': o+=std::to_wstring(va_arg(v,int)); break; case 'x': { wchar_t b[16]; swprintf(b,16,L"%x",va_arg(v,unsigned)); o+=b; break; } default: assert(0); } } return o; }
int wsprintfW(wchar_t *o,const wchar_t *f,...) { va_list v; va_start(v,f); auto s=format(f,v); va_end(v); wcscpy(o,s.c_str()); return (int)s.size(); }
void ihu_log(const wchar_t *f,...) { va_list v; va_start(v,f); auto s=format(f,v); va_end(v); std::lock_guard<std::recursive_mutex> l(m); for(wchar_t c:s) said+=(char)c; said+='\n'; }
void ihu_log_to_file(const wchar_t *p) { disk[p]={'x'}; }
struct File { std::wstring name; size_t at; bool chip; }; static std::map<HANDLE,File> open_; static size_t handles=100; static unsigned char reg; static Bytes certificate,challenge,signature; static int signs,busy;
static Bytes slurp(const std::string &p) { std::ifstream f(p,std::ios::binary); return Bytes(std::istreambuf_iterator<char>(f),{}); }
HANDLE CreateFileW(const wchar_t *n,DWORD,DWORD,void*,DWORD how,DWORD,HANDLE) { std::lock_guard<std::recursive_mutex> l(m); std::wstring s=n; const bool c=s==L"IPD1:"; if(!c) { if(how==CREATE_ALWAYS) disk[s].clear(); else if(!disk.count(s)) return INVALID_HANDLE_VALUE; } HANDLE h=(HANDLE)++handles; open_[h]={s,0,c}; return h; }
BOOL CloseHandle(HANDLE h) { std::lock_guard<std::recursive_mutex> l(m); open_.erase(h); return 1; }
static BOOL ctl(HANDLE h,DWORD code,void *in,DWORD n,void*,DWORD,DWORD*,void*) { assert(open_[h].chip && code==0x42808 && n==1); reg=*(unsigned char*)in; busy=1; return 1; }
BOOL ReadFile(HANDLE h,void *to,DWORD n,DWORD *got,void*) { std::lock_guard<std::recursive_mutex> l(m); auto &f=open_[h]; if(f.chip) { if(busy-->0) return 0; Bytes v; if(reg==0x10) v={(unsigned char)(signature.empty()?0x80:0x10)}; else if(reg==0x11) v={0,128}; else if(reg==0x12) v=signature; else if(reg==0x30) v={(unsigned char)(certificate.size()>>8),(unsigned char)certificate.size()}; else if(reg==0x31) v=certificate; assert(n==v.size()); memcpy(to,v.data(),n); *got=n; return 1; } auto &d=disk[f.name]; size_t k=std::min<size_t>(n,d.size()-f.at); memcpy(to,d.data()+f.at,k); f.at+=k; *got=(DWORD)k; return 1; }
BOOL WriteFile(HANDLE h,const void *p,DWORD n,DWORD *done,void*) { std::lock_guard<std::recursive_mutex> l(m); auto &f=open_[h]; auto b=(const unsigned char*)p; if(!f.chip) { auto &d=disk[f.name]; d.insert(d.end(),b,b+n); } else if(reg==0x20) { assert(n==22 && !b[0] && b[1]==20); } else { assert(reg==0x10 && *b==1); if(!signs++) return 1; signature=Bytes(128,7); } *done=n; return 1; }
BOOL FlushFileBuffers(HANDLE) { return 1; } BOOL DeleteFileW(const wchar_t *n) { disk.erase(n); return 1; } BOOL CreateDirectoryW(const wchar_t*,void*) { return 1; }
HANDLE FindFirstFileW(const wchar_t*,WIN32_FIND_DATAW *e) { e->dwFileAttributes=16; wcscpy(e->cFileName,L"UH1"); return (HANDLE)5; } BOOL FindNextFileW(HANDLE,WIN32_FIND_DATAW*) { return 0; } BOOL FindClose(HANDLE) { return 1; }
static std::thread worker; HANDLE CreateThread(void*,DWORD,DWORD(*f)(void*),void *a,DWORD,DWORD*) { worker=std::thread(f,a); return (HANDLE)6; } DWORD WaitForSingleObject(HANDLE,DWORD) { worker.join(); return 0; } HANDLE CreateMutexW(void*,BOOL,const wchar_t*) { return (HANDLE)7; }
DWORD GetModuleFileNameW(HANDLE,wchar_t *o,DWORD) { wcscpy(o,L"\\HDD3\\Qt\\0x000000E9\\app\\SensusCarPlayReceiver.exe"); return (DWORD)wcslen(o); }
// ---- the radio's sockets on those of this computer
static void there(const void *a,sockaddr_in6 &o) { memcpy(&o,a,28); assert(((const unsigned char*)a)[0]==23 && !((const unsigned char*)a)[1]); o.sin6_len=28; o.sin6_family=AF_INET6; } static void back(const sockaddr_in6 &i,void *a) { memcpy(a,&i,28); ((unsigned char*)a)[0]=23; ((unsigned char*)a)[1]=0; }
static int w_start(WORD,void*) { return 0; } static unsigned w_open(int f,int t,int) { assert(f==23); int s=socket(AF_INET6,t,0),one=1; setsockopt(s,SOL_SOCKET,SO_REUSEADDR,&one,4); return (unsigned)s; }
static int w_bind(unsigned s,const void *a,int n) { assert(n==28); sockaddr_in6 o; there(a,o); return bind((int)s,(sockaddr*)&o,28); } static int w_listen(unsigned s,int n) { return listen((int)s,n); }
static unsigned w_accept(unsigned s,void *a,int *n) { assert(*n==28); sockaddr_in6 i; socklen_t k=28; int r=accept((int)s,(sockaddr*)&i,&k); back(i,a); return (unsigned)r; }
static int w_connect(unsigned s,const void *a,int) { sockaddr_in6 o; there(a,o); assert(o.sin6_scope_id==(o.sin6_addr.s6_addr[0]==0xfe?7u:0u)); return connect((int)s,(sockaddr*)&o,28); }
static int w_recv(unsigned s,void *p,int n,int) { return (int)recv((int)s,p,(size_t)n,0); } static int w_send(unsigned s,const void *p,int n,int) { return (int)send((int)s,p,(size_t)n,0); }
static int w_from(unsigned s,void *p,int n,int,void *a,int*) { sockaddr_in6 i; socklen_t k=28; int r=(int)recvfrom((int)s,p,(size_t)n,0,(sockaddr*)&i,&k); back(i,a); return r; } static int w_to(unsigned s,const void *p,int n,int,const void *a,int) { sockaddr_in6 o; there(a,o); return (int)sendto((int)s,p,(size_t)n,0,(sockaddr*)&o,28); }
static int w_close(unsigned s) { return close((int)s); } static int w_control(unsigned,long c,unsigned*) { assert(c==(long)0x8004667e); return 0; } static int w_option(unsigned,int,int,const void*,int) { return 0; } static int w_error() { return errno==EINPROGRESS?10035:errno; }
static int refs; static bool announced,seen,resolved,addressed;
static int w_select(int,void *r,void *w,void*,const void *t) { auto tv=(const int*)t; fd_set a,b; FD_ZERO(&a); FD_ZERO(&b); int top=0; auto s=(sock::Set*)r,x=(sock::Set*)w; sock::Set pretended={}; const bool finder=s && s->count && s->s[0]>=1000;
    if(finder) { Sleep(100); for(unsigned i=0;i<s->count;i++) { unsigned k=s->s[i]-1000; if((k==1 && !announced) || (k==2 && !seen && GetTickCount()>9000) || (k==3 && !resolved) || (k==4 && !addressed)) pretended.s[pretended.count++]=s->s[i]; } *s=pretended; return (int)s->count; }
    if(s) for(unsigned i=0;i<s->count;i++) { FD_SET((int)s->s[i],&a); top=std::max(top,(int)s->s[i]); } if(x) for(unsigned i=0;i<x->count;i++) { FD_SET((int)x->s[i],&b); top=std::max(top,(int)x->s[i]); }
    long us=(tv[0]*1000000L+tv[1])/Fast; timeval z={us/1000000,(suseconds_t)(us%1000000)}; int n=select(top+1,&a,&b,0,&z); for(auto q:{s,x}) if(q) { sock::Set o={}; for(unsigned i=0;i<q->count;i++) if(n>0 && FD_ISSET((int)q->s[i],q==s?&a:&b)) o.s[o.count++]=q->s[i]; *q=o; } return n; }
// ---- the phone
static int phoneDoor,phonePort; static std::string asked; static unsigned char keys[33]={1,9}; static size_t proof; static int refusals=2;
static void phoneThread() { for(;;) { int c=accept(phoneDoor,0,0); char b[600]; ssize_t n=recv(c,b,600,0); assert(n>0); asked.assign(b,(size_t)n); if(refusals-->0) { close(c); continue; } const char *ok="HTTP/1.1 200 OK\r\nContent-Length: 0\r\n\r\n"; send(c,ok,strlen(ok),0); close(c); break; }
    int s=socket(AF_INET6,SOCK_STREAM,0); sockaddr_in6 a={}; a.sin6_family=AF_INET6; a.sin6_port=htons(finder::door); a.sin6_addr=in6addr_loopback; assert(!connect(s,(sockaddr*)&a,28)); std::string r="POST /auth-setup RTSP/1.0\r\nCSeq: 1\r\nContent-Length: 33\r\n\r\n"; r.append((char*)keys,33); send(s,r.data(),r.size(),0); char b[4000]; ssize_t n; usleep(300000); n=recv(s,b,4000,0); proof=(size_t)n; close(s); }
static int d_an(void **r,DWORD,DWORD card,const char *n,const char *t,const char*,const char*,unsigned short port,unsigned short k,const void *txt,void*,void*) { assert(!card && !strcmp(n,"SensusCarPlay") && !strcmp(t,"_airplay._tcp") && ntohs(port)==finder::door); auto p=(const unsigned char*)txt; std::vector<std::string> f; for(unsigned i=0;i<k;i+=1u+p[i]) f.push_back(std::string((const char*)p+i+1,p[i])); assert(f.size()==8 && f[0].size()==26 && f[1]=="features=0x44540380,0x61" && f[6].size()==39 && f[7].size()==67); *r=(void*)1; ++refs; return 0; }
static int d_br(void **r,DWORD,DWORD,const char *t,const char*,void*,void*) { assert(!strcmp(t,"_carplay-ctrl._tcp")); *r=(void*)2; ++refs; return 0; }
static int d_re(void **r,DWORD,DWORD card,const char *n,const char *,const char*,void*,void*) { assert(card==10000007 && !strcmp(n,"Private Phone")); *r=(void*)3; ++refs; return 0; }
static int d_ad(void **r,DWORD,DWORD card,DWORD p,const char *h,void*,void*) { assert(card==10000007 && p==2 && !strcmp(h,"private.local.")); *r=(void*)4; ++refs; return 0; }
static int d_so(void *r) { return 1000+(int)(size_t)r; } static void d_cl(void*) { --refs; }
static int d_pr(void *r) { switch((size_t)r) { case 1: announced=true; finder::onAnnounce(0,0,0,0,0,0,0); break; case 2: seen=true; finder::onFound(0,2,10000007,0,"Private Phone","_carplay-ctrl._tcp.","local.",0); break; case 3: resolved=true; finder::onPort(0,0,10000007,0,"x","private.local.",htons((unsigned short)phonePort),0,0,0); break; default: { addressed=true; unsigned char a[28]={23}; a[23]=1; finder::onAddress(0,0,10000007,0,"x",a,1,0); } } return 0; }
// ---- the firewall
static std::vector<std::string> rules; static bool wallOpen; static wall::Guid layer;
static DWORD f_open(const wchar_t*,unsigned a,void*,const wall::Session *s,HANDLE *h) { assert(a==10 && s->flags==1); *h=(HANDLE)9; wallOpen=true; first0=(int)session::port[0]; return 0; } static DWORD f_close(HANDLE) { wallOpen=false; return 0; } static DWORD f_layer(HANDLE,const wall::Layer *l,void*) { layer=l->key; return 0; }
static DWORD f_add(HANDLE,const wall::Filter *f,void*,void*) { for(unsigned i=0;i<f->count;i++) for(unsigned k=0;k<i;k++) if(!memcmp(&f->conditions[i].field,&f->conditions[k].field,16)) return 0x8032002a; if(refuse && f->action==0x1002) return 5; assert(!memcmp(&f->sublayer,&layer,16)); std::string s=f->action==0x1002 && f->flags==8?"let ":f->action==0x1001 && !f->flags?"stop ":"?"; s+=!memcmp(&f->layer,&wall::In6,16)?"in6 ":!memcmp(&f->layer,&wall::In4,16)?"in4 ":"out6 "; assert(!memcmp(&f->conditions[0].field,&wall::Protocol,16)); s+=std::to_string(f->conditions[0].value.u)+(!memcmp(&f->conditions[1].field,&wall::LocalPort,16)?" own ":" far ")+std::to_string(f->conditions[1].value.u); rules.push_back(s); return 0; }
static int w_state(unsigned,int,int,void*,int*);
static BOOL rnd(DWORD n,BYTE *p) { arc4random_buf(p,n); return 1; }
HANDLE LoadLibraryW(const wchar_t*) { return (HANDLE)1; }
void *GetProcAddressW(HANDLE,const wchar_t *n) { static const std::map<std::wstring,void*> f={{L"DeviceIoControl",(void*)ctl},{L"CeGenRandom",(void*)rnd},{L"WSAStartup",(void*)w_start},{L"socket",(void*)w_open},{L"bind",(void*)w_bind},{L"listen",(void*)w_listen},{L"accept",(void*)w_accept},{L"connect",(void*)w_connect},{L"recv",(void*)w_recv},{L"send",(void*)w_send},{L"recvfrom",(void*)w_from},{L"sendto",(void*)w_to},{L"closesocket",(void*)w_close},{L"select",(void*)w_select},{L"ioctlsocket",(void*)w_control},{L"setsockopt",(void*)w_option},{L"WSAGetLastError",(void*)w_error},{L"getsockopt",(void*)w_state},{L"DNSServiceRegister",(void*)d_an},{L"DNSServiceBrowse",(void*)d_br},{L"DNSServiceResolve",(void*)d_re},{L"DNSServiceGetAddrInfo",(void*)d_ad},{L"DNSServiceRefSockFD",(void*)d_so},{L"DNSServiceProcessResult",(void*)d_pr},{L"DNSServiceRefDeallocate",(void*)d_cl},{L"FwpmEngineOpen0",(void*)f_open},{L"FwpmEngineClose0",(void*)f_close},{L"FwpmSubLayerAdd0",(void*)f_layer},{L"FwpmFilterAdd0",(void*)f_add}}; auto i=f.find(n); assert(i!=f.end()); return i->second; }
static int w_state(unsigned s,int a,int b,void *v,int *n) { assert(a==0xffff && b==0x1007); socklen_t k=4; int r=getsockopt((int)s,SOL_SOCKET,SO_ERROR,v,&k); *n=4; return r; }
int main(int c,char**) {
    refuse=c>1;
    signal(SIGPIPE,SIG_IGN); certificate=Bytes(908,0x30); phoneDoor=socket(AF_INET6,SOCK_STREAM,0); sockaddr_in6 a={}; a.sin6_family=AF_INET6; a.sin6_addr=in6addr_loopback; assert(!bind(phoneDoor,(sockaddr*)&a,28) && !listen(phoneDoor,3)); socklen_t k=28; getsockname(phoneDoor,(sockaddr*)&a,&k); phonePort=ntohs(a.sin6_port);
    std::thread p(phoneThread); assert(!ihu_main()); p.join(); puts(said.c_str()); check::Status s; assert(check::load(L"\\HDD3\\Qt\\0x000000E9\\",s));
    
    const std::string far=std::to_string(phonePort); std::vector<std::string> want; auto let=[&](const char *w,int first,int n) { for(int i=0;i<n;i++) want.push_back(w+std::to_string(first+i)); };
    if(!refuse) { let("let in6 6 own ",first0,4); let("let in6 17 own ",first0+4,8); let("let out6 17 own ",first0+4,8); let("let out6 6 own ",52280,16); want.insert(want.end(),{"stop in6 6 own 7000","stop in4 6 own 7000","stop out6 6 far "+far}); }
    assert(rules==want);
    assert(s.step==check::StepDone && !s.problem && s.wall==(refuse?5u:1u) && s.shown==1 && s.phone && s.asked==200 && s.joined==1 && s.chip==1 && s.ms>=180000 && s.exported==1 && !refs && !wallOpen && open_.empty());
    assert(proof>1068 && signs==2 && asked.find("GET /ctrl-int/1/connect HTTP/1.1\r\nHost: private.local.\r\n")==0 && asked.find("AirPlay-Receiver-Device-ID: ")!=asked.npos);
    assert(disk[Data+L"identity.bin"].size()==sizeof(pairing::Me) && disk.count(L"\\UH1\\SensusCarPlay\\odbiornik.txt") && said.find("rivate")==said.npos && said.find("sums 1")!=said.npos); puts("OK"); fflush(stdout); _Exit(0);
}
