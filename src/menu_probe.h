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
typedef VOID (WINAPI *NotifyFn)(DWORD,DWORD,ULONGLONG,PWCHAR,PVOID);
static NotifyFn notify=0;
static wchar_t welcome[]=L"XenosBoost360 loaded. Hold LB + RB + BACK, then release to open menu.";
static wchar_t gameWelcome[]=L"XenosBoost360 activated for this title. AA/FPS changes unavailable.";
struct KernelVersion {WORD major,minor,build,qfe;};
static PVOID resolve(const char* module,DWORD ordinal) {
    HANDLE h=0;PVOID addr=0;
    if(XexGetModuleHandle(module,&h)!=0 || !h)return 0;
    return XexGetProcedureAddress(h,ordinal,&addr)==0?addr:0;
}
static BoolFn uiActive=0,guideInvoked=0;
static TitleFn titleId=0;
static DWORD expectedTitle=0,expectedUser=XUSER_INDEX_ANY;
static volatile LONG stage=0;
static volatile DWORD resultCode=ERROR_CANCELLED,buttonIndex=0xFFFFFFFF,callCode=0xFFFFFFFF,uiFault=0;
static MESSAGEBOX_RESULT result={0};
static XOVERLAPPED overlapped={0};
static LPCWSTR buttons[]={L"Diagnostics",L"Close"};
static const wchar_t* const text=L"XenosBoost360 is loaded.\nOffline / local profiles supported by this test path.\nGraphics / AA and Performance / FPS are not implemented.\nSelect Diagnostics to confirm menu delivery, or Close to exit.";
static DWORD WINAPI show(LPVOID) {
    InterlockedExchange(&stage,1);
    __try {
        if(stopped || KeGetCurrentProcessType()!=1 || titleId()!=expectedTitle || uiActive()){
            resultCode=ERROR_CANCELLED;InterlockedExchange(&stage,4);return 0;
        }
        result.dwButtonPressed=0xFFFFFFFF;
        InterlockedExchange(&stage,2);
        DWORD rc=XShowMessageBoxUI(expectedUser,L"XenosBoost360",text,2,buttons,1,XMB_NOICON,&result,&overlapped);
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
static bool markerExists(const char* name) {
    char marker[128];strcpy(marker,logPath);char* tail=strrchr(marker,'\\');
    if(!tail)return true;
    if(strlen(name)>=40)return true;
    strcpy(tail+1,name);
    return GetFileAttributesA(marker)!=(DWORD)-1;
}
static bool disabled(){return markerExists("MenuProbe.disable");}
static DWORD pickUser() {
    DWORD firstConnected=XUSER_INDEX_ANY;
    for(DWORD i=0;i<4;++i){
        XINPUT_STATE input={0};
        DWORD rc=XInputGetState(i,&input);
        if(!append("input_initial_slot",(i<<24)|(rc&0xFFFFFF)))return XUSER_INDEX_ANY;
        XUSER_SIGNIN_STATE state=XUserGetSigninState(i);
        if(!append("profile_local_signin_state",(i<<24)|((DWORD)state&0xFFFFFF)))return XUSER_INDEX_ANY;
        if(rc==ERROR_SUCCESS && firstConnected==XUSER_INDEX_ANY)firstConnected=i;
        if(rc==ERROR_SUCCESS && xenosboost360::localProfile((unsigned)state))return i;
    }
    return firstConnected;
}
static bool toast(DWORD user,PWCHAR message,const char* before,const char* after) {
    if(!notify || markerExists("Notify.disable"))return true;
    if(!append(before,user))return false;
    // Console/exclamation type 34, conventional high priority 2; not friend-online
    // type 0. No Live authentication, permission patches or notification overrides.
    notify(34,user,2,message,0);
    return append(after,user); // void return: submission only, visibility unverified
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
    notify=(NotifyFn)resolve("xam.xex",656);
    DWORD mask=(uiActive?1:0)|(guideInvoked?2:0)|(titleId?4:0)|(notify?8:0);
    if(!append("menu_probe_exports_mask",mask) || !uiActive || !titleId)return;
    if(!append("offline_input_probe_begin",0))return;
    DWORD user=pickUser();
    if(!append("offline_selected_user",user))return;
    if(!toast(user,welcome,"startup_notification_call_begin","startup_notification_call_returned"))return;
    if(!append("menu_probe_wait_guide_or_lb_rb_back_release",0))return;
    xenosboost360::MenuProbeGate gate;
    xenosboost360::ControllerMenuGate chord[4];
    DWORD last=0xFFFFFFFF,lastTitle=0xFFFFFFFF,lastGameToast=0;
    DWORD inputPrevious[4]={0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFF};
    DWORD stableTitle=0;unsigned stable=0;
    bool menuAttempted=false;
    for(unsigned i=0;i<xenosboost360::MenuMaxPolls && !stopped;++i){
        if(i%10==0 && disabled()){append("menu_probe_disabled_by_marker",0);return;}
        DWORD title=titleId();
        bool active=uiActive()!=FALSE,guide=guideInvoked && guideInvoked()!=FALSE;
        if(title!=lastTitle){if(!append("menu_probe_current_title",title))return;lastTitle=title;}
        if(title!=stableTitle){stableTitle=title;stable=0;lastGameToast=0;}
        else if(stable<8)++stable;
        if(title && (title&0xFFFF0000)!=0xFFFE0000 && !active && stable>=8 && lastGameToast!=title){
            lastGameToast=title;
            if(!toast(user,gameWelcome,"title_notification_call_begin","title_notification_call_returned"))return;
        }
        if(i%240==0 && !append("menu_probe_heartbeat",i))return;
        DWORD state=(active?1:0)|(guide?2:0);
        if(state!=last){if(!append("menu_probe_guide_flags",state))return;last=state;}
        bool shortcut=false;DWORD chordUser=user;
        for(DWORD slot=0;slot<4;++slot){
            XINPUT_STATE input={0};DWORD rc=XInputGetState(slot,&input);
            if(inputPrevious[slot]!=rc){
                inputPrevious[slot]=rc;
                if(!append("input_slot_status",(slot<<24)|(rc&0xFFFFFF)))return;
            }
            if(chord[slot].observe(rc==ERROR_SUCCESS,input.Gamepad.wButtons) && !shortcut){
                shortcut=true;chordUser=slot;
            }
        }
        bool guideTrigger=gate.observe(title,active,guide);
        if(shortcut && !append("controller_chord_released",chordUser))return;
        if((shortcut || guideTrigger) && !menuAttempted && title && !active){
            menuAttempted=true;expectedTitle=title;expectedUser=shortcut?chordUser:user;
            if(!append(shortcut?"menu_trigger_controller":"menu_trigger_guide",expectedUser))return;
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
    append("menu_probe_no_trigger_within_30_minute_window",0);
}
}
static void runMenuProbe(){menu_probe::run();}
#endif
