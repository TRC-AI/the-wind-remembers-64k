// The wind remembers
#include "player.h"
#include "grand.h"
#include "brush.c"
#include "garden.c"
#include "gate.c"
#include "flight.c"
#include "signature.c"
static U peaks,reflection,proof;
static void setup(void){
    peaks=pass(mountains);
    reflection=pass(lake);
    proof=pass(printBlock);
    texture(1,W,H,F16,0);
    texture(2,W,H,F16,1);
    texture(9,W,H,U8,0);
    brushSetup();
    paintGarden();
    signature();
}
static void frame(float r){
    // Real beats r; story beats b ease to a halt at the lake while the
    // seasons turn and pick up again 32 beats later (see paint.glsl).
    rb=r;
    seasonQ=fminf(1,fmaxf(0,(r-64)/32));
    float a=fminf(8,fmaxf(0,r-60)),c=fminf(8,fmaxf(0,r-92));
    float b=r-a*a/16-fminf(24,fmaxf(0,r-68))-c+c*c/16;
    // Lightning goes on its own layer, set between sky and hills.
    target(9);
    glClearColor(0,0,0,0);
    glClear(0x4000);
    lightning(b);
    if(count)flush(9,0,0,16.f/9,1);
    render(1,peaks,r);
    drawFlock(b);
    render(2,reflection,r);
    drawForeground(b);
    mip(2);
    render(0,proof,r);
}
