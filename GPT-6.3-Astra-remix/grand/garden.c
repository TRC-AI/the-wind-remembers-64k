// The scene clock for painted things: sun, water line and camera follow
// the same curves as paint.glsl, so they stay put in the landscape.
static float islX,islS,sunX,sunY,waterY,travelX,rb,seasonQ,fallC,winterC,springC;
static void season(float b){
    fallC=span(0,.1f,.3f,.4f,seasonQ);
    winterC=span(.3f,.42f,.68f,.84f,seasonQ);
    springC=span(.66f,.8f,.95f,1,seasonQ);
    float age=b-32,cut=span(47,49,62,65,b),high=span(65,81,89,97,b);
    float dawn=smooth(91,97,b),bridge=smooth(64,80,b),set=smooth(110,122,b);
    sunX=-.024f-.002f*age+.302f*bridge+.318f*dawn-.18f*set-.105f*high;
    sunY=.15f+.0032f*age-.23f*bridge+.014f*dawn-.116f*set-.095f*high;
    waterY=-.172f-.001f*age-.13f*cut-.32f*bridge+.29f*dawn-.38f*high;
    float drift=.24f*smooth(58,102,rb);
    islX=.535f-.008f*age+.085f*cut+.18f*bridge-.55f*drift;
    islS=.88f+.012f*age+.52f*cut;
    travelX=.0046f*age+.25f*cut-.29f*bridge+1.67f*smooth(91,118,b)+drift;
}

static float beatPulse(float b){return expf(-5*fmodf(b,1));}

// The island is painted once into a large transparent plate. Drawing at
// multiple scales lets the camera come close without losing the tilework.
static void tier(float x,float y,float s,int level){
    U roof=RGB(0x16232b),dark=RGB(0x241e21),red=RGB(0x9f271e);
    U warm=RGB(0xe75329),light=RGB(0xedb568);
    int top=level==4;
    float w=(139-level*9)*s,body=w*.53f,h=y+65*s;
    rect(x-body,y,x+body,h,red);
    for(int i=-3;i<3;i++){
        float width=body/3;
        float l=x+i*width;
        rect(l+1*s,y,l+width-1*s,h,roof);
        U pane=rnd()>.2f?light:RGB(0x794139);
        rect(l+3*s,y+14*s,l+width-3*s,y+41*s,pane);
        for(int k=1;k<5;k++){
            float pos=l+3*s+(width-6*s)*k/5;
            rect(pos,y+13*s,pos+s*1.5f,y+44*s,dark);
        }
        rect(l,y+27*s,l+width,y+28*s,dark);
        rect(l,y+37*s,l+width,y+39*s,red);
        rect(l,y,l+2*s,h,red);
    }
    for(int side=-1;side<=1;side+=2){
        float edge=x+side*w;
        rect(x,y-4*s,x+side*body*1.35f,y+4*s,dark);
        rect(x,y+15*s,x+side*body*1.35f,y+18*s,warm);
        rect(x,y+10*s,x+side*body*1.32f,y+12*s,red);
        for(int i=1;i<=9;i++){
            float j=x+side*body*i*.15f;
            rect(j,y+4*s,j+side*2.7f*s,y+20*s,red);
            rect(j,y+17*s,j+side*2.7f*s,y+19*s,light);
            line(point(j,y+48*s),point(j+9*s*side,y+60*s),6*s,dark);
        }
        for(int j=0;j<3;j++)
            rect(x,y+(41+j*5)*s,x+side*body*(1.09f+.12f*j),y+(44+j*5)*s,red);
        tri(point(x+side*body,y+34*s),point(edge,h+6*s),point(x,h+11*s),dark);
        float pitch=top?63:36;
        for(int i=0;i<45;i++){
            float a=(float)i/45,b=(i+1.f)/45;
            float x0=x+(edge-x)*a,x1=x+(edge-x)*b;
            float lo0=h+s*(17*powf(a,4)-10),lo1=h+s*(17*powf(b,4)-10);
            float hi0=h+s*(pitch*(1-a)*(1-a)+14*powf(a,6)+2);
            float hi1=h+s*(pitch*(1-b)*(1-b)+14*powf(b,6)+2);
            U tile=rnd()<.48f?roof:RGB(0x27323a);
            quad(point(x0,lo0),point(x0,hi0),point(x1,hi1),point(x1,lo1),tile);
            line(point(x0,hi0),point(x1,hi1),2*s,roof);
            line(point(x0,lo0),point(x1,lo1),3*s,red);
            rect(x0,lo0-4*s,x1,lo0-1*s,i%3?roof:light);
        }
        P tip=point(edge,h+15*s);
        arc(from(tip,-22*s*side,-6*s),tip,from(tip,6*s*side,14*s),4*s,0,9,roof);
        line(tip,from(tip,0,-36*s),s*1.4f,roof);
        oval(from(tip,0,-29*s),s*3.1f,s*4.6f,light);
        rect(edge-3*s,h-20*s,edge+3*s,h-16*s,red);
        if(top){
            rect(x-4*s,h+56*s,x+4*s,h+104*s,dark);
            rect(x-s,h+86*s,x+s,h+144*s,dark);
            oval(point(x,h+69*s),13*s,9*s,roof);
            for(int j=0;j<9;j++)
                oval(point(x,h+(77+j*5)*s),(10-.56f*j)*s,s*1.8f,roof);
            oval(point(x,h+126*s),4*s,6*s,light);
            line(from(tip,-6*s*side,-7*s),point(x,h+82*s),s,roof);
        }
    }
}
static void tower(float x,float y,float s){
    rect(x-66*s,y,x+66*s,y+31*s,RGB(INK));
    for(int i=0;i<6;i++)rect(x-110*s,y+i*s*5,x+110*s,y+(i+.72f)*s*5,RGB(0x333139));
    for(int i=0;i<5;i++)tier(x,y+(30+i*76)*s,s,i);
}

