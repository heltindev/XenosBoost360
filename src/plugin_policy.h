#ifndef XENOSBOOST360_PLUGIN_POLICY_H
#define XENOSBOOST360_PLUGIN_POLICY_H
#include "settings.h"
namespace xenosboost360 {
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
    case LoadedToast:return L"XenosBoost360 loaded. Game AA/FPS patches unavailable.";
    case AaEnabledToast:return L"XenosBoost360: Anti-aliasing active";
    case AaDisabledToast:return L"XenosBoost360: Anti-aliasing disabled";
    case AaUnavailableToast:return L"XenosBoost360: AA requested, but this game is unsupported";
    default:return L"";
    }
}
}
#endif
