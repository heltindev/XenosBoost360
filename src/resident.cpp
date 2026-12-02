// Xbox 360 DashLaunch system DLL. Native Guide-triggered dialog, not a Guide XUI row.
// Game framebuffer processing is not implemented; never report game AA active.
#include <xtl.h>
#include <stdio.h>
#include <string.h>
#include "diagnostics.h"
#include "configuration.h"
#include "quality.h"
#include "plugin_policy.h"
#include "telemetry.h"
#include "diagnostic_report.h"
#include <xui.h>

struct ObjectString { USHORT length,maximum; PCHAR buffer; };
extern "C" {
DWORD XexGetModuleHandle(PCSTR name,PHANDLE handle);
DWORD XexGetProcedureAddress(HANDLE module,DWORD ordinal,PVOID* address);
DWORD ExCreateThread(PHANDLE handle,DWORD stack,LPDWORD id,PVOID startup,
                     LPTHREAD_START_ROUTINE entry,LPVOID param,DWORD flags);
VOID XapiThreadStartup(VOID (__cdecl* entry)(VOID*),VOID* param);
LONG KeWaitForSingleObject(PVOID object,DWORD reason,DWORD mode,BOOLEAN alertable,PLARGE_INTEGER timeout);
VOID ObDereferenceObject(PVOID object);
UCHAR KeGetCurrentProcessType(VOID);
LONG ObCreateSymbolicLink(ObjectString* link,ObjectString* device);
LONG KeDelayExecutionThread(CHAR mode,BOOL alertable,PLARGE_INTEGER interval);
}
// ExCreateThread flags are kernel flags, not Win32 CREATE_SUSPENDED (0x4).
static const DWORD ThreadSuspended=0x1,ThreadSystem=0x2,ThreadObject=0x80,ThreadTitle=0x100;
struct KernelVersion { WORD major,minor,build,qfe; };
struct ExecutionId { DWORD media,version,base,title; BYTE tail[8]; };
struct TitleInfo {
    wchar_t displayName[128];char name[384];xenosboost360::Temperatures temperatures;
    DWORD nameResult,width,height,availableRam,media,version,baseVersion;
    bool named,execution;
    TitleInfo():nameResult(ERROR_NOT_SUPPORTED),width(0),height(0),availableRam(0),
                media(0),version(0),baseVersion(0),named(false),execution(false) {
        wcscpy(displayName,L"Unknown");strcpy(name,"unknown");
    }
};
typedef DWORD (*TitleFn)();
typedef DWORD (*ExecutionFn)(ExecutionId**);
typedef DWORD (*LoaderFn)();
typedef BOOL (*BoolFn)();
typedef DWORD (*TitleNameFn)(DWORD,LPWSTR,PDWORD);
typedef VOID (*SmcFn)(PVOID,PVOID);
typedef VOID (WINAPI *NotifyFn)(DWORD,DWORD,ULONGLONG,const wchar_t*,void*);
static volatile LONG stopRequested=0;
static TitleFn currentTitle=0;static LoaderFn loaderState=0;
static BoolFn uiActive=0,guideInvoked=0;static NotifyFn queueNotify=0;
static char folder[128];
static char settingsPath[128];
static char titlesPath[128];
static char logPath[128];
static char oldPath[128];
static char metaPath[128];
static char metaOld[128];
static char reportPath[128];
static char runningPath[128];
static char pluginPath[128];
static char pluginOld[128];
static char faultPath[128];
static char faultOld[128];
static char disablePath[128];
static wchar_t reportDisplay[128];
static void selectStoragePaths(const char* root,const wchar_t* displayRoot) {
    sprintf(folder,"%s\\XenosBoost360",root);
    sprintf(settingsPath,"%s\\XenosBoost360.ini",folder);
    sprintf(titlesPath,"%s\\Titles",folder);
    sprintf(logPath,"%s\\XenosBoost360.log",folder);
    sprintf(oldPath,"%s\\XenosBoost360.previous.log",folder);
    sprintf(metaPath,"%s\\Titles.log",folder);
    sprintf(metaOld,"%s\\Titles.previous.log",folder);
    sprintf(reportPath,"%s\\Report.txt",folder);
    sprintf(runningPath,"%s\\Resident.running",folder);
    sprintf(pluginPath,"%s\\Plugin.log",folder);
    sprintf(pluginOld,"%s\\Plugin.previous.log",folder);
    sprintf(faultPath,"%s\\Fault.log",folder);
    sprintf(faultOld,"%s\\Fault.previous.log",folder);
    sprintf(disablePath,"%s\\XenosBoost360.disable",folder);
    swprintf(reportDisplay,L"%s/XenosBoost360/Report.txt",displayRoot);
}
static DWORD swapEntry=0,swapWords[4]={0};static bool swapReadable=false,swapMatches=false;
static void delay(DWORD ms) {
    LARGE_INTEGER interval;interval.QuadPart=-static_cast<LONGLONG>(ms)*10000;
    KeDelayExecutionThread(0,FALSE,&interval);
}
static PVOID resolve(const char* name,DWORD ordinal) {
    HANDLE module=0;PVOID p=0;
    if(XexGetModuleHandle(name,&module)!=0 || !module)return 0;
    return XexGetProcedureAddress(module,ordinal,&p)==0?p:0;
}
static void note(const char* text,DWORD code);
// Read-only Guide discovery. Export availability is not a registered row or a valid UI-thread context.
static void inspectGuideEnvironment() {
    HANDLE hud=0,skin=0;
    DWORD mask=0;
    if(XexGetModuleHandle("hud.xex",&hud)==0 && hud)mask|=1;
    if(XexGetModuleHandle("huduiskin.xex",&skin)==0 && skin)mask|=2;
    // XAM export names are catalogued in emoose/xbox-reversing (x360_imports.py).
    if(resolve("xam.xex",0x325))mask|=4;  // XuiCreateObject
    if(resolve("xam.xex",0x328))mask|=8;  // XuiElementAddChild
    if(resolve("xam.xex",0x32A))mask|=16; // XuiElementGetChildById
    if(resolve("xam.xex",0x357))mask|=32; // XuiSceneCreate
    if(resolve("xam.xex",0x35F))mask|=64; // XuiSendMessage
    note("guide_environment_probe",mask);
}
static bool supportedKernel() {
    const KernelVersion* k=(const KernelVersion*)resolve("xboxkrnl.exe",344);
    return k && k->major==2 && k->minor==0 && k->build==17559 && k->qfe==0;
}
static void inspectPresentationEntry() {
    swapEntry=(DWORD)resolve("xboxkrnl.exe",603);
    if(!swapEntry)return;
    __try {
        const volatile DWORD* entry=(const volatile DWORD*)swapEntry;
        for(unsigned i=0;i<4;++i)swapWords[i]=entry[i];
        swapReadable=true;
    } __except(EXCEPTION_EXECUTE_HANDLER){swapReadable=false;}
    swapMatches=swapReadable && xenosboost360::knownVdSwap17559(swapEntry,swapWords,4);
}
static bool exists(const char* path) { FILE* f=fopen(path,"rb");if(!f)return false;fclose(f);return true; }
static bool directory(const char* path) {
    return CreateDirectoryA(path,0)!=FALSE || GetLastError()==ERROR_ALREADY_EXISTS;
}
static bool mountStorage() {
    // Private global drive alias; never overwrite another dashboard's Hdd mapping.
    char linkName[]="\\System??\\XB360Hdd:";
    char deviceName[]="\\Device\\Harddisk0\\Partition1";
    ObjectString link={(USHORT)strlen(linkName),(USHORT)sizeof(linkName),linkName};
    ObjectString device={(USHORT)strlen(deviceName),(USHORT)sizeof(deviceName),deviceName};
    // A temporary homebrew runtime may already have mounted the HDD or USB.
    // Never replace global aliases owned by another module.
    ObCreateSymbolicLink(&link,&device);
    const char* roots[]={"XB360Hdd:","Hdd:","Hdd1:","Usb0:","Usb1:","Usb2:","Usb:"};
    const wchar_t* labels[]={L"Hdd:",L"Hdd:",L"Hdd1:",L"Usb0:",L"Usb1:",L"Usb2:",L"Usb:"};
    for(int i=0;i<50 && !stopRequested;++i) {
        for(unsigned j=0;j<sizeof(roots)/sizeof(roots[0]);++j) {
            char drive[32];sprintf(drive,"%s\\",roots[j]);
            DWORD attr=GetFileAttributesA(drive);
            if(attr==static_cast<DWORD>(-1) || !(attr&FILE_ATTRIBUTE_DIRECTORY))continue;
            selectStoragePaths(roots[j],labels[j]);
            if(directory(folder) && directory(titlesPath)) {
                // Open only our own log in append mode to check write access.
                FILE* probe=fopen(pluginPath,"ab");
                if(probe){fclose(probe);return true;}
            }
        }
        delay(100);
    }
    return false;
}
static FILE* rotating(const char* path,const char* previous) {
    FILE* f=fopen(path,"ab+");if(!f)return 0;
    if(fseek(f,0,SEEK_END)!=0){fclose(f);return 0;}
    long size=ftell(f);if(size<0){fclose(f);return 0;}
    if(size>=1024L*1024L) {
        fclose(f);remove(previous);
        if(rename(path,previous)!=0)return 0;
        f=fopen(path,"ab");
    }
    return f;
}
static void note(const char* text,DWORD code=0) {
    FILE* f=rotating(pluginPath,pluginOld);
    if(!f)return;
    fprintf(f,"tick_ms=%lu event=%s code=%08lX\n",GetTickCount(),text,code);fflush(f);fclose(f);
}
static void metadata(DWORD id,const ExecutionId* e,const xenosboost360::Settings& cfg,xenosboost360::ConfigResult config,TitleInfo& info) {
    MEMORYSTATUS mem={0};mem.dwLength=sizeof(mem);GlobalMemoryStatus(&mem);
    XVIDEO_MODE video={0};XGetVideoMode(&video);
    info.width=video.dwDisplayWidth;info.height=video.dwDisplayHeight;info.availableRam=(DWORD)mem.dwAvailPhys;
    info.execution=e!=0;info.media=e?e->media:0;info.version=e?e->version:0;info.baseVersion=e?e->base:0;
    FILE* f=rotating(metaPath,metaOld);if(!f)return;
    fprintf(f,"tick_ms=%lu title_id=%08lX metadata=%s media_id=%08lX version=%08lX base_version=%08lX output_width=%lu output_height=%lu available_physical_bytes=%lu internal_resolution=unknown gpu_us=unknown name=\"%s\" name_source=%s name_result=%08lX requested_aa=%d quality=%s config_result=%d renderer=unavailable requested_profile=%s performance_state=%s game_fps=unknown",
        GetTickCount(),id,e?"available":"unavailable",e?e->media:0,e?e->version:0,e?e->base:0,
        video.dwDisplayWidth,video.dwDisplayHeight,(unsigned long)mem.dwAvailPhys,
        info.name,info.named?"xam_title_cache":"unavailable",info.nameResult,
        cfg.enabled,xenosboost360::qualityName(cfg.quality),static_cast<int>(config),
        xenosboost360::gameProfileName(cfg.profile),xenosboost360::gameProfileStatus(cfg.profile));
    const char* labels[]={"cpu_c","gpu_c","edram_c","chassis_c"};
    for(unsigned i=0;i<4;++i) {
        if(info.temperatures.validMask&(1U<<i))fprintf(f," %s=%u.%02u",labels[i],info.temperatures.centiC[i]/100,info.temperatures.centiC[i]%100);
        else fprintf(f," %s=unknown",labels[i]);
    }
    fprintf(f," temperature_source=%s vdswap_readable=%d vdswap_signature_match=%d presentation_hook=not_installed\n",info.temperatures.validMask?"smc_07_unverified_on_hardware":"unavailable",swapReadable,swapMatches);
    fflush(f);fclose(f);
}
static void readName(TitleNameFn fn,DWORD id,TitleInfo& info) {
    info.named=false;strcpy(info.name,"unknown");wcscpy(info.displayName,L"Unknown");
    if(!fn || !id){info.nameResult=ERROR_NOT_SUPPORTED;return;}
    wchar_t buffer[128]={0};DWORD count=128,rc=ERROR_GEN_FAILURE;
    __try { rc=fn(id,buffer,&count); }
    __except(EXCEPTION_EXECUTE_HANDLER){rc=ERROR_GEN_FAILURE;}
    info.nameResult=rc;
    if(rc==ERROR_SUCCESS && count<=128 &&
       xenosboost360::titleNameUtf8((const unsigned short*)buffer,128,info.name,sizeof(info.name))) {
        wcscpy(info.displayName,buffer);info.named=true;
    } else strcpy(info.name,"unknown");
}
static xenosboost360::Temperatures readTemperatures(SmcFn fn) {
    __declspec(align(16)) BYTE request[16]={0},reply[16]={0};request[0]=0x07;
    if(!fn)return xenosboost360::Temperatures();
    __try { fn(request,reply); }
    __except(EXCEPTION_EXECUTE_HANDLER){return xenosboost360::Temperatures();}
    return xenosboost360::decodeTemperatures(reply,sizeof(reply));
}
struct FaultRecord { DWORD code,address,title,context; };
static FaultRecord fault;static volatile LONG faultReady=0;
static volatile DWORD observedTitle=0;
static LONG captureFault(EXCEPTION_POINTERS* exception,DWORD context) {
    if(exception && exception->ExceptionRecord && InterlockedCompareExchange(&faultReady,-1,0)==0) {
        fault.code=exception->ExceptionRecord->ExceptionCode;
        fault.address=(DWORD)exception->ExceptionRecord->ExceptionAddress;
        fault.title=observedTitle;fault.context=context;InterlockedExchange(&faultReady,1);
    }
    return EXCEPTION_EXECUTE_HANDLER;
}
static void flushFault() {
    if(InterlockedCompareExchange(&faultReady,1,1)!=1)return;
    FaultRecord copy=fault;InterlockedExchange(&faultReady,0);
    FILE* f=rotating(faultPath,faultOld);
    if(!f)return;
    fprintf(f,"tick_ms=%lu exception=%08lX address=%08lX title_id=%08lX context=%s dump=unavailable\n",
        GetTickCount(),copy.code,copy.address,copy.title,copy.context==1?"resident_worker":"native_ui");
    fflush(f);fclose(f);
}
static bool exportReport(DWORD title,const TitleInfo& info,const xenosboost360::Settings& cfg) {
    char summary[2048],titlePath[260];
    sprintf(summary,"tick_ms=%lu kernel=2.0.17559.0 hardware_validation=pending\ntitle_id=%08lX name=\"%s\" name_source=%s\nmedia_id=%08lX version=%08lX base_version=%08lX\noutput=%lux%lu available_ram_bytes=%lu\nrequested_aa=%d requested_profile=%s performance_state=%s\ngame_renderer=unavailable game_fps=unknown internal_resolution=unknown gpu_us=unknown\nCPU_centi_c=%u GPU_centi_c=%u eDRAM_centi_c=%u chassis_centi_c=%u temperature_valid_mask=%u\nvdswap_entry=%08lX readable=%d known_signature=%d hook=not_installed words=%08lX,%08lX,%08lX,%08lX\nZero temperature values are unavailable unless their validity bit is set.\nThis is a bounded log snapshot, not a crash dump or proof of visible UI delivery.\n",
        GetTickCount(),title,info.name,info.named?"xam_title_cache":"unavailable",info.media,info.version,info.baseVersion,
        info.width,info.height,info.availableRam,cfg.enabled,xenosboost360::gameProfileName(cfg.profile),
        xenosboost360::gameProfileStatus(cfg.profile),info.temperatures.centiC[0],info.temperatures.centiC[1],
        info.temperatures.centiC[2],info.temperatures.centiC[3],info.temperatures.validMask,
        swapEntry,swapReadable,swapMatches,swapWords[0],swapWords[1],swapWords[2],swapWords[3]);
    if(!xenosboost360::titleConfigurationPath(titlesPath,title,titlePath))return false;
    xenosboost360::ReportSource sources[]={
        {"Plugin.log",pluginPath},{"Plugin.previous.log",pluginOld},
        {"Session log",logPath},{"Previous session log",oldPath},{"Title metadata",metaPath},{"Previous title metadata",metaOld},
        {"Fault.log",faultPath},{"Fault.previous.log",faultOld},
        {"Global settings",settingsPath},{"Current title settings",titlePath}};
    return xenosboost360::exportDiagnosticReport(reportPath,summary,sources,sizeof(sources)/sizeof(sources[0]));
}
static bool readExecution(ExecutionFn fn,DWORD id,ExecutionId& result) {
    if(!fn || !id)return false;
    __try {
        ExecutionId* p=0;if(fn(&p)!=0 || !p)return false;result=*p;
        return result.title==id && currentTitle()==id;
    } __except(EXCEPTION_EXECUTE_HANDLER){return false;}
}
enum UiKind { ToastJob,MenuJob };
enum UiPage { GuideEntryPage,OverviewPage,GraphicsPage,PerformancePage,PerformanceInfoPage,MorePage,ScopePage,DiagnosticsPage };
enum MenuAction { NoAction,ToggleRequest,NextQuality,NextProfile,ToggleNotifications,
    ToggleScope,ResetTitle,ExportReport,OpenOverview,OpenGraphics,OpenPerformance,
    OpenPerformanceInfo,OpenMore,OpenScope,OpenDiagnostics };
