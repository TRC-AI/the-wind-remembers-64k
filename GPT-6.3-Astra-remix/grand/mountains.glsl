layout(binding=3)uniform sampler2D island;
layout(binding=4)uniform sampler2D distant;
layout(binding=5)uniform sampler2D maple;
layout(binding=6)uniform sampler2D skiff;
layout(binding=9)uniform sampler2D storm;

// Clouds are low ribbons of ink over a split fountain sky gradient.
vec3 sky(vec2 p){
    float h=p.y-water;
    float m=S(.04,.89,h);
    vec3 lo=mix(vec3(1.,.945,.794),vec3(.986,.402,.19),dawn);
    vec3 hi=mix(vec3(.47,.697,.72),vec3(.204,.327,.489),dawn);
    lo=mix(lo,vec3(.486,.277,.295),night);
    hi=mix(hi,vec3(.031,.07,.155),night);
    vec3 paper=mix(lo,hi,m);
    // Clouds drift and slowly change shape.
    vec2 q=(p+vec2(.0065*rt+.048*travel,0))*vec2(1.7,8.);
    float clouds=fbm(q+fbm(q*1.6+vec2(.021*rt,.009*rt))+vec2(0,.004*rt));
    float glow=length(p-sun);
    float radius=.114+.067*high+.017*S(28.,45.,t)+.083*bridge-.038*dawn+.004*pulse(rt);
    float n=fbm(55.*p);
    float halo=radius/(glow+.001);
    paper+=vec3(.19,.168,.085)*min(1.6,halo)*(.45+dawn+.16*pulse(rt));
    paper=mix(paper,cream,.28*S(.51,.81,clouds)*(1.-night));
    paper=mix(paper,vec3(.79,.82,.86)*(.9+.12*clouds),winter*.55);
    // A faint rainbow stands over the lake once the shower has passed.
    float bow=S(46.5,49.,t)*(1.-S(54.,60.,t));
    float d=(length(p-vec2(.12,water-.4))-.98)/.045;
    if(bow>0.&&abs(d)<1.){
        vec3 hue=clamp(abs(fract((1.-d)*.375+vec3(1,.667,.333))*6.-3.)-1.,0.,1.);
        paper=mix(paper,paper*.55+hue*.6,bow*.46*(1.-d*d)*S(.0,.14,p.y-water)*(.55+.45*fbm(p*4.)));
    }
    // Hollow golden orbit around the sun
    float line=abs(glow-radius*1.17);
    paper=mix(paper,vec3(1,.808,.444),.88*(1.-S(.00032,.00145,line))*(.4+.6*n));
    if(night>.0){
        vec2 gal=p+.003*t;
        float dust=fbm(gal*3.+vec2(0,fbm(gal*4.)*2.7));
        paper+=high*vec3(.17,.14,.08)*S(.36,.86,dust);
        vec2 st=(p+vec2(.004,.001)*t)*90.;
        float star=S(.93,1.,hash(floor(st)))*S(.168,.001,length(fract(st)-.5));
        paper+=star*cream*night*(.66+.3*cos(t*1.3+st.y));
    }
    vec3 pigment=mix(vec3(.99,.158,.067),vec3(.949,.369,.084),sat(.64-3.*(p.y-sun.y)));
    pigment=mix(pigment,vec3(1.15,.975,.635),dawn);
    pigment=mix(pigment,vec3(1.09,.651,.233),night);
    pigment*=.959+.079*n;
    float wet=glow-radius+.0019*(n-.5);
    paper=mix(paper,pigment,1.-S(-.001,.001,wet));
    float shadow=length((p-sun)+vec2(.037,-.031)*(.6+night*.53));
    paper=mix(paper,hi*.77,night*S(.45,.94,night)*(1.-S(.0,.001,shadow-radius*.94)));
    paper+=night*gold*(.12*exp(-abs(wet)*34.)+.023/(abs(wet)+.1))*S(-.02,.1,p.x-sun.x+.062);
    // In totality the corona streams out of the dark disc.
    float ca=atan(p.y-sun.y,p.x-sun.x);
    float streak=fbm(vec2(ca*6.,.1*t))*.6+.4*fbm(vec2(ca*17.,t*.05+4.));
    float halo2=exp(-max(0.,glow-radius)*(9.-5.*streak))*S(radius*.98,radius*1.02,glow);
    paper+=high*night*vec3(1.,.83,.52)*halo2*S(.35,.75,streak)*(.55+.25*pulse(rt));
    // As totality ends a single bead of light flares on the rim.
    vec2 bead=sun+radius*vec2(cos(.6),sin(.6));
    float flare=S(89.,90.,t)*(1.-S(90.6,92.5,t));
    vec2 db=p-bead;
    float star=.002/(abs(db.x*db.y)*40.+.0004)+.012/(length(db)+.004);
    paper+=flare*vec3(1.,.95,.82)*min(star*.12,3.)*exp(-length(db)*3.);
    // Rays fan out of the morning sun through gaps in the cloud.
    vec2 ds=p-sun;
    float ang=atan(ds.y,ds.x);
    float rays=fbm(vec2(ang*9.,.25*t))*fbm(vec2(ang*23.,-.17*t+3.));
    float reach=exp(-1.7*length(ds))*S(radius,radius*1.6,length(ds));
    paper+=dawn*(1.-S(110.,122.,t)*.6)*vec3(1.,.78,.45)*S(.22,.5,rays)*reach*.36;
    // Moonlit veils of cloud slide past the eclipse.
    float veil=fbm(vec2(p.x*2.2+.02*t,p.y*5.)+fbm(p*3.1-.01*t));
    paper=mix(paper,vec3(.33,.3,.42),night*.32*S(.55,.8,veil)*S(.0,.3,length(ds)-radius));
    // Combed edge of a bank of cloud
    float haze=fbm((p+vec2(.005*rt+.075*travel,0))*vec2(2.4,28.)+11.+vec2(.012*rt,0));
    float edge=haze+.3*clouds+.1*n;
    vec3 lit=mix(cream,vec3(.963,.556,.321),dawn);
    lit=mix(lit,vec3(.813,.533,.419),night);
    paper=mix(paper,lit,S(.79,.84,edge)*(.55+.16*n)*(.99-.84*night));
    paper=mix(paper,vec3(1.,.808,.525),.47*S(.017,.0,abs(edge-.815))*(1.-.72*night));
    return paper;
}
float cliff(float x,float seed){
    return fbm(vec2(1.4*x,seed))+.19*fbm(vec2(10*x,seed+21.));
}
vec3 terrain(vec3 col,vec2 p){
    vec3 rock=mix(vec3(.09,.212,.267),vec3(.204,.15,.237),dawn);
    vec3 mist=mix(cream,vec3(1,.686,.41),dawn);
    mist=mix(mist,vec3(.262,.302,.476),night);
    rock=mix(rock,vec3(.017,.032,.087),night);
    vec2 uv=vec2(p.x,p.y-water);
    float fleck=fbm(uv*vec2(66,31));
    float blotch=fbm(uv*vec2(10,4));
    float h=uv.y;
    float wisp=fbm(uv*vec2(3.2,36)+vec2(-rt*.047,0));
    // A snow line pulled into the grooves of the cone.
    float x=uv.x+.39+.12*travel;
    float xx=abs(x/zoom);
    float summit=.512*zoom;
    float ridge=cliff(x*5.,19.);
    float slope=1.16*pow(max(0.,xx-.037),.84);
    float height=summit*exp(-slope*1.61)+.023*(ridge-.57);
    float edge=h-height;
    if(edge<.002){
        float r=x/(summit-h+.065);
        float vein=fbm(vec2(29.*r,5.*h)+blotch);
        float shade=fbm(vec2(7.*r,2.*h));
        float dry=vein*.42+fleck*.2+shade*.38;
        float lit=S(-.25,.84,r+.15*dry);
        float snow=S(.706-.42*winter,.727-.42*winter,h/summit+.59*(dry-.48)+.14*(lit-.5));
        vec3 face=mix(rock,vec3(.37,.516,.608),sat(.69*lit+.8*(dry-.45)));
        face=mix(face,mix(vec3(.657,.729,.77),cream,lit),snow);
        face*=.72+.48*dry;
        // Strata and gullies under the snow
        float strata=sin(h*170.+12.*vein+6.*fbm(vec2(r*12.,h*9.)));
        face*=1.-.08*S(.6,1.,strata)*(1.-snow);
        face=mix(face,face*.8,.5*S(.62,.78,fbm(vec2(r*48.,h*3.)))*(1.-snow*.7));
        float fade=.18+.67*S(.43,.11,h+.128*(wisp-.5));
        col=mix(col,mix(face,mist,fade),1.-S(-.001,.001,edge));
    }
    // Successive dry brush ridges cut through pockets of flat mist.
    for(int i=0;i<6;i++){
        float j=float(i);
        float f=j/5.;
        float u=p.x+travel*(.26+1.63*f);
        float v=u*(2.+j*.22)+11.*j;
        float rid=cliff(v,.11+j*1.61);
        float hill=.184-.054*j+.063*cos(u*5.+j*3.1);
        hill+=.072*sin(u*6.-j*2.7);
        float side=S(.12,.9,abs(u-.1+.22*sin(j)));
        float top=zoom*(hill+.22*(rid-.6)+side*(.12+.05*j)*sin(2.4*j+1.4)*(1.-.53*dawn));
        top+=.006*(fleck-.5);
        float dh=top-h;
        if(dh>-.002){
            float brush=fbm(vec2(v*7.+1.8*blotch,h*7.));
            float shading=.7*brush+.3*fleck;
            float fog=S(.25,.025,h+.20*(wisp-.5));
            float tint=.79-.156*j+.26*(shading-.5)+.1*(blotch-.4);
            tint+=.61*fog*(1.-tint)*(1.-.49*f);
            vec3 c=mix(rock,mist,sat(tint));
            c*=.93+.15*fleck-.07*exp(-90.*abs(dh));
            // Autumn colours the woods, winter lays snow on the ridges.
            c=mix(c,mix(vec3(.72,.3,.12),vec3(.86,.6,.22),blotch),fall*.62*S(.3,.7,brush)*(1.-fog));
            c=mix(c,vec3(.9,.92,.95),winter*.55*S(.45,.6,brush+.25*(1.-f)-.2*fog));
            col=mix(col,c,S(-.001,.001,dh));
        }
    }
    return mix(col,mist,.44*S(.11,.0,h+.075*(wisp-.5)));
}
void main(){
    season();
    vec2 p=(gl_FragCoord.xy/res-.5)*aspect;
    vec3 col=lay(sky(p),texture(storm,gl_FragCoord.xy/res));
    col=terrain(col,p);
    float cut=S(47.,49.,t)*(1.-S(62.,65.,t));
    float size=.88+.012*age+.52*cut;
    float x=.535-.008*age+.085*cut+.18*bridge-.55*drift;
    vec2 patchUV=vec2(p.x-x,p.y-water);
    vec2 q=patchUV/vec2(size,size*.5)+vec2(.5,.049);
    vec4 plate=texture(island,q);
    vec4 trees=texture(distant,vec2(p.x+travel+.87,p.y-water)*vec2(.91,2.73)+vec2(.5,.044));
    trees*=1.-S(-.48,-.32,p.x+travel+.92*(p.y-water));
    trees.rgb=mix(trees.rgb,vec3(.9,.92,.95)*trees.a,winter*.5*S(.4,.6,fbm(p*50.)));
    vec3 grove=lay(col,trees);
    col=mix(col,grove,.68*(1.-bridge));
    // The island through the year: cherries turn orange, then all is snow.
    float pink=S(.015,.06,plate.b-plate.g);
    plate.rgb=mix(plate.rgb,vec3(.86,.42,.14)*plate.a,fall*pink*.8);
    // Snow settles where nothing lies above: roofs, branches, rocks.
    float cap=0.;
    for(int k=1;k<4;k++)cap=max(cap,plate.a-texture(island,q+vec2(0,.0025*float(k))).a);
    plate.rgb=mix(plate.rgb,vec3(.93,.95,.98)*plate.a,winter*max(pink,S(.2,.6,cap)));
    col=lay(col,plate*(1.-S(.91,1.,bridge)));
    // After dusk the windows and stone lanterns of the island are lit.
    // The pagoda island, far off now, drifts out of the morning view.
    float far=dawn*(1.-S(118.,124.,t));
    if(far>0.){
        float ix=-.18-.36*1.67*S(91.,118.,t);
        vec4 isl=texture(island,vec2(p.x-ix,p.y-water+.004)/vec2(.34,.17)+vec2(.5,.049));
        vec3 hazeCol=mix(vec3(.93,.6,.42),vec3(.98,.78,.55),S(.0,.15,p.y-water));
        vec3 tint=mix(isl.rgb/max(isl.a,.001),hazeCol,.36);
        col=mix(col,tint,min(1.,isl.a*1.8)*far);
    }
    vec4 soft=textureLod(island,q,4.);
    float lit=S(.18,.32,plate.r-plate.b)*S(.5,.62,plate.g/(plate.a+.001))*plate.a;
    float bloom=S(.1,.3,soft.r-soft.b)*S(.35,.6,soft.g/(soft.a+.001))*soft.a;
    float evening=(S(58.,70.,t)+.5*winter)*(1.-S(.91,1.,bridge))*(1.-dawn);
    col+=evening*(vec3(1.,.72,.3)*lit*.9+vec3(1.,.55,.2)*bloom*.45);
    // Lamps of a village twinkle along the far shore.
    float sx=floor((p.x+travel*.6)*170.);
    float hv=hash(vec2(sx,3.));
    vec2 lp=vec2((sx+.5)/170.-travel*.6,water+.006+.02*hash(vec2(sx,9.)));
    float lamp=step(.72,hv)*exp(-dot(p-lp,p-lp)*2e5)*(.7+.3*sin(rt*3.+hv*50.));
    col+=S(58.,70.,t)*(1.-S(.6,.95,bridge))*(1.-dawn)*vec3(1.,.75,.38)*(lamp*1.4+.25*step(.72,hv)*exp(-length(p-lp)*120.));
    col=mix(col,vec3(.277,.284,.386),night*.22*S(.31,.1,p.y-water));
    // A passing shower greys the far hills and lowers the cloud.
    float squall=fbm(vec2(p.x*3.+.05*t,p.y*1.5)+vec2(.2*(p.y-p.x)*t*.01,0));
    col=mix(col,mix(vec3(.5,.55,.6),vec3(.3,.35,.41),squall),rain*(.34+.4*S(.0,.45,p.y-water))*(.7+.3*squall));
    // Lightning lights up the clouds and hills for a moment.
    float flash=0.;
    for(int k=0;k<4;k++){
        float a=t-(k==0?37.5:k==1?40.25:k==2?42.75:45.);
        if(a>0.)flash+=exp(-a*14.)+.7*exp(-abs(a-.22)*40.);
    }
    col+=min(flash,1.)*vec3(.26,.28,.36)*(.35+.65*S(-.05,.45,p.y-water));
    // Seasonal light: golden autumn, pale winter.
    col=mix(col,col*vec3(1.1,.94,.76)+vec3(.03,.015,0),fall*.55);
    col=mix(col,vec3(dot(col,vec3(.3,.59,.11)))*vec3(.9,.97,1.07)+.03,winter*.45);
    C=vec4(col,1);
}
