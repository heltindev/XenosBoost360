// Experimental resident diagnostics module. No GPU hooks or Guide patches.
#include <xtl.h>
#include <stdio.h>
#include "diagnostics.h"

extern "C" {
DWORD XexGetModuleHandle(PCSTR name, PHANDLE handle);
DWORD XexGetProcedureAddress(HANDLE module, DWORD ordinal, PVOID* address);
DWORD ExCreateThread(PHANDLE handle, DWORD stack, LPDWORD id, PVOID startup,
                     LPTHREAD_START_ROUTINE entry, LPVOID param, DWORD flags);
VOID XapiThreadStartup(VOID (__cdecl* entry)(VOID*), VOID* param);
}
struct KernelVersion { WORD major, minor, build, qfe; };
struct ExecutionId { DWORD media, version, base, title; BYTE tail[8]; };
typedef DWORD (*TitleFn)();
typedef DWORD (*ExecutionFn)(ExecutionId**);
static volatile LONG stopRequested=0;
static const char* logPath="Hdd:\\XenosAA\\XenosAA.log";
static const char* oldPath="Hdd:\\XenosAA\\XenosAA.previous.log";
static const char* metaPath="Hdd:\\XenosAA\\Titles.log";
static const char* metaOld="Hdd:\\XenosAA\\Titles.previous.log";
static PVOID resolve(const char* name,DWORD ordinal) {
    HANDLE module=0; PVOID p=0;
    if(XexGetModuleHandle(name,&module)!=0 || !module) return 0;
    if(XexGetProcedureAddress(module,ordinal,&p)!=0) return 0;
    return p;
}
static bool supportedKernel() {
    const KernelVersion* k=(const KernelVersion*)resolve("xboxkrnl.exe",344);
    return k && k->major==2 && k->minor==0 && k->build==17559;
}
static bool optIn() {
    FILE* f=fopen("Hdd:\\XenosAA\\diagnostics.enable","rb");
    if(!f)return false; fclose(f);return true;
}
// Rotation and flushing take place only on the system worker.
static void metadata(DWORD id, const ExecutionId* e) {
    FILE* f=fopen(metaPath,"ab+"); if(!f)return;
    if(fseek(f,0,SEEK_END)!=0){fclose(f);return;}
    long size=ftell(f);
    if(size<0){fclose(f);return;}
    if(size>=1024L*1024L){
        fclose(f);remove(metaOld);
        if(rename(metaPath,metaOld)!=0)return;
        f=fopen(metaPath,"ab");if(!f)return;
    }
    MEMORYSTATUS mem={0};mem.dwLength=sizeof(mem);GlobalMemoryStatus(&mem);
    XVIDEO_MODE video={0};XGetVideoMode(&video);
    fprintf(f,"tick_ms=%lu title_id=%08lX metadata=%s media_id=%08lX version=%08lX base_version=%08lX output_width=%lu output_height=%lu available_physical_bytes=%lu internal_resolution=unknown gpu_us=unknown cpu_temp=unknown gpu_temp=unknown name=unknown\n",
        GetTickCount(),id,e?"available":"unavailable",e?e->media:0,e?e->version:0,e?e->base:0,
        video.dwDisplayWidth,video.dwDisplayHeight,(unsigned long)mem.dwAvailPhys);
    fflush(f);fclose(f);
}
static bool readExecution(ExecutionFn fn,TitleFn title,DWORD id,ExecutionId& result) {
    if(!fn || !id)return false;
    __try {
        ExecutionId* p=0;
        if(fn(&p)!=0 || !p)return false;
        result=*p;
        return result.title==id && title()==id;
    } __except(EXCEPTION_EXECUTE_HANDLER) { return false; }
}
static DWORD WINAPI worker(LPVOID) {
    // No storage creation at boot. Explicit test folder and opt-in marker required.
    Sleep(1500);
    if(!optIn() || !supportedKernel())return 0;
    xenosaa::Diagnostics log(logPath,oldPath);
    if(!log.boot(GetTickCount()))return 0;
    TitleFn title=(TitleFn)resolve("xam.xex",463);
    ExecutionFn exec=(ExecutionFn)resolve("xam.xex",640);
    if(!title){log.error(GetTickCount(),0xE0010001);return 0;}
    DWORD lastId=0, lastMeta=0; bool first=true;
    while(!InterlockedCompareExchange(&stopRequested,0,0)){
        if(!optIn())break;
        DWORD now=GetTickCount(), id=title();
        // No renderer exists in this module. Never report AA active.
        if(!log.observe(now,id,false,xenosaa::Disabled))break;
        if(first || id!=lastId || now-lastMeta>=5000){
            ExecutionId e={0};
            bool ok=readExecution(exec,title,id,e);
            metadata(id,ok?&e:0);
            first=false;lastId=id;lastMeta=now;
        }
        Sleep(500);
    }
    log.finish(GetTickCount());
    return 0;
}
BOOL APIENTRY DllMain(HANDLE module,DWORD reason,LPVOID reserved) {
    if(reason==DLL_PROCESS_ATTACH){
        // System thread survives title switches. Experimental: no dynamic unload.
        HANDLE thread=0;DWORD id=0;
        DWORD rc=ExCreateThread(&thread,0x8000,&id,(PVOID)XapiThreadStartup,worker,0,0x2|CREATE_SUSPENDED);
        if(rc!=0 || !thread)return FALSE;
        SetThreadPriority(thread,THREAD_PRIORITY_LOWEST);
        ResumeThread(thread);CloseHandle(thread);
    } else if(reason==DLL_PROCESS_DETACH) InterlockedExchange(&stopRequested,1);
    return TRUE;
}
