// Sumi-e bamboo: jointed stalks and blades of leaf grow out of the paper.
float bamboo(vec2 p,float grow,float side,float seed){
    float ink2=0.;
    for(int i=0;i<4;i++){
        float fi=float(i);
        float h0=hash(vec2(fi,seed));
        float x0=side*(.6+.09*fi+.03*h0);
        float lean=side*(.05+.04*h0);
        float top=-.55+(1.25+.2*h0)*S(fi*.12,fi*.12+.7,grow);
        float y=p.y;
        // Wind: irregular gusts bend the stalk a little.
        float gust=.55*sin(t*.53+fi*1.7+seed)+.3*sin(t*1.31+fi*.6+seed*2.)+.6*(noise(vec2(t*.37,fi*3.+seed))-.5);
        float x=x0+lean*(y+.5)*(y+.5)+.011*gust*(y+.55)*(y+.55);
        float w=.011+.006*h0-.003*fi;
        float d=abs(p.x-x);
        float seg=fract((y+.5+.05*fi)/(.13+.02*h0));
        float node=S(.03,.0,seg)+S(.97,1.,seg);
        float dry=fbm(vec2(p.y*40.,p.x*400.+fi*9.));
        float stalk=S(w,w*.8,d)*step(y,top)*(1.-.75*node)*(.65+.35*dry)*(.55+.3*fi/3.);
        stalk+=S(w*1.6,w,d)*node*step(y,top)*.9;
        ink2=max(ink2,stalk);
        for(int k=0;k<3;k++){
            float ny=-.25+.2*float(k)+.07*fi;
            if(ny>top-.02)continue;
            vec2 base=vec2(x0+lean*(ny+.5)*(ny+.5)+.011*gust*(ny+.55)*(ny+.55),ny);
            for(int l=0;l<4;l++){
                float h=hash(vec2(fi*7.+float(k),float(l)+seed));
                float a=-side*(.3+.5*h)+(float(l)-1.5)*.45-.6*S(.5,1.,float(l)/3.)*side+pi*.5*(1.-side)*0.-.55;
                if(side<0.)a=pi-a;
                // Leaves flutter more than the stalks, each at its own pace.
                a+=(.045+.035*h)*sin(t*(1.7+1.1*h)+h*19.)*(.7+.5*abs(gust))+.06*gust*side;
                float L=(.07+.05*h)*S(.0,.25,grow-fi*.12-.2-.1*float(k));
                vec2 v=rot(a)*(p-base);
                float u=v.x/max(L,1e-4);
                float wd=L*.13*pow(sin(pi*min(1.,max(0.,u))),.7)*(1.-.35*u);
                float blade=S(wd,wd*.6,abs(v.y-.08*L*u*u))*step(0.,u)*step(u,1.);
                ink2=max(ink2,blade*(.75+.25*dry));
            }
        }
    }
    return ink2;
}
// A broad calligraphic stroke. Fibres of the brush part and leave dry
// channels. Pockets of water transport the pigment along the paper grain.
float enso(vec2 q,float begin,float duration,float offset,float width,float decay,float rough){
    float angle=mod(offset-atan(q.y,q.x),2.*pi);
    float progress=angle/(2.*pi);
    float along=S(0.,1.,(t-begin)/duration);
    float r=length(q)-.34+.023*sin(angle*1.6)+.012*cos(angle*3.1);
    float drag=noise(vec2(r*615.,angle*1.7));
    float hair=fbm(vec2(527.*r,angle*1.38));
    float paint=fbm(q*27.);
    float f=width*(1.08-progress*decay)*(.82+.21*sin(angle-.94));
    float edge=f-abs(r)+.02*(paint-.44)+rough*(hair-.54);
    float end=along-progress+.028*(drag-.5)+.07*(hair-.5);
    float alpha=S(-.012,.003,edge)*S(-.02,.0,end)*S(.0,.012,progress);
    alpha*=S(-.005,.003,.98-progress);
    return alpha*S(begin,begin+.77,t)*(.47+.5*S(.16,.62,hair));
}
float lineArt(float d,float w){return 1.-S(w,w+.0012,abs(d));}
vec3 firstMark(vec3 picture,vec2 p,vec3 paper,float grain,float tooth){
    // Pull back from the first bead. Later, the composition pivots around
    // this same bead to uncover the red sun and reflected lake.
    float turn=S(.0,24.,t);
    vec2 center=vec2(-.024,.15)*S(21.,29.,t);
    vec2 q=rot(-.47*turn)*(p-center);
    q=rot(.47*turn)*((q*(.42+.58*turn))+vec2(-.324,.102)*(1.-turn));
    vec2 flow=q*4;
    float soak=1.-exp(-.38*t);
    vec2 grainflow=vec2(fbm(flow*1.6+.1*t),fbm(flow*1.6-.071*t+18.))-.5;
    vec2 drag=vec2(fbm(flow*2.7+grainflow*3.),fbm(flow*2.3-grainflow*3.))-.5;
    vec2 bleed=drag*.044+grainflow*.084+vec2(grain,tooth)*.003-.0015;
    float fibre=fbm(76.*(q+bleed));
    float drying=S(10.,23.,t);
    vec2 wet=q+bleed*soak*(1.-.84*drying);
    float tendril=fbm((wet+grainflow*.03)*53.+2.7*drag);
    float stain=fbm(55.*(wet-.57*bleed)+tendril);
    wet+=.066*(stain-.53)*normalize(vec2(stain-.41,tendril-.48))*(1.-drying)*soak;
    float radius=length(wet);
    float depth=0.,red=0.,gild=0.,ripple=0.;
    const float notes[16]=float[16](0,3,5,6,8,11,12,14.5,16,19,21,22,24,27,28,29.5);
    for(int i=0;i<16;i++){
        float f=float(i);
        float age=t-notes[i];
        if(age<0.)break;
        float angle=2.837-f*.432;
        if(i==2)angle=3.46;
        if(i==3)angle=3.94;
        vec2 axis=vec2(cos(angle),sin(angle));
        vec2 pos=axis*(.34+.035*sin(f*1.4));
        float r=.023+.046*hash(vec2(f,91.));
        if(i==0){r=.079;pos=vec2(-.324,.102);}
        if(i==4){pos=vec2(0);r=.107;}
        float pull=1.-exp(-age*1.95);
        float swell=1.-exp(-age*.25);
        if(i<=3)r*=1.-.46*drying;
        float mark=length(wet-pos);
        float edge=(.19+.45*pull+.75*swell)-mark/r;
        float wash=(.41+.34*pull+.82*swell)-length(q+bleed*1.66-pos)/r;
        float pigment=.17*S(-.3,.15,wash)+.65*S(-.02,.05,edge)+.24*S(-.06,.4,edge);
        float fringe=(.19+.45*pull+.95*swell)-length(q+bleed*1.14-pos)/r;
        pigment+=.28*S(-.15,.2,fringe)*S(.34,.72,tendril);
        pigment+=.21*S(-.32,.11,fringe)*S(.047,.01,abs(stain-.47));
        pigment+=.09*S(-.38,.21,fringe)*fibre;
        pigment+=.28*lineArt(wash*r,.001)*swell;
        pigment*=.91+.14*fibre;
        if(i==4||i==11||i==13)red+=pigment;
        else depth+=pigment;
        float pool=length(q-pos);
        float circle=pool-.158*sqrt(age);
        ripple+=lineArt(circle,.00058)*exp(-age*.36);
        ripple+=lineArt(circle+.012,.00014)*exp(-age*.51);
        // Stray particles from the brush
        for(int k=0;k<14;k++){
            vec2 id=vec2(i,k);
            float s=hash(id+33.);
            vec2 a=rot(63.*hash(id.yx+9.))*axis;
            vec2 o=pos+a*r*(1.1+2.7*s)*(.39+.61*pull);
            float splat=length(q+bleed*.098-o);
            float size=r*(.009+.132*pow(hash(id+1.),2.));
            float alpha=S(size+.0008,size-.0008,splat)*pull;
            if(k==0||k==5||k==9)gild+=alpha;
            else depth+=alpha;
        }
    }
    vec3 coal=mix(ink,vec3(.01,.014,.025),S(.46,1.34,depth));
    vec3 c=mix(paper,coal,sat(depth));
    c=mix(c,scarlet,sat(red));
    vec2 v=q+bleed*(.048+.34*(1.-drying));
    float sweep=enso(v,6.,15.,2.85,.074,.86,.072);
    float echo=enso(v*1.18,13.,11.,-2.13,.027,.91,.032);
    float broad=enso(v*.893,14.,8.,.61,.045,.93,.051);
    float trail=enso(v*.856,14.5,9.,.43,.008,.91,.012);
    c=mix(c,ink*.6,sat(sweep+echo*.84));
    c=mix(c,vec3(.606,.061,.027),broad*.86);
    c=mix(c,ink*.7,sat(.78*sweep+.54*echo));
    c=mix(c,scarlet,S(.128,.11,length(v))*S(12.,18.,t));
    float bristle=sin(49.*radius+4.*fibre+10.*drag.x);
    c=mix(c,ink,.18*S(.09,.0,abs(bristle))*(1.-drying)*sat(depth+red));
    // Burnished arcs and broken leaf.
    vec3 metal=vec3(.837,.542,.18)+vec3(.26,.26,.23)*S(.32,.68,fibre);
    float crest=length(v);
    float circle=lineArt(crest-.207,.00074)+lineArt(crest-.217,.00018);
    float ring=lineArt(crest-.434,.001)+lineArt(crest-.44,.00016);
    c=mix(c,metal,sat(trail+gild+.76*ripple+.67*(circle+ring)*S(15.,20.,t)));
    c=mix(c,metal,.57*S(.59,.87,tooth+grain*.19)*S(.19,.42,crest)*sat(depth+echo));
    // Loose grains of pigment are drawn in to the circle and settle on it.
    float th=atan(q.y,q.x)+pi,rho=length(q);
    for(int k=0;k<3;k++){
        float n=48.+31.*float(k);
        float cell=floor(th*n/(2.*pi));
        float h1=hash(vec2(cell,float(k))),h2=hash(vec2(float(k),cell+7.));
        float pull=S(1.+7.*h1,9.+11.*h2,t);
        float r=mix(.06+.95*h2,.44+.012*(h1-.5),pull);
        float a=(cell+.5+.35*(h1-.5)*(1.-pull))*2.*pi/n+.35*(1.-pull)*sin(t*.4+h1*9.);
        vec2 at=vec2(cos(a-pi),sin(a-pi))*r;
        float size=.002+.004*h1*h1+.002*(1.-pull);
        float g=S(size,size*.4,length(q-at))*S(.0,1.5,t-h2*3.)*(1.-.6*S(19.,26.,t));
        c=mix(c,h1>.8?metal:ink*.8,g*(h1>.8?.9:.75));
    }
    // Bamboo rises at both edges as the circle closes.
    float bam=max(bamboo(p,S(7.,22.,t),-1.,3.),.8*bamboo(p*vec2(1,1)+vec2(.02,.04),S(10.,24.,t),1.,7.));
    c=mix(c,ink*.9,bam*.85*(1.-S(25.,31.,t)));
    // The disk becomes the sun. Water breaks through the dried brush.
    float wake=S(23.,35.,t);
    float mask=1.38*wake-.056+(.23*fbm(5.*p+bleed*6.)-.106)+.31*bleed.x;
    float flood=mask-length(q)*(.84+.31*(tooth-.5));
    float show=S(-.061,.012,flood)*S(23.,27.,t);
    c=mix(c,ink,.5*S(.08,.001,abs(flood))*S(24.,28.,t));
    c=mix(c,picture,show);
    return c;
}
