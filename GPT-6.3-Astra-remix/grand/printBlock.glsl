layout(binding=2)uniform sampler2D painting;
layout(binding=7)uniform sampler2D lettering;
layout(binding=9)uniform sampler2D soloist;
float box(vec2 p,vec2 size){
    p=abs(p)-size;
    return length(max(p,0))+min(0,max(p.x,p.y));
}
vec3 lastMark(vec3 c,vec2 p,vec3 paper,float grain,float tooth){
    float age=S(115.,121.,t);
    vec2 d=p-vec2(.0,.072);
    float water=fbm(vec2(p.x*3.,p.y*4.)+.36*tooth);
    float wipe=S(.07,.22,age*.94-abs(p.y-.34)*.84+.37*(water-.5));
    float keep=sat(1.-S(-.32,.08,p.y)*.87);
    vec3 hand=mix(paper,c,.023+.2*keep);
    hand=mix(hand,paper*.93,.24*S(.54,.65,water));
    c=mix(c,hand,wipe);
    // A quiet ink landscape seeps up beneath the title.
    float land=S(117.5,123.,t);
    for(int i=0;i<3;i++){
        float j=float(i);
        float x=p.x*(1.2+.7*j)+5.*j+.01*(t-118.)*(1.+j);
        float rn=1.-abs(2.*noise(vec2(x*2.3,j*7.))-1.);
        float h=-.12-.085*j+(.13-.02*j)*(.62*fbm(vec2(x*1.3,j*3.))+.38*rn*rn)-.06;
        if(i==0)h=max(h,-.03-.62*abs(p.x+.48)+.012*fbm(vec2(p.x*60.,2.)));
        float under=h-p.y;
        float reveal=S(.0,.35,land*1.5-.3*j-.25*abs(p.x+.1)-.15*(water-.5));
        float dry=fbm(vec2(p.x*24.,p.y*90.)+j*4.);
        c=mix(c,paper*(.97+.03*dry),.9*S(.0,.012,under)*reveal);
        float wash=S(.0,.002,under)*exp(-under*(10.-2.*j))*(.6+.6*dry);
        float rim=S(.0045,.0,abs(under))*(.5+.6*S(.3,.7,dry));
        c=mix(c,mix(paper,ink,.32+.25*j),sat(wash*(.65+.15*j)+rim)*reveal);
    }
    c=mix(c,ink*.95,bamboo(p,S(117.5,124.,t),-1.,11.)*.8*land);
    // Two cranes cross the empty sky in a few strokes.
    for(int i=0;i<2;i++){
        float fi=float(i);
        vec2 o=vec2(-.75+.07*(t-118.)+.09*fi,.33+.05*fi+.01*sin(t*.8+fi));
        vec2 b=(p-o)*vec2(1.,1.3)*(26.-6.*fi);
        float fl=.5*sin(t*3.+fi*2.);
        float wing=abs(b.y-(.55+fl)*abs(b.x)+.1*b.x*b.x)-.06;
        wing=max(wing,abs(b.x)-1.);
        float body=length(vec2(b.x*.35,b.y+.02))-.09;
        c=mix(c,ink*1.2,S(.03,-.02,min(wing,body))*land*S(116.,128.,t)*.85);
    }
    // Flakes of gold leaf drift down through the closing chord.
    for(int k=0;k<3;k++){
        vec2 g=p*vec2(14.+5.*float(k),9.+3.*float(k))+vec2(0,.7*(t-115.)*(.6+.2*float(k)));
        vec2 id=floor(g),f=fract(g)-.5;
        float h=hash(id+float(k)*17.);
        f=rot(t*.7+h*9.)*(f-.25*(vec2(hash(id+3.),hash(id+7.))-.5));
        float flake=S(.07,.04,max(abs(f.x)*.7,abs(f.y)*1.6))*step(.86,h);
        c=mix(c,mix(vec3(.72,.48,.15),gold,.5+.5*sin(t*4.+h*40.)),flake*land*.9);
    }
    float scale=1.+.037*S(118.,128.,t);
    vec2 q=d/scale;
    float radius=.106;
    float sun=length(q-vec2(-.239,.0));
    float rise=S(116.,120.,t);
    c=mix(c,scarlet,(1.-S(radius*rise-.003,radius*rise+.001,sun+tooth*.003))*rise);
    // The red seeps a little way into the paper fibres.
    c=mix(c,scarlet,rise*.28*exp(-max(0.,sun-radius*rise)*60.)*S(.5,.78,fbm(q*85.+3.*tooth))*S(radius*rise-.01,radius*rise+.003,sun));
    c=mix(c,gold,lineArt(sun-.123,.00072)*rise*.86);
    vec3 metal=mix(vec3(.707,.431,.091),gold,.74*water+.21*grain);
    float ring=lineArt(sun-.126,.00038);
    c=mix(c,metal,ring*rise);
    // Ink the five letters left to right with a frayed leading edge.
    vec2 st=(q+vec2(.008,0))/vec2(1.34,.335)+.5;
    float alpha=S(.0,.1,1.39*S(118.15,121.22,t)-.659-p.x+.12*(water-.54));
    vec4 mark=texture(lettering,st+.0019*(vec2(grain,tooth)-.5));
    c=lay(c,mark*alpha);
    // A red artist's seal with a crane picked out in paper.
    vec2 u=(q-vec2(.61,-.063)+.002*vec2(grain,tooth))*27.;
    float stamp=box(u,vec2(.76,.959))-.1;
    float frame=abs(stamp+.178)-.035;
    float wing=abs(u.y-.49*abs(u.x)+.05)-.079;
    wing=max(wing,abs(u.x)-.56);
    float neck=abs(u.x+.15*sin(u.y*4.))-.061;
    neck=max(neck,abs(u.y)-.57);
    float seal=S(121.,121.44,t)*S(.05,-.03,stamp)*S(-.01,.04,min(frame,min(wing,neck)));
    c=mix(c,scarlet*.94,seal*(.89+.11*grain));
    return c;
}
void main(){
    season();
    vec2 uv=gl_FragCoord.xy/res;
    uv.y=1.-uv.y;
    vec2 top=uv;
    vec2 p=(uv-.5)*aspect;
    float n=hash(floor(uv*res));
    float grain=fbm(p*472.);
    float tooth=fbm(p*94.);
    uv+=vec2(grain-.5,tooth-.5)*vec2(.003,.004);
    vec3 c=texture(painting,uv).rgb;
    vec3 paper=mix(vec3(.948,.884,.746),vec3(1.,.989,.896),.26+.54*fbm(p*3.2));
    vec3 halo=.45*textureLod(painting,uv,3.).rgb+.35*textureLod(painting,uv,5.).rgb+.2*textureLod(painting,uv,7.).rgb;
    float lum=dot(halo,vec3(.3,.55,.15));
    c+=halo*S(.42,.9,lum)*(.06+.5*night+.22*dawn)*(1.-S(114.,118.,t))*S(26.,31.,t);
    if(t<36.)c=firstMark(c,p,paper,grain,tooth);
    if(t>115.)c=lastMark(c,p,paper,grain,tooth);
    // The last crane flies above the print and lands on the title.
    if(t>112.)c=lay(c,texture(soloist,top));
    c*=.94+.123*tooth+.18*(grain-.5)+.058*(n-.5);
    c=mix(c,cream,.041);
    c*=1.02-.11*dot(p,p);
    c*=1.-S(125.1,127.95,t);
    C=vec4(c,1);
}
