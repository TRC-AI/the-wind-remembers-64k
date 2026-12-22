// The body flies along local X. The bend at the wrist and the lag of
// each flight feather carry the wing through the two halves of a stroke.
static float yaw,tilt,bank,beat,scale,flap,fold,stand;
// Blends a flight pose towards the standing one.
static float st(float a,float b){return mix(a,b,stand);}
// Standing, the crane may turn its head back to preen its wing.
static float preen;
#define NECK(a,b,c) mix(st(a,b),c,preen)
static P center;
static P project(float x,float y,float z){
    float a=z*cosf(bank)-y*sinf(bank);
    float b=z*sinf(bank)+y*cosf(bank);
    return from(center, scale*(x*cosf(yaw)+a*sinf(yaw)),
                  scale*(b*cosf(tilt)+(x*sinf(yaw)-a*cosf(yaw))*sinf(tilt)));
}
static void feather(P root,P mid,P tip,float radius,U edge,U light,int n){
    // A convex vane narrows to a slightly ragged point.
    P a=root,b=root;
    for(int j=1;j<=n;j++){
        float f=(float)j/n;
        P p=bez(root,mid,tip,f);
        P d=perp(dir(tween(root,mid,f),tween(mid,tip,f)));
        float w=radius*powf(fmaxf(0,sinf(f*PI)),.58f);
        P c=add(p,mul(d,w)),e=sub(p,mul(d,w));
        quad(a,b,e,c,blend(edge,light,.41f+.56f*f));
        line(a,c,radius*.068f,edge);
        a=c;b=e;
    }
    arc(root,mid,tip,radius*.047f,0,6,edge);
    if(scale>.19f){
        for(int i=0;i<7;i++){
            float f=.48f+.044f*i;
            P p=bez(root,mid,tip,f);
            P d=dir(tween(root,mid,f),tween(mid,tip,f));
            P q=add(p,mul(add(mul(d,1.31f),perp(d)),radius*.88f*sinf(f*PI)));
            stroke(p,q,.006f*scale,0,RGBA(light,.54f));
        }
    }
}
static P wing(float u,float side,float back){
    float a=flap*cosf(beat-.12f);
    float b=flap*(cosf(beat-.92f)*1.13f-.18f);
    float c=flap*(cosf(beat-1.42f)*1.21f-.28f);
    float e=fminf(.59f,u);
    float f=fminf(.66f,fmaxf(0,u-.59f));
    float g=fmaxf(0,u-1.25f);
    float y=(sinf(a)*e+sinf(b)*f+sinf(c)*g)+.055f;
    float z=(cosf(a)*e+cosf(b)*f+cosf(c)*g)+.067f;
    float x=.23f-.23f*e+.57f*f-.97f*g-.23f*(1-cosf(beat))*(f+g);
    y+=back*.29f*sinf(beat-1.f);
    // Folded, the wing lies back along the body.
    float s=e+f+g;
    x=mix(x-back,.22f-.42f*s-.36f*back,fold);
    y=mix(y,.07f-.05f*s-.1f*back,fold);
    return project(x,y,mix(z,.1f,fold)*side);
}
static void spread(int side){
    U rim=RGB(0x484255);
    U shade=side>0?RGB(0xa6a0a1):RGB(0x595c6a);
    U pearl=side>0?RGB(0xfff9e3):RGB(0xe4d5ba);
    U black=RGB(0x141925),slate=RGB(0x47424b);
    // Primary feathers fan from the wrist.
    for(int i=0;i<13;i++){
        float k=i/12.f,u=.83f+.48f*k;
        P base=wing(u,side,.14f);
        P mid=wing(u+.28f,side,.46f-.49f*k);
        P tip=wing(1.34f+.74f*sinf(k*2.08f),side,.68f-.87f*k);
        feather(base,mid,tip,scale*(.128f-.063f*k),shade,pearl,13);
    }
    // Black secondaries, characteristic of the red-crowned crane
    for(int i=0;i<18;i++){
        float k=i/17.f,u=1.13f-k*1.04f;
        P a=wing(u,side,.08f);
        P b=wing(u+.09f,side,.55f);
        P c=wing(u+.1f*(1.-k),side,.79f+.37f*k-.29f*k*k+.027f*sinf(k*67));
        feather(a,b,c,scale*(.099f+.051f*k),black,blend(slate,black,.36f+k*.45f),10);
    }
    // Short, overlapping coverts across the leading edge
    for(int j=0;j<3;j++){
        P prev=wing(.0f,side,-.06f),prev2=wing(.0f,side,.41f);
        for(int i=1;i<=29;i++){
            float k=i/29.f,u=k*1.36f;
            float w=.56f-.13f*j-.26f*k*k*k;
            P a=wing(u,side,-.06f);
            P b=wing(u,side,w);
            quad(prev,prev2,b,a,blend(shade,pearl,.44f+j*.15f));
            prev=a;prev2=b;
        }
        for(int i=0;i<28;i++){
            float k=i/27.f,u=k*1.31f;
            float w=.59f-.16f*j-.21f*k*k;
            P a=wing(u,side,-.05f);
            P b=wing(u+.046f,side,w*.53f);
            P c=wing(u+.01f,side,w+.077f+.019f*cosf(i*91.f));
            feather(a,b,c,scale*.075f,blend(shade,rim,.14f),pearl,8);
        }
    }
    for(int i=0;i<24;i++){
        P a=wing(i*.054f,side,-.07f),b=wing((i+1)*.054f,side,-.07f);
        line(a,b,scale*.033f,pearl);
        line(from(a,0,.013f*scale),from(b,0,.013f*scale),.007f*scale,RGB(GOLD));
    }
}
static void crane(P where,float size,float direction,float angle,float roll,float phase,float force){
    scale=size;center=where;yaw=direction;tilt=angle;bank=roll;beat=phase;flap=force;
    U black=RGB(0x101421),tan=RGB(0xd99846),white=RGB(0xfff6df),shade=RGB(0xbab5af);
    for(int i=-1;i<2;i+=2){
        float z=i*.071f;
        P a=project(st(-.22f,-.08f),st(-.064f,-.12f),z);
        P b=project(st(-.92f,-.2f),st(-.145f+.043f*i,-.72f),z);
        P c=project(st(-1.41f,-.04f*i),st(-.176f+.077f*i,-1.32f),z*1.31f);
        stroke(a,b,.032f*size,.016f*size,black);
        oval(b,.027f*size,.022f*size,black);
        stroke(b,c,.017f*size,.014f*size,black);
        for(int j=-1;j<2;j++)
            stroke(c,project(st(-1.58f,.12f+.07f*j-.04f*i),st(-.176f+.077f*i+.041f*j,-1.34f),z*1.47f),.011f*size,0,black);
    }
    int near=cosf(yaw)<0?-1:1;
    spread(-near);
    for(int i=-5;i<=5;i++){
        float z=.031f*i;
        feather(project(0,.01f,0),project(-.49f,.08f,z),project(-.88f+.51f*fabsf(z),.021f+.29f*z,z),.074f*size,shade,white,8);
    }
    P body=project(0,0,0),chest=project(.23f,.016f,0);
    P axis=add(sub(project(.52f,0,0),body),point(.03f*size,0));
    axis=tween(axis,point(.225f*size,0),1-smooth(.22f,.52f,cosf(yaw)));
    ellipse(body,axis,mul(perp(dir(point(0,0),axis)),size*.194f),32,shade);
    ellipse(from(body,0,.036f*size),mul(axis,.98f),mul(perp(dir(point(0,0),axis)),size*.166f),32,white);
    float breath=.014f*cosf(phase),nib=.035f*preen*sinf(phase*7);
    P throat=project(NECK(.84f,.5f,.46f),NECK(.077f,.55f,.66f)+breath,0);
    P head=project(NECK(1.26f,.72f,.02f),NECK(.173f,1.02f,.36f)+breath+nib,0);
    P chin=project(NECK(1.08f,.66f,.2f),NECK(.106f,.9f,.62f)+breath,0);
    arc(chest,project(NECK(.63f,.42f,.52f),NECK(.088f,.22f,.4f),0),throat,.112f*size,.053f*size,14,black);
    arc(throat,chin,head,.054f*size,.077f*size,12,black);
    arc(from(chest,0,.047f*size),project(NECK(.66f,.47f,.56f),NECK(.162f,.25f,.45f),0),from(throat,0,.039f*size),.075f*size,.019f*size,14,white);
    arc(from(throat,0,.039f*size),from(chin,0,.051f*size),from(head,0,.056f*size),.02f*size,.032f*size,12,white);
    oval(head,.13f*size,.097f*size,black);
    P tip=project(NECK(1.86f,1.28f,-.48f),NECK(.122f,.9f,.16f)+breath+1.5f*nib,0);
    tri(from(head,0,.057f*size),from(head,0,-.065f*size),tip,black);
    stroke(from(head,0,.017f*size),tip,.039f*size,0,tan);
    arc(from(chin,-size*.114f,size*.054f),from(head,-size*.103f,size*.01f),
        from(head,.037f*size,.061f*size),.026f*size,.012f*size,9,white);
    oval(from(head,-.009f*size,.072f*size),.086f*size,.039f*size,RGB(0xe5290f));
    P eye=from(head,.034f*size,.014f*size);
    oval(eye,.024f*size,.024f*size,black);
    oval(eye,.014f*size,.014f*size,tan);
    oval(eye,.008f*size,.008f*size,black);
    oval(from(eye,.004f*size,.004f*size),.003f*size,.003f*size,white);
    if(yaw>.84f){
        // Back of the bird comes into view
        float fore=span(.84f,1.3f,1.84f,2.3f,yaw);
        oval(body,.199f*size,.18f*size,RGBA(shade,fore));
    }
    spread(near);
}
static void starling(P p,float r,float phase,float angle,U color){
    P u=polar(r,angle),v=perp(u);
    P front=add(p,mul(u,.49f)),tail=sub(p,mul(u,.41f));
    tri(front,add(tail,mul(v,.12f)),sub(tail,mul(v,.12f)),color);
    float flap=.66f*sinf(phase);
    for(int i=-1;i<=1;i+=2){
        P elbow=add(p,add(mul(u,i*.44f),mul(v,.26f+flap*.43f)));
        P tip=add(p,add(mul(u,i*(.86f-.2f*fabsf(flap))),mul(v,.14f+flap)));
        P down=sub(elbow,mul(v,.211f));
        tri(p,elbow,down,color);
        tri(tip,down,elbow,color);
    }
}
static P stream(float k,float b,float s){
    float a=b-64-9*k;
    float x=.31f-.178f*a;
    float y=-.074f+.49f*sinf(a*.36f)+.065f*sinf(s*.2f+a*.9f);
    P rise=point(x,y);
    float f=b*.38f-k*6.86f;
    P turn=point(.84f*cosf(f),.054f+.26f*sinf(f*2.0f));
    P a1=tween(rise,turn,smooth(69,75,b));
    float arc=1.28f*b-11.52f*k;
    float radius=.287f+.273f*k+.067f*sinf(3.f*arc+b);
    P eclipse=point(.012f+radius*1.34f*cosf(arc),.07f+radius*.75f*sinf(arc));
    P a2=tween(a1,eclipse,smooth(76,84,b));
    return tween(a2,point(-1.28f+2.56f*k,.036f+.28f*sinf(7*k+b*.97f)),smooth(87,94,b));
}
static void murmuration(float b){
    // Phase offsets along the flow create waves of individual wingbeats.
    float fall=smooth(90,95.7f,b);
    float heat=smooth(72,81,b);
    float a=fmodf(b,4);
    float pulse=expf(-4*(a-(a>=3?3:a>=1.5f?1.5f:0)));
    if(b>69&&b<94){
        float strength=span(69,78,88,94,b);
        for(int thread=0;thread<34;thread++){
            P last={0};
            float start=.08f+.043f*sinf(.54f*b+thread);
            for(int i=0;i<168;i++){
                float k=start+i*.00471f;
                float offset=thread*.037f;
                P p=stream(k,b-offset,0);
                p=from(p,.046f*sinf(13*k+thread+.16f*b),.063f*sinf(6*k+thread-.21f*b));
                float glow=sinf(PI*i/168);
                float width=.00034f+.00083f*glow;
                float alpha=strength*glow*(.21f+.13f*pulse);
                if(i){
                    line(p,last,width,RGBA(0xffcd6f,alpha));
                    if(thread%5==0)line(p,last,width*7,RGBA(0xffac48,alpha*.19f));
                }
                last=p;
            }
        }
    }
    for(int i=0;i<8800;i++){
        float k=rnd(),r=randf(-1,1),y=randf(-1,1),s=randf(-1,1);
        float offset=randf(0,TAU);
        float speed=rnd(),h=rnd(),shine=rnd();
        float life=smooth(64,65.6f,b-8*k-.74f*s);
        float form=smooth(65,69,b-7*k);
        float phase=offset+b*(5.32f+1.6f*speed);
        float dev=.071f+.037f*cosf(b+k*11);
        P p=stream(k,b,s);
        p=from(p,r*.104f+.038f*sinf(phase*.17f),dev*y+.025f*sinf(phase*.28f)+.035f*s);
        p=tween(point(.27f+s*.16f,-.076f+y*.04f),p,form);
        float w=1/(1.051f-fall*(.74f+.3f*h));
        p=mul(p,w);
        float angle=.38f*cosf(8*k-b*.7f)+.28f*y;
        float size=life*w*mix(.0021f,.013f+.006f*heat,h*h)*(1+.31f*pulse);
        size*=1.-smooth(95.2f,96.f,b);
        float shade=heat*(.32f+.68f*powf(shine,.64f));
        U pigment=blend(0x0d1520,0xffcb70,shade);
        if(shine>.952f)pigment=blend(0xcc2d16,0xffefb4,heat);
        if(p.x>1||p.x< -1||p.y<-.65f||p.y>.65f||size<.0004f)continue;
        if(shine>.85f&&b>74){
            float opacity=heat*(.11f+.13f*pulse);
            ellipse(p,point(1.33f*size,0),point(0,1.13f*size),7,RGBA(0xffad39,opacity));
            ellipse(p,point(.41f*size,0),point(0,.35f*size),6,RGBA(WHITE,opacity*3));
        }
        starling(p,size,phase,angle,pigment);
    }
}
// Glowing paper lanterns, released from the lake one by one with the
// drum. They wander up on the warm air, then settle into a slow wheel
// around the eclipse, a ring of order around the dark sun.
static void skyLantern(P p,float s,float tilt,float glow,float alpha){
    P u=polar(s,tilt),v=perp(u);
    for(int i=0;i<5;i++){
        float r=3.6f-.62f*i;
        ellipse(add(p,mul(v,-.2f)),mul(u,r*.9f),mul(v,r),18,RGBA(0xffa43a,alpha*glow*(.035f+.012f*i)));
    }
    int n=9;
    for(int i=0;i<n;i++){
        float f=(float)i/n,g=(i+1.f)/n;
        float w0=.5f+.22f*sqrtf(fmaxf(0,sinf(PI*(.15f+.85f*f)))),w1=.5f+.22f*sqrtf(fmaxf(0,sinf(PI*(.15f+.85f*g))));
        P a=add(p,mul(v,.75f-1.5f*f)),c=add(p,mul(v,.75f-1.5f*g));
        U col=blend(0xb8341a,0xffd27a,powf(f,1.4f)*(.55f+.45f*glow));
        quad(sub(a,mul(u,w0)),add(a,mul(u,w0)),add(c,mul(u,w1)),sub(c,mul(u,w1)),RGBA(col,alpha));
    }
    for(int k=-1;k<=1;k+=2){
        P a=add(p,mul(u,k*.36f));
        line(add(a,mul(v,.74f)),sub(a,mul(v,.74f)),s*.05f,RGBA(0x7a2414,alpha*.6f));
    }
    line(add(p,add(mul(v,.76f),mul(u,-.52f))),add(p,add(mul(v,.76f),mul(u,.52f))),s*.12f,RGBA(0x2a1418,alpha));
    line(add(p,add(mul(v,-.76f),mul(u,-.42f))),add(p,add(mul(v,-.76f),mul(u,.42f))),s*.1f,RGBA(0x5a1c14,alpha));
    ellipse(add(p,mul(v,-.6f)),mul(u,.13f),mul(v,.22f+.06f*glow),10,RGBA(0xfff2c0,alpha));
}

