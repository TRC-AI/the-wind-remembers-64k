layout(location=0)uniform float rt;
out vec4 C;
#define S smoothstep
#define pi 3.14159265
const vec3 ink=vec3(.044,.075,.119), scarlet=vec3(.81,.125,.076),cream=vec3(.995,.94,.805),gold=vec3(1,.714,.35);
const vec2 res=vec2(1920,1080),aspect=vec2(1.7777778,1);
float sat(float v){return clamp(v,0.,1.);}
float sq(float v){return v*v;}
float hash(vec2 p){
    vec3 a=fract(vec3(p.xyx)*vec3(.1031,.103,.0973));
    a+=dot(a,a.yzx+33.33);
    return fract((a.x+a.y)*a.z);
}
float noise(vec2 p){
    vec2 i=floor(p),f=fract(p);
    vec2 u=f*f*(3.-2.*f);
    return mix(mix(hash(i),hash(i+vec2(1,0)),u.x),
               mix(hash(i+vec2(0,1)),hash(i+1.),u.x),u.y);
}
mat2 rot(float a){return mat2(cos(a),sin(a),-sin(a),cos(a));}
float fbm(vec2 p){
    float n=0.,a=.5;
    for(int i=0;i<6;i++){
        n+=a*noise(p);
        p=mat2(1.6,1.3,-1.3,1.6)*p+13.;
        a*=.5;
    }
    return n;
}
vec3 lay(vec3 paper,vec4 brush){return paper*(1.-brush.a)+brush.rgb;}
float pulse(float b){return exp(-4.*mod(b,4.));}
float t,yr,drift,fall,winter,spring,rain,age,night,dawn,water,zoom,travel,bridge,high;
vec2 sun;
void season(){
    // Story time slows to a halt at the lake (real beats 60-68), waits
    // while the seasons turn, and picks up again (92-100), 32 beats later.
    float a=clamp(rt-60.,0.,8.),c=clamp(rt-92.,0.,8.);
    t=rt-a*a/16.-clamp(rt-68.,0.,24.)-c+c*c/16.;
    yr=clamp((rt-64.)/32.,0.,1.);
    fall=S(.0,.1,yr)*(1.-S(.3,.4,yr));
    winter=S(.3,.42,yr)*(1.-S(.68,.84,yr));
    spring=S(.66,.8,yr);
    age=t-32.;
    rain=S(35.,38.5,t)*(1.-S(44.,47.5,t));
    night=S(61.,83.,t)*(1.-S(91.,96.,t));
    dawn=S(91.,97.,t);
    bridge=S(64.,80.,t);
    high=S(65.,81.,t)*(1.-S(89.,97.,t));
    float cut=S(47.,49.,t)*(1.-S(62.,65.,t));
    zoom=1.+.008*age+.28*cut-.42*bridge-.34*dawn;
    travel=.0046*age+.25*cut-.29*bridge;
    // The camera drifts slowly right through the seasons.
    drift=.24*S(58.,102.,rt);
    travel+=1.67*S(91.,118.,t)+drift;
    sun=vec2(-.024-.002*age,.15+.0032*age);
    sun+=vec2(.302,-.23)*bridge;
    sun+=vec2(.318,.014)*dawn;
    sun+=vec2(-.18,-.116)*S(110.,122.,t);
    sun+=vec2(-.105,-.095)*high;
    water=-.172-.001*age-.13*cut-.32*bridge+.29*dawn-.38*high;
}