static void needles(P p,float size,U c){
    // Flattened clusters of seventeen distinct tufts.
    for(int i=0;i<17;i++){
        float u=randf(-1,1);
        P b=from(p,u*size,(randf(-.19f,.17f)-u*u*.24f)*size);
        float r=randf(.08f,.23f)*size;
        ellipse(b,point(r*1.46f,0),point(0,r*.62f),7,c);
        for(int k=0;k<8;k++){
            P v=add(b,polar(r*randf(.86f,1.67f),randf(-.25f,3.54f)));
            stroke(b,v,r*.35f,0,c);
        }
        if(i%3==0)stroke(from(b,-r,r*.28f),from(b,r,r*.18f),.01f,.019f*size,RGBA(0xb5b577,.47f));
    }
}
static void pineTree(P p,float h,int side,U c){
    P a=p;
    for(int i=0;i<9;i++){
        float f=i/9.f;
        P b=from(a,h*(side*(.04f+.064f*f)+randf(-.19f,.146f)),h*randf(.087f,.15f));
        float w=h*(.04f-.029f*f);
        stroke(a,b,w,w*.75f,c);
        stroke(from(a,-w*.58f,0),from(b,-w*.51f,0),.18f*w,.04f*w,RGBA(GOLD,.34f));
        oval(b,w*.85f,w*.82f,c);
        if(i>=2){
            float len=h*(.78f-.52f*f);
            if(i%2==0)len*=-.63f;
            P tip=from(b,len*side,h*randf(.01f,.18f));
            arc(b,from(tip,-len*side*.24f,-h*.19f),tip,w*.73f,w*.15f,6,c);
            needles(tip,h*randf(.14f,.29f),c);
            if(i%2==1){
                P fork=from(b,len*side*.61f,h*.12f);
                stroke(from(b,len*side*.27f,-h*.034f),fork,w*.35f,0,c);
                needles(fork,h*.136f,c);
            }
        }
        a=b;
    }
    needles(a,h*.207f,c);
}
static void crag(P p,float r,float h,U shade){
    int n=35;
    P old=p;
    float v=.0f;
    for(int i=0;i<n;i++){
        float f=2.f*i/(n-1)-1;
        v=.77f*v+randf(-.086f,.095f);
        P q=from(p,r*f,h*(1-powf(fabsf(f),1.64f))*(.91f+v));
        P floor=point(q.x-.19f*q.y,-14);
        if(i>0)quad(old,q,floor,point(old.x-.19f*old.y,-14),shade);
        if(i>0){
            stroke(old,q,1.4f,2.1f,RGBA(GOLD,.39f));
            stroke(q,tween(q,floor,randf(.2f,1.f)),r*randf(.008f,.061f),0,RGBA(0x07121b,.48f));
        }
        old=q;
    }
}
static void gate(float x,float y,float w){
    U red=RGB(0xb93119),shade=RGB(0x441d21),black=RGB(0x141c23);
    rect(x-.4f*w,y+.68f*w,x+.4f*w,y+.74f*w,shade);
    rect(x-.4f*w,y+.71f*w,x+.4f*w,y+.75f*w,red);
    for(int i=-1;i<=1;i+=2){
        P base=point(x+i*.29f*w,y),top=point(x+i*.24f*w,y+.87f*w);
        stroke(base,top,w*.041f,w*.036f,red);
        stroke(from(base,w*.027f,0),from(top,w*.024f,0),w*.014f,w*.012f,shade);
        stroke(base,tween(base,top,.16f),w*.048f,w*.044f,black);
        rect(top.x-.07f*w,top.y-.06f*w,top.x+.07f*w,top.y,shade);
    }
    rect(x-.045f*w,y+.67f*w,x+.045f*w,y+.86f*w,black);
    rect(x-.027f*w,y+.72f*w,x+.027f*w,y+.821f*w,RGB(GOLD));
    for(int i=0;i<2;i++){
        P mid=point(x,y+w*(.79f+i*.052f));
        P a=from(mid,-.54f*w,.111f*w),b=from(mid,.54f*w,.111f*w);
        arc(a,mid,b,.028f*w,.028f*w,26,i?black:red);
    }
}

