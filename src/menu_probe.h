#ifndef XENOSBOOST360_MENU_PROBE_H
#define XENOSBOOST360_MENU_PROBE_H
// Only included in the explicitly selected menu probe build. No XUI hooks,
// automatic writes to system UI, sensor queries, patching or startup UI.
extern "C" {
DWORD XexGetModuleHandle(PCSTR name,PHANDLE handle);
DWORD XexGetProcedureAddress(HANDLE module,DWORD ordinal,PVOID* address);
UCHAR KeGetCurrentProcessType(VOID);
}
namespace menu_probe {
typedef BOOL (WINAPI *BoolFn)();
typedef DWORD (WINAPI *TitleFn)();
struct KernelVersion {WORD major,minor,build,qfe;};
static PVOID resolve(const char* module,DWORD ordinal) {
    HANDLE h=0;PVOID addr=0;
    if(XexGetModuleHandle(module,&h)!=0 || !h)return 0;
    return XexGetProcedureAddress(h,ordinal,&addr)==0?addr:0;
}
static BoolFn uiActive=0,guideInvoked=0;
static TitleFn titleId=0;
static DWORD expectedTitle=0;
static volatile LONG stage=0;
static volatile DWORD resultCode=ERROR_CANCELLED,buttonIndex=0xFFFFFFFF,callCode=0xFFFFFFFF,uiFault=0;
static MESSAGEBOX_RESULT result={0};
static XOVERLAPPED overlapped={0};
static LPCWSTR buttons[]={L"Diagnostics",L"Close"};
static const wchar_t* const text=L"XenosBoost360 loaded.\nMenu delivery test. Graphics / AA and Performance / FPS are unavailable.\nSelect Diagnostics to confirm the menu works, or Close to exit.";
static DWORD WINAPI show(LPVOID) {
    InterlockedExchange(&stage,1);
    __try {
        if(stopped || KeGetCurrentProcessType()!=1 || titleId()!=expectedTitle || uiActive()){
            resultCode=ERROR_CANCELLED;InterlockedExchange(&stage,4);return 0;
        }
        result.dwButtonPressed=0xFFFFFFFF;
        InterlockedExchange(&stage,2);
        DWORD rc=XShowMessageBoxUI(XUSER_INDEX_ANY,L"XenosBoost360",text,2,buttons,1,XMB_NOICON,&result,&overlapped);
        callCode=rc;
        InterlockedExchange(&stage,3);
        if(rc==ERROR_IO_PENDING)rc=XGetOverlappedResult(&overlapped,0,TRUE);
        resultCode=rc;
        buttonIndex=result.dwButtonPressed;
        InterlockedExchange(&stage,4);
    } __except(EXCEPTION_EXECUTE_HANDLER) {
        uiFault=GetExceptionCode();resultCode=ERROR_GEN_FAILURE;InterlockedExchange(&stage,5);
    }
    return 0;
}
static bool disabled() {
    char marker[128];strcpy(marker,logPath);char* tail=strrchr(marker,'\\');
    if(!tail)return true;
    strcpy(tail+1,"MenuProbe.disable");
    return GetFileAttributesA(marker)!=(DWORD)-1;
}
static void run() {
    if(disabled()){append("menu_probe_disabled_by_marker",0);return;}
    if(!append("menu_probe_kernel_check_begin",0))return;
    const KernelVersion* k=(const KernelVersion*)resolve("xboxkrnl.exe",344);
    if(!k || k->major!=2 || k->minor!=0 || k->build!=17559 || k->qfe!=0){
        append("menu_probe_kernel_unsupported",0);return;
    }
    if(!append("menu_probe_resolve_xam_begin",0))return;
    uiActive=(BoolFn)resolve("xam.xex",748);
    guideInvoked=(BoolFn)resolve("xam.xex",746);
    titleId=(TitleFn)resolve("xam.xex",463);
    DWORD mask=(uiActive?1:0)|(guideInvoked?2:0)|(titleId?4:0);
    if(!append("menu_probe_exports_mask",mask) || mask!=7)return;
    if(!append("menu_probe_wait_open_then_close_guide",0))return;
    xenosboost360::MenuProbeGate gate;
    DWORD last=0xFFFFFFFF;
    for(unsigned i=0;i<xenosboost360::MenuMaxPolls && !stopped;++i){
        if(i%10==0 && disabled()){append("menu_probe_disabled_by_marker",0);return;}
        DWORD title=titleId();
        bool active=uiActive()!=FALSE,guide=guideInvoked()!=FALSE;
        DWORD state=(active?1:0)|(guide?2:0);
        if(state!=last){if(!append("menu_probe_guide_flags",state))return;last=state;}
        if(gate.observe(title,active,guide)){
            expectedTitle=title;
            if(!append("menu_probe_user_trigger_title",title))return;
            if(!append("menu_probe_title_thread_create_begin",0))return;
            HANDLE thread=0;
            // Title execution context; no global hook or patch.
            DWORD rc=ExCreateThread(&thread,0x10000,0,(PVOID)XapiThreadStartup,show,0,0x100);
            if(thread)CloseHandle(thread);
            if(!append("menu_probe_title_thread_create_result",rc) || rc)return;
            LONG previous=-1;
            for(unsigned j=0;j<xenosboost360::MenuResultPolls && !stopped;++j){
                LONG s=InterlockedCompareExchange(&stage,0,0);
                if(s!=previous){if(!append("menu_probe_ui_stage",(DWORD)s))return;previous=s;}
                if(s>=4){
                    append("menu_probe_xshow_return",callCode);
                    append("menu_probe_ui_result",resultCode);
                    append("menu_probe_button_index",buttonIndex);
                    if(s==5)append("menu_probe_ui_exception",uiFault);
                    else if(xenosboost360::menuConfirmed(resultCode,buttonIndex))append("menu_probe_user_confirmed_diagnostics",0);
                    else append("menu_probe_closed_or_not_confirmed",resultCode);
                    return;
                }
                delay(xenosboost360::MenuPollMs);
            }
            append("menu_probe_ui_pending_timeout_no_forced_cancel",stage);
            return;
        }
        delay(xenosboost360::MenuPollMs);
    }
    append("menu_probe_no_trigger_within_window",0);
}
}
static void runMenuProbe(){menu_probe::run();}
#endif