static void skyLanterns(float b){
    if(b<64||b>108)return;
    seed=7741;
    int N=40;
    for(int i=0;i<N;i++){
        float born=66+i*.5f;
        float x0=randf(-.82f,.82f),drift=randf(-.012f,.012f),rise=randf(.022f,.04f);
        float phase=randf(0,TAU),size=randf(.014f,.024f),y0=randf(.035f,.095f);
        float sx=randf(-.45f,.45f),sy=randf(-.12f,.12f),climb=randf(.016f,.03f);
        float age=b-born;
        if(age<0)continue;
        P wild=point(x0+drift*age+.018f*sinf(.7f*age+phase),waterY-y0+rise*age*(1+.06f*age));
        float a=i*TAU/N+.055f*b;
        float ring=.35f+.012f*sinf(3*a+b*.4f);
        P order=point(sunX+ring*cosf(a),sunY+ring*.86f*sinf(a));
        // After the eclipse the wheel loosens, the lanterns spread out again
        // and climb on the warm air until they leave the sky.
        float settle=smooth(79+.09f*i,85+.09f*i,b),loose=smooth(90+.05f*i,93.5f+.05f*i,b);
        P free=from(order,sx+(order.x-sunX)*.6f,sy);
        P p=tween(tween(wild,order,settle),free,loose);
        float up=fmaxf(0,b-91-.04f*i);
        p=from(p,.02f*sinf(.6f*b+phase)*loose,climb*up*up*(.6f+.4f*loose));
        if(p.y>.62f)continue;
        float flicker=.78f+.22f*sinf(b*7.3f+phase*3)+.25f*beatPulse(b+.13f*i)*settle*(1-loose);
        skyLantern(p,size*(1+.4f*settle),.12f*sinf(.9f*age+phase)*(1-settle+loose),flicker,smooth(0,1.2f,age));
    }
}