// Stone lanterns, a drum bridge and blossoming cherries on the island.
static void toro(float x,float y,float s){
    U stone=RGB(0x5d5f63),dark=RGB(0x2b2d33);
    rect(x-6*s,y,x+6*s,y+3*s,dark);
    rect(x-2.2f*s,y+3*s,x+2.2f*s,y+15*s,stone);
    rect(x-6*s,y+15*s,x+6*s,y+18*s,dark);
    rect(x-4.5f*s,y+18*s,x+4.5f*s,y+26*s,stone);
    rect(x-2.6f*s,y+19.5f*s,x+2.6f*s,y+24.5f*s,RGB(0xf2c46a));
    tri(point(x-10*s,y+26*s),point(x+10*s,y+26*s),point(x,y+33*s),dark);
    oval(point(x,y+34*s),1.6f*s,2*s,stone);
}
static void drumBridge(float x0,float x1,float y){
    U red=RGB(0xae2c1c),dark=RGB(0x3a1a1c);
    float span=x1-x0,mid=(x0+x1)*.5f;
    for(int k=0;k<2;k++)
        arc(point(x0,y-2),point(mid,y+span*.62f),point(x1,y-2),k?2.2f:5.f,k?2.2f:5.f,30,k?RGB(0xe1813a):dark);
    for(int i=0;i<=12;i++){
        float f=i/12.f,u=x0+span*f;
        float h=y+span*.31f*(1-(2*f-1)*(2*f-1));
        rect(u-1.1f,h,u+1.1f,h+11,red);
        if(i%3==0)oval(point(u,h+12),1.8f,1.8f,RGB(GOLD));
    }
    arc(point(x0,y+10),point(mid,y+span*.62f+10),point(x1,y+10),1.6f,1.6f,30,red);
    for(int i=0;i<4;i++){
        float u=x0+span*(.2f+.2f*i);
        rect(u-1.5f,y-14,u+1.5f,y+span*.31f*(1-(2*(.2f+.2f*i)-1)*(2*(.2f+.2f*i)-1)),dark);
    }
}
static void cherry(P p,float h){
    U bark=RGB(0x2a2024);
    P a=p;
    float ang=PI*.5f;
    for(int i=0;i<5;i++){
        ang+=randf(-.4f,.4f);
        P b=add(a,polar(h*.18f,ang));
        stroke(a,b,h*(.045f-.007f*i),h*(.038f-.007f*i),bark);
        for(int k=0;k<14;k++){
            P q=add(b,polar(randf(0,h*.28f),randf(0,TAU)));
            float r=h*randf(.04f,.09f);
            oval(q,r*1.3f,r,RGBA(blend(0xe8a3b4,0xfde6ec,rnd()),.8f));
        }
        if(i>1)stroke(b,add(b,polar(h*.3f,ang+(i&1?1:-1)*.9f)),h*.02f,h*.005f,bark);
        a=b;
    }
}
static void pagoda(void){
    plate(3,4096,2048);
    for(int i=0;i<47;i++){
        float x=randf(-478,487);
        pineTree(point(x,39),randf(47,185)*(1-fabsf(x)*.00165f),i%2?1:-1,RGB(0x445352));
    }
    for(int i=0;i<40;i++){
        float x=randf(-535,540);
        crag(point(x,0),randf(34,124),randf(41,143)*(1-fabsf(x)*.0017f),RGB(0x272d31));
    }
    crag(point(0,0),275,159,RGB(0x1d2b34));
    tower(31,130,.96f);
    pineTree(point(247,62),206,1,RGB(0x0d1e26));
    pineTree(point(181,104),156,1,RGB(0x253132));
    pineTree(point(-101,101),118,-1,RGB(0x172327));
    for(int i=0;i<75;i++){
        float x=randf(-421,478),a=1-fabsf(x)*.002f;
        P p=point(x,randf(55,139)*a);
        crag(point(x,0),randf(18,96),p.y,RGB(0x162731));
        if(i%3==0)needles(p,randf(17,58),rnd()<.63f?RGB(0x1c242c):RGB(0x912921));
    }
    for(int i=0;i<70;i++){
        float x=randf(-526,525);
        oval(point(x,0),randf(12,82),randf(5,37),RGB(0x121f28));
    }
    gate(-283,18,142);
    cherry(point(-180,48),120);
    cherry(point(395,30),95);
    cherry(point(-400,22),80);
    drumBridge(300,470,8);
    static const float spots[]={-230,-150,-60,110,180,265,-345,505};
    for(int i=0;i<8;i++)toro(spots[i],randf(6,22),.95f+.3f*rnd());
    for(int i=0;i<7000;i++){
        float x=randf(-483,478);
        P p=point(x,randf(5,90)*(1-.0019f*fabsf(x)));
        stroke(p,from(p,randf(-3,4),randf(1,11)),randf(.3f,1.7f),0,
            rnd()<.5f?RGBA(0x568078,.26f):RGBA(GOLD,.32f));
    }
    flush(3,0,327,1450,725);
    mip(3);
}
static void mapleLeaf(P p,float angle,float s,U c){
    for(int i=-3;i<=3;i++){
        float a=angle+i*.68f+randf(-.18f,.18f);
        float size=s*(1.f-.16f*abs(i));
        P u=polar(size,a),v=mul(perp(u),.16f);
        P mid=add(p,mul(u,.44f));
        quad(p,add(mid,v),add(p,u),sub(mid,v),c);
    }
    stroke(p,add(p,polar(-.41f*s,angle)),.036f*s,.019f*s,c);
}
static void branch(P root,float s,float angle,int depth){
    P a=root;
    U wood=RGB(0x171820);
    float w=s*(.008f+.015f*depth);
    for(int i=0;i<4;i++){
        angle+=randf(-.34f,.34f);
        P b=add(a,polar(s*.25f,angle));
        stroke(a,b,w,w*.79f,wood);
        if(depth>1)oval(b,w*.81f,w*.8f,wood);
        if(depth>0&&i!=0){
            float delta=randf(.48f,1.14f)*((i+depth)%2?1:-1);
            branch(b,s*randf(.52f,.83f),angle+delta,depth-1);
        }
        if(depth==0||(i==3&&depth<=2)){
            U shades[]={0x6a1721,0x911d18,0xb32315,0xc33614,0xe9520c,0xcf320f};
            for(int k=0;k<6;k++){
                float f=randf(-2,1.75f);
                P p=add(b,polar(randf(2,27),angle+f));
                line(b,p,.57f,wood);
                mapleLeaf(p,angle+f,randf(7,21),RGB(shades[(int)randf(0,6)]));
            }
        }
        stroke(from(a,0,w*.61f),from(b,0,w*.46f),w*.15f,0,RGBA(0x615044,.72));
        a=b;
        w*=.8f;
    }
}
static void branches(void){
    plate(5,3072,2048);
    branch(point(-76,431),423,.2f,4);
    branch(point(-30,491),316,-.61f,3);
    flush(5,692,269,1458,972);
    mip(5);
}
static void shore(void){
    plate(4,3072,1024);
    for(int i=0;i<340;i++){
        float x=randf(-940,921);
        float height=randf(42,114)+66*sinf(x*.0074f);
        if(height>0){
            crag(point(x,-2),randf(28,92),height,RGB(0x22343a));
            pineTree(point(x,height*.66f),randf(30,132),-1,RGB(0x172b32));
        }
    }
    flush(4,0,292,1920,640);
    mip(4);
}
static void boat(void){
    plate(6,1536,768);
    U black=RGB(0x121922);
    P stern=point(-206,37),bow=point(209,54);
    for(int i=0;i<=7;i++){
        arc(stern,point(10,-5-2*i),bow,3,2,34,i==0?RGB(GOLD):black);
    }
    rect(-141,8,133,19,black);
    for(int i=0;i<23;i++){
        float x=i*10-109;
        float y=25+35*sinf(PI*i/22);
        rect(x,16,x+11,y,black);
        rect(x,y-5,x+10,y,RGB(0x836049));
    }
    line(point(100,20),point(204,45),5,black);
    line(point(-159,30),point(-131,43),3,black);
    rect(-162,22,-157,83,black);
    line(point(-187,78),point(-148,78),4,black);
    line(point(-183,78),point(-183,63),2,black);
    oval(point(-183,57),6,9,RGB(RED));
    oval(point(-184,58),4,7,RGB(0xffc15a));
    // The boatman, straw rain cape, hat and a long oar
    tri(point(107,23),point(142,25),point(137,90),black);
    stroke(point(119,50),point(147,50),21,13,black);
    oval(point(136,93),7,8,black);
    tri(point(114,93),point(157,93),point(136,106),black);
    line(point(136,79),point(154,58),7,black);
    line(point(43,-4),point(193,87),3,black);
    flush(6,0,98,440,220);
    mip(6);
}
static void paintGarden(void){seed=147;pagoda();shore();branches();boat();}

