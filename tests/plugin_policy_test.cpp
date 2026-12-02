#include "../src/plugin_policy.h"
#include <cassert>
#include <cwchar>
#include <cstdio>
#include <cstring>
using namespace xenosboost360;
int main() {
    TitleSession session;
    assert(session.observe(0x1234,true));unsigned long oldEpoch=session.epoch();
    assert(session.accepts(0x1234,oldEpoch));
    assert(!session.observe(0x1234,true));
    assert(session.observe(0x1234,false));assert(!session.accepts(0x1234,oldEpoch));
    assert(session.observe(0x1234,true));assert(!session.accepts(0x1234,oldEpoch));
    assert(session.accepts(0x1234,session.epoch()));
    assert(session.observe(0x5678,true));assert(!session.accepts(0x1234,session.epoch()));
    Settings defaults;
    assert(defaults.profile==OriginalProfile);
    assert(strcmp(gameProfileStatus(OriginalProfile),"unchanged")==0);
    assert(strcmp(gameProfileStatus(PerformanceProfile),"unsupported")==0);
    assert(strcmp(gameProfileStatus(QualityProfile),"unsupported")==0);
    assert(wcsstr(pluginToastText(LoadedToast),L"FPS patches unavailable")!=0);
    assert(isPlayableTitle(0x545408A7));
    assert(!isPlayableTitle(0));
    assert(!isPlayableTitle(0xFFFE07D1));
    assert(wcsstr(pluginToastText(TitleLoadedToast),L"activated for this title")!=0);
    assert(wcsstr(pluginToastText(TitleLoadedToast),L"patches unavailable")!=0);
    LaunchToastGate launch;
    launch.reset(0xFFFE07D1,true);assert(!launch.pending());
    launch.reset(0x545408A7,false);assert(!launch.pending());
    launch.reset(0x545408A7,true);
    assert(!launch.ready(false,true,false));
    assert(!launch.ready(true,false,false));
    assert(!launch.ready(true,true,true));
    assert(launch.ready(true,true,false));
    launch.attempted();assert(launch.pending());
    launch.attempted();assert(!launch.pending());
    launch.reset(0x545408A7,true);assert(launch.pending());
    launch.attempted();launch.submitted();assert(!launch.pending());
    launch.reset(0x1234,true);launch.suppress();assert(!launch.pending());
    assert(acceptGuidePress(true,true,true,false));
    assert(!acceptGuidePress(false,true,true,false));
    assert(!acceptGuidePress(true,false,true,false)); // Guide closed / B before dispatch
    assert(!acceptGuidePress(true,true,false,false));
    assert(!acceptGuidePress(true,true,true,true));
    assert(acceptMenuSelection(true,true,0,3));
    assert(!acceptMenuSelection(false,true,0,3)); // B / cancellation
    assert(!acceptMenuSelection(true,true,0xFFFFFFFF,3));
    assert(!acceptMenuSelection(true,false,0,3));
    assert(!acceptMenuSelection(true,true,3,3));
    GuideGate gate;
    assert(!gate.observe(false,false,true));
    assert(gate.observe(true,false,true));
    assert(!gate.observe(true,false,true));
    assert(!gate.observe(false,true,true)); // our modal changes the origin flag
    assert(!gate.observe(true,true,true));
    assert(!gate.observe(true,false,true)); // closing modal must not reopen it
    assert(!gate.observe(false,false,true));
    assert(gate.observe(true,false,true)); // a genuinely new Guide opening
    gate.reset();
    assert(!gate.observe(true,false,false));
    assert(!gate.observe(true,true,true));
    assert(gate.observe(true,false,true));
    State state;Settings cfg;
    assert(stateToast(state.confirm(false,false))==NoPluginToast);
    cfg.enabled=true;state.request(cfg);
    assert(state.status()==Pending);
    assert(stateToast(state.confirm(false,false))==AaUnavailableToast);
    assert(state.status()==Unsupported);
    assert(stateToast(state.confirm(false,false))==NoPluginToast);
    // Unsupported requests must never produce the "active" message.
    assert(wcsstr(pluginToastText(AaUnavailableToast),L"unsupported")!=0);
    cfg.notifications=false;state.request(cfg);
    assert(stateToast(state.confirm(false,false))==NoPluginToast);
    cfg.notifications=true;state.request(cfg);
    assert(stateToast(state.confirm(true,true))==AaEnabledToast);
    assert(state.status()==Active); // only possible with explicit renderer confirmation
    puts("Guide debounce and honest notification policy tests passed");
    return 0;
}