// Shooting stars on the accents of the night.
static void meteors(float b){
    if(b<70||b>92)return;
    static const float at[]={71,74.5f,78,81.5f,84,86.5f,88,90};
    seed=4404;
    for(int i=0;i<8;i++){
        float age=b-at[i];
        P s=point(randf(-.8f,.6f),randf(.25f,.45f));
        float ang=randf(-2.7f,-2.3f),sp=randf(.5f,.8f);
        if(age<0||age>1.2f)continue;
        float life=sinf(PI*age/1.2f);
        P head=add(s,polar(sp*age,ang));
        for(int k=0;k<12;k++){
            P q=add(head,polar(-.025f*k*(.5f+age),ang));
            P r=add(head,polar(-.025f*(k+1)*(.5f+age),ang));
            line(q,r,.0035f*(1-k/12.f),RGBA(0xfff0c0,life*(1-k/12.f)*.85f));
        }
        oval(head,.006f,.006f,RGBA(0xffe6a0,.3f*life));
    }
}

// Junks with battened sails cross the lit horizon at dawn.
static void junk(P p,float s,float dirx,float alpha){
    U hull=RGBA(0x2c2232,alpha),sail=RGBA(0x4a3038,alpha*.92f),rib=RGBA(0x1c141e,alpha);
    P bow=from(p,dirx*1.1f*s,.12f*s),stern=from(p,-dirx*1.0f*s,.22f*s);
    quad(from(p,-dirx*.8f*s,0),from(p,dirx*.85f*s,0),bow,stern,hull);
    for(int m=0;m<2;m++){
        float mx=(m?.38f:-.22f)*dirx*s,h=(m?1.5f:2.1f)*s,w=(m?.62f:.86f)*s;
        line(from(p,mx,.1f*s),from(p,mx,.1f*s+h),.05f*s,rib);
        P a=from(p,mx-dirx*w*.1f,.35f*s),b2=from(p,mx-dirx*w,.38f*s);
        P c=from(p,mx-dirx*w*1.08f,h),d=from(p,mx+dirx*.06f*s,h*.98f);
        quad(a,b2,c,d,sail);
        for(int k=1;k<6;k++){
            float f=k/6.f;
            line(tween(a,d,f),tween(b2,c,f),.035f*s,rib);
        }
    }
}