struct UiJob {
    UiKind kind;DWORD title; xenosboost360::Settings cfg;
    xenosboost360::PluginToast toast;DWORD result;MenuAction action;UiPage page;
    TitleInfo info;bool global,hasOverride;int reportState;
};
static UiJob job;static PVOID uiThread=0;
static volatile DWORD activeEpoch=0;static DWORD jobEpoch=0;
// The UI host owns the scene, layout and event delivery. Only the mailbox
// crosses into the worker; never open a blocking dialog on the XUI thread.
static volatile LONG guideBridgeReady=0,guideBridgeAttached=0,guidePressEpoch=0,guideInputEnabled=0;
#ifdef XENOSBOOST360_EXPERIMENTAL_GUIDE_BRIDGE
#include "guide_media_bridge.h"
#endif
static DWORD nativeUiBody() {
    // This thread belongs to the title; no fixed-address notification permission patches.
    if(KeGetCurrentProcessType()!=1 || loaderState()!=5 || currentTitle()!=job.title || activeEpoch!=jobEpoch)return 0;
    if(job.kind==ToastJob) {
        if(queueNotify) {
            queueNotify(0,XUSER_INDEX_ANY,XNOTIFY_SYSTEM,xenosboost360::pluginToastText(job.toast),0);
            job.result=ERROR_SUCCESS; // request submitted; visible delivery still unverified
        }
        return 0;
    }
    wchar_t message[1024];LPCWSTR buttons[3];MenuAction actions[3];
    DWORD buttonCount=3,defaultButton=2;
    const wchar_t* scope=job.global?L"GLOBAL DEFAULTS":L"THIS TITLE";
    if(job.page==GuideEntryPage) {
        swprintf(message,L"XenosBoost360 settings\nSelect XenosBoost360 with A to open settings, or Back to dismiss.\nNative Media blade registration is not available in this build.");
        buttons[0]=L"XenosBoost360";actions[0]=OpenOverview;
        buttons[1]=L"Back";actions[1]=NoAction;
        buttonCount=2;defaultButton=0;
    } else if(job.page==GraphicsPage) {
        swprintf(message,L"Editing: %s\nTitle: %s (%08lX)\nAA request: %s | Filter quality: %s\nActual game AA: UNAVAILABLE (no render adapter).\nChanges save to the selected scope.",
            scope,job.info.displayName,job.title,job.cfg.enabled?L"On":L"Off",job.cfg.quality==xenosboost360::Low?L"Low":job.cfg.quality==xenosboost360::High?L"High":L"Medium");
        buttons[0]=job.cfg.enabled?L"Request AA Off":L"Request AA On";actions[0]=ToggleRequest;
        buttons[1]=L"Next AA quality";actions[1]=NextQuality;
        buttons[2]=L"Back";actions[2]=OpenOverview;
    } else if(job.page==PerformancePage) {
        swprintf(message,L"Editing: %s\nTitle ID: %08lX\nRequested profile: %s\nOriginal: keep the game's behavior.\nPerformance: prioritize real FPS (planned).\nQuality: prioritize image quality (planned).\nGame FPS patches: UNAVAILABLE. Only the preference is saved.\nNo FPS gain has been measured; game FPS is unknown.",
            scope,job.title,xenosboost360::gameProfileLabel(job.cfg.profile));
        buttons[0]=L"Next profile";actions[0]=NextProfile;
        buttons[1]=L"Planned FPS options";actions[1]=OpenPerformanceInfo;
        buttons[2]=L"Back";actions[2]=OpenOverview;
    } else if(job.page==PerformanceInfoPage) {
        swprintf(message,L"Planned per-game options (none applied):\n- Verified FPS-cap / frame-pacing patches.\n- Lower internal resolution (720p / 540p / 480p).\n- Reduce shadows, native AA and motion blur.\n- Measure real FPS, frame times and stability.\nEach option needs exact game-build compatibility.\nOverclock: separate hardware research only.\nThis plugin cannot run on a stock/locked console.");
        buttons[0]=L"Back";actions[0]=OpenPerformance;buttonCount=1;defaultButton=0;
    } else if(job.page==MorePage) {
        swprintf(message,L"Editing: %s\nTitle: %s (%08lX)\nChoose global defaults or this title's complete profile.\nDiagnostics can export a combined report to the internal HDD.\nAll native UI and sensor behavior still needs console validation.",scope,job.info.displayName,job.title);
        buttons[0]=L"Settings scope";actions[0]=OpenScope;
        buttons[1]=L"Diagnostics / report";actions[1]=OpenDiagnostics;
        buttons[2]=L"Close";actions[2]=NoAction;
    } else if(job.page==ScopePage) {
        swprintf(message,L"Editing: %s\nTitle ID: %08lX\nSaved title override: %s\nGlobal defaults apply when a title has no valid override.\nTitle profiles contain all options, not just changed fields.\nReset removes this title's settings and backup copies, then uses global defaults.",
            scope,job.title,job.hasOverride?L"Yes":L"No");
        buttons[0]=job.global?L"Edit this title":L"Edit global defaults";actions[0]=ToggleScope;
        buttons[1]=L"Reset this title";actions[1]=ResetTitle;
        buttons[2]=L"Back";actions[2]=OpenOverview;
    } else if(job.page==DiagnosticsPage) {
        wchar_t cpu[32],gpu[32];
        if(job.info.temperatures.validMask&1)swprintf(cpu,L"%u.%02u C",job.info.temperatures.centiC[0]/100,job.info.temperatures.centiC[0]%100);
        else wcscpy(cpu,L"Unavailable");
        if(job.info.temperatures.validMask&2)swprintf(gpu,L"%u.%02u C",job.info.temperatures.centiC[1]/100,job.info.temperatures.centiC[1]%100);
        else wcscpy(gpu,L"Unavailable");
        swprintf(message,L"Title: %s (%08lX)\nOutput: %lux%lu | Free RAM: %lu MiB\nCPU: %s | GPU: %s (SMC readings unverified on hardware)\nGame FPS / internal resolution / GPU time: unknown.\nEditing notifications: %s\nReport: %s\nExport destination: %s\nA report is a log snapshot, not a crash dump.",
            job.info.displayName,job.title,job.info.width,job.info.height,job.info.availableRam/(1024UL*1024UL),cpu,gpu,scope,
            job.reportState==1?L"Saved":job.reportState==2?L"Export failed":L"Not exported in this session",reportDisplay);
        buttons[0]=L"Export report";actions[0]=ExportReport;
        buttons[1]=job.cfg.notifications?L"Notifications Off":L"Notifications On";actions[1]=ToggleNotifications;
        buttons[2]=L"Back";actions[2]=OpenMore;
    } else {
        swprintf(message,L"Xbox 360 graphics and performance\nTitle: %s (%08lX)\nEditing: %s\nRequested profile: %s | AA request: %s\nGame AA and FPS patches: UNAVAILABLE.\nNative Guide-triggered dialog; embedded Guide entry pending.",
            job.info.displayName,job.title,scope,xenosboost360::gameProfileLabel(job.cfg.profile),job.cfg.enabled?L"On":L"Off");
        buttons[0]=L"Graphics / AA";actions[0]=OpenGraphics;
        buttons[1]=L"Performance / FPS";actions[1]=OpenPerformance;
        buttons[2]=L"More / close";actions[2]=OpenMore;
    }
    MESSAGEBOX_RESULT result={0};result.dwButtonPressed=0xFFFFFFFF;XOVERLAPPED overlapped={0};
    DWORD rc=XShowMessageBoxUI(XUSER_INDEX_ANY,L"XenosBoost360",message,buttonCount,buttons,defaultButton,XMB_NOICON,&result,&overlapped);
    if(rc==ERROR_IO_PENDING) {
        DWORD transferred=0;rc=XGetOverlappedResult(&overlapped,&transferred,TRUE);
    }
    job.result=rc;
    if(xenosboost360::acceptMenuSelection(rc==ERROR_SUCCESS,currentTitle()==job.title && activeEpoch==jobEpoch,result.dwButtonPressed,buttonCount))job.action=actions[result.dwButtonPressed];
    return 0;
}
static DWORD WINAPI titleUi(LPVOID) {
    __try { return nativeUiBody(); }
    __except(captureFault(GetExceptionInformation(),2)) { job.result=ERROR_GEN_FAILURE;return 0; }
}
static bool dispatch(UiKind kind,DWORD title,const xenosboost360::Settings& cfg,xenosboost360::PluginToast toast,UiPage page=OverviewPage,
                     bool global=false,const TitleInfo* info=0,bool hasOverride=false,int reportState=0) {
    if(uiThread || !loaderState || loaderState()!=5 || !title)return false;
    job.kind=kind;job.title=title;job.cfg=cfg;job.toast=toast;job.page=page;
    job.result=ERROR_CANCELLED;job.action=NoAction;
    job.global=global;job.info=info?*info:TitleInfo();job.hasOverride=hasOverride;job.reportState=reportState;
    jobEpoch=activeEpoch;
    // Explicit title execution + referenced kernel object: valid across process handle-table changes.
    DWORD rc=ExCreateThread((PHANDLE)&uiThread,0x10000,0,(PVOID)XapiThreadStartup,titleUi,0,ThreadTitle|ThreadObject);
    if(rc!=0 || !uiThread){uiThread=0;note("ui_thread_create_failed",rc);return false;}
    return true;
}
static bool jobFinished() {
    if(!uiThread)return false;
    LARGE_INTEGER timeout;timeout.QuadPart=0;
    return KeWaitForSingleObject(uiThread,0,0,FALSE,&timeout)==0;
}
static bool different(const xenosboost360::Settings& a,const xenosboost360::Settings& b) {
    return a.enabled!=b.enabled || a.quality!=b.quality || a.notifications!=b.notifications ||
        a.openOnGuide!=b.openOnGuide || a.startupNotification!=b.startupNotification || a.profile!=b.profile || a.readTemperatures!=b.readTemperatures;
}
static DWORD workerBody() {
    using namespace xenosboost360;
    delay(1500);
    if(stopRequested || !supportedKernel() || !mountStorage())return 0;
    note("plugin_auto_start");
    note(folder);
    if(exists(disablePath)){note("disabled_by_marker");return 0;}
    if(exists(runningPath))note("previous_session_interrupted_or_rebooted");
    FILE* runningMarker=fopen(runningPath,"wb");
    if(runningMarker){fputs("resident_session\n",runningMarker);fclose(runningMarker);}
    else note("session_marker_write_failed");
    currentTitle=(TitleFn)resolve("xam.xex",463);
    loaderState=(LoaderFn)resolve("xam.xex",1191);
    uiActive=(BoolFn)resolve("xam.xex",748);
    guideInvoked=(BoolFn)resolve("xam.xex",746);
    queueNotify=(NotifyFn)resolve("xam.xex",656);
    ExecutionFn exec=(ExecutionFn)resolve("xam.xex",640);
    TitleNameFn cachedName=(TitleNameFn)resolve("xam.xex",694);
    SmcFn smc=(SmcFn)resolve("xboxkrnl.exe",41);
    if(!currentTitle || !loaderState){note("required_export_missing");return 0;}
    if(!uiActive || !guideInvoked)note("guide_detection_unavailable");
    note("guide_native_row_not_registered",0);
    inspectGuideEnvironment();
    if(!queueNotify)note("native_notifications_unavailable");
    if(!cachedName)note("title_name_cache_unavailable");
    if(!smc)note("temperature_export_unavailable");
    inspectPresentationEntry();
    note(swapMatches?"vdswap_reference_signature_matches_no_hook":"vdswap_reference_signature_unavailable_or_mismatched",swapEntry);
    Settings cfg;ConfigResult initial=loadConfiguration(settingsPath,cfg);
    if(initial==ConfigMissing && !saveConfiguration(settingsPath,cfg))note("default_settings_save_failed");
    Diagnostics log(logPath,oldPath);bool logging=log.boot(GetTickCount());
    DWORD lastId=0,lastMeta=0,stableSince=GetTickCount(),menuAt=0;
    bool first=true,refresh=true,menuPending=false,startupDue=true;
    State state;Settings previous;GuideGate gate;
    PluginToast toastDue=NoPluginToast;
    UiPage menuPage=OverviewPage;
    bool editGlobal=false;int reportState=0;
    TitleInfo info;Temperatures temperatures;DWORD temperatureAt=0;bool haveTemperatureTick=false;
    TitleSession session;LaunchToastGate launchToast;
    InterlockedExchange(&guideBridgeReady,1);
    bool autoHost=false,nativeEntryPending=false;
#ifdef XENOSBOOST360_EXPERIMENTAL_GUIDE_BRIDGE
    char autoDisabled[128];sprintf(autoDisabled,"%s\\GuideAuto.disable",folder);
    char autoEnabled[128];sprintf(autoEnabled,"%s\\GuideAuto.enable",folder);
    // A prior release froze during startup. Do not install an unverified
    // global XUI filter automatically, even in the research image.
    if(exists(autoEnabled) && !exists(autoDisabled) && uiActive && guideInvoked)autoHost=guide_media::installAutoHost();
    note(autoHost?"guide_auto_filter_installed":"guide_auto_filter_unavailable_or_disabled");
#endif
    DWORD lastGuideFlags=0xFFFFFFFF;unsigned menuDispatchAttempts=0;
    while(!InterlockedCompareExchange(&stopRequested,0,0)) {
        if(exists(disablePath))break;
        DWORD now=GetTickCount(),id=currentTitle();bool running=loaderState()==5 && id!=0;
        observedTitle=id;flushFault();
        if(session.observe(id,running)) {
            activeEpoch=session.epoch();stableSince=now;menuPending=false;nativeEntryPending=false;menuPage=OverviewPage;
            launchToast.reset(id,running);
            editGlobal=false;reportState=0;gate.reset();refresh=true;
            state=State();toastDue=NoPluginToast;lastGuideFlags=0xFFFFFFFF;menuDispatchAttempts=0;
        }
        if(jobFinished()) {
            ObDereferenceObject(uiThread);uiThread=0;
            if(job.kind==MenuJob)note("native_menu_completed",job.result);
            if(job.kind==ToastJob && job.toast==TitleLoadedToast && session.accepts(job.title,jobEpoch)) {
                if(job.result==ERROR_SUCCESS){launchToast.submitted();note("title_launch_toast_requested",job.title);}
                else note("title_launch_toast_failed",job.result);
            }
            if(job.result!=ERROR_SUCCESS)note("native_ui_cancelled_or_failed",job.result);
            else if(job.kind==ToastJob)note("native_toast_requested",job.toast);
            else if(session.accepts(job.title,jobEpoch) && job.action!=NoAction) {
                if(job.action==ToggleRequest || job.action==NextQuality || job.action==NextProfile || job.action==ToggleNotifications) {
                    Settings changed=job.cfg;
                    if(job.action==ToggleRequest)changed.enabled=!changed.enabled;
                    else if(job.action==NextQuality)changed.quality=static_cast<Quality>((changed.quality+1)%3);
                    else if(job.action==NextProfile)changed.profile=static_cast<GameProfile>((changed.profile+1)%3);
                    else changed.notifications=!changed.notifications;
                    if(saveScopedConfiguration(settingsPath,titlesPath,id,job.global,changed)) {
                        note(job.global?"global_settings_saved":"title_settings_saved",id);refresh=true;menuPending=true;menuAt=now;
                    } else note(job.global?"global_settings_save_failed":"title_settings_save_failed",id);
                } else if(job.action==ToggleScope) {
                    editGlobal=!editGlobal;menuPending=true;menuAt=now;
                } else if(job.action==ResetTitle) {
                    if(resetTitleConfiguration(titlesPath,id)){note("title_profile_reset",id);refresh=true;}
                    else note("title_profile_reset_failed",id);
                    menuPending=true;menuAt=now;
                } else if(job.action==ExportReport) {
                    reportState=exportReport(id,info,cfg)?1:2;
                    note(reportState==1?"diagnostic_report_exported":"diagnostic_report_export_failed",id);
                    menuPending=true;menuAt=now;
                } else {
                    menuPage=job.action==OpenGraphics?GraphicsPage:job.action==OpenPerformance?PerformancePage:
                        job.action==OpenPerformanceInfo?PerformanceInfoPage:job.action==OpenMore?MorePage:
                        job.action==OpenScope?ScopePage:job.action==OpenDiagnostics?DiagnosticsPage:OverviewPage;
                    menuPending=true;menuAt=now;
                }
            }
        }
        if(first || refresh || id!=lastId || now-lastMeta>=5000) {
            Settings next;ConfigResult config=loadTitleConfiguration(settingsPath,titlesPath,id,next);
            ExecutionId e={0};bool ok=readExecution(exec,id,e);
            if(currentTitle()!=id){delay(100);continue;}
            cfg=next;
            if(first || refresh || id!=lastId || different(cfg,previous))state.request(cfg);
            previous=cfg;
            readName(cachedName,id,info);
            if(!cfg.readTemperatures){temperatures=Temperatures();haveTemperatureTick=false;}
            else if(!haveTemperatureTick || now-temperatureAt>=10000) {
                temperatures=readTemperatures(smc);temperatureAt=now;haveTemperatureTick=true;
            }
            info.temperatures=temperatures;
            if(currentTitle()!=id){delay(100);continue;}
            metadata(id,ok?&e:0,cfg,config,info);
            first=false;refresh=false;lastId=id;lastMeta=now;
        }
        // No game render adapter exists. Enabling a request must produce Unsupported.
        PluginToast changedToast=stateToast(state.confirm(false,false));
        if(changedToast!=NoPluginToast)toastDue=changedToast;
        if(logging && !log.observe(now,id,cfg.enabled,state.status())){logging=false;note("diagnostics_write_failed");}
        DWORD guideFlags=0;
        if(running) {
            guideFlags|=1;
            if(uiActive && uiActive())guideFlags|=2;
            if(guideInvoked && guideInvoked())guideFlags|=4;
        }
        if(lastGuideFlags!=guideFlags) {
            note("guide_state_changed",guideFlags);
            lastGuideFlags=guideFlags;
        }
        bool guideOpen=guideFlags==7;
        InterlockedExchange(&guideInputEnabled,cfg.openOnGuide && running && !uiThread?1:0);
#ifdef XENOSBOOST360_EXPERIMENTAL_GUIDE_BRIDGE
        LONG nativeStage=InterlockedExchange(&guide_media::lastNativeStage,0);
        if(nativeStage){note("guide_native_stage",(DWORD)nativeStage);note("guide_native_hresult",(DWORD)InterlockedCompareExchange(&guide_media::lastNativeResult,0,0));}
        LONG autoEvent=InterlockedExchange(&guide_media::autoStatus,0);
        if(autoEvent)note("guide_auto_event",(DWORD)autoEvent);
        if(autoEvent==-3){autoHost=false;note("guide_auto_filter_fault_fallback");}
        if(InterlockedCompareExchange(&guide_media::filterFaulted,0,0))InterlockedExchange(&guideInputEnabled,0);
#endif
        const bool nativeAttached=InterlockedCompareExchange(&guideBridgeAttached,0,0)!=0;
        const DWORD pressedEpoch=(DWORD)InterlockedExchange(&guidePressEpoch,0);
        if(acceptGuidePress(pressedEpoch!=0 && session.accepts(id,pressedEpoch),guideOpen,cfg.openOnGuide,uiThread!=0)) {
            menuPending=true;nativeEntryPending=true;menuPage=OverviewPage;editGlobal=false;menuAt=now;menuDispatchAttempts=0;
            note("guide_media_native_press",id);
        }
        if(gate.observe(guideOpen,uiThread!=0 || menuPending,cfg.openOnGuide && !nativeAttached && !autoHost)) {
            menuPending=true;menuPage=GuideEntryPage;editGlobal=false;menuAt=now;menuDispatchAttempts=0;
            note("guide_open_detected",id);inspectGuideEnvironment();
        }
        if(!running){menuPending=false;delay(100);continue;}
        if(menuPending && (menuPage==GuideEntryPage || nativeEntryPending) && !guideOpen){menuPending=false;nativeEntryPending=false;note("guide_menu_request_cancelled_closed");}
        // Do not dispatch into a title while it is still initializing.
        if(!uiThread && now-stableSince>=1500) {
            if(menuPending && cfg.openOnGuide && now-menuAt>=350) {
                menuPending=false;nativeEntryPending=false;
                Settings editing,override;
                loadScopedConfiguration(settingsPath,titlesPath,id,editGlobal,editing);
                char titlePath[260];bool hasOverride=false;
                if(titleConfigurationPath(titlesPath,id,titlePath)) {
                    ConfigResult titleResult=loadConfiguration(titlePath,override);
                    hasOverride=titleResult==ConfigLoaded || titleResult==ConfigRecovered;
                }
                if(dispatch(MenuJob,id,editing,NoPluginToast,menuPage,editGlobal,&info,hasOverride,reportState)) {
                    note("native_menu_dispatched",id);menuDispatchAttempts=0;
                } else {
                    note("native_menu_dispatch_failed",id);
                    // A transient thread creation failure must not lose the entire Guide request.
                    // Retry at most once, within the same observed title session.
                    if(menuDispatchAttempts++==0){menuPending=true;menuAt=now;}
                    else menuDispatchAttempts=0;
                }
            } else if(launchToast.pending()) {
                // Do not queue launch notifications over the Guide or a system modal.
                if(!cfg.notifications || !cfg.startupNotification || !queueNotify) {
                    launchToast.suppress();startupDue=false;
                    note("title_launch_toast_suppressed",id);
                } else if(launchToast.ready(cfg.notifications,cfg.startupNotification,(guideFlags&2)!=0)) {
                    launchToast.attempted();startupDue=false;
                    if(!dispatch(ToastJob,id,cfg,TitleLoadedToast))note("title_launch_toast_dispatch_failed",id);
                }
            } else if(startupDue) {
                if(!cfg.startupNotification || !cfg.notifications || !queueNotify)startupDue=false;
                else if(!(guideFlags&2) && dispatch(ToastJob,id,cfg,LoadedToast))startupDue=false;
            } else if(toastDue!=NoPluginToast) {
                if(!cfg.notifications)toastDue=NoPluginToast;
                else if(dispatch(ToastJob,id,cfg,toastDue))toastDue=NoPluginToast;
            }
        }
        delay(100);
    }
    InterlockedExchange(&guideBridgeReady,0);
    InterlockedExchange(&guideInputEnabled,0);
    InterlockedExchange(&guidePressEpoch,0);
    if(logging)log.finish(GetTickCount());
    note("plugin_worker_stopped");
    remove(runningPath);
    // Boot-resident lifetime only. Do not dynamically unload while a UI job runs.
    return 0;
}
static DWORD WINAPI worker(LPVOID) {
    __try { return workerBody(); }
    __except(captureFault(GetExceptionInformation(),1)) {
        // Best-effort first-fault record. This does not catch GPU/kernel hangs
        // or make an unsafe dynamically unloaded image recoverable.
        __try { flushFault();note("resident_worker_exception"); }
        __except(EXCEPTION_EXECUTE_HANDLER) {}
        return ERROR_GEN_FAILURE;
    }
}
BOOL APIENTRY DllMain(HANDLE,DWORD reason,LPVOID) {
    if(reason==DLL_PROCESS_ATTACH) {
        HANDLE thread=0;DWORD id=0;
        DWORD rc=ExCreateThread(&thread,0x10000,&id,(PVOID)XapiThreadStartup,worker,0,ThreadSystem|ThreadSuspended);
        if(rc!=0 || !thread)return FALSE;
        SetThreadPriority(thread,THREAD_PRIORITY_LOWEST);ResumeThread(thread);CloseHandle(thread);
    } else if(reason==DLL_PROCESS_DETACH)InterlockedExchange(&stopRequested,1);
    return TRUE;
}
