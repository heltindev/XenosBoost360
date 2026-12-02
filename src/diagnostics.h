#ifndef XENOSBOOST360_DIAGNOSTICS_H
#define XENOSBOOST360_DIAGNOSTICS_H
#include <stdio.h>
#include "settings.h"

namespace xenosboost360 {
// Single worker owns this object. Never perform file I/O in the GPU hook.
class Diagnostics {
    const char* path_;
    const char* previous_;
    bool seen_;
    unsigned long title_, start_, last_, sequence_;
    int status_, requested_;
    static const char* label(Status s) {
        switch(s) {
        case Disabled: return "disabled";
        case Pending: return "pending";
        case Active: return "active";
        case Unsupported: return "unsupported";
        default: return "unknown";
        }
    }
    bool write(unsigned long now, const char* event, unsigned long id,
               unsigned long elapsed, int requested, const char* status,
               unsigned long frames, unsigned long windowMs, long gpuUs,
               unsigned long error) {
        FILE* f = fopen(path_, "ab+");
        if (!f) return false;
        if (fseek(f, 0, SEEK_END) != 0) { fclose(f); return false; }
        long size = ftell(f);
        if (size < 0) { fclose(f); return false; }
        if (size >= 1024L * 1024L) {
            if (fclose(f) != 0) return false;
            remove(previous_);
            if (rename(path_, previous_) != 0) return false;
            f = fopen(path_, "ab");
            if (!f) return false;
        }
        int n = fprintf(f, "tick_ms=%lu seq=%lu event=%s title_id=%08lX session_ms=%lu requested=%d status=%s frames=%lu window_ms=%lu gpu_us=%ld error=%08lX\n",
            now, sequence_++, event, id, elapsed, requested, status, frames,
            windowMs, gpuUs, error);
        int flushed = fflush(f);
        int closed = fclose(f);
        return n >= 0 && flushed == 0 && closed == 0;
    }
public:
    // Paths must be distinct, stable, and owned by the caller.
    Diagnostics(const char* path, const char* previous)
        : path_(path), previous_(previous), seen_(false), title_(0), start_(0),
          last_(0), sequence_(0), status_(-1), requested_(-1) {}
    bool boot(unsigned long now) {
        return write(now,"boot",0,0,-1,"unobserved",0,0,-1,0);
    }
    // Tick values must be unsigned 32-bit millisecond counters on Xbox 360.
    // A zero ID is retained as unknown; do not invent a game name.
    // Frames/windowMs = 0 and gpuUs = -1 mean metrics are unavailable.
    bool observe(unsigned long now, unsigned long id, bool requested, Status status,
                 unsigned long frames=0, unsigned long windowMs=0, long gpuUs=-1) {
        bool ok = true;
        if (!seen_ || id != title_) {
            if (seen_) ok = write(now,"title_end",title_,now-start_,requested_,
                                  label(static_cast<Status>(status_)),0,0,-1,0);
            title_=id; start_=now; last_=now; seen_=true;
            status_=status; requested_=requested;
            return write(now,"title_observed",id,0,requested,label(status),0,0,-1,0) && ok;
        }
        if (status_ != status || requested_ != static_cast<int>(requested)) {
            status_=status; requested_=requested;
            ok = write(now,"state_changed",id,now-start_,requested,label(status),0,0,-1,0);
        }
        if (now-last_ >= 5000UL) {
            last_=now;
            ok = write(now,"heartbeat",id,now-start_,requested,label(status),
                       frames,windowMs,gpuUs,0) && ok;
        }
        return ok;
    }
    bool error(unsigned long now, unsigned long code) {
        return write(now,"error",title_,seen_?now-start_:0,requested_,
                     seen_?label(static_cast<Status>(status_)):"unobserved",0,0,-1,code);
    }
    bool finish(unsigned long now) {
        if (!seen_) return true;
        bool ok=write(now,"title_end",title_,now-start_,requested_,
                      label(static_cast<Status>(status_)),0,0,-1,0);
        seen_=false; return ok;
    }
};
}
#endif