static void fleet(float b){
    if(b<92||b>122)return;
    seed=5501;
    float show=span(92,96,116,121,b);
    for(int i=0;i<6;i++){
        float s=randf(.011f,.024f),dir=i%2?1:-1,x0=randf(-1.3f,1.3f),sp=randf(.004f,.009f),a=randf(.6f,.95f);
        // Sailing on their own, and sliding by slowly as the camera flies.
        float x=x0+dir*sp*(b-96)-.3f*travelX;
        x-=2.6f*floorf((x+1.3f)/2.6f);
        if(x<-1.05f||x>1.05f)continue;
        junk(point(x,waterY-.0025f),s,dir,show*a);
    }
}

// A pine bough slides in from the right with the flight and stays.
static void bough(float b){
    if(b<93)return;
    seed=6060;
    float show=1-smooth(117,120.5f,b);
    if(show<.01f)return;
    U c=RGBA(0x15121a,show);
    float sway=.012f*sinf(b*.55f);
    P a=point(1.0f+.7f*(1-smooth(93,101,b)),.56f);
    float ang=PI+.18f;
    float w=.013f;
    for(int i=0;i<7;i++){
        ang+=randf(-.16f,.12f);
        P q=add(a,polar(.075f,ang+sway*i));
        stroke(a,q,w,w*.85f,c);
        if(i>0){
            for(int s=-1;s<=1;s+=2){
                P t=add(q,polar(randf(.05f,.11f),ang+s*randf(.5f,1.1f)+sway*i));
                stroke(q,t,w*.45f,w*.1f,c);
                needles(t,randf(.035f,.06f),c);
            }
        }
        a=q;
        w*=.84f;
    }
    needles(a,.05f,c);
}

