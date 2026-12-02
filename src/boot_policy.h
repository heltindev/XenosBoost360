#ifndef XENOSBOOST360_BOOT_POLICY_H
#define XENOSBOOST360_BOOT_POLICY_H
namespace xenosboost360 {
enum { BootDelayMs=10000, RetryDelayMs=5000, MaxStorageAttempts=3, CheckpointDelayMs=15000, MaxLogBytes=131072 };
inline const char* bootFolder(unsigned i) {
    static const char* const paths[]={
        "Hdd1:\\APLICATIVOS\\XenosBoost360",
        "Hdd:\\APLICATIVOS\\XenosBoost360",
        "XB360Hdd:\\APLICATIVOS\\XenosBoost360",
        "Usb0:\\APLICATIVOS\\XenosBoost360",
        "Usb1:\\APLICATIVOS\\XenosBoost360",
        "Usb:\\APLICATIVOS\\XenosBoost360"
    };
    return i<sizeof(paths)/sizeof(paths[0])?paths[i]:0;
}
inline bool canAppendBootLog(unsigned long size,unsigned long count) {
    return size<=MaxLogBytes && count<=MaxLogBytes-size;
}
}
#endif