// Life on the lake

// Fireflies over the reeds keep time with the shaker.
static void fireflies(float b){
    if(b<28||b>66)return;
    seed=2213;
    float show=span(29,34,60,66,b)*(1-span(0,.1f,.9f,1,seasonQ));
    for(int i=0;i<70;i++){
        float x=randf(-1,1),y=randf(-.14f,.1f),ph=randf(0,TAU),sp=randf(.3f,.8f);
        P p=point(x-travelX*.8f+.03f*sinf(sp*rb+ph),waterY+.015f+y*.6f+.02f+.015f*sinf(sp*1.3f*rb+ph*2));
        if(p.x<-1||p.x>1)continue;
        float blink=powf(.5f+.5f*sinf(PI*rb*(i%3?1:2)+ph),6);
        float a=show*(.15f+.85f*blink);
        oval(p,.006f,.006f,RGBA(0xffd86a,.08f*a));
        oval(p,.0022f,.0022f,RGBA(0xfff3b0,.85f*a));
    }
}

// Lotus pads float on the lake and keep their place on the water. Depth u
// (0 far, 1 near) sets size, distance below the shore and how fast a pad
// slides by when the camera moves. The field wraps far outside the frame,
// so pads drift out on one side and new ones come in on the other.
static float lakeDepth(float u){return .012f+.34f*u*u;}

static float lakeSpeed(float u){return .35f+1.9f*u;}
// Screen position of something resting at world x and depth u on the water.
static P onWater(float wx,float u,float spread){
    float x=wx-travelX*lakeSpeed(u),w=2*spread;
    return point(x-w*floorf((x+spread)/w),waterY-lakeDepth(u));
}

