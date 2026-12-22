// Foreground proscenium. A pair of lacquered pillars enters from the
// right. The viewer passes under a twisted rice straw rope and lanterns.
static void spiral(P c,float r,float turn,float w,U col){
    P prev=c;
    for(int i=0;i<=36;i++){
        float a=turn*i/36.f*TAU,rr=r*i/36.f;
        P q=add(c,polar(rr,a));
        if(i)line(prev,q,w,col);
        prev=q;
    }
}
static void cloudBand(float x,float y,float w){
    // Lacquered cloud scrolls, picked out in gold leaf.
    U gold=RGBA(0xe2a74c,.85f),dark=RGBA(0x5a1a18,.7f);
    for(int i=0;i<4;i++){
        float cx=x+(i%2?.28f:-.28f)*w,cy=y+i*.55f*w;
        spiral(point(cx+1,cy-1),.26f*w,1.6f*(i%2?-1:1),2.6f,dark);
        spiral(point(cx,cy),.26f*w,1.6f*(i%2?-1:1),1.6f,gold);
        arc(point(cx,cy-.26f*w),point(x,cy+.1f*w),point(x+(i%2?-.28f:.28f)*w,cy+.55f*w-.26f*w),1.2f,1.2f,12,gold);
    }
}
static void pillar(float x,float side){
    U shadow=RGB(0x261726);
    rect(x-72,-1010,x+72,560,shadow);
    for(int i=-65;i<66;i++){
        float f=side*i/65.f;
        float amount=fmaxf(0,.82f-f*.38f-f*f*.66f);
        rect(x+i,-1010,x+i+1.01f,493,blend(0x471925,0xce381b,amount));
    }
    for(int i=0;i<148;i++){
        float u=randf(-64,64),y=randf(-1050,506);
        stroke(point(x+u,y),point(x+u+randf(-3,3),y+randf(21,234)),
               randf(.23f,2.1f),0,RGBA(rnd()<.42f?0x230f21:0xf08536,.21f));
    }
    for(int i=0;i<6;i++){
        float y=i<=2?301+8*i:-379+11*i;
        rect(x-74,y,x+74,y+8,shadow);
        rect(x-70,y,x+70,y+2,RGB(0xc37137));
        rect(x-35,y,x+6,y+2,RGB(GOLD));
    }
    cloudBand(x,-260,92);
    cloudBand(x,-30,92);
    for(int i=-1;i<=1;i+=2){
        rect(x-75,i==1?317:-651,x+75,i==1?414:-313,shadow);
        rect(x-61,i==1?317:-651,x+61,i==1?410:-319,RGB(0x372026));
        for(int j=-2;j<=2;j++){
            P p=point(x+j*24,i==1?363:-343);
            oval(p,5,5,RGB(0x110e1b));
            oval(from(p,-2,1),2,3,RGB(0xc78849));
        }
    }
}
static float glowBeat;
static void lantern(float x,float y,float a){
    P o=point(x,y);
    P u=point(cosf(a),sinf(a)),v=perp(u);
    U black=RGB(0x1d1720);
    P body=sub(o,mul(v,132));
    stroke(o,body,2,2,black);
    for(int i=0;i<7;i++){
        float r=.12f*i;
        ellipse(body,mul(u,143-r*64),mul(v,163-r*64),32,RGBA(0xff9a27,.03f+.03f*glowBeat));
    }
    for(int k=0;k<2;k++){
        P p=add(body,mul(v,k?78:-78));
        line(sub(p,mul(u,34)),add(p,mul(u,34)),21,black);
        line(sub(p,mul(u,32)),add(p,mul(u,32)),4,RGB(0xa87239));
        line(sub(p,mul(u,23)),add(p,mul(u,20)),2,RGB(0xfacc74));
    }
    ellipse(body,mul(u,57),mul(v,85),36,black);
    for(int j=0;j<20;j++){
        float f=j/20.f;
        U c=blend(0x9c1712,0xffac3c,powf(f,.78f));
        ellipse(body,mul(u,54-44*f),mul(v,82-27*f),32,c);
    }
    for(int i=-12;i<=12;i++){
        P p=add(body,mul(v,i*6));
        P q=mul(u,57*sqrtf(1-i*i*.00494f));
        line(sub(p,q),add(p,q),1.69f,RGBA(0x551b15,.67f));
    }
    P start=sub(body,mul(v,91));
    line(start,sub(start,mul(v,37)),4,black);
    oval(sub(start,mul(v,30)),6,6,RGB(GOLD));
    for(int i=0;i<9;i++){
        arc(sub(start,mul(v,38)),from(start,i-6,-65),from(start,i*2-4+a*100,-94-i),
            2,.8f,7,blend(0x81201c,0xcc3b1a,i/9.f));
    }
}
static void braid(float b){
    P prev=point(-600,345);
    for(int i=1;i<=252;i++){
        float x=-600+i*(1200.f/252);
        float y=257+.000245f*x*x;
        P p=point(x,y);
        line(prev,p,23,RGB(0x332024));
        P l=from(p,-5,-9),r=from(p,4,9);
        line(l,r,5,RGB(0x875738));
        line(l,r,1.58f,RGB(0xdead66));
        if((i%8)==0){
            P a=from(p,-3,-9);
            for(int j=0;j<6;j++){
                P end=from(a,-3+j*2+8*sinf(b*.37f+x),-randf(12,26));
                stroke(a,end,1.37f,0,RGB(0xc4914f));
            }
        }
        if((i%28)==0&&i<252){
            // A glass wind bell with a paper strip catching the draught.
            float sw=.22f*sinf(.9f*b+i*.37f);
            P top=from(p,0,-12),u=polar(1,-PI*.5f+sw),v=perp(u);
            P bell=add(top,mul(u,16));
            line(top,bell,1.2f,RGB(0x2a2224));
            for(int k=0;k<10;k++){
                float a=PI*k/10.f,c=PI*(k+1)/10.f;
                tri(bell,add(bell,add(mul(v,11*cosf(a)),mul(u,11*sinf(a)))),add(bell,add(mul(v,11*cosf(c)),mul(u,11*sinf(c)))),RGBA(0xcfe6ee,.72f));
            }
            line(sub(bell,mul(v,9)),add(bell,mul(v,9)),2.2f,RGBA(0xc0362a,.9f));
            oval(add(bell,mul(u,4)),2.5f,2.5f,RGBA(0x30566a,.8f));
            P clap=add(bell,mul(u,14));
            line(bell,clap,.8f,RGB(0x2a2224));
            float sw2=sw*1.8f+.1f*sinf(1.7f*b+i);
            P w=polar(1,-PI*.5f+sw2),wp=perp(w);
            quad(add(clap,mul(wp,5)),sub(clap,mul(wp,5)),add(sub(clap,mul(wp,5)),mul(w,34)),add(add(clap,mul(wp,5)),mul(w,34)),RGB(i%56?0xf6e3b5:0xd9473a));
        }
        if((i%28)==14){
            float a=.12f+sinf(.58f*b+i)*.3f;
            P u=point(cosf(a),sinf(a)),v=perp(u);
            P q=from(p,0,-12);
            for(int k=0;k<5;k++){
                P r=add(q,add(mul(u,k%2?-18:18),mul(v,-17)));
                quad(q,r,add(r,mul(u,13)),add(q,mul(u,13)),RGB(k%2?0xd4b499:0xfff0cc));
                q=r;
            }
        }
        prev=p;
    }
}
static void gateway(float b){
    if(b<44||b>=64)return;
    seed=4061;
    glowBeat=expf(-3*fmodf(b,2));
    float x=2.37f*(1.-smooth(44,52,b))+.105f-.024f*(b-52);
    float s=.00094f+.000027f*(b-48)+.00228f*smooth(54,64,b);
    float y=.045f+.019f*sinf(.19f*b)+.37f*smooth(57,64,b);
    U dark=RGB(0x281321);
    rect(-986,354,986,433,dark);
    rect(-986,366,986,426,RGB(0xb22a1f));
    rect(-986,415,986,422,RGB(0xe56e32));
    for(int i=-1;i<=1;i+=2){
        pillar(i*602,i);
        P a=point(0,535),c=point(i*1187,658);
        P mid=point(i*703,539);
        arc(a,mid,c,79,49,61,dark);
        arc(a,mid,c,56,36,61,RGB(0x98211c));
        arc(from(a,0,57),from(mid,0,52),from(c,0,11),19,11,61,RGB(0x180f1d));
        for(int j=0;j<4;j++){
            float x=i*(482+j*54);
            rect(x-8,426,x+8,550,dark);
        }
        rect(i*396,426,i*788,440,RGB(0xaa2f1e));
        lantern(i*434,367,.07f+.12f*sinf(b*.64f+i));
    }
    rect(-63,372,63,516,dark);
    rect(-54,381,54,524,RGB(0xb17640));
    rect(-51,384,51,524,RGB(0x13182a));
    for(int i=0;i<12;i++){
        P p=point(0,436);
        P v=polar(18,i*TAU/12);
        ellipse(add(p,v),v,mul(perp(v),.26f),11,RGB(GOLD));
    }
    braid(b);
    flush(2,-x/s,-y/s,16.f/(9*s),1.f/s);
}
