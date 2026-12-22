/* Offline video renderer for the MORPH 64k demo on macOS.
 *
 * Stands in for common/player.h: the demo's own drawing code (grand/*.c,
 * shaders, score) is compiled unchanged. macOS offers OpenGL 4.1 core, so
 * the GLSL 4.50 sources are lowered to 4.10 when they are linked:
 *   - "#version 450"            -> "#version 410"
 *   - layout(binding=N) sampler -> plain uniform, unit set after linking
 *   - layout(location=0) uniform -> plain uniform, looked up by name
 * Every frame is rendered off screen at 1920x1080, read back and handed to
 * the video writer (AVFoundation on macOS) together with the stereo score.
 */
#include "api.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define W 1920
#define H 1080
#define TEX 0xDE1
#define FB 0x8D40
#define F16 0x881A
#define U8 0x8058
#define TIMEBASE (128.f/60000)
#define SAMPLES (90*48000)   /* room for the longest score */
static void setup(void);
static void frame(float beat);
static U fbo, textures[16], screen[W*H];
static int widths[16],heights[16];

extern void glGenVertexArrays(int,U*), glBindVertexArray(U), glUniform1i(int,int);
extern int glGetUniformLocation(U,const char*);
extern void compose(float*);
int writer_open(const char *path,int w,int h,int fps,int bitrate);
void writer_audio(const float *stereo,long frames);
int writer_video(const void *bgra,long index);
int writer_close(void);

/* Program bookkeeping: the uniform that the demo addresses as location 0,
   and whether the program is a full-screen pass (no vertex attributes). */
static int umap[8192];
static char ispass[8192];
static U current, passVAO, brushVAO;

static char *lower(const char *src,int *units,char names[][40],int *count)
{
    char *out=malloc(strlen(src)+64), *o=out;
    const char *s=src;
    while (*s) {
        if (!strncmp(s,"#version 450",12)) { o+=sprintf(o,"#version 410"); s+=12; continue; }
        if (!strncmp(s,"layout(binding=",15)) {
            int unit=atoi(s+15);
            s=strchr(s,')')+1;
            const char *n=strstr(s,"sampler2D");
            if (n && *count<16) {
                n+=9;
                while (*n==' ') n++;
                int k=0;
                while (n[k] && n[k]!=';' && n[k]!=' ' && n[k]!=',' && k<39) { names[*count][k]=n[k]; k++; }
                names[*count][k]=0;
                units[(*count)++]=unit;
            }
            continue;
        }
        if (!strncmp(s,"layout(location=0)uniform",25)) { s+=18; continue; }
        *o++=*s++;
    }
    *o=0;
    return out;
}
static void report(U object,int program,const char *source)
{
    char msg[16384]={0};
    if (program) glGetProgramInfoLog(object,sizeof msg,0,msg);
    else glGetShaderInfoLog(object,sizeof msg,0,msg);
    if (*msg && strstr(msg,"rror")) fprintf(stderr,"GLSL:\n%s\n--- source ---\n%.3000s\n",msg,source?source:"");
}
static U linkShaders(const char *vert,const char *frag)
{
    int units[16], count=0;
    char names[16][40];
    U program=glCreateProgram();
    for (int k=0;k<2;k++) {
        char *text=lower(k?vert:frag,units,names,&count);
        U shader=glCreateShader(0x8B30+k);
        const char *t=text;
        glShaderSource(shader,1,&t,0);
        glCompileShader(shader);
        report(shader,0,text);
        glAttachShader(program,shader);
        free(text);
    }
    glLinkProgram(program);
    report(program,1,0);
    int loc=glGetUniformLocation(program,"t");
    if (loc<0) loc=glGetUniformLocation(program,"rt");
    if (loc<0) loc=glGetUniformLocation(program,"view");
    if (program<8192) umap[program]=loc;
    glUseProgram(program);
    for (int i=0;i<count;i++) {
        int l=glGetUniformLocation(program,names[i]);
        if (l>=0) glUniform1i(l,units[i]);
    }
    glUseProgram(current);
    return program;
}
static U pass(const char *source)
{
    U p=linkShaders("#version 450\nvoid main(){gl_Position=vec4((gl_VertexID<<1&2)*2-1,(gl_VertexID&2)*2-1,0,1);}",source);
    if (p<8192) ispass[p]=1;
    return p;
}
static void macUseProgram(U p) { current=p; glUseProgram(p); }
static void macUniform1f(int l,float a) { (void)l; glUniform1f(umap[current],a); }
static void macUniform4f(int l,float a,float b,float c,float d) { (void)l; glUniform4f(umap[current],a,b,c,d); }
static void macDrawArrays(U mode,int first,int n)
{
    if (ispass[current]) { glBindVertexArray(passVAO); glDrawArrays(mode,first,n); glBindVertexArray(brushVAO); }
    else glDrawArrays(mode,first,n);
}
static void texture(int n,int width,int height,int format,int mips){
    glActiveTexture(0x84C0+n);
    glBindTexture(TEX,textures[n]);
    widths[n]=width;heights[n]=height;
    glTexImage2D(TEX,0,format,width,height,0,0x1908,0x1401,0);
    glTexParameteri(TEX,0x2801,mips?0x2703:0x2601);
    glTexParameteri(TEX,0x2802,0x812F);
    glTexParameteri(TEX,0x2803,0x812F);
}
static void target(int n){
    glViewport(0,0,widths[n],heights[n]);
    glFramebufferTexture2D(FB,0x8CE0,TEX,textures[n],0);
}
static void mip(int n){
    glActiveTexture(0x84C0+n);
    glGenerateMipmap(TEX);
}
static void render(int n, U program, float beat){
    target(n);
    macUseProgram(program);
    glUniform1f(umap[program],beat);
    macDrawArrays(4,0,3);
}