static void lotusField(float b,int n,float spread,float scale,U seedv,float flowers,float show){
    seed=seedv;
    for(int i=0;i<n;i++){
        float wx=randf(-spread,spread),u=randf(.08f,1),ph=randf(0,TAU),notch=randf(0,TAU);
        float size=randf(.75f,1.25f),bloomAt=randf(28,46);
        int flower=rnd()<flowers;
        // Through the year: pads brown and sink, then grow back from the water.
        float st=fmodf(ph,1),q=seasonQ;
        // They brown first; before the ice comes half drift off and half
        // sink. Once the ice has gone they grow again where they were.
        int fall=q>0&&q<.6f,cold=q>0&&q<1;
        float grow=smooth(.8f+.06f*st,.92f+.06f*st,q),brown=fall*smooth(.02f,.14f,q);
        float gone=smooth(.13f+.1f*st,.27f+.04f*st,q),drift=fall&&st>.5f?gone:0;
        float vis=cold?fall?1-smooth(.15f+.08f*st,.29f,q):grow:1;
        float r=scale*(.008f+.07f*u*u)*size*vis;
        P c=from(onWater(wx,u,spread),.004f*u*sinf(.31f*rb+ph)+(1.6f+u)*drift*drift*(ph>PI?1:-1),.0015f*(.3f+u)*sinf(.55f*rb+ph*2));
        if(r<.0005f||c.x<-1-2*r||c.x>1+2*r||c.y<-.5f-r)continue;
        float squash=.22f+.16f*u;
        notch+=.08f*sinf(.27f*rb+ph);
        int m=22;
        P prev=add(c,point(r*cosf(notch+.35f),squash*r*sinf(notch+.35f)));
        for(int k=1;k<=m;k++){
            float a=notch+.35f+(TAU-.7f)*k/m;
            P q=add(c,point(r*cosf(a),squash*r*sinf(a)));
            tri(c,prev,q,RGBA(blend(blend(0x1f3a30,0x4f7a52,.5f+.5f*sinf(a*2+ph)),0x6e5532,brown),.93f*show));
            stroke(prev,q,.0008f+.001f*u,.0008f+.001f*u,RGBA(0x8db07a,.5f*show));
            prev=q;
        }
        for(int k=0;k<7;k++){
            float a=notch+.4f+k*.8f;
            stroke(c,add(c,point(.85f*r*cosf(a),.85f*squash*r*sinf(a))),.0006f+.0008f*u,0,RGBA(0x18302a,.6f*show));
        }
        if(flower){
            float bloom=smooth(bloomAt,bloomAt+4,b)*(1-smooth(.02f,.12f,q)*(1-smooth(.88f,.99f,q)));
            P f=from(c,r*.15f,.004f*u);
            for(int k=0;k<9;k++){
                float a=PI*(.08f+.84f*k/8.f);
                float open=.25f+.75f*bloom;
                float len=r*(.42f+.16f*(k%2))*(.55f+.45f*bloom);
                P tip=add(f,point(len*cosf(a)*open*1.3f,len*sinf(a)*(.6f+.4f*(1-open))+len*.25f));
                P side=mul(perp(dir(f,tip)),len*.22f);
                quad(f,add(tween(f,tip,.5f),side),tip,sub(tween(f,tip,.5f),side),RGBA(blend(0xd9647a,0xfbd9df,k/8.f),show));
            }
            oval(from(f,0,r*.08f),r*.07f,r*.05f,RGBA(GOLD,show*bloom));
        }
    }
}

static void lotus(float b){
    // On the lake from the first sight of it until the camera rises away.
    if(b>=20&&b<84)lotusField(b,30,1.7f,1,3307,.34f,1);
    // A few small pads on the morning water.
    if(b>=90)lotusField(b,22,1.8f,.55f,4411,.2f,1-smooth(117,120,b));
}

// Koi under the surface. They dart about at random, then fall into
// a slow, even ring around the lotus. They belong to the water, so they
// slide with it when the camera moves.
static void koi(float b){
    if(b<20||b>84)return;
    float show=smooth(20,24,b);
    float order=smooth(48,57,b);
    seed=8810;
    static const U skins[][2]={{0xe8692a,0xf6efe4},{0xf2efe8,0xd8342a},{0xe9a23b,0x1c1a20},{0xf4ece0,0xe8692a},{0xd8342a,0xf6efe4},{0x26252b,0xe9a23b}};
    int N=11;
    float u=.62f,scale=.55f+.75f*u;
    float cx=.62f-travelX*lakeSpeed(u),cy=waterY-lakeDepth(u);
    for(int i=0;i<N;i++){
        float ph=randf(0,TAU),sp=randf(.18f,.32f),len=randf(.045f,.075f)*scale;
        float alpha=show*(.42f+.2f*rnd()),fr=rnd();
        float a=ph+rb*sp;
        P wild=point(cx-.2f+.5f*sinf(a*.83f+i)+.15f*sinf(a*1.9f),cy+.05f*sinf(a*1.27f+2*i));
        float ra=i*TAU/N+.21f*rb;
        P ring=point(cx+.17f*cosf(ra),cy+.045f*sinf(ra));
        // They leave in all directions as the water cools and come back,
        // one by one from all sides, in spring; then swim freely again.
        order*=1-smooth(0,.12f,seasonQ);
        P c=tween(wild,ring,order),out=polar(1,i*2.39996f);
        float away=smooth(.08f+.1f*fr,.26f+.1f*fr,seasonQ)*(1-smooth(.78f+.14f*fr,.9f+.08f*fr,seasonQ));
        c=from(c,1.6f*away*out.x,.12f*away*out.y);
        alpha*=1-smooth(.55f,.9f,away);
        if(c.x<-1.1f||c.x>1.1f||c.y<-.56f)continue;
        float heading=atan2f(.045f*cosf(ra),-.17f*sinf(ra));
        float hw=atan2f(.05f*1.27f*cosf(a*1.27f+2*i),.5f*.83f*cosf(a*.83f+i)+.15f*1.9f*cosf(a*1.9f));
        float hd=order>.5f?heading:hw;
        if(away>.02f&&away<.98f)hd=atan2f(out.y*.12f,out.x)+(seasonQ>.5f?PI:0);
        U base=skins[i%6][0],spot=skins[i%6][1];
        P prev=c,pl=c,pr=c;
        float wig=rb*6+ph;
        for(int k=1;k<=12;k++){
            float f=k/12.f;
            float ang=hd+PI+.35f*f*f*sinf(wig-f*4);
            P q=add(prev,polar(len/12,ang));
            float w=len*.16f*sinf(PI*powf(f,.6f))*(1-.6f*f)+.002f;
            P n=mul(perp(polar(1,ang)),w);
            P ql=add(q,n),qr=sub(q,n);
            U col=(k>3&&k<8&&(i+k)%3==0)?spot:base;
            quad(pl,pr,qr,ql,RGBA(col,alpha));
            if(k==4){
                for(int s=-1;s<=1;s+=2){
                    P fin=add(q,add(mul(n,s*2.6f),polar(len*.08f,ang)));
                    tri(add(q,mul(n,s*.8f)),fin,add(q,polar(len*.12f,ang)),RGBA(0xf8efe4,alpha*.6f));
                }
            }
            prev=q;pl=ql;pr=qr;
            if(k==12){
                P t1=add(q,add(polar(len*.25f,ang+.5f*sinf(wig)),mul(n,6)));
                P t2=add(q,add(polar(len*.25f,ang+.5f*sinf(wig)),mul(n,-6)));
                tri(q,t1,t2,RGBA(base,alpha*.7f));
            }
        }
        oval(add(c,polar(len*.02f,hd)),len*.1f,len*.07f,RGBA(base,alpha));
    }
}

