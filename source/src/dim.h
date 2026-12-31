#pragma once
// The CarPlay picture on the driver display. On IHU 3.2 GraphicsLib.dll keeps a
// table of planes: number 1 is the 640x480 place where the navigation draws its
// map. The place is wiped and given back when the phone is not heard for three
// seconds, so that an old map never stays in front of the driver.
#include "plane.h"
namespace dim {
using U=unsigned;
using hw::motion;
enum : U { W=640, H=480, Quiet=3000 };
struct Surface { int w,h,zero; U shown,back,more[11]; };
struct Window { int w,h; U first,second; int spare[8]; };       // EGL keeps its address
static Window window;
static volatile U finished,drawn,code;

// The phone draws for this very size. Read from photos of a V90: the gauges cover the
// sides, so everything between 88 and 552 is seen, from line 34 to 414, right
// above the thin line over the trip data. The picture goes under the gauges and ends at those lines. What the
// phone writes on it stays a little inside (safeArea in session.h).
enum : U { Top=34, Lines=380 };
static hw::Counter lastAt;                                // when the phone was last heard, with a map open
static unsigned char hudBuf[W*H*3/2];
static unsigned char bands[48];
static unsigned char bassLvl;
static bool wasMapLive;

static float fAbs(float x) { return x<0 ? -x : x; }
static float fSqrt(float x) {
    if(x<=0.0f) return 0.0f;
    float r=x;
    for(int i=0;i<6;i++) r=0.5f*(r+x/r);
    return r;
}
static float fMod(float a,float b) { return a-(int)(a/b)*b; }
static float fSin(float x) {
    // Wrap to [-pi, pi]
    const float pi=3.14159265f,twoPi=6.2831853f;
    x=fMod(x,twoPi);
    if(x>pi) x-=twoPi;
    if(x<-pi) x+=twoPi;
    const float x2=x*x;
    return x*(1.0f-x2*(1.0f/6.0f-x2*(1.0f/120.0f-x2/5040.0f)));
}
static float fCos(float x) { return fSin(x+1.5707963f); }
static float fAtan2Deg(float y,float x) {
    const float ax=fAbs(x),ay=fAbs(y);
    if(ax<0.001f && ay<0.001f) return 0.0f;
    float a=ay<ax ? ay/ax : ax/ay;
    float s=a*a;
    float r=((-0.0464964749f*s+0.15931422f)*s-0.327622764f)*s*a+a;
    if(ay>ax) r=1.57079637f-r;
    if(x<0) r=3.14159265f-r;
    if(y<0) r=-r;
    return r*57.2957795f+180.0f;
}

static void hsvToRgb(float h,float s,float v,int &r,int &g,int &b) {
    while(h<0) h+=360.0f;
    while(h>=360.0f) h-=360.0f;
    const float c=v*s, x=c*(1.0f-fAbs(fMod(h/60.0f,2.0f)-1.0f)), m=v-c;
    float rp=0,gp=0,bp=0;
    if(h<60) { rp=c; gp=x; }
    else if(h<120) { rp=x; gp=c; }
    else if(h<180) { gp=c; bp=x; }
    else if(h<240) { gp=x; bp=c; }
    else if(h<300) { rp=x; bp=c; }
    else { rp=c; bp=x; }
    r=(int)((rp+m)*255.0f); g=(int)((gp+m)*255.0f); b=(int)((bp+m)*255.0f);
}

static void rgbToYuv(int r,int g,int b,unsigned char &Y,unsigned char &U,unsigned char &V) {
    int y=(int)(0.299f*r+0.587f*g+0.114f*b);
    int u=(int)(-0.1687f*r-0.3313f*g+0.5f*b+128);
    int v=(int)(0.5f*r-0.4187f*g-0.0813f*b+128);
    Y=(unsigned char)(y<0?0:y>255?255:y);
    U=(unsigned char)(u<0?0:u>255?255:u);
    V=(unsigned char)(v<0?0:v>255?255:v);
}

static void updateBands(bool musicOn) {
    const U env=shared::area ? __atomic_load_n(&shared::area->audioLevel,__ATOMIC_ACQUIRE) : 0;
    if(!musicOn || !shared::area || !env) {
        for(int i=0;i<48;i++) bands[i]=bands[i]>4 ? (unsigned char)(bands[i]-4) : 0;
        bassLvl=bassLvl>4 ? (unsigned char)(bassLvl-4) : 0;
        return;
    }
    const auto &snd=shared::area->sound[0];
    const U mask=shared::Sound::Size-1;
    const U head=__atomic_load_n(&snd.in,__ATOMIC_ACQUIRE);
    U bassAcc=0;
    for(int b=0;b<48;b++) {
        U acc=0;
        const U base=(head-(U)((48-b)*14))&mask;
        for(int k=0;k<14;k+=2) {
            int s=snd.data[(base+(U)k)&mask];
            if(s<0) s=-s;
            acc+=(U)s;
        }
        U avg=acc/7;
        U lvl=avg>11000 ? 100 : (avg*100)/11000;
        if(b<8) bassAcc+=lvl;
        if(lvl>bands[b]) bands[b]=(unsigned char)lvl;
        else if(bands[b]>3) bands[b]=(unsigned char)(bands[b]-3);
        else bands[b]=0;
    }
    const U bAvg=bassAcc/8;
    if(bAvg>bassLvl) bassLvl=(unsigned char)bAvg;
    else if(bassLvl>3) bassLvl=(unsigned char)(bassLvl-3);
}

static void fillNV12(unsigned char *buf,int x0,int y0,int x1,int y1,unsigned char y,unsigned char u,unsigned char v) {
    x0&=~1; x1=(x1+1)&~1; y0&=~1; y1=(y1+1)&~1;
    if(x0<0) x0=0;
    if(x1>(int)W) x1=W;
    if(y0<0) y0=0;
    if(y1>(int)H) y1=H;
    if(x0>=x1 || y0>=y1) return;
    for(int r=y0;r<y1;r++) memset(buf+r*W+x0,y,(size_t)(x1-x0));
    unsigned char *uv=buf+W*H;
    for(int r=y0/2;r<y1/2;r++) {
        unsigned char *p=uv+r*W+x0;
        for(int c=x0;c<x1;c+=2) { *p++=u; *p++=v; }
    }
}

static void blendPx(unsigned char *buf,int x,int y,unsigned char cy,unsigned char cu,unsigned char cv,U alpha) {
    if(x<0 || x>=(int)W || y<0 || y>=(int)H || !alpha) return;
    unsigned char *p=buf+y*W+x;
    *p=(unsigned char)((*p*(255-alpha)+cy*alpha)/255);
    if((x&1)==0 && (y&1)==0) {
        unsigned char *uv=buf+W*H+(y/2)*W+x;
        uv[0]=(unsigned char)((uv[0]*(255-alpha)+cu*alpha)/255);
        uv[1]=(unsigned char)((uv[1]*(255-alpha)+cv*alpha)/255);
    }
}

static void blendRectRgb(unsigned char *buf,int x0,int y0,int x1,int y1,int r,int g,int b,U alpha) {
    unsigned char cy,cu,cv; rgbToYuv(r,g,b,cy,cu,cv);
    for(int y=y0;y<y1;y++)
        for(int x=x0;x<x1;x++)
            blendPx(buf,x,y,cy,cu,cv,alpha);
}

static void drawAAPill(unsigned char *buf,float x0,float y0,float x1,float y1,float rad,
                       int fr,int fg,int fb,U fillAlpha,int br,int bg,int bb,U borderAlpha) {
    unsigned char fY,fU,fV,bY,bU,bV;
    rgbToYuv(fr,fg,fb,fY,fU,fV);
    rgbToYuv(br,bg,bb,bY,bU,bV);
    const float cx0=x0+rad, cx1=x1-rad, cy=(y0+y1)*0.5f;
    for(int y=(int)y0-2;y<=(int)y1+2;y++) {
        for(int x=(int)x0-2;x<=(int)x1+2;x++) {
            const float dx=(x<cx0) ? (cx0-x) : (x>cx1) ? (x-cx1) : 0.0f;
            const float dy=fAbs((float)y-cy);
            const float d=fSqrt(dx*dx+dy*dy)-rad;
            if(d<1.0f) {
                float cov=1.0f-(d>0.0f ? d : 0.0f);
                if(cov>1.0f) cov=1.0f;
                blendPx(buf,x,y,fY,fU,fV,(U)(fillAlpha*cov));
                const float bdist=fAbs(d+0.5f);
                if(bdist<1.0f) blendPx(buf,x,y,bY,bU,bV,(U)(borderAlpha*(1.0f-bdist)));
            }
        }
    }
}

static void drawAACircleRainbow(unsigned char *buf,float cx,float cy,float radius,float thickness,U maxAlpha) {
    const int x0=(int)(cx-radius-thickness-2),x1=(int)(cx+radius+thickness+2);
    const int y0=(int)(cy-radius-thickness-2),y1=(int)(cy+radius+thickness+2);
    for(int y=y0;y<=y1;y++) {
        for(int x=x0;x<=x1;x++) {
            const float dx=x-cx, dy=y-cy;
            const float d=fSqrt(dx*dx+dy*dy);
            const float dist=fAbs(d-radius);
            if(dist<thickness*0.5f+1.0f) {
                float cov=1.0f-(dist-thickness*0.5f);
                if(cov>1.0f) cov=1.0f;
                if(cov>0.0f) {
                    int r,g,b; hsvToRgb(fAtan2Deg(dy,dx),0.74f,0.94f,r,g,b);
                    unsigned char cy,cu,cv; rgbToYuv(r,g,b,cy,cu,cv);
                    blendPx(buf,x,y,cy,cu,cv,(U)(maxAlpha*cov));
                }
            }
        }
    }
}

static void drawAACircle(unsigned char *buf,float cx,float cy_,float radius,float thickness,int r,int g,int b,U maxAlpha) {
    unsigned char cy,cu,cv; rgbToYuv(r,g,b,cy,cu,cv);
    const int x0=(int)(cx-radius-thickness-2),x1=(int)(cx+radius+thickness+2);
    const int y0=(int)(cy_-radius-thickness-2),y1=(int)(cy_+radius+thickness+2);
    for(int y=y0;y<=y1;y++) {
        for(int x=x0;x<=x1;x++) {
            const float d=fSqrt((x-cx)*(x-cx)+(y-cy_)*(y-cy_));
            const float dist=fAbs(d-radius);
            if(dist<thickness*0.5f+1.0f) {
                float cov=1.0f-(dist-thickness*0.5f);
                if(cov>1.0f) cov=1.0f;
                if(cov>0.0f) blendPx(buf,x,y,cy,cu,cv,(U)(maxAlpha*cov));
            }
        }
    }
}

static void drawAADisc(unsigned char *buf,float cx,float cy_,float radius,int r,int g,int b,U maxAlpha) {
    unsigned char cy,cu,cv; rgbToYuv(r,g,b,cy,cu,cv);
    const int x0=(int)(cx-radius-2),x1=(int)(cx+radius+2);
    const int y0=(int)(cy_-radius-2),y1=(int)(cy_+radius+2);
    for(int y=y0;y<=y1;y++) {
        for(int x=x0;x<=x1;x++) {
            const float d=fSqrt((x-cx)*(x-cx)+(y-cy_)*(y-cy_));
            if(d<radius+1.0f) {
                float cov=radius+0.5f-d;
                if(cov>1.0f) cov=1.0f;
                if(cov>0.0f) blendPx(buf,x,y,cy,cu,cv,(U)(maxAlpha*cov));
            }
        }
    }
}

static void drawAALine(unsigned char *buf,float x0,float y0,float x1,float y1,int r,int g,int b,U alpha) {
    unsigned char cy,cu,cv; rgbToYuv(r,g,b,cy,cu,cv);
    const float dx=x1-x0, dy=y1-y0, len=fSqrt(dx*dx+dy*dy);
    const int steps=(int)(len*2)+1;
    for(int i=0;i<=steps;i++) {
        const float t=(float)i/steps;
        blendPx(buf,(int)(x0+dx*t+0.5f),(int)(y0+dy*t+0.5f),cy,cu,cv,alpha);
    }
}

static void drawAAPlay(unsigned char *buf,float cx,float cy_,float sz,bool playing,int r,int g,int b,U alpha) {
    unsigned char cy,cu,cv; rgbToYuv(r,g,b,cy,cu,cv);
    if(!playing) {
        const int pw=(int)(sz*0.4f)>1 ? (int)(sz*0.4f) : 2;
        blendRectRgb(buf,(int)(cx-sz*0.6f),(int)(cy_-sz),(int)(cx-sz*0.6f+pw),(int)(cy_+sz),r,g,b,alpha);
        blendRectRgb(buf,(int)(cx+sz*0.6f-pw),(int)(cy_-sz),(int)(cx+sz*0.6f),(int)(cy_+sz),r,g,b,alpha);
        return;
    }
    for(int y=(int)(cy_-sz-1);y<=(int)(cy_+sz+1);y++) {
        const float dy=fAbs((float)y-cy_);
        if(dy>sz) continue;
        const float w=(1.0f-dy/sz)*sz*1.45f;
        const float xStart=cx-sz*0.45f, xEnd=xStart+w;
        for(int x=(int)xStart-1;x<=(int)xEnd+1;x++) {
            float cov=1.0f;
            if(x<xStart) cov=1.0f-(xStart-x);
            else if(x>xEnd) cov=1.0f-(x-xEnd);
            if(cov>0.0f) blendPx(buf,x,y,cy,cu,cv,(U)(alpha*cov));
        }
    }
}

static void drawMusicView(unsigned char *buf,bool playing) {
    updateBands(playing);
    fillNV12(buf,0,0,W,H,7,128,128);
    drawAADisc(buf,320,178,76,14,15,19,255);
    drawAACircle(buf,320,178,86,1.2f,95,98,106,160);
    const U ringAlpha=145+(U)bassLvl*105/100;
    drawAACircleRainbow(buf,320,178,76,2.0f,ringAlpha>255?255:ringAlpha);
    drawAACircle(buf,320,178,52,0.8f,65,68,74,160);
    for(int k=0;k<24;k++) {
        const float a=k*(6.283185f/24.0f);
        const float r0=(k%6==0) ? 78.0f : 81.0f;
        drawAALine(buf,320+fCos(a)*r0,178+fSin(a)*r0,320+fCos(a)*85.0f,178+fSin(a)*85.0f,210,214,222,k%6==0?210:120);
    }
    drawAAPlay(buf,322,178,15.0f,playing,244,244,248,240);
    const int wy=330;
    blendRectRgb(buf,156,wy,484,wy+1,80,84,92,100);
    for(int i=0;i<48;i++) {
        const int bx=176+i*6;
        const int halfH=2+(int)bands[i]*34/100;
        int r,g,b; hsvToRgb((float)i/47.0f*300.0f,0.78f,0.95f,r,g,b);
        unsigned char cy,cu,cv; rgbToYuv(r,g,b,cy,cu,cv);
        for(int dy=-halfH;dy<=halfH;dy++) {
            const float edge=1.0f-(fAbs((float)dy)/(float)(halfH+1))*0.4f;
            blendPx(buf,bx,wy+dy,cy,cu,cv,(U)(225*edge));
            blendPx(buf,bx+1,wy+dy,cy,cu,cv,(U)(225*edge));
        }
    }
}

static void overlayMusicBar(unsigned char *dst,const unsigned char *src,bool playing) {
    memcpy(dst+Top*W,src+Top*W,(size_t)(Lines*W));
    memcpy(dst+W*H+(Top/2)*W,src+W*H+(Top/2)*W,(size_t)((Lines/2)*W));
    updateBands(playing);
    drawAAPill(dst,112.0f,368.0f,528.0f,410.0f,21.0f,10,12,16,64,200,206,216,68);
    drawAACircleRainbow(dst,138.0f,389.0f,12.0f,1.6f,175);
    drawAAPlay(dst,139.0f,389.0f,6.0f,playing,240,242,246,195);
    for(int i=0;i<44;i++) {
        const int bx=166+i*8;
        const int halfH=2+(int)bands[i*48/44]*12/100;
        int r,g,b; hsvToRgb((float)i/43.0f*300.0f,0.78f,0.96f,r,g,b);
        unsigned char cy,cu,cv; rgbToYuv(r,g,b,cy,cu,cv);
        for(int dy=-halfH;dy<=halfH;dy++) {
            const float edge=1.0f-(fAbs((float)dy)/(float)(halfH+1))*0.42f;
            blendPx(dst,bx,389+dy,cy,cu,cv,(U)(125*edge));
            blendPx(dst,bx+1,389+dy,cy,cu,cv,(U)(125*edge));
        }
    }
}

static void drawMirrorView(unsigned char *buf) {
    fillNV12(buf,0,0,W,H,0,128,128);
    if(!shared::mirror) return;
    const int mw=(int)shared::Mirror::MW, mh=(int)shared::Mirror::MH;
    const int ox=(W-mw)/2, oy=Top+(int)(Lines-mh)/2;
    const unsigned char *sy=shared::mirror->data;
    for(int y=0;y<mh;y++) memcpy(buf+(oy+y)*W+ox,sy+y*mw,(size_t)mw);
    const unsigned char *suv=sy+mw*mh;
    unsigned char *duv=buf+W*H+(oy/2)*W+ox;
    for(int y=0;y<mh/2;y++) memcpy(duv+y*W,suv+y*mw,(size_t)mw);
    // Audi Virtual Cockpit style rounded card (r=10) with subtle 1px glass border
    const int r=10;
    for(int x=ox+r;x<ox+mw-r;x++) {
        buf[oy*W+x]=(unsigned char)((buf[oy*W+x]*2+130)/3);
        buf[(oy+mh-1)*W+x]=(unsigned char)((buf[(oy+mh-1)*W+x]*2+95)/3);
    }
    for(int y=oy+r;y<oy+mh-r;y++) {
        buf[y*W+ox]=(unsigned char)((buf[y*W+ox]*2+110)/3);
        buf[y*W+ox+mw-1]=(unsigned char)((buf[y*W+ox+mw-1]*2+110)/3);
    }
    for(int dy=0;dy<r;dy++) {
        for(int dx=0;dx<r;dx++) {
            const float dist=fSqrt((float)((r-dx)*(r-dx)+(r-dy)*(r-dy)));
            if(dist>(float)r) {
                const int xs[2]={ox+dx, ox+mw-1-dx};
                const int ys[2]={oy+dy, oy+mh-1-dy};
                for(int yi=0;yi<2;yi++) for(int xi=0;xi<2;xi++) {
                    buf[ys[yi]*W+xs[xi]]=0;
                    if((xs[xi]&1)==0 && (ys[yi]&1)==0) {
                        buf[W*H+(ys[yi]/2)*W+xs[xi]]=128;
                        buf[W*H+(ys[yi]/2)*W+xs[xi]+1]=128;
                    }
                }
            } else if(dist>(float)(r-1)) {
                const int xs[2]={ox+dx, ox+mw-1-dx};
                const int ys[2]={oy+dy, oy+mh-1-dy};
                for(int yi=0;yi<2;yi++) for(int xi=0;xi<2;xi++)
                    buf[ys[yi]*W+xs[xi]]=(unsigned char)((buf[ys[yi]*W+xs[xi]]*2+120)/3);
            }
        }
    }
}

static unsigned resolveDimMode(bool mapLive,bool hasMirror) {
    if(mapLive!=wasMapLive) {
        wasMapLive=mapLive;
        if(shared::area) shared::area->dimOverride=0;
    }
    const unsigned ov=shared::area ? shared::area->dimOverride : 0;
    const unsigned m=shared::area ? ((ov&0x80u) ? (ov&3u) : shared::area->dimMode) : 0;
    if(shared::area) shared::area->mirrorWanted=(m==1 || m==2) ? m : 0u;
    if(m==1 || m==2) return hasMirror ? 2 : (mapLive ? 1 : 0);
    return mapLive ? 1 : 0;
}
static U draw() {
    HANDLE g=LoadLibraryW(L"GraphicsLib.dll"),e=LoadLibraryW(L"libEGL.dll"),s=LoadLibraryW(L"libGLESv2.dll");
    if(!g || !e || !s) return 1;
#define DIM_FN(lib,prefix,n,r,...) auto n=(r(*)(__VA_ARGS__))GetProcAddressW(lib,prefix L## #n); if(!n) { ihu_log(L"[dim] missing " L## #n); return 2; }
#define DIM_G(n,r,...) DIM_FN(g,L"NGFX_",n,r,__VA_ARGS__)
#define DIM_E(n,r,...) DIM_FN(e,L"egl",n,r,__VA_ARGS__)
#define DIM_L(n,r,...) DIM_FN(s,L"gl",n,r,__VA_ARGS__)
    DIM_G(GetSurfaceInfo,void,int,U,Surface*)
    DIM_G(Show,void,U)
    DIM_E(GetDisplay,void*,void*)
    DIM_E(Initialize,U,void*,int*,int*)
    DIM_E(GetError,int,void)
    DIM_E(ChooseConfig,U,void*,const int*,void**,int,int*)
    DIM_E(CreateContext,void*,void*,void*,void*,const int*)
    DIM_E(DestroyContext,U,void*,void*)
    DIM_E(CreateWindowSurface,void*,void*,void*,void*,const int*)
    DIM_E(DestroySurface,U,void*,void*)
    DIM_E(MakeCurrent,U,void*,void*,void*,void*)
    DIM_E(SwapInterval,U,void*,int)
    DIM_E(SwapBuffers,U,void*,void*)
    DIM_L(CreateProgram,U,void)
    DIM_L(CreateShader,U,U)
    DIM_L(ShaderSource,void,U,int,const char**,const int*)
    DIM_L(CompileShader,void,U)
    DIM_L(AttachShader,void,U,U)
    DIM_L(BindAttribLocation,void,U,U,const char*)
    DIM_L(LinkProgram,void,U)
    DIM_L(GetProgramiv,void,U,U,int*)
    DIM_L(UseProgram,void,U)
    DIM_L(GetUniformLocation,int,U,const char*)
    DIM_L(Uniform1i,void,int,int)
    DIM_L(ActiveTexture,void,U)
    DIM_L(PixelStorei,void,U,int)
    DIM_L(TexSubImage2D,void,U,int,int,int,int,int,U,U,const void*)
    DIM_L(GenTextures,void,int,U*)
    DIM_L(BindTexture,void,U,U)
    DIM_L(TexParameteri,void,U,U,int)
    DIM_L(TexImage2D,void,U,int,int,int,int,int,U,U,const void*)
    DIM_L(Viewport,void,int,int,int,int)
    DIM_L(VertexAttribPointer,void,U,int,U,unsigned char,int,const void*)
    DIM_L(EnableVertexAttribArray,void,U)
    DIM_L(DrawArrays,void,U,int,int)
    DIM_L(Clear,void,U)
    DIM_L(Enable,void,U)
    DIM_L(Disable,void,U)
    DIM_L(Scissor,void,int,int,int,int)
    DIM_L(Finish,void,void)
    auto glError=(U(*)(void))GetProcAddressW(s,L"glGetError"); if(!glError) return 2;
#undef DIM_L
#undef DIM_E
#undef DIM_G
#undef DIM_FN
    static Surface at;
    at=Surface{};
    GetSurfaceInfo(0,1,&at);
    for(int i=0;i<4;i++) { Surface o={}; GetSurfaceInfo(0,i,&o); ihu_log(L"[dim] surface %d: %d x %d, %x, shown %x, back %x, %x %x %x %x %x %x",i,o.w,o.h,(U)o.zero,o.shown,o.back,o.more[0],o.more[1],o.more[2],o.more[3],o.more[4],o.more[5]); }
    if(at.w!=W || at.h!=H || !at.shown || !at.back || at.shown==at.back || at.shown==~0u || at.back==~0u || ((at.shown|at.back)&15)) return 3;
    void *display=GetDisplay(0);
    if(!display || !Initialize(display,0,0)) return 4;
    const int want[]={0x3020,32,0x3024,8,0x3023,8,0x3022,8,0x3021,8,0x3033,4,0x3040,4,0x3038},two[]={0x3098,2,0x3038};
    void *config=0; int n=0;
    if(!ChooseConfig(display,want,&config,1,&n) || n<1) return 5;
    void *context=CreateContext(display,config,0,two);
    if(!context) return 6;
    window=Window{W,H,at.shown,at.back,{}};
    void *surface=CreateWindowSurface(display,config,&window,0);
    U code=0,frames=0,same=0,last=0;
    if(!surface || !MakeCurrent(display,surface,surface,context)) code=7;
    else {
        SwapInterval(display,1);
        const char *vertex="attribute highp vec2 p; varying highp vec2 v; void main(){v=p*vec2(.5,-.5)+.5;gl_Position=vec4(p,0.,1.);}";
        // The phone sends full range, BT.601.
        const char *parts[]={vertex,
            "precision mediump float; varying highp vec2 v; uniform sampler2D a,b; void main(){float y=texture2D(a,v).r;"
            "vec2 c=texture2D(b,v).ra-.50196; gl_FragColor=vec4(y+1.402*c.y,y-.344*c.x-.714*c.y,y+1.772*c.x,1.);}"};
        U program=CreateProgram(),texture[2]={};
        for(U k=0;k<2;k++) { U part=CreateShader(k?0x8B30:0x8B31); ShaderSource(part,1,parts+k,0); CompileShader(part); AttachShader(program,part); }
        BindAttribLocation(program,0,"p"); LinkProgram(program);
        int linked=0; GetProgramiv(program,0x8B82,&linked);
        if(!linked) code=8;
        else {
            UseProgram(program);
            Uniform1i(GetUniformLocation(program,"a"),0); Uniform1i(GetUniformLocation(program,"b"),1);
            GenTextures(2,texture);
            PixelStorei(0xCF5,1);
            for(U i=0;i<2;i++) {
                ActiveTexture(0x84C0+i); BindTexture(0xDE1,texture[i]);
                for(U k=0;k<4;k++) TexParameteri(0xDE1,0x2800+k,k<2?0x2601:0x812F);
            }
            static const float corners[]={-1,-1,1,-1,-1,1,1,1};
            EnableVertexAttribArray(0); VertexAttribPointer(0,2,0x1406,0,0,corners);
            U width=0,height=0;
            bool on=false;
            // The last to flip before the display's beat is seen, so ours is given late, just in
            // time: a frame of the navigation in between has little time left to win.
            U wait=0,most=12,steady=0,beat=GetTickCount(),missed=0,between=0,mine=0;
            motion.takes.put(1);
            static unsigned char lastMap[W*H*3/2];
            static bool hasLastMap=false;
            U hudAt=0;
            while(!code && !finished) {
                const bool fresh=motion.ready.get();
                const U now=GetTickCount();
                const U la=lastAt.get();
                const bool mapLive=la && (int)(now-la)<=(int)Quiet;
                const bool musicOn=shared::area && shared::area->sound[0].on && shared::area->sound[0].kind==1;
                const U eff=resolveDimMode(mapLive,musicOn);
                if(on && !eff) {
                    on=false;
                    Disable(0xC11);
                    for(U k=0;k<3 && !code;k++) { Clear(0x4000); if(!SwapBuffers(display,surface)) code=9; }
                    ihu_log(L"[dim] display given back after %u frames",frames);
                    continue;
                }
                if(!eff) { Sleep(5); continue; }
                const bool needHud=(eff==3) || (eff==2 && (fresh || (hasLastMap && (int)(now-hudAt)>=45)));
                if(!fresh && !on && !needHud) { Sleep(3); continue; }
                GetSurfaceInfo(0,1,&at);
                if(on && at.shown==last) ++same;
                last=at.shown;
                if(fresh) {
                    if(motion.vw==W && motion.vh==H) { memcpy(lastMap,motion.pixels,sizeof lastMap); hasLastMap=true; }
                }
                const unsigned char *src=0;
                U vw=W,vh=H;
                static U lastEff=0;
                if(eff==3) {
                    if((int)(now-hudAt)>=45 || !on || lastEff!=3) { drawMusicView(hudBuf,musicOn); hudAt=now; src=hudBuf; }
                } else if(eff==2 && (fresh || (hasLastMap && ((int)(now-hudAt)>=45 || lastEff!=2)))) {
                    const unsigned char *m=fresh && motion.vw==W && motion.vh==H ? motion.pixels : hasLastMap ? lastMap : 0;
                    if(m) { overlayMusicBar(hudBuf,m,musicOn); hudAt=now; src=hudBuf; }
                } else if(fresh) {
                    src=motion.pixels; vw=motion.vw; vh=motion.vh;
                } else if(eff==1 && lastEff!=1 && hasLastMap) {
                    src=lastMap;
                }
                lastEff=eff;
                if(src) {
                    for(U i=0;i<2;i++) {
                        const U format=i?0x190A:0x1909;
                        ActiveTexture(0x84C0+i);
                        if(width!=vw || height!=vh) TexImage2D(0xDE1,0,format,vw>>i,vh>>i,0,format,0x1401,0);
                        TexSubImage2D(0xDE1,0,0,0,vw>>i,vh>>i,format,0x1401,src+i*vw*vh);
                    }
                    width=vw; height=vh;
                }
                Disable(0xC11); Clear(0x4000);
                Viewport(0,0,W,H);
                Scissor(0,(int)(H-Top-Lines),W,Lines); Enable(0xC11);
                DrawArrays(5,0,4);
                if(frames%60==0) Show(1);       // the navigation switches the plane off when it has no map
                Finish();
                if(on && wait) Sleep(wait);
                GetSurfaceInfo(0,1,&at);
                if(on && mine && at.shown!=mine) ++between;
                const bool ok=SwapBuffers(display,surface);
                GetSurfaceInfo(0,1,&at);
                mine=at.shown;
                const U took=GetTickCount()-beat;
                beat+=took;
                if(on && took>20) { ++missed; steady=0; most=wait>2 ? wait-1 : 1; wait=wait>2 ? wait-2 : 0; }
                else if(++steady>=30) { steady=0; if(wait<most) ++wait; else if(most<12 && frames%600<30) ++most; }
                if(fresh) motion.ready.put(0);
                if(!ok) { code=9; break; }
                if(!on) ihu_log(L"[dim] mode %u (%u x %u) on the driver display, GL error %u",eff,width,height,glError());
                on=true;
                ++frames; drawn=drawn+1;
                // How often it got in between, for the report: it depends on what the display is set to.
                if(frames%1800==0) ihu_log(L"[dim] %u frames, not seen %u, another in between %u, late by %u ms, beats missed %u, buffers %x %x",frames,same,between,wait,missed,at.shown,at.back);
            }
            motion.takes.put(0);
            Disable(0xC11);
            // Transparent again. Never NGFX_Hide: the navigation uses the same switch.
            for(U k=0;k<3 && code!=9;k++) { Clear(0x4000); if(!SwapBuffers(display,surface)) code=10; }
            Finish();
        }
    }
    if(code) ihu_log(L"[dim] EGL error %x",(U)GetError());
    MakeCurrent(display,0,0,0);
    if(surface) DestroySurface(display,surface);
    DestroyContext(display,context);
    ihu_log(L"[dim] frames %u, not seen on the display %u",frames,same);
    return code;
}
// The better way: in memory of our own (plane.h). True: it worked until the end.
static volatile U own;                                    // 1: it works
static bool drawOwn() {
    // As Qt does before it touches the display's library
    HANDLE e=LoadLibraryW(L"libEGL.dll");
    auto display=e ? (void*(*)(void*))GetProcAddressW(e,L"eglGetDisplay") : 0;
    auto start=e ? (U(*)(void*,int*,int*))GetProcAddressW(e,L"eglInitialize") : 0;
    if(display && start) start(display(0),0,0);
    if(!plane::lookUp()) return false;
    motion.takes.put(1);
    bool good=true;
    static unsigned char lastMap[W*H*3/2];
    static bool hasLastMap=false;
    U hudAt=0,lastEff=0,seenSeq=0;
    static auto scaleTo640=[](const unsigned char *src,U sw,U sh,unsigned char *dst) {
        if(sw==W && sh==H) { memcpy(dst,src,W*H*3/2); return; }
        for(U y=0;y<H;y++) {
            const U sy=(y*sh)/H;
            const unsigned char *row=src+sy*sw;
            unsigned char *d=dst+y*W;
            for(U x=0;x<W;x++) d[x]=row[(x*sw)/W];
        }
        const U sh2=sh/2,H2=H/2;
        const unsigned char *suv=src+sw*sh;
        unsigned char *duv=dst+W*H;
        for(U y=0;y<H2;y++) {
            const U sy=(y*sh2)/H2;
            const unsigned char *row=suv+sy*sw;
            unsigned char *d=duv+y*W;
            for(U x=0;x<W;x+=2) {
                const U sx=((x*sw)/W)&~1u;
                d[x]=row[sx]; d[x+1]=row[sx+1];
            }
        }
    };
    while(good && !finished) {
        const bool fresh=motion.ready.get();
        const U now=GetTickCount();
        if(fresh && motion.vw>=W && motion.vh>=H) { scaleTo640(motion.pixels,motion.vw,motion.vh,lastMap); hasLastMap=true; }
        const U la=lastAt.get();
        const bool mapLive=la && (int)(now-la)<=(int)Quiet;
        const U mseq=shared::mirror ? __atomic_load_n(&shared::mirror->seq,__ATOMIC_ACQUIRE) : 0;
        const bool hasMirror=shared::mirror && mseq>0 && shared::mirror->w==shared::Mirror::MW && shared::mirror->h==shared::Mirror::MH;
        const U eff=resolveDimMode(mapLive,hasMirror);
        if(!eff) {
            lastEff=0;
            if(fresh) motion.ready.put(0);
            if(plane::open_) { ihu_log(L"[dim] display given back"); good=plane::close(); }
            else good=plane::stay();
            Sleep(10);
            continue;
        }
        if(eff==2) {
            if(fresh) motion.ready.put(0);
            if(mseq!=seenSeq || !plane::open_ || lastEff!=2) {
                seenSeq=mseq; hudAt=now; lastEff=2;
                drawMirrorView(hudBuf);
                good=plane::draw(hudBuf,W,H,Top,Lines);
                if(good) { ++drawn; own=1; }
            } else { good=plane::stay(); Sleep(10); }
            continue;
        }
        if(!fresh) {
            if(lastEff!=1 && hasLastMap) {
                lastEff=1;
                good=plane::draw(lastMap,W,H,Top,Lines);
                if(good) { ++drawn; own=1; }
            } else {
                good=plane::stay();
                Sleep(4);
            }
            continue;
        }
        lastEff=1;
        good=plane::draw(hasLastMap ? lastMap : motion.pixels,W,H,Top,Lines);
        motion.ready.put(0);
        if(good) { ++drawn; own=1; }
    }
    motion.takes.put(0);
    own=good;
    for(int i=0;i<20 && !plane::close();i++) Sleep(100);
    return good;
}
static DWORD run(void*) {
    ihu_log(L"[dim] starts");
    auto set=(BOOL(*)(HANDLE,int))GetProcAddressW(LoadLibraryW(L"coredll.dll"),L"CeSetThreadPriority");
    if(set) set((HANDLE)(size_t)0x41,245);                // 0x41: this thread
    if(!drawOwn() && !plane::ours && !finished) {
        ihu_log(L"[dim] not in memory of our own: together with the navigation, as before");
        // A beat that is missed belongs to the other map.
        if(set) set((HANDLE)(size_t)0x41,230);
        code=draw();
    }
    ihu_log(L"[dim] end, code %u, frames %u",code,drawn);
    motion.takes.put(0);
    finished=2;
    return code;
}
}
