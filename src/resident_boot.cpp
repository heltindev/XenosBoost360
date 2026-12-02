// v1.1.1 boot isolation build: no XAM, XUI, SMC, GPU or title queries.
// Never wait for a worker or open files from DllMain.
#include <xtl.h>
#include <stdio.h>
#include <string.h>
#include "boot_policy.h"
#ifdef XENOSBOOST360_MENU_PROBE
#include "menu_probe_policy.h"
#endif
extern "C" {
DWORD ExCreateThread(PHANDLE handle,DWORD stack,LPDWORD id,PVOID startup,
                     LPTHREAD_START_ROUTINE entry,LPVOID param,DWORD flags);
VOID XapiThreadStartup(VOID (__cdecl* entry)(VOID*),VOID* param);
LONG KeDelayExecutionThread(CHAR mode,BOOL alertable,PLARGE_INTEGER interval);
ULONG __cdecl DbgPrint(PCSTR format,...);
}
using namespace xenosboost360;
static volatile LONG stopped=0;
static volatile LONG threadResult=-1;
static volatile LONG attachReturned=0;
static DWORD entryTick=0,threadId=0;
static char logPath[128]={0},previousPath[128]={0};
static DWORD ioError=0;
static unsigned attemptedPaths=0;
static void delay(DWORD ms) {
    LARGE_INTEGER interval;interval.QuadPart=-static_cast<LONGLONG>(ms)*10000;
    KeDelayExecutionThread(0,FALSE,&interval);
}
static void debug(const char* event,DWORD code) {
#ifdef XENOSBOOST360_MENU_PROBE
    DbgPrint("XenosBoost360 v1.1.2-test.2 %s code=%08lX\n",event,code);
#else
    DbgPrint("XenosBoost360 v1.1.1 %s code=%08lX\n",event,code);
#endif
}
static bool append(const char* event,DWORD code) {
    debug(event,code);
    if(!logPath[0])return false;
    char line[256];
    int n=_snprintf(line,sizeof(line)-1,"tick_ms=%lu event=%s code=%08lX\r\n",
        GetTickCount(),event,code);
    if(n<=0 || n>=(int)sizeof(line))return false;
    HANDLE h=CreateFileA(logPath,GENERIC_WRITE,FILE_SHARE_READ,0,OPEN_ALWAYS,FILE_ATTRIBUTE_NORMAL,0);
    if(h==INVALID_HANDLE_VALUE){ioError=GetLastError();debug("log_open_failed",ioError);return false;}
    DWORD size=GetFileSize(h,0),written=0;
    bool ok=false;
    if(size!=(DWORD)-1 && canAppendBootLog(size,n) && SetFilePointer(h,0,0,FILE_END)!=(DWORD)-1) {
        ok=WriteFile(h,line,n,&written,0)!=FALSE && written==(DWORD)n;
        if(ok)ok=FlushFileBuffers(h)!=FALSE;
        if(!ok)ioError=GetLastError();
    } else ioError=ERROR_DISK_FULL;
    CloseHandle(h);
    if(!ok)debug("log_write_or_flush_failed",ioError);
    return ok;
}
static bool selectLog() {
    for(unsigned attempt=0;attempt<MaxStorageAttempts && !stopped;++attempt) {
        for(unsigned i=0;bootFolder(i) && !stopped;++i) {
            const char* path=bootFolder(i);
            ++attemptedPaths;
            // The installation directory must already exist. No drive links,
            // disk mounting, directory creation or probing unrelated paths.
            DWORD attr=GetFileAttributesA(path);
            if(attr==(DWORD)-1 || !(attr&FILE_ATTRIBUTE_DIRECTORY)){
                ioError=GetLastError();continue;
            }
            sprintf(logPath,"%s\\Boot.log",path);
            sprintf(previousPath,"%s\\Boot.previous.log",path);
            // Keep the prior boot log, including the last flushed checkpoint.
            if(GetFileAttributesA(logPath)!=(DWORD)-1) {
                if(GetFileAttributesA(previousPath)!=(DWORD)-1 && !DeleteFileA(previousPath)){
                    ioError=GetLastError();logPath[0]=0;continue;
                }
                if(!MoveFileA(logPath,previousPath)){
                    ioError=GetLastError();logPath[0]=0;continue;
                }
            }
#ifdef XENOSBOOST360_MENU_PROBE
            if(append("boot_log_open_v1_1_2_test_2",attempt+1))return true;
#else
            if(append("boot_log_open_v1_1_1",attempt+1))return true;
#endif
            logPath[0]=0;
        }
        if(attempt+1<MaxStorageAttempts && !stopped)delay(RetryDelayMs);
    }
    debug("storage_unavailable",ioError);
    return false;
}
static DWORD faultCode=0,faultAddress=0;
static LONG capture(EXCEPTION_POINTERS* e) {
    if(e && e->ExceptionRecord){
        faultCode=e->ExceptionRecord->ExceptionCode;
        faultAddress=(DWORD)e->ExceptionRecord->ExceptionAddress;
    }
    return EXCEPTION_EXECUTE_HANDLER;
}
#ifdef XENOSBOOST360_MENU_PROBE
#include "menu_probe.h"
#endif
static DWORD workerBody() {
    debug("worker_entered",0);
    // Delay disk access until after loader attach; do not infer boot readiness.
    delay(BootDelayMs);
    if(stopped)return 0;
    if(!selectLog())return 0;
    if(!append("dll_attach_tick",entryTick))return 0;
    if(!append("thread_create_status",(DWORD)threadResult))return 0;
    if(!append("thread_id",threadId))return 0;
    if(!append("attach_returning_flag",(DWORD)attachReturned))return 0;
    if(!append("storage_paths_attempted",attemptedPaths))return 0;
    if(!append("last_storage_error",ioError))return 0;
#ifdef XENOSBOOST360_MENU_PROBE
    if(!append("baseline_no_hooks_no_ui_until_checkpoints",0))return 0;
#else
    if(!append("diagnostic_only_no_hooks_no_ui_no_smc_no_gpu",0))return 0;
#endif
    if(!append("worker_alive_initial",0))return 0;
    for(unsigned i=1;i<=2 && !stopped;++i) {
        delay(CheckpointDelayMs);
        if(stopped)return 0;
        if(!append("worker_alive_checkpoint",i))return 0;
    }
    if(!append("baseline_checkpoints_complete",0))return 0;
#ifdef XENOSBOOST360_MENU_PROBE
    if(!stopped)runMenuProbe();
#endif
    append("worker_complete_idle_no_background_polling",0);
    return 0;
}
static DWORD WINAPI worker(LPVOID) {
    __try {return workerBody();}
    __except(capture(GetExceptionInformation())) {
        __try {append("worker_exception_code",faultCode);append("worker_exception_address",faultAddress);}
        __except(EXCEPTION_EXECUTE_HANDLER) {debug("exception_logging_failed",faultCode);}
        return 0;
    }
}
BOOL APIENTRY DllMain(HANDLE,DWORD reason,LPVOID) {
    if(reason==DLL_PROCESS_ATTACH) {
        entryTick=GetTickCount();
        debug("dll_process_attach",0);
        HANDLE thread=0;
        // System worker starts without a suspend/resume or priority operation.
        // No blocking I/O, loader lookups, hooks or waits in the attach path.
        DWORD rc=ExCreateThread(&thread,0x10000,&threadId,(PVOID)XapiThreadStartup,worker,0,0x2);
        InterlockedExchange(&threadResult,(LONG)rc);
        debug("thread_create_return",rc);
        if(thread)CloseHandle(thread);
        // Fail open: a diagnostic worker failure must not reject DLL attach.
        InterlockedExchange(&attachReturned,1);
        debug("dll_attach_returning",0);
    } else if(reason==DLL_PROCESS_DETACH) {
        InterlockedExchange(&stopped,1);
    }
    return TRUE;
}