// Dragonflies hop between hovering points, two beats at a time.
static void dragonflies(float b){
    if(b<31||b>62)return;
    float show=span(31,34,58,62,b)*(1-.8f*span(36,38,44,46,b));
    for(int i=0;i<4;i++){
        float step=floorf(b*.5f+i*.37f),f=b*.5f+i*.37f-step;
        seed=(U)(step*977+i*131);
        P a=point(randf(-.8f,.8f),randf(-.33f,-.15f));
        seed=(U)((step+1)*977+i*131);
        P c=point(randf(-.8f,.8f),randf(-.33f,-.15f));
        float m=smooth(.7f,.95f,f);
        P p=tween(a,c,m);
        p.y+=.004f*sinf(b*9+i);
        float hd=c.x>a.x?0:PI;
        P u=polar(1,hd),v=perp(u);
        U body=RGBA(i%2?0x1d4f6a:0x9a2e1e,show);
        line(add(p,mul(u,.012f)),sub(p,mul(u,.03f)),.0022f,body);
        oval(add(p,mul(u,.013f)),.0028f,.0028f,body);
        float flick=.5f+.5f*sinf(b*40+i*3);
        for(int s=-1;s<=1;s+=2)for(int w=0;w<2;w++){
            P root=add(p,mul(u,.004f-.005f*w));
            P tip=add(root,add(mul(v,s*.02f*(1-.15f*w)),mul(u,(.004f-.006f*w)*flick)));
            ellipse(tween(root,tip,.5f),sub(tip,tween(root,tip,.5f)),mul(u,.0028f),8,RGBA(0xdfeef2,.45f*show));
        }
    }
}

// A shower sweeps across the lake.
static void shower(float b){
    if(b<35||b>48)return;
    float rain=span(35,38.5f,44,47.5f,b);
    seed=1201;
    for(int i=0;i<1100;i++){
        float x=randf(-1.2f,1.2f),v=rnd(),sp=randf(.55f,.9f),len=randf(.025f,.07f);
        float y=.62f-fmodf(v*1.3f+b*sp,1.3f);
        x+=.35f*(.62f-y)*.25f;
        P a=point(x,y),c=point(x-len*.22f,y+len);
        if(x<-1||x>1)continue;
        line(a,c,randf(.0006f,.0016f),RGBA(0xe4ecf0,rain*randf(.12f,.3f)));
    }
}

// Lightning in the shower: a few short strikes, each branching anew in a
// slightly different place. The sky flash is in mountains.glsl.
static const float strikes[]={37.5f,40.25f,42.75f,45.f};

static void bolt(P a,float len,float ang,float w,int depth,float alpha){
    P p=a;
    for(int i=0;i<12;i++){
        ang+=randf(-.42f,.42f);
        P q=add(p,polar(len/12,ang));
        line(p,q,w*7,RGBA(0x9fb2ff,alpha*.22f));
        line(p,q,w*2.5f,RGBA(0xdfe6ff,alpha*.5f));
        line(p,q,w,RGBA(0xffffff,alpha));
        if(depth>0&&rnd()<.2f)bolt(q,len*randf(.25f,.5f),ang+randf(-.8f,.8f),w*.6f,depth-1,alpha*.75f);
        p=q;
        ang+=(-PI*.5f-ang)*.25f;
    }
}

static void lightning(float b){
    if(b<36||b>46)return;
    for(int k=0;k<4;k++){
        float age=b-strikes[k];
        if(age<0||age>.45f)continue;
        float flick=age<.1f?1:age<.17f?.2f:age<.27f?.85f:.35f*(1-(age-.27f)/.18f);
        seed=901+k*77;
        float x=randf(-.8f,.35f);
        bolt(point(x,.56f),randf(.55f,.7f),-PI*.5f+randf(-.25f,.25f),.003f,3,flick);
    }
}

