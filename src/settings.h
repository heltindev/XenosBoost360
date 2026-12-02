#ifndef XENOSBOOST360_SETTINGS_H
#define XENOSBOOST360_SETTINGS_H

namespace xenosboost360 {
enum Quality { Low, Medium, High };
// Saved intent only. No verified game adapter is shipped yet.
enum GameProfile { OriginalProfile, PerformanceProfile, QualityProfile };
inline const char* gameProfileName(GameProfile profile) {
    return profile==PerformanceProfile?"Performance":profile==QualityProfile?"Quality":"Original";
}
inline const wchar_t* gameProfileLabel(GameProfile profile) {
    return profile==PerformanceProfile?L"Performance":profile==QualityProfile?L"Quality":L"Original";
}
inline const char* gameProfileStatus(GameProfile profile) {
    return profile==OriginalProfile?"unchanged":"unsupported";
}
enum Status { Disabled, Pending, Active, Unsupported };
enum Event { NoEvent, EnabledToast, DisabledToast, UnsupportedToast };

struct Settings {
    bool enabled;
    bool notifications;
    Quality quality;
    bool openOnGuide;
    bool startupNotification;
    GameProfile profile;
    bool readTemperatures;
    Settings() : enabled(false), notifications(true), quality(Medium),
                 openOnGuide(true), startupNotification(true), profile(OriginalProfile), readTemperatures(true) {}
};

// Single-owner state. Console adapter must serialize access.
class State {
    Settings requested_;
    Status status_;
    bool applied_;
public:
    State() : status_(Disabled), applied_(false) {}
    const Settings& requested() const { return requested_; }
    Status status() const { return status_; }
    void request(const Settings& next) {
        requested_ = next;
        if (!applied_ && next.enabled) status_ = Pending;
        else if (applied_ && !next.enabled) status_ = Pending;
        else status_ = applied_ ? Active : Disabled;
    }
    // Call only after a verified renderer reports its actual frame state.
    Event confirm(bool compatible, bool applied) {
        const Status previous = status_;
        const bool wasApplied = applied_;
        applied_ = compatible && applied;
        if (!requested_.enabled && !applied_) status_ = Disabled;
        else if (!compatible && requested_.enabled) status_ = Unsupported;
        else if (requested_.enabled != applied_) status_ = Pending;
        else status_ = applied_ ? Active : Disabled;
        if (!requested_.notifications) return NoEvent;
        if (wasApplied != applied_) return applied_ ? EnabledToast : DisabledToast;
        if (status_ == Unsupported && previous != Unsupported) return UnsupportedToast;
        return NoEvent;
    }
};
}
#endif
