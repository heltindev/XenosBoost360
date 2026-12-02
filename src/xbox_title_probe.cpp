// Experimental Xbox 360 adapter; compile-only until tested on real hardware.
#include <xtl.h>
#include "diagnostics.h"
namespace xenosboost360 {
typedef DWORD (WINAPI *CurrentTitleIdFn)();
static CurrentTitleIdFn resolveTitleId() {
    HMODULE xam = GetModuleHandleA("xam.xex");
    if (!xam) return 0;
    return reinterpret_cast<CurrentTitleIdFn>(
        GetProcAddress(xam, reinterpret_cast<LPCSTR>(463)));
}
// Invoke only from a serialized diagnostics worker after the target
// kernel and ordinal ABI have been validated. No hooks or patches.
bool pollXboxTitle(Diagnostics& log, bool kernelValidated,
                   bool requested, Status status) {
    if (!kernelValidated) return false;
    CurrentTitleIdFn probe = resolveTitleId();
    if (!probe) return false;
    return log.observe(GetTickCount(), probe(), requested, status);
}
}