// A grey heron waits in the shallows by the far shore. As the light turns
// it calls, lifts off and flies away over the hills.
static void heron(float b){
    if(b<26||rb>69)return;
    int first=count;
    P base=onWater(-.3f,.13f,9);
    float s=.052f,a=rb-62;
    U grey=RGB(0x80868c),dark=RGB(0x25282e),pale=RGB(0xe2e1da),bill=RGB(0xd0a43c);
    // Points of the bird in units of its height, facing right.
    #define HP(x,y) from(o,s*(x),s*(y))
    if(a<0){
        P o=base;
        float look=.03f*sinf(b*.45f)+.04f*smooth(.3f,.9f,sinf(b*.23f));
        line(HP(0,0),HP(.01f,.4f),s*.018f,dark);
        line(HP(.05f,0),HP(.035f,.4f),s*.016f,dark);
        ellipse(HP(-.02f,.5f),polar(s*.2f,.35f),polar(s*.075f,.35f+PI*.5f),14,grey);
        ellipse(HP(-.06f,.52f),polar(s*.15f,.3f),polar(s*.055f,.3f+PI*.5f),12,RGB(0x585e66));
        tri(HP(-.18f,.47f),HP(-.26f,.38f),HP(-.12f,.44f),dark);
        P neck=HP(.11f+look,.8f),head=HP(.15f+look,.93f);
        arc(HP(.14f,.56f),HP(.24f,.68f),neck,s*.05f,s*.032f,10,pale);
        arc(neck,HP(.06f+look,.88f),head,s*.032f,s*.026f,8,pale);
        oval(head,s*.042f,s*.03f,pale);
        tri(from(head,s*.02f,s*.012f),from(head,s*.02f,-s*.012f),from(head,s*.2f,-s*.01f),bill);
        line(from(head,-s*.02f,s*.018f),from(head,-s*.15f,s*.035f),s*.009f,dark);
        line(from(head,-s*.01f,s*.004f),from(head,s*.03f,s*.006f),s*.008f,dark);
        for(int k=0;k<2;k++){
            float f=fmodf(rb*.35f+k*.5f,1);
            ring(from(base,s*.025f,0),s*(.06f+.3f*f),.25f,.0006f,RGBA(0xe8efee,.35f*(1-f)));
        }
    }else{
        // Slow heavy wingbeats, neck folded back, legs trailing.
        P o=from(base,-.1f*a-.02f*a*a,.05f*a+.03f*a*a);
        float flap=sinf(a*5.5f);
        ellipse(o,point(s*.26f,0),point(0,s*.06f),12,grey);
        oval(HP(.25f,.04f),s*.05f,s*.04f,pale);
        tri(HP(.28f,.055f),HP(.28f,.025f),HP(.48f,.035f),bill);
        line(HP(-.22f,-.01f),HP(-.5f,-.05f),s*.016f,dark);
        for(int w=-1;w<=1;w+=2){
            P el=HP(-.05f,.38f*flap*(w>0?1:.8f)+.05f*w),tip=HP(-.28f,.55f*flap+.08f*w);
            quad(HP(.12f,.02f),el,tip,HP(-.14f,0),w>0?RGB(0x3d4248):grey);
        }
    }
    #undef HP
    reflect(first,base.y,.85f,0x5d7d80,.4f,b);
}

// Now and then a fish leaps clear of the water, with a splash on the way
// out and one on the way back in.
static const float leaps[]={59.7f,99,103.5f,107,111.5f,115};
static void fish(float b){
    for(int k=0;k<6;k++){
        float age=b-leaps[k];
        if(age<0||age>3)continue;
        seed=777+k*31;
        float u=randf(.2f,.55f),sx=randf(-.55f,.55f),sc=.9f+1.8f*u;
        season(leaps[k]);
        float wx=sx+travelX*lakeSpeed(u);
        season(b);
        P o=onWater(wx,u,9);
        int first=count;
        if(age<.9f){
            float f=age/.9f,ang=atan2f(.27f*(1-2*f),.08f);
            P c=from(o,(f-.5f)*.08f*sc,.068f*sc*4*f*(1-f));
            P d=polar(.012f*sc,ang),n=mul(perp(d),.32f);
            ellipse(c,d,n,12,RGB(0x4d5a63));
            ellipse(from(c,-n.x*.3f,-n.y*.3f),mul(d,.9f),mul(n,.45f),10,RGB(0xb9c4c6));
            P t=sub(c,mul(d,1.05f));
            tri(t,sub(add(t,mul(n,1.4f)),mul(d,.5f)),sub(sub(t,mul(n,1.4f)),mul(d,.5f)),RGB(0x3c4850));
            reflect(first,o.y,.7f,0x557070,.4f,b);
        }
        for(int e=0;e<2;e++){
            float t=age-.9f*e;
            if(t<0||t>2)continue;
            P at=from(o,(e-.5f)*.08f*sc,0);
            for(int j=0;j<3;j++)ring(at,.006f*sc+.035f*sc*sqrtf(t)*(1-.25f*j),.28f,.0008f,RGBA(0xf2f1ea,.5f*(1-t*.5f)*(1-.3f*j)));
            for(int j=0;j<7&&t<.5f;j++){
                float a=randf(-1.2f,1.2f),v=randf(.5f,1);
                oval(from(at,.02f*sc*sinf(a)*t*4,.03f*sc*v*(t*4-8*t*t)),.0018f*sc,.0018f*sc,RGBA(0xf5f7f2,.8f));
            }
        }
    }
}

// Cherry petals on the morning water: some lie there already, others float
// down and stay where they land, sliding past with the water.
static void petals(float b){
    if(b<92||b>120)return;
    float show=1-smooth(117,120,b);
    seed=2727;
    for(int i=0;i<70;i++){
        float wx=randf(-1.8f,1.8f),u=randf(.05f,1),land=randf(84,118),ph=randf(0,TAU),tone=rnd();
        float fall=land-b,sc=.004f+.009f*u;
        if(fall>5)continue;
        P p=onWater(wx,u,1.8f);
        U col=RGBA(blend(0xf3a9b9,0xfff2f4,tone),.92f*show);
        if(fall>0){
            p=from(p,.03f*sinf(b*1.3f+ph)*fall,fall*(.05f+.04f*u));
            ellipse(p,polar(sc,ph+b*2),polar(sc*(.15f+.5f*fabsf(sinf(b*3+ph))),ph+b*2+PI*.5f),8,col);
        }else{
            ellipse(from(p,0,.0006f*sinf(b*.7f+ph)),polar(sc,ph+.2f*sinf(b*.3f+ph)),point(0,sc*(.18f+.14f*u)),8,col);
            if(fall>-1.5f)ring(p,sc*(1.5f-fall*2.5f),.3f,.0006f,RGBA(0xfff3e0,.4f*(1+fall/1.5f)*show));
        }
    }
}

