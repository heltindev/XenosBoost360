#ifndef XENOSAA_PLUGIN_POLICY_H
#define XENOSAA_PLUGIN_POLICY_H
#include "settings.h"
namespace xenosaa {
// One menu request per Guide opening. Native dialogs must not recursively reopen it.
class GuideGate {
    bool latched_;
public:
    GuideGate():latched_(false){}
    void reset(){latched_=false;}
    bool observe(bool openedByGuide,bool busy,bool enabled) {
        // A title-created modal can temporarily change the Guide-origin flag.
        // Keep the latch while our job is alive to avoid immediately reopening.
        if(busy)return false;
        if(!openedByGuide){latched_=false;return false;}
        if(latched_ || !enabled)return false;
        latched_=true;return true;
    }
};
enum PluginToast { NoPluginToast, LoadedToast, AaEnabledToast, AaDisabledToast, AaUnavailableToast };
inline PluginToast stateToast(Event event) {
    return event==EnabledToast?AaEnabledToast:event==DisabledToast?AaDisabledToast:
           event==UnsupportedToast?AaUnavailableToast:NoPluginToast;
}
inline const wchar_t* pluginToastText(PluginToast toast) {
    switch(toast) {
    case LoadedToast:return L"XenosAA plugin loaded. Game AA unavailable.";
    case AaEnabledToast:return L"XenosAA: Anti-aliasing active";
    case AaDisabledToast:return L"XenosAA: Anti-aliasing disabled";
    case AaUnavailableToast:return L"XenosAA: AA requested, but this game is unsupported";
    default:return L"";
    }
}
}
#endif
