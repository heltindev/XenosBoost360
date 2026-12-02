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
    puts("One-shot Guide trigger, stale title and cancellation policy tests passed");
    return 0;
}
