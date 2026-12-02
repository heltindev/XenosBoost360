#include "../src/menu_probe_policy.h"
#include <cassert>
#include <cstdio>
using namespace xenosboost360;
int main(){
    MenuProbeGate g;
    assert(!g.observe(42,true,true)); // already open at start
    assert(!g.observe(42,false,false));
    assert(!g.observe(42,false,false));
    assert(!g.observe(42,true,true));
    assert(g.observe(42,false,false));
    assert(!g.observe(42,true,true));
    assert(!g.observe(42,false,false));
    MenuProbeGate stale;
    assert(!stale.observe(7,false,false));
    assert(!stale.observe(7,false,false));
    assert(!stale.observe(7,false,false));
    assert(!stale.observe(7,true,true));
    assert(!stale.observe(8,false,false));
    assert(!stale.observe(8,false,false));
    MenuProbeGate modal;
    assert(!modal.observe(1,false,false));assert(!modal.observe(1,false,false));assert(!modal.observe(1,false,false));
    assert(!modal.observe(1,true,false));assert(!modal.observe(1,false,false));
    assert(menuConfirmed(0,0));assert(!menuConfirmed(0,1));assert(!menuConfirmed(1223,0));assert(!menuConfirmed(0,0xFFFFFFFF));
    ControllerMenuGate chord;
    for(int i=0;i<3;++i)assert(!chord.observe(true,ChordMask));
    assert(!chord.observe(true,0)); // too short
    for(int i=0;i<4;++i)assert(!chord.observe(true,ChordMask));
    assert(chord.observe(true,0));assert(!chord.observe(true,0));
    for(int i=0;i<4;++i)assert(!chord.observe(true,ChordMask));
    assert(!chord.observe(false,0));assert(!chord.observe(true,0));
    assert(localProfile(1));assert(localProfile(2));assert(!localProfile(0));
    puts("Guide, offline controller chord, cancellation and local profile policy tests passed");
    return 0;
}