// One white feather, shed in the morning, settles on the paper.
static void feather1(float b){
    if(b<108||b>124)return;
    float age=b-108,show=span(108,109,119.5f,121,b);
    P p=point(.15f-.012f*age+.05f*sinf(age*.9f),.32f-.045f*age);
    float a=-PI*.5f+.7f*sinf(age*.9f+.5f);
    P u=polar(.045f,a),v=perp(u);
    for(int i=0;i<14;i++){
        float f=i/14.f,g=(i+1)/14.f;
        float w0=.22f*sinf(PI*powf(f,.7f)),w1=.22f*sinf(PI*powf(g,.7f));
        P a0=add(p,mul(u,f-.5f)),a1=add(p,mul(u,g-.5f));
        quad(sub(a0,mul(v,w0*.8f)),add(a0,mul(v,w0)),add(a1,mul(v,w1)),sub(a1,mul(v,w1*.8f)),RGBA(blend(0xd8d2c8,0xfffaf0,f),show));
    }
    line(add(p,mul(u,-.6f)),add(p,mul(u,.5f)),.0012f,RGBA(0x9c958c,show));
}

static void cranes(float b);
// A few crows row across the winter sky.
static void crows(void){
    float a=rb-77;
    if(a<0||a>13)return;
    for(int k=0;k<5;k++){
        float f=a-.7f*k;
        P p=point(1.1f-.22f*f,.3f+.04f*k-.012f*f+.01f*sinf(f*2+k));
        starling(p,.024f,f*6+k*1.7f,PI+.1f,RGBA(0x15161b,.92f));
    }
}
// Wild geese pass southwards in a wedge as the autumn begins.
static void geese(void){
    float a=rb-65;
    if(a<0||a>10)return;
    for(int k=-4;k<=4;k++){
        P p=point(-1.15f+.25f*a-.032f*abs(k),.36f+.012f*a-.02f*abs(k)*(k<0?1:.8f)+.004f*sinf(a+k));
        starling(p,.016f,a*9+k,0,RGBA(0x2a2a30,.9f));
    }
}
static void drawFlock(float b){
    season(b);
    fireflies(b);
    fleet(b);
    meteors(b);
    incense(b);
    skyLanterns(b);
    geese();
    crows();
    // The cranes are painted into the sky layer too, so the lake mirrors them.
    cranes(b);
    seed=94035;
    if(b>=64&&b<96)murmuration(b);
    if(b>=27&&b<64){
        for(int i=0;i<23;i++){
            float r=randf(.005f,.017f);
            float x=-1.42f+.068f*(b-28)+.42f*rnd();
            float y=.22f+.081f*sinf(5*x)-.25f*fabsf(rnd()-.5f)+.01f*cosf(b);
            starling(point(x,y),r,rnd()*TAU+b*(3.92f+randf(.1f,.96f)),randf(-.43f,.41f),RGB(0x222730));
        }
    }
    if(count)flush(1,0,0,16.f/9,1);
}
static void wind(float b){
    seed=39182;
    for(int i=0;i<224;i++){
        seed=87931*i+72367;
        float z=rnd(),u=rnd(),v=rnd(),phase=randf(0,TAU),spd=randf(1,1.4f);
        float a=span(27,36,60,73,b);
        float last=1.5f*span(92,96,111,118,b);
        float drive=(a>0?1:-1)*(.024f+.096f*z*z)*spd;
        float time=rb*drive;
        float x=fmodf(41+u*5.2f+time,5.2f)-2.6f;
        float y=.61f-fmodf(v*1.22f+.33f*fabsf(time),1.22f);
        y+=.061f*cosf(time*7+phase)+.014f*sinf(phase+rb);
        // Autumn thickens the fall of leaves, winter stops it, spring brings
        // blossom instead.
        float w=(.0016f+.017f*powf(z,7))*(a*(1+1.6f*fallC)*(1-winterC)*(1-springC)+last+.9f*springC);
        if(x>1||x< -1||w<.0002f)continue;
        U col=blend(0xa41f0e,0xf85709,v);
        if(last>.01f)col=blend(0xbf4115,0xffdc81,v);
        if((last>.01f&&i%2)||springC>.3f){
            // Cherry petals ride the same morning wind.
            P q=point(x,y),u=polar(w*.75f,phase+b*1.7f),vv=mul(perp(u),.55f+.45f*sinf(phase+b*3));
            ellipse(q,u,vv,9,RGBA(blend(0xf3a9b9,0xfff0f3,u.x*0+v),.9f));
            continue;
        }
        mapleLeaf(point(x,y),phase+rb*.89f,w*(.76f+.24f*sinf(phase+2*rb)),RGBA(col,.88f));
    }
}

