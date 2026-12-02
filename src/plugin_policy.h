#ifndef XENOSBOOST360_PLUGIN_POLICY_H
#define XENOSBOOST360_PLUGIN_POLICY_H
#include "settings.h"
namespace xenosboost360 {
// Token for a polling-observed title lifetime. A UI result from an earlier
// instance of the same Title ID must not write into the newly launched title.
class TitleSession {
    unsigned long title_,epoch_;bool initialized_,running_;
public:
    TitleSession():title_(0),epoch_(0),initialized_(false),running_(false){}
    bool observe(unsigned long title,bool running) {
        bool changed=!initialized_ || title!=title_ || running!=running_;
        if(changed)++epoch_;
        title_=title;running_=running;initialized_=true;return changed;
    }
    unsigned long epoch()const{return epoch_;}
    bool accepts(unsigned long title,unsigned long epoch)const {
        return initialized_ && running_ && title==title_ && epoch==epoch_;
    }
};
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
// Non-system title heuristic: excludes the dashboard and reserved FFFE title family.
// Homebrew with a game-like Title ID may also qualify; this is not a game database.
inline bool isPlayableTitle(unsigned long title) {
    return title!=0 && (title & 0xFFFF0000UL)!=0xFFFE0000UL;
}
// Worker-owned, one request per observed title lifetime; at most two attempts
// if a title-thread dispatch fails before the notification is submitted.
class LaunchToastGate {
    unsigned attempts_; bool pending_;
public:
    LaunchToastGate():attempts_(0),pending_(false){}
    void reset(unsigned long title,bool running) {
        attempts_=0;pending_=running && isPlayableTitle(title);
    }
    bool pending()const{return pending_ && attempts_<2;}
    bool ready(bool notifications,bool startup,bool uiBusy)const {
        return pending() && notifications && startup && !uiBusy;
    }
    void suppress(){pending_=false;}
    void attempted(){if(attempts_<2)++attempts_;}
    void submitted(){pending_=false;}
};
// Native message-box result policy: a cancellation (including B), invalid
// selection or stale title never dispatches an action or writes settings.
inline bool acceptGuidePress(bool sameSession,bool guideOpen,bool enabled,bool busy) {
    return sameSession && guideOpen && enabled && !busy;
}
inline bool acceptMenuSelection(bool success,bool sameSession,unsigned index,unsigned count) {
    return success && sameSession && index<count;
}
enum PluginToast { NoPluginToast, LoadedToast, AaEnabledToast, AaDisabledToast, AaUnavailableToast, TitleLoadedToast };
inline PluginToast stateToast(Event event) {
    return event==EnabledToast?AaEnabledToast:event==DisabledToast?AaDisabledToast:
           event==UnsupportedToast?AaUnavailableToast:NoPluginToast;
}
inline const wchar_t* pluginToastText(PluginToast toast) {
    switch(toast) {
    case LoadedToast:return L"XenosBoost360 loaded. Game AA/FPS patches unavailable.";
    case TitleLoadedToast:return L"XenosBoost360 activated for this title.\nGame AA/FPS patches unavailable.";
    case AaEnabledToast:return L"XenosBoost360: Anti-aliasing active";
    case AaDisabledToast:return L"XenosBoost360: Anti-aliasing disabled";
    case AaUnavailableToast:return L"XenosBoost360: AA requested, but this game is unsupported";
    default:return L"";
    }
}
}
#endif
