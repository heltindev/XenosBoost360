// Xbox 360 DashLaunch system DLL. Native Guide-triggered dialog, not a Guide XUI row.
// Game framebuffer processing is not implemented; never report game AA active.
#include <xtl.h>
#include <stdio.h>
#include <string.h>
#include "diagnostics.h"
#include "configuration.h"
#include "quality.h"
#include "plugin_policy.h"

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
}
// ExCreateThread flags are kernel flags, not Win32 CREATE_SUSPENDED (0x4).
static const DWORD ThreadSuspended=0x1,ThreadSystem=0x2,ThreadObject=0x80,ThreadTitle=0x100;
struct KernelVersion { WORD major,minor,build,qfe; };
struct ExecutionId { DWORD media,version,base,title; BYTE tail[8]; };
typedef DWORD (*TitleFn)();
typedef DWORD (*ExecutionFn)(ExecutionId**);
typedef DWORD (*LoaderFn)();
typedef BOOL (*BoolFn)();
typedef VOID (WINAPI *NotifyFn)(DWORD,DWORD,ULONGLONG,const wchar_t*,void*);
static volatile LONG stopRequested=0;
static TitleFn currentTitle=0;static LoaderFn loaderState=0;
static BoolFn uiActive=0,guideInvoked=0;static NotifyFn queueNotify=0;
static const char* folder="XB360Hdd:\\XenosBoost360";
static const char* settingsPath="XB360Hdd:\\XenosBoost360\\XenosBoost360.ini";
static const char* titlesPath="XB360Hdd:\\XenosBoost360\\Titles";
static const char* logPath="XB360Hdd:\\XenosBoost360\\XenosBoost360.log";
static const char* oldPath="XB360Hdd:\\XenosBoost360\\XenosBoost360.previous.log";
static const char* metaPath="XB360Hdd:\\XenosBoost360\\Titles.log";
static const char* metaOld="XB360Hdd:\\XenosBoost360\\Titles.previous.log";
static PVOID resolve(const char* name,DWORD ordinal) {
    HANDLE module=0;PVOID p=0;
    if(XexGetModuleHandle(name,&module)!=0 || !module)return 0;
    return XexGetProcedureAddress(module,ordinal,&p)==0?p:0;
}
static bool supportedKernel() {
    const KernelVersion* k=(const KernelVersion*)resolve("xboxkrnl.exe",344);
    return k && k->major==2 && k->minor==0 && k->build==17559 && k->qfe==0;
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
    if(ObCreateSymbolicLink(&link,&device)<0)return false;
    for(int i=0;i<50 && !stopRequested;++i) {
        if(directory(folder) && directory(titlesPath))return true;
        Sleep(100);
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
    FILE* f=rotating("XB360Hdd:\\XenosBoost360\\Plugin.log","XB360Hdd:\\XenosBoost360\\Plugin.previous.log");
    if(!f)return;
    fprintf(f,"tick_ms=%lu event=%s code=%08lX\n",GetTickCount(),text,code);fflush(f);fclose(f);
}
static void metadata(DWORD id,const ExecutionId* e,const xenosboost360::Settings& cfg,xenosboost360::ConfigResult config) {
    FILE* f=rotating(metaPath,metaOld);if(!f)return;
    MEMORYSTATUS mem={0};mem.dwLength=sizeof(mem);GlobalMemoryStatus(&mem);
    XVIDEO_MODE video={0};XGetVideoMode(&video);
    fprintf(f,"tick_ms=%lu title_id=%08lX metadata=%s media_id=%08lX version=%08lX base_version=%08lX output_width=%lu output_height=%lu available_physical_bytes=%lu internal_resolution=unknown gpu_us=unknown cpu_temp=unknown gpu_temp=unknown name=unknown requested_aa=%d quality=%s config_result=%d renderer=unavailable requested_profile=%s performance_state=%s game_fps=unknown\n",
        GetTickCount(),id,e?"available":"unavailable",e?e->media:0,e?e->version:0,e?e->base:0,
        video.dwDisplayWidth,video.dwDisplayHeight,(unsigned long)mem.dwAvailPhys,
        cfg.enabled,xenosboost360::qualityName(cfg.quality),static_cast<int>(config),
        xenosboost360::gameProfileName(cfg.profile),xenosboost360::gameProfileStatus(cfg.profile));
    fflush(f);fclose(f);
}
static bool readExecution(ExecutionFn fn,DWORD id,ExecutionId& result) {
    if(!fn || !id)return false;
    __try {
        ExecutionId* p=0;if(fn(&p)!=0 || !p)return false;result=*p;
        return result.title==id && currentTitle()==id;
    } __except(EXCEPTION_EXECUTE_HANDLER){return false;}
}
enum UiKind { ToastJob,MenuJob };
enum UiPage { OverviewPage,GraphicsPage,PerformancePage,PerformanceInfoPage };
enum MenuAction { NoAction,ToggleRequest,NextQuality,NextProfile,OpenOverview,OpenGraphics,OpenPerformance,OpenPerformanceInfo };
struct UiJob {
    UiKind kind;DWORD title; xenosboost360::Settings cfg;
    xenosboost360::PluginToast toast;DWORD result;MenuAction action;UiPage page;
};
static UiJob job;static PVOID uiThread=0;
static DWORD WINAPI titleUi(LPVOID) {
    // This thread belongs to the title; no fixed-address notification permission patches.
    if(KeGetCurrentProcessType()!=1 || loaderState()!=5 || currentTitle()!=job.title)return 0;
    if(job.kind==ToastJob) {
        if(queueNotify) {
            queueNotify(0,XUSER_INDEX_ANY,XNOTIFY_SYSTEM,xenosboost360::pluginToastText(job.toast),0);
            job.result=ERROR_SUCCESS; // request submitted; visible delivery still unverified
        }
        return 0;
    }
    wchar_t message[768];LPCWSTR buttons[3];MenuAction actions[3];
    DWORD buttonCount=3,defaultButton=2;
    if(job.page==GraphicsPage) {
        swprintf(message,L"Title ID: %08lX\nAA request: %s | Filter quality: %s\nActual game AA: UNAVAILABLE (no render adapter).\nChanges save to this title's profile.",
            job.title,job.cfg.enabled?L"On":L"Off",job.cfg.quality==xenosboost360::Low?L"Low":job.cfg.quality==xenosboost360::High?L"High":L"Medium");
        buttons[0]=job.cfg.enabled?L"Request AA Off":L"Request AA On";actions[0]=ToggleRequest;
        buttons[1]=L"Next AA quality";actions[1]=NextQuality;
        buttons[2]=L"Back";actions[2]=OpenOverview;
    } else if(job.page==PerformancePage) {
        swprintf(message,L"Title ID: %08lX\nRequested profile: %s\nOriginal: keep the game's behavior.\nPerformance: prioritize real FPS (planned).\nQuality: prioritize image quality (planned).\nGame FPS patches: UNAVAILABLE. Only the preference is saved.\nNo FPS gain has been measured; game FPS is unknown.",
            job.title,xenosboost360::gameProfileLabel(job.cfg.profile));
        buttons[0]=L"Next profile";actions[0]=NextProfile;
        buttons[1]=L"Planned FPS options";actions[1]=OpenPerformanceInfo;
        buttons[2]=L"Back";actions[2]=OpenOverview;
    } else if(job.page==PerformanceInfoPage) {
        swprintf(message,L"Planned per-game options (none applied):\n- Verified FPS-cap / frame-pacing patches.\n- Lower internal resolution (720p / 540p / 480p).\n- Reduce shadows, native AA and motion blur.\n- Measure real FPS, frame times and stability.\nEach option needs exact game-build compatibility.\nOverclock: separate hardware research only.\nThis plugin cannot run on a stock/locked console.");
        buttons[0]=L"Back";actions[0]=OpenPerformance;buttonCount=1;defaultButton=0;
    } else {
        swprintf(message,L"Xbox 360 graphics and performance\nTitle ID: %08lX\nRequested profile: %s | AA request: %s\nGame AA and FPS patches: UNAVAILABLE.\nChoose a page to save preferences or view planned options.\nNative Guide-triggered dialog; embedded Guide entry pending.",
            job.title,xenosboost360::gameProfileLabel(job.cfg.profile),job.cfg.enabled?L"On":L"Off");
        buttons[0]=L"Graphics / AA";actions[0]=OpenGraphics;
        buttons[1]=L"Performance / FPS";actions[1]=OpenPerformance;
        buttons[2]=L"Close";actions[2]=NoAction;
    }
    MESSAGEBOX_RESULT result={0};XOVERLAPPED overlapped={0};
    DWORD rc=XShowMessageBoxUI(XUSER_INDEX_ANY,L"XenosBoost360",message,buttonCount,buttons,defaultButton,XMB_NOICON,&result,&overlapped);
    if(rc==ERROR_IO_PENDING) {
        DWORD transferred=0;rc=XGetOverlappedResult(&overlapped,&transferred,TRUE);
    }
    job.result=rc;
    if(rc==ERROR_SUCCESS && currentTitle()==job.title) {
        if(result.dwButtonPressed<buttonCount)job.action=actions[result.dwButtonPressed];
    }
    return 0;
}
static bool dispatch(UiKind kind,DWORD title,const xenosboost360::Settings& cfg,xenosboost360::PluginToast toast,UiPage page=OverviewPage) {
    if(uiThread || !loaderState || loaderState()!=5 || !title)return false;
    job.kind=kind;job.title=title;job.cfg=cfg;job.toast=toast;job.page=page;
    job.result=ERROR_CANCELLED;job.action=NoAction;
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
        a.openOnGuide!=b.openOnGuide || a.startupNotification!=b.startupNotification || a.profile!=b.profile;
}
static DWORD WINAPI worker(LPVOID) {
    using namespace xenosboost360;
    Sleep(1500);
    if(stopRequested || !supportedKernel() || !mountStorage())return 0;
    note("plugin_auto_start");
    if(exists("XB360Hdd:\\XenosBoost360\\XenosBoost360.disable")){note("disabled_by_marker");return 0;}
    currentTitle=(TitleFn)resolve("xam.xex",463);
    loaderState=(LoaderFn)resolve("xam.xex",1191);
    uiActive=(BoolFn)resolve("xam.xex",748);
    guideInvoked=(BoolFn)resolve("xam.xex",746);
    queueNotify=(NotifyFn)resolve("xam.xex",656);
    ExecutionFn exec=(ExecutionFn)resolve("xam.xex",640);
    if(!currentTitle || !loaderState){note("required_export_missing");return 0;}
    if(!uiActive || !guideInvoked)note("guide_detection_unavailable");
    if(!queueNotify)note("native_notifications_unavailable");
    Settings cfg;ConfigResult initial=loadConfiguration(settingsPath,cfg);
    if(initial==ConfigMissing && !saveConfiguration(settingsPath,cfg))note("default_settings_save_failed");
    Diagnostics log(logPath,oldPath);bool logging=log.boot(GetTickCount());
    DWORD lastId=0,lastMeta=0,stableSince=GetTickCount(),menuAt=0;
    bool first=true,wasRunning=false,refresh=true,menuPending=false,startupDue=true;
    State state;Settings previous;GuideGate gate;
    PluginToast toastDue=NoPluginToast;
    UiPage menuPage=OverviewPage;
    while(!InterlockedCompareExchange(&stopRequested,0,0)) {
        if(exists("XB360Hdd:\\XenosBoost360\\XenosBoost360.disable"))break;
        DWORD now=GetTickCount(),id=currentTitle();bool running=loaderState()==5 && id!=0;
        if(jobFinished()) {
            ObDereferenceObject(uiThread);uiThread=0;
            if(job.result!=ERROR_SUCCESS)note("native_ui_cancelled_or_failed",job.result);
            else if(job.kind==ToastJob)note("native_toast_requested",job.toast);
            else if(job.title==id && job.action!=NoAction && running) {
                if(job.action==ToggleRequest || job.action==NextQuality || job.action==NextProfile) {
                    Settings changed=job.cfg;
                    if(job.action==ToggleRequest)changed.enabled=!changed.enabled;
                    else if(job.action==NextQuality)changed.quality=static_cast<Quality>((changed.quality+1)%3);
                    else changed.profile=static_cast<GameProfile>((changed.profile+1)%3);
                    char path[260];
                    if(titleConfigurationPath(titlesPath,id,path) && saveConfiguration(path,changed)) {
                        note("title_settings_saved",id);refresh=true;menuPending=true;menuAt=now;
                    } else note("title_settings_save_failed",id);
                } else {
                    menuPage=job.action==OpenGraphics?GraphicsPage:job.action==OpenPerformance?PerformancePage:
                        job.action==OpenPerformanceInfo?PerformanceInfoPage:OverviewPage;
                    menuPending=true;menuAt=now;
                }
            }
        }
        if(first || id!=lastId || (running && !wasRunning)) {
            stableSince=now;menuPending=false;menuPage=OverviewPage;gate.reset();refresh=true;
            state=State();toastDue=NoPluginToast;
        }
        wasRunning=running;
        if(first || refresh || id!=lastId || now-lastMeta>=5000) {
            Settings next;ConfigResult config=loadTitleConfiguration(settingsPath,titlesPath,id,next);
            ExecutionId e={0};bool ok=readExecution(exec,id,e);
            if(currentTitle()!=id){Sleep(100);continue;}
            cfg=next;
            if(first || refresh || id!=lastId || different(cfg,previous))state.request(cfg);
            previous=cfg;
            metadata(id,ok?&e:0,cfg,config);
            first=false;refresh=false;lastId=id;lastMeta=now;
        }
        // No game render adapter exists. Enabling a request must produce Unsupported.
        PluginToast changedToast=stateToast(state.confirm(false,false));
        if(changedToast!=NoPluginToast)toastDue=changedToast;
        if(logging && !log.observe(now,id,cfg.enabled,state.status())){logging=false;note("diagnostics_write_failed");}
        bool guideOpen=running && uiActive && guideInvoked && uiActive() && guideInvoked();
        if(gate.observe(guideOpen,uiThread!=0,cfg.openOnGuide)) {
            menuPending=true;menuPage=OverviewPage;menuAt=now;note("guide_open_detected",id);
        }
        if(!running){menuPending=false;Sleep(100);continue;}
        // Do not dispatch into a title while it is still initializing.
        if(!uiThread && now-stableSince>=1500) {
            if(menuPending && cfg.openOnGuide && now-menuAt>=350) {
                menuPending=false;
                if(!dispatch(MenuJob,id,cfg,NoPluginToast,menuPage))note("native_menu_dispatch_failed");
            } else if(startupDue) {
                if(!cfg.startupNotification || !cfg.notifications)startupDue=false;
                else if(dispatch(ToastJob,id,cfg,LoadedToast))startupDue=false;
            } else if(toastDue!=NoPluginToast) {
                if(!cfg.notifications)toastDue=NoPluginToast;
                else if(dispatch(ToastJob,id,cfg,toastDue))toastDue=NoPluginToast;
            }
        }
        Sleep(100);
    }
    if(logging)log.finish(GetTickCount());
    note("plugin_worker_stopped");
    // Boot-resident lifetime only. Do not dynamically unload while a UI job runs.
    return 0;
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