static int mirrored;
static void company(float b){
    // A small wedge of distant birds echoes the soloist's turn.
    int first=count;
    float turn=smooth(101,114,b);
    float age=b-103;
    for(int i=6;i>=1;i--){
        float k=(i+1)/2;
        float side=i%2?1.f:-1.f;
        float lane=side*k*(.19f-.097f*turn);
        float offset=1.27f*(1-smooth(101+k,110+k,b));
        float x=.19f+lane+side*offset+.021f*sinf(.42f*age+side*k);
        float y=.186f-k*.053f+side*.21f*(1-turn)+.011f*cosf(.83f*age+i);
        float size=.035f-.017f*turn;
        if(fabsf(x)<1.02f)
            crane(point(x,y),size,.74f+.74f*turn,.39f,.16f*sinf(k+age),age*3.1f+i*2.7f,.63f);
    }
    // They fly too high for the lake to mirror them in frame, so their
    // reflections are laid on the water, squashed and softened.
    if(mirrored)reflect(first,waterY,.45f,0x9a7a68,.55f,b);
}
// After the climb the soloist banks back, sweeps round over the paper as
// the painting fades, and comes down to stand on the R of the title.
static const float way[6][5]={
    {109,.122f,-.022f,.214f,.81f},{112.5f,.32f,.15f,.22f,.25f},{115,.46f,.17f,.19f,1.45f},
    {117.2f,.55f,.3f,.15f,2.6f},{119.3f,.22f,.33f,.12f,2.95f},{121,-.012f,.298f,.1f,3.f},
};
static float home(float b,int j){
    int i=0;
    while(i<4&&b>way[i+1][0])i++;
    float t=fminf(1,fmaxf(0,(b-way[i][0])/(way[i+1][0]-way[i][0])));
    float p0=way[i>0?i-1:0][j],p1=way[i][j],p2=way[i+1][j],p3=way[i<4?i+2:5][j];
    return .5f*(2*p1+(p2-p0)*t+(2*p0-5*p1+4*p2-p3)*t*t+(3*p1-p0-3*p2+p3)*t*t*t);
}
static void cranes(float b){
    seed=169;
    int top=b>112;
    stand=fold=preen=0;
    // The wedge stays in the painting and is wiped away with it.
    if(b>101&&b<121)company(b);
    if(top&&count)flush(2,0,0,16.f/9,1);
    if(b>=94){
        float age=b-96;
        float turn=smooth(103,117,b),recede=smooth(106,122,b);
        float phase=PI*(age*.73f+.29f*sinf(age*.54f))+.46f;
        float force=.81f-.54f*smooth(102,106,b)+.46f*smooth(108,111,b);
        float size=.232f-.195f*recede;
        float x=-.06f+.014f*age-1.6f*(1-smooth(94,97.6f,b));
        float y=-.03f+.058f*sinf(age*.47f)-.025f*cosf(phase)+.197f*recede;
        float dir=.31f+.064f*sinf(age*.51f)+1.215f*turn,tilt=-.27f+.67f*turn,roll=.17f*cosf(age*.51f);
        float w=smooth(108.5f,110,b);
        stand=smooth(119.8f,121,b);
        fold=smooth(121,122.2f,b);
        preen=span(122.8f,123.4f,124.3f,124.9f,b);
        if(w>0){
            float land=b-121,settle=land>0?.006f*expf(-3*land)*sinf(8*land):0;
            x=mix(x,home(b,1),w);
            y=mix(y,home(b,2),w)-settle;
            size=mix(size,home(b,3),w);
            roll=mix(roll,.35f*(home(b+.6f,4)-home(b,4))*(1-stand),w);
            dir=mix(dir,home(b,4),w);
            tilt=mix(tilt,.08f*(1-stand),w);
            force=mix(force,mix(.72f,.38f,span(116.8f,117.5f,119,119.4f,b))+.5f*span(119.4f,120,120.6f,121,b),w);
            if(land>0)phase=PI*(117.6f+1.6f*land);
        }
        crane(point(x,y),size,dir,tilt,roll,phase,force);
    }
    if(top)flush(9,0,0,16.f/9,1);
}
// Winter on the lake: a skater draws figures in the ice, a fox hunts mice
// under the snow, and robins settle on a bough until it sheds its load.
static float iceU,fk,ff,fpitch;
static P fo;
static P skate(float a){
    // Weaving, but always onwards: in from the left, out on the right.
    iceU=.66f+.16f*sinf(a*.9f+1.2f)*cosf(a*.45f);
    P p=onWater(0,iceU,9);
    p.x=-1.02f+.2f*a+.1f*sinf(a*.9f);
    return p;
}
static float foxX(float a){
    return 1.95f-.3f*fminf(a,2.6f)-.15f*smooth(3.6f,4.4f,a)+.4f*fmaxf(0,a-5.8f);
}
// Breath clouds hang in the cold air where they were breathed out.
static void breathe(P at,float age,float k,float al){
    if(age<1)oval(from(at,0,.15f*k*age),(.09f+.2f*age)*k,(.07f+.14f*age)*k,RGBA(0xffffff,.85f*al*(1-age)*(1-age)));
}
static P F(float x,float y){
    float c=cosf(fpitch),s=sinf(fpitch);
    return from(fo,ff*(x*c-y*s)*fk,(x*s+y*c)*fk);
}
static void fov(float x,float y,float rx,float ry,U c){
    float a=cosf(fpitch)*fk,b=sinf(fpitch)*fk;
    ellipse(F(x,y),point(ff*a*rx,b*rx),point(-ff*b*ry,a*ry),16,c);
}
static void winterLife(void){
    U ink=RGB(0x1b1f2a),fur=RGB(0xc8642a),cream=RGB(0xf2e8da),snowy=RGB(0xeef2f7),brown=RGB(0x6b4f3a);
    float al=span(75.5f,76,88,89,rb)*(rb<86.5f);
    if(al>0){
        float a=rb-76;
        P p=skate(a),q=skate(a+.05f);
        float k=.09f*(.6f+.8f*iceU),f=q.x>p.x?1:-1,ph=a*PI*1.6f,sw=sinf(ph);
        for(int j=1;j<48&&a>j*.07f;j++)
            line(skate(a-j*.07f),skate(a-(j-1)*.07f),.0016f,RGBA(0x5f7286,.45f*al*(1-j/48.f)));
        int first=count;
        U c=RGBA(ink,al);
        P hip=from(p,0,.5f*k),sh=from(hip,f*.13f*k,.32f*k);
        stroke(hip,p,.035f*k,.025f*k,c);
        stroke(hip,from(p,-f*(.2f+.12f*sw)*k,(.04f+.05f*fmaxf(0,sw))*k),.035f*k,.025f*k,c);
        stroke(hip,sh,.075f*k,.065f*k,c);
        tri(from(hip,-.09f*k,-.12f*k),from(hip,.09f*k,-.1f*k),from(sh,0,-.1f*k),c);
        oval(from(sh,f*.05f*k,.12f*k),.065f*k,.07f*k,c);
        stroke(sh,from(sh,-f*.17f*k*cosf(ph),-.22f*k),.025f*k,.018f*k,c);
        stroke(from(sh,0,.04f*k),from(sh,-f*.26f*k,.02f*k+.03f*k*sinf(ph*2)),.025f*k,.01f*k,RGBA(0xc0392b,al));
        line(from(p,-.07f*k,0),from(p,.09f*k,0),.008f*k,c);
        for(int e=0;e<2;e++){
            float t=floorf(a/1.1f)*1.1f-1.1f*e;
            if(t>=0)breathe(from(skate(t),f*.14f*k,.95f*k),(a-t)/1.1f,k,al);
        }
        reflect(first,p.y,.45f,0x9fb0c0,.25f,rb);
    }
    al=span(79,79.6f,88.2f,89,rb);
    if(al>0){
        float a=rb-79,jump=smooth(3.6f,4.4f,a),dive=span(4.3f,4.5f,5.3f,5.8f,a);
        float wx=foxX(a);
        fo=onWater(wx,.6f,9);fk=.065f;ff=a>5.9f?1:-1;
        // Paw prints in the snow, slowly filling in again.
        for(int j=0;j*.15f<a;j++){
            float t=j*.15f,age=a-t;
            if((t>3.5f&&t<5.9f)||age>5)continue;
            P q=onWater(foxX(t)+(j&1?.012f:-.012f),.6f+(j&1?.01f:-.01f),9);
            oval(q,.005f,.002f,RGBA(0x71839a,.6f*al*(1-age/5)));
        }
        float hop=a>3.6f&&a<4.4f?sinf(PI*(a-3.6f)/.8f):0,trot=a<2.6f||a>5.8f;
        fpitch=.5f*hop-1.57f*jump*(1-smooth(5.3f,5.8f,a))+.1f*span(2.6f,2.8f,3.3f,3.6f,a);
        fo=from(fo,0,(.9f*hop+.9f*dive)*fk);
        U o=RGBA(fur,al),w=RGBA(cream,al),d=RGBA(0x2a1b14,al);
        float ph=a*TAU*1.6f*trot,tail=.1f*sinf(a*3);
        stroke(F(-.7f,.62f),F(-1.7f,.45f+tail),.17f*fk,.13f*fk,o);
        fov(-1.8f,.43f+tail,.1f,.09f,w);
        for(int i=0;i<4;i++){
            float x=i<2?-.5f:.55f,sx=.2f*sinf(ph+i*PI*.5f+(i&1)*PI);
            stroke(F(x+.04f*(i&1),.45f),F(x+sx+.25f*hop,(1-hop)*.02f),.07f*fk,.05f*fk,d);
        }
        fov(0,.6f,.75f,.28f,o);
        fov(.1f,.46f,.5f,.12f,w);
        fov(.75f,.62f,.2f,.22f,w);
        fov(.95f,.86f,.24f,.21f,o);
        tri(F(1.1f,.93f),F(1.1f,.72f),F(1.48f,.78f),w);
        tri(F(1.05f,.96f),F(1.12f,.8f),F(1.46f,.8f),o);
        fov(1.47f,.79f,.035f,.035f,d);
        for(int e=0;e<2;e++)tri(F(.8f+.12f*e,1.),F(.95f+.12f*e,1.),F(.86f+.12f*e,1.3f),d);
        for(int e=0;e<2;e++){
            float t=floorf(a/.9f)*.9f-.9f*e;
            if(t>=0&&(t<3.4f||t>5.9f))breathe(from(onWater(foxX(t),.6f,9),(t>5.9f?1:-1)*1.6f*fk,.82f*fk),(a-t)/.9f,fk,al);
        }
        P g=F(1.3f,.8f);
        if(dive>0){
            for(int j=0;j<3;j++)oval(from(g,(j-1)*.3f*fk,(.12f*(j&1)-.15f)*fk),(.42f-.1f*(j&1))*fk*dive,.4f*fk*dive,RGBA(blend(snowy,0x9fb0c0,.12f*j),al));
            seed=77;
            float t=a-4.4f;
            for(int j=0;j<16&&t>0&&t<1.2f;j++)
                oval(from(g,randf(-.6f,.6f)*fk*t*2,(randf(.4f,1.4f)*t-1.6f*t*t)*fk*2),.03f*fk,.03f*fk,RGBA(snowy,al*(1-t/1.2f)));
        }
    }
    al=span(75.5f,77.5f,87.5f,89.5f,rb);
    if(al<=0)return;
    // The bough slides in from the right as the camera drifts.
    float in=.4f*(1-al),bend=0;
    static const float perch[4]={.22f,.45f,.62f,.8f};
    for(int k=0;k<4;k++){
        float t=rb-78.4f-.55f*k,o=rb-85.2f-.25f*k;
        if(t>0)bend+=.014f*expf(-3*t)*cosf(10*t)+(o<0?.004f:0);
        if(o>0)bend-=.01f*expf(-4*o)*sinf(10*o);
    }
    P r0=point(1+in,.33f),r1=point(.74f+in,.35f),r2=point(.53f+in,.48f);
    #define BOUGH(f) from(bez(r0,r1,r2,f),0,-bend*(f)*(f))
    float shed=1-.6f*smooth(85.2f,86.2f,rb);
    for(int i=0;i<16;i++){
        P a=BOUGH(i/16.f),b=BOUGH((i+1)/16.f);
        stroke(a,b,.011f*(1-.04f*i),.011f*(1-.04f*i-.04f),RGBA(0x2b2320,al));
        if(i%3)stroke(from(a,0,.006f),from(b,0,.006f),.006f*shed,.005f*shed,RGBA(snowy,al));
    }
    for(int t=0;t<2;t++){
        P a=BOUGH(.35f+.35f*t);
        stroke(a,from(a,-.05f+.09f*t,.08f-.02f*t),.005f,.002f,RGBA(0x2b2320,al));
    }
    for(int k=0;k<4;k++){
        float t=rb-78.4f-.55f*k,o=rb-85.2f-.25f*k,fc=k&1?1:-1;
        P at=from(BOUGH(perch[k]),0,.02f);
        if(t<-1.4f||o>1.6f)continue;
        seed=90+k;
        if(t<0||o>0){
            float s=t<0?1+t/1.4f:o/1.6f;
            P away=point(1.1f+.1f*k,.18f+.06f*k),fly=t<0?bez(away,point(.8f,.55f),at,s):bez(at,point(.6f,.6f),point(-.2f+.3f*k,.75f),s);
            starling(fly,.03f,rb*14+k,t<0?PI*(1-.1f*s):PI-.4f,RGBA(brown,al));
        }else{
            float hop=.004f*fmaxf(0,sinf(rb*5+k*2)),turn=sinf(rb*.9f+k)>.6f?-fc:fc;
            P p=from(at,0,hop);
            float r=.018f;
            stroke(from(p,-turn*.6f*r,.1f*r),from(p,-turn*1.5f*r,-.2f*r),.25f*r,.15f*r,RGBA(brown,al));
            oval(p,.9f*r,.7f*r,RGBA(brown,al));
            oval(from(p,turn*.35f*r,-.1f*r),.55f*r,.45f*r,RGBA(0xd9622b,al));
            oval(from(p,turn*.6f*r,.55f*r),.42f*r,.4f*r,RGBA(brown,al));
            tri(from(p,turn*.9f*r,.62f*r),from(p,turn*.9f*r,.45f*r),from(p,turn*1.25f*r,.55f*r),RGBA(0x2a1b14,al));
            oval(from(p,turn*.72f*r,.62f*r),.08f*r,.08f*r,RGBA(0x0e0e10,al));
        }
        // Snow falls where a bird lands or springs away.
        for(int e=0;e<2;e++){
            float s=e?o:t;
            for(int j=0;j<9&&s>0&&s<1.4f;j++)
                oval(from(at,randf(-.02f,.02f)+.02f*s,-.02f-randf(.05f,.12f)*s-.12f*s*s),.0025f,.0025f,RGBA(snowy,al*(1-s/1.4f)));
        }
    }
}
static void drawForeground(float b){
    season(b);
    koi(b);
    lotus(b);
    dragonflies(b);
    heron(b);
    fish(b);
    reeds(b);
    petals(b);
    if(count)flush(2,0,0,16.f/9,1);
    gateway(b);
    wind(b);
    mirrored=1;
    cranes(b);
    mirrored=0;
    shower(b);
    winterLife();
    snow();
    bough(b);
    feather1(b);
    if(count)flush(2,0,0,16.f/9,1);
}
