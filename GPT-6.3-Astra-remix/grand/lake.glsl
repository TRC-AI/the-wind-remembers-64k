layout(binding=1)uniform sampler2D view;
layout(binding=5)uniform sampler2D maple;
layout(binding=6)uniform sampler2D skiff;
void main(){
    season();
    vec2 p=(gl_FragCoord.xy/res-.5)*aspect;
    float h=water-p.y;
    if(h>0.){
        float y=h+.025;
        // Ripples belong to the water: they slide with the camera, near
        // water faster than far water (same rate as the lotus pads).
        float u=sqrt(clamp((h-.012)/.34,0.,1.));
        vec2 uv=vec2(p.x+travel*(.35+1.9*u),y)*vec2(8.,131.);
        float nx=fbm(uv+vec2(.38*rt,-.58*rt));
        float n=fbm(uv*vec2(2.,2.7)-rt*.55+nx);
        // The lake freezes in winter; in spring the ice breaks into floes.
        float floe=fbm(vec2(p.x+travel*(.35+1.9*u),h)*vec2(6.,30.)+7.);
        float ice=S(-.02,.02,S(.33,.46,yr)-1.25*S(.66,.84,yr)+.2-(1.-floe)*.8);
        vec2 o=p;
        p.y=water+h*.77+(.83*y*(nx-.5)+.31*y*(n-.5))*(1.-.85*ice);
        p.x+=.12*y*(n-.5)*(1.-.85*ice);
        vec3 c=texture(view,p/aspect+.5).rgb;
        c=mix(c,mix(vec3(.247,.469,.487),ink,night),.28+.61*h);
        c+=cream*(.11+.34*S(.7,.82,n))*S(.46,.79,nx);
        // Cat's paws of wind darken the surface as they pass.
        float paw=fbm(vec2(p.x*3.-.09*rt,h*14.)+vec2(.3*sin(.1*rt),0));
        c*=1.-.13*S(.55,.75,paw)*(1.-night*.5);
        float gleam=abs(p.x-sun.x)+.31*(.5-n);
        c+=gold*S(.177,.024,gleam)*S(.51,.68,nx);
        // Ice belongs to the lake: its cracks slide with the water.
        float wx=o.x+travel*(.35+1.9*u);
        float crack=abs(fbm(vec2(wx,h)*vec2(9.,30.)+3.)-.5);
        vec3 frost=vec3(.8,.86,.9)*(.9+.14*fbm(vec2(wx*30.,h*90.)))*(1.-.22*S(.025,.0,crack));
        // Gusts chase spindrift across the ice.
        frost+=winter*.13*S(.58,.85,fbm(vec2(wx*2.5-rt*.55,h*55.+.3*sin(rt*.4))))*(.6+.4*sin(rt*.9+wx*3.));
        c=mix(c,frost,ice*.93);
        // Sparkles dance on the sun path to the beat.
        vec2 sg=vec2(p.x*90.,h*400.);
        float sh=hash(floor(sg)+floor(rt*2.));
        float spark=step(.93,sh)*S(.5,.1,length(fract(sg)-.5))*S(.12,.02,gleam);
        c+=vec3(1.,.95,.8)*spark*(.4+.6*dawn+night*.3)*(.5+.5*pulse(rt*2.));
        C=vec4(c,1);
        // Raindrops print rings in the water.
        if(rain>0.){
            vec2 orig0=(gl_FragCoord.xy/res-.5)*aspect;
            vec2 g=vec2(orig0.x*(14.+40.*h),h*(70.+150.*h));
            for(int k=0;k<2;k++){
                vec2 id=floor(g+.5*float(k)),f=fract(g+.5*float(k))-.5;
                float r0=hash(id+float(k)*31.);
                float ph=fract(t*.9+r0*7.);
                float ring=abs(length(f*vec2(1.,1.))-ph*.45);
                C.rgb=mix(C.rgb,cream,rain*.5*(1.-ph)*S(.05,.0,ring)*step(.35,r0));
            }
        }
    }else C=texture(view,p/aspect+.5);
    vec2 orig=(gl_FragCoord.xy/res-.5)*aspect;
    vec2 b=orig-vec2(-.37+.018*age-.9*drift,water-.059-.033*sin(.062*age));
    b.y+=.0015*sin(rt*1.3);
    float size=.212+.0013*age;
    float side=b.y;
    if(t>28.&&t<71.){
        // Drum strikes send narrow rings through the reflection.
        float a=mod(rt,2.);
        for(int i=0;i<4;i++){
            float delay=a+2.*i;
            float radius=.106*sqrt(delay);
            vec2 q=vec2(b.x-.01+delay*.018,(b.y+.003)*6.);
            float edge=length(q)-radius;
            float echo=exp(-.56*delay)*S(.0,.08,delay);
            float wave=exp(-220.*abs(edge))+.43*exp(-208.*abs(edge+.014));
            C.rgb=mix(C.rgb,cream,.86*echo*wave*(1.-bridge)*(1.-winter));
        }
    }
    if(side<0.)b=vec2(b.x,-b.y+.036*fbm(119.*b+rt*.2));
    vec4 cutout=texture(skiff,b/vec2(size,size*.5)+vec2(.5,.05));
    C.rgb=lay(C.rgb,cutout*(1.-bridge)*(side>0.?1.:.42));
    vec2 u=(orig+vec2(.94+.009*age+.3*drift,-.043+.0015*age));
    u+=vec2(.009,.013)*sin(2.4*u.x+4.*u.y+.44*rt)*u.x;
    // The branch is near the camera: when it rises it sweeps out of frame.
    float rise=S(63.,75.,t);
    u+=vec2(.35,.75)*rise*rise;
    vec4 leaves=texture(maple,u*vec2(1.,1.5));
    // The branch through the year: leaves fall in autumn, snow lies on the
    // bare wood in winter, and in spring it flowers pink.
    vec3 lc=leaves.rgb/max(leaves.a,.001);
    float leaf=S(.12,.3,lc.r-lc.g),n2=fbm(u*60.);
    float gone=S(.0,.3,yr*1.4-.4*n2)*(1.-S(.66,.86,yr+.15*n2));
    vec4 wood=leaves*(1.-leaf);
    wood.rgb=mix(wood.rgb,vec3(.95,.96,.98)*wood.a,winter*.65*S(.42,.58,n2));
    leaves=wood+vec4(mix(lc,vec3(.97,.74,.82)+.08*n2,S(.6,.8,yr)),1)*leaves.a*leaf*(1.-gone);
    C.rgb=lay(C.rgb,leaves*(1.-S(.8,1.,rise)));
}