#ifdef __APPLE__
/* CGL, declared by hand so that no system header meets the demo code. */
extern int CGLChoosePixelFormat(const int*,void**,int*);
extern int CGLCreateContext(void*,void*,void**);
extern int CGLSetCurrentContext(void*);
static int context(void)
{
    const int attrs[]={99,0x4100,73,96,0};   /* profile GL4 core, accelerated, offline renderers */
    void *pix=0,*ctx=0;
    int n=0;
    if (CGLChoosePixelFormat(attrs,&pix,&n) || !pix) return 0;
    if (CGLCreateContext(pix,0,&ctx) || !ctx) return 0;
    return CGLSetCurrentContext(ctx)==0;
}
#else
/* Linux test path: an OpenGL 4.1 core context on an EGL device, so the
   lowered shaders and core profile rules can be checked with Mesa. */
static int context(void)
{
    void *devices[16], *display=0;
    int count=0;
    ((int(*)(int,void**,int*))eglGetProcAddress("eglQueryDevicesEXT"))(16,devices,&count);
    while (count--) {
        void *d=eglGetPlatformDisplay(0x313F,devices[count],0);
        if (eglInitialize(d,0,0)) { display=d; if (*eglQueryString(d,0x3053)=='N') break; }
    }
    if (!display) return 0;
    eglBindAPI(0x30A2);
    const int attrs[]={0x3098,4,0x30FB,1,0x30FD,1,0x3038};
    void *ctx=eglCreateContext(display,0,0,attrs);
    return ctx && eglMakeCurrent(display,0,0,ctx);
}
#endif

static void gpu(void){
    if (!context()) { fprintf(stderr,"Kein OpenGL-4.1-Kontext verfügbar.\n"); exit(1); }
    fprintf(stderr,"GPU: %s / OpenGL %s\n",glGetString(0x1F01),glGetString(0x1F02));
    glGenVertexArrays(1,&passVAO);
    glGenVertexArrays(1,&brushVAO);
    glBindVertexArray(brushVAO);
    glGenFramebuffers(1,&fbo);
    glBindFramebuffer(FB,fbo);
    glGenTextures(16,textures);
    texture(0,W,H,U8,0);
    setup();
}

static double now(void){ struct timespec t; clock_gettime(CLOCK_MONOTONIC,&t); return t.tv_sec+t.tv_nsec*1e-9; }

int main(int argc,char **argv)
{
    const char *out=argc>1 ? argv[1] : "morph.mp4";
    int fps=argc>2 ? atoi(argv[2]) : 60;
    double from=argc>3 ? atof(argv[3]) : 0, to=argc>4 ? atof(argv[4]) : 60;
    int mbit=argc>5 ? atoi(argv[5]) : 30;
    if (fps<1) fps=60;
    if (from<0) from=0;
    if (to>90) to=90;
    if (to<=from) { fprintf(stderr,"Ungültiger Zeitbereich.\n"); return 1; }
    double t0=now();
    fprintf(stderr,"Musik wird synthetisiert ...\n");
    float *music=calloc((size_t)SAMPLES*2,sizeof(float));
    compose(music);
    fprintf(stderr,"  fertig in %.1f s\nBilder werden vorbereitet ...\n",now()-t0);
    gpu();
    if (!writer_open(out,W,H,fps,mbit*1000000)) { fprintf(stderr,"Videodatei kann nicht angelegt werden: %s\n",out); return 1; }
    long a=(long)(from*48000), b=(long)(to*48000);
    writer_audio(music+2*a,b-a);
    long frames=(long)((to-from)*fps+.5);
    double t1=now();
    for (long i=0;i<frames;i++) {
        double sec=from+(double)i/fps;
        frame((float)(sec*1000*TIMEBASE));
        glReadPixels(0,0,W,H,0x80E1,0x1401,screen);
        if (i==0) { U e=glGetError(); if (e) fprintf(stderr,"GL-Fehler 0x%x im ersten Bild\n",e); }
        if (!writer_video(screen,i)) { fprintf(stderr,"Schreiben fehlgeschlagen bei Bild %ld\n",i); return 1; }
        if (i%30==29 || i==frames-1) {
            double el=now()-t1, eta=el/(i+1)*(frames-i-1);
            fprintf(stderr,"\r  Bild %ld/%ld  (%.1f fps, noch ~%.0f s)   ",i+1,frames,(i+1)/el,eta);
        }
    }
    fprintf(stderr,"\nVideo wird abgeschlossen ...\n");
    if (!writer_close()) return 1;
    fprintf(stderr,"Fertig: %s  (%.0f s gesamt)\n",out,now()-t0);
    return 0;
}

/* From here on the demo's own code is compiled. Route its calls through
   the 4.1 shims above. */
#define glUseProgram(p) macUseProgram(p)
#define glUniform1f(l,a) macUniform1f(l,a)
#define glUniform4f(l,a,b,c,d) macUniform4f(l,a,b,c,d)
#define glDrawArrays(m,f,n) macDrawArrays(m,f,n)