// Bamboo stands in the shallows of the morning lake. Far stems slide by
// slowly, near ones quickly, as the water does at their depth.
static void reeds(float b){
    if(b<92||b>120)return;
    float show=1-smooth(117,120,b);
    for(int i=0;i<6;i++){
        seed=6161+i*977;
        float wx=-1.8f+.6f*i+randf(0,.4f),u=randf(.06f,.8f),h=randf(.6f,1.f)*(.05f+.17f*u),ph=randf(0,TAU);
        P base=onWater(wx,u,1.8f);
        if(base.x<-1.25f||base.x>1.25f)continue;
        U col=RGBA(blend(0x1d2620,0xb98262,.7f*(1-u)),show);
        int first=count,stems=1+(i==2);
        for(int k=0;k<stems;k++){
            float hh=h*randf(.65f,1.05f),w=.002f+.006f*u,lean=randf(-.06f,.06f)+.015f*sinf(b*.4f+ph+k);
            P a=from(base,k*.016f*(.3f+u),0),prev=a;
            for(int s=1;s<=6;s++){
                P q=from(a,lean*hh*s*s/36,hh*s/6);
                stroke(prev,q,w,w*.92f,col);
                line(from(q,-w*1.2f,0),from(q,w*1.2f,0),w*.5f,col);
                prev=q;
            }
            for(int l=0;l<4;l++){
                P root=from(a,lean*hh*(.7f+.08f*l),hh*(.72f+.08f*l));
                float ang=(l&1?.3f:PI-.3f)-.5f+.1f*sinf(b*.9f+ph+l);
                P tip=add(root,polar(hh*.16f,ang));
                quad(root,add(tween(root,tip,.4f),mul(perp(polar(1,ang)),w*1.6f)),tip,tween(root,tip,.4f),col);
            }
        }
        reflect(first,base.y,.9f,0x9a7a68,.38f,b);
    }
}

// Snow drifts down while the lake lies frozen.
static void snow(void){
    if(winterC<=0)return;
    // Gusts drive the snow in waves: the wind's push is its own integral.
    float gust=.06f*rb+.22f*sinf(rb*.45f)+.08f*sinf(rb*1.3f);
    seed=3131;
    for(int i=0;i<520;i++){
        float x0=randf(-1.2f,1.2f),v=rnd(),z=rnd(),ph=randf(0,TAU);
        float y=.58f-fmodf(v*1.2f+rb*(.05f+.13f*z),1.2f);
        float x=x0+gust*(.4f+.9f*z)+.035f*sinf(rb*.8f+ph)+.04f*(.58f-y);
        x-=2.4f*floorf((x+1.2f)/2.4f);
        float r=.001f+.004f*z*z;
        oval(point(x,y),r,r,RGBA(0xf6f8fb,winterC*(.45f+.55f*z)));
    }
    // Now and then a clump slides off the branch and bursts into powder.
    static const float drops[]={77.5f,80.2f,82.9f,85.1f};
    for(int k=0;k<4;k++){
        float a=rb-drops[k];
        if(a<0||a>1.6f)continue;
        P o=point(-.83f+.11f*k,.47f-.03f*k-.11f*a*a);
        oval(o,.007f,.006f,RGBA(0xf4f6fa,winterC*(1-a/1.6f)));
        seed=40+k;
        for(int j=0;j<12;j++)oval(from(o,randf(-.03f,.03f)*a,randf(-.01f,.03f)*a),.003f,.003f,RGBA(0xf8f9fc,.5f*winterC*(1-a/1.6f)));
    }
}

// A point on the island plate (drawing units of pagoda() in garden.c).
static P onIsland(float gx,float gy){
    return point(islX+gx/1450*islS,waterY+((gy-327)/725+.451f)*islS*.5f);
}
// A little bronze censer by the island shrine; its smoke curls up a
// short way and drifts off.
static void incense(float b){
    if(b<24||b>70)return;
    float k=islS/1450,fade=1-smooth(64,70,b);
    P o=onIsland(-214,26);
    U bronze=RGBA(0x5d4428,fade),dark=RGBA(0x21170f,fade);
    rect(o.x-9*k,o.y,o.x+9*k,o.y+3*k,dark);
    ellipse(from(o,0,7*k),point(10*k,0),point(0,5*k),12,bronze);
    rect(o.x-11*k,o.y+7*k,o.x+11*k,o.y+9*k,RGBA(0x8a6534,fade));
    oval(from(o,0,13*k),1.2f*k,1.2f*k,RGBA(0xff6a2a,fade));
    for(int i=0;i<26;i++){
        float f=fmodf(i/26.f+rb*.06f,1);
        float x=sinf(f*4+rb*.5f+i*.4f)*(1+9*f)+14*f*f;
        float r=(2+9*f)*k;
        ellipse(from(o,x*k,(14+95*f)*k),point(r,0),point(0,r*.7f),10,RGBA(0xf6f4ef,fade*.55f*(1-f)*fminf(1,f*8)));
    }
}
