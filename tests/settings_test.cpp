#include "../src/settings.h"
#include <cassert>
#include <cstdio>
using namespace xenosboost360;
int main() {
    State s;
    assert(s.status() == Disabled);
    Settings cfg;
    cfg.enabled = true;
    s.request(cfg);
    assert(s.status() == Pending);
    assert(s.confirm(true, false) == NoEvent);
    assert(s.confirm(true, true) == EnabledToast);
    assert(s.status() == Active);
    assert(s.confirm(true, true) == NoEvent);
    cfg.enabled = false;
    s.request(cfg);
    assert(s.status() == Pending);
    assert(s.confirm(true, false) == DisabledToast);
    cfg.enabled = true;
    s.request(cfg);
    assert(s.confirm(false, false) == UnsupportedToast);
    assert(s.confirm(false, false) == NoEvent);
    cfg.notifications = false;
    s.request(cfg);
    assert(s.confirm(true, true) == NoEvent);
    assert(s.status() == Active);
    std::puts("Settings tests passed");
    return 0;
}
