// All painted shapes are triangles. Work in a y-up plane in arbitrary
// drawing units and change the transform when printing a new layer.
extern void glBlendFuncSeparate(U,U,U,U);
typedef struct {float x,y;} P;
typedef struct {P xy; U c;} Vertex;
static Vertex mesh[6000000];
static int count;
static U brush, vbo,seed, msaa, overlay;
static const float TAU=6.28318530718f;
#define PI (TAU*.5f)
#define RGBA(rgb,a) ((rgb&0xffffff)|((U)(255*(a))<<24))
#define RGB(rgb) ((rgb)|0xff000000)
#define INK 0x18202a
#define RED 0xbb2720
#define GOLD 0xe7b361
#define WHITE 0xfff4da

static float rnd(void){seed=seed*1664525u+1013904223;return (seed>>8)/16777216.f;}
static float randf(float lo,float hi){return lo+(hi-lo)*rnd();}
static float mix(float a,float b,float r){return a+(b-a)*r;}
static float smooth(float a,float b,float x){
    x=fminf(1,fmaxf(0,(x-a)/(b-a)));
    return x*x*(3-2*x);
}
// Fades in over a..b and out over c..d.
static float span(float a,float b,float c,float d,float x){return smooth(a,b,x)*(1-smooth(c,d,x));}
static P point(float x,float y){return (P){x,y};}
static P polar(float r,float angle){return point(r*cosf(angle),r*sinf(angle));}
static P add(P p,P q){return point(p.x+q.x,p.y+q.y);}
static P mul(P p,float r){return point(p.x*r,p.y*r);}
static P from(P p,float x,float y){return add(p,point(x,y));}
static P sub(P p,P q){return point(p.x-q.x,p.y-q.y);}
static P tween(P p,P q,float r){return add(p,mul(sub(q,p),r));}
static P perp(P p){return point(-p.y,p.x);}
static P dir(P a,P b){
    P v=sub(b,a);
    return mul(v,1/sqrtf(v.x*v.x+v.y*v.y+1e-14f));
}
static P bez(P a,P b,P c,float t){return tween(tween(a,b,t),tween(b,c,t),t);}
static void brushSetup(void){
    brush=linkShaders(artistVS,artistFS);
    glGenBuffers(1,&vbo);
    glBindBuffer(0x8892,vbo);
    glVertexAttribPointer(0,2,0x1406,0,sizeof(Vertex),0);
    glVertexAttribPointer(1,4,0x1401,1,sizeof(Vertex),(void*)8);
    glEnableVertexAttribArray(0);glEnableVertexAttribArray(1);
    glBlendFuncSeparate(0x302,0x303,1,0x303);
    // Figures painted straight into the scene go through a multisampled
    // transparent layer first, then are laid over the picture.
    int samples=8;
    glGetIntegerv(0x8D57,&samples);
    if(samples>8)samples=8;
    U rb;
    glGenFramebuffers(1,&msaa);
    glGenRenderbuffers(1,&rb);
    glBindRenderbuffer(0x8D41,rb);
    glRenderbufferStorageMultisample(0x8D41,samples,F16,W,H);
    glBindFramebuffer(FB,msaa);
    glFramebufferRenderbuffer(FB,0x8CE0,0x8D41,rb);
    glBindFramebuffer(FB,fbo);
    texture(8,W,H,F16,0);
    overlay=pass("#version 450\nlayout(binding=8)uniform sampler2D l;out vec4 C;void main(){C=texelFetch(l,ivec2(gl_FragCoord.xy),0);}");
}
static void flush(int index,float x,float y,float width,float height){
    int direct=index<3||index==9;
    if(direct){
        glBindFramebuffer(FB,msaa);
        glViewport(0,0,W,H);
        glClearColor(0,0,0,0);
        glClear(0x4000);
    }else target(index);
    glEnable(0xBE2);
    glUseProgram(brush);
    glUniform4f(0,x,y,2/width,2/height);
    glBufferData(0x8892,count*sizeof(Vertex),mesh,0x88E0);
    glDrawArrays(4,0,count);
    if(direct){
        glBindFramebuffer(FB,fbo);
        target(8);
        glBindFramebuffer(0x8CA8,msaa);
        glBlitFramebuffer(0,0,W,H,0,0,W,H,0x4000,0x2600);
        glBindFramebuffer(FB,fbo);
        target(index);
        glBlendFunc(1,0x303);
        glUseProgram(overlay);
        glDrawArrays(4,0,3);
        glBlendFuncSeparate(0x302,0x303,1,0x303);
    }
    glDisable(0xBE2);
#ifdef PREVIEW
    if(index>=3)fprintf(stderr,"plate %d, %d triangles\n",index,count/3);
#endif
    count=0;
}
static void plate(int index,int w,int h){
    texture(index,w,h,U8,1);
    glTexParameteri(TEX,0x2802,0x812d);
    glTexParameteri(TEX,0x2803,0x812d);
    target(index);
    glClearColor(0,0,0,0);
    glClear(0x4000);
}
static void dot(P p,U c){mesh[count++]=(Vertex){p,c};}
static void tri(P p,P q,P r,U c){dot(p,c);dot(q,c);dot(r,c);}
static void quad(P a,P b,P c,P d,U color){tri(a,b,c,color);tri(a,c,d,color);}
static void rect(float l,float b,float r,float t,U c){
    quad(point(l,b),point(l,t),point(r,t),point(r,b),c);
}
static void stroke(P a,P b,float start,float end,U c){
    P v=perp(dir(a,b)),v0=mul(v,start),v1=mul(v,end);
    quad(add(a,v0),sub(a,v0),sub(b,v1),add(b,v1),c);
}
static void line(P a,P b,float w,U c){stroke(a,b,w*.5f,w*.5f,c);}
static void ellipse(P p,P u,P v,int n,U c){
    P a=add(p,u);
    for(int i=1;i<=n;i++){
        float f=i*TAU/n;
        P b=add(p,add(mul(u,cosf(f)),mul(v,sinf(f))));
        tri(p,a,b,c);
        a=b;
    }
}
static void oval(P p,float x,float y,U c){ellipse(p,point(x,0),point(0,y),16,c);}
static void arc(P a,P b,P c,float start,float end,int n,U color){
    P old=a;
    for(int j=1;j<=n;j++){
        float t=(float)j/n;
        P cur=bez(a,b,c,t);
        stroke(old,cur,mix(start,end,t-1.f/n),mix(start,end,t),color);
        old=cur;
    }
}
static U blend(U a,U b,float t){
    U c=0xff000000;
    t=fminf(1,fmaxf(0,t));
    for(int i=0;i<24;i+=8)
        c|=(U)mix((a>>i)&255,(b>>i)&255,t)<<i;
    return c;
}

// Mirror what was drawn since `first` in the water line at `axis`: squashed,
// trembling, tinted towards the water and fainter.
static void reflect(int first,float axis,float squash,U tint,float alpha,float b){
    for(int j=first,end=count;j<end;j++){
        Vertex v=mesh[j];
        v.xy.y=axis-(v.xy.y-axis)*squash+.0015f*sinf(v.xy.x*80+b*2);
        v.c=(blend(v.c,tint,.35f)&0xffffff)|(U)((v.c>>24)*alpha)<<24;
        mesh[count++]=v;
    }
}
// A ring on the water, seen at a flat angle.
static void ring(P c,float r,float squash,float w,U col){
    P a=from(c,r,0);
    for(int i=1;i<=28;i++){
        P q=add(c,point(r*cosf(i*TAU/28),squash*r*sinf(i*TAU/28)));
        line(a,q,w,col);
        a=q;
    }
}
