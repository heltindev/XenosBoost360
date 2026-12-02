// Standalone visual prototype. Never load this title as a DashLaunch plugin.
#include <xtl.h>
#include <d3d9.h>
#include <stdio.h>
#include "diagnostics.h"
#include "configuration.h"
#include "quality.h"
#include "../build/demo_vs.h"
#include "../build/demo_ps.h"
#include "../build/fxaa_texture.h"

struct Vertex { float x,y,z,w,u,v; };
static const Vertex quad[]={
    {-1,1,0,1,0,0},{1,1,0,1,1,0},
    {-1,-1,0,1,0,1},{1,-1,0,1,1,1}
};
static const char* configPath="game:\\XenosBoost360.ini";
static void note(const char* s) {
    FILE* f=fopen("game:\\XenosBoost360_demo.txt","ab+");if(!f)return;
    if(fseek(f,0,SEEK_END)!=0){fclose(f);return;}
    if(ftell(f)>=1024L*1024L) {
        fclose(f);remove("game:\\XenosBoost360_demo.previous.txt");
        if(rename("game:\\XenosBoost360_demo.txt","game:\\XenosBoost360_demo.previous.txt")!=0)return;
        f=fopen("game:\\XenosBoost360_demo.txt","ab");if(!f)return;
    }
    fprintf(f,"tick_ms=%lu %s\n",GetTickCount(),s);fflush(f);fclose(f);
}
static void persist(const xenosboost360::Settings& cfg) {
    if(!xenosboost360::saveConfiguration(configPath,cfg))note("ERROR: settings save failed; running with in-memory settings");
}
typedef void (WINAPI *NotifyFn)(DWORD,DWORD,ULONGLONG,const wchar_t*,void*);
static void toast(xenosboost360::Event event) {
    if(event==xenosboost360::NoEvent)return;
    const wchar_t* message=event==xenosboost360::EnabledToast?L"XenosBoost360: Demo AA GPU work completed":
        event==xenosboost360::DisabledToast?L"XenosBoost360: Demo AA off":L"XenosBoost360: Demo filter unavailable";
    HMODULE xam=GetModuleHandleA("xam.xex");
    NotifyFn fn=xam?reinterpret_cast<NotifyFn>(GetProcAddress(xam,reinterpret_cast<LPCSTR>(656))):0;
    if(fn){fn(0,0xFF,0,message,0);note("Native toast requested; delivery unverified");}
    else note("Native notification export unavailable");
}
struct Completion {
    IDirect3DQuery9* query;bool pending,enabled;DWORD generation,tick;
    Completion():query(0),pending(false),enabled(false),generation(0),tick(0){}
};
struct Benchmark {
    int stage;DWORD start,frames;
    Benchmark():stage(-1),start(0),frames(0){}
    bool running()const{return stage>=0;}
    void begin(DWORD now){stage=0;start=now;frames=0;note("BENCHMARK started: Off, Low, Medium, High; each 2s warmup + 6s sample; submitted frames/s, not displayed FPS or GPU time");}
    void update(DWORD now) {
        if(!running())return;
        if(now-start>=2000)++frames;
        if(now-start>=8000) {
            char line[220];DWORD elapsed=now-start-2000;
            sprintf(line,"BENCHMARK mode=%s submitted_frames=%lu window_ms=%lu submitted_fps=%.3f gpu_us=unknown",
                stage==0?"Off":stage==1?"Low":stage==2?"Medium":"High",frames,elapsed,elapsed?1000.0*frames/elapsed:0);
            note(line);++stage;start=now;frames=0;
            if(stage==4){stage=-1;note("BENCHMARK completed; user settings restored");}
        }
    }
    xenosboost360::Settings settings(const xenosboost360::Settings& saved)const{
        xenosboost360::Settings s=saved;
        if(running()){s.enabled=stage!=0;s.quality=stage==1?xenosboost360::Low:stage==3?xenosboost360::High:xenosboost360::Medium;s.notifications=false;}
        return s;
    }
};
int main() {
    using namespace xenosboost360;
    note("Demo starting. A: AA; Left/Right: quality; Y: native dialog; X: experimental toasts; Back: defaults; Start: benchmark; B: exit");
    Settings cfg;cfg.notifications=false;
    ConfigResult config=loadConfiguration(configPath,cfg);
    if(config==ConfigRecovered)note("Recovered last known good settings from .bak");
    else if(config==ConfigInvalid || config==ConfigIoError)note("Settings unavailable or invalid; using defaults");
    // An unfinished previous run causes an AA-off recovery start.
    FILE* marker=fopen("game:\\XenosBoost360.running","rb");
    if(marker){fclose(marker);cfg.enabled=false;note("Previous run did not close cleanly; AA disabled for recovery");}
    marker=fopen("game:\\XenosBoost360.running","wb");
    bool marked=marker!=0;if(marker){fputs("running\n",marker);fclose(marker);}
    IDirect3D9* d3d=Direct3DCreate9(D3D_SDK_VERSION);
    if(!d3d){note("Direct3DCreate9 failed");return 1;}
    XVIDEO_MODE video={0};XGetVideoMode(&video);unsigned long width,height;
    demoResolution(video.dwDisplayWidth,video.dwDisplayHeight,width,height);
    D3DPRESENT_PARAMETERS pp={0};
    pp.BackBufferWidth=width;pp.BackBufferHeight=height;pp.BackBufferFormat=D3DFMT_X8R8G8B8;
    pp.BackBufferCount=1;pp.SwapEffect=D3DSWAPEFFECT_DISCARD;pp.PresentationInterval=D3DPRESENT_INTERVAL_ONE;
    IDirect3DDevice9* dev=0;
    if(FAILED(d3d->CreateDevice(0,D3DDEVTYPE_HAL,0,D3DCREATE_HARDWARE_VERTEXPROCESSING,&pp,&dev))){
        note("CreateDevice failed");d3d->Release();return 2;
    }
    D3DVERTEXELEMENT9 elements[]={
        {0,0,D3DDECLTYPE_FLOAT4,D3DDECLMETHOD_DEFAULT,D3DDECLUSAGE_POSITION,0},
        {0,16,D3DDECLTYPE_FLOAT2,D3DDECLMETHOD_DEFAULT,D3DDECLUSAGE_TEXCOORD,0},D3DDECL_END()
    };
    IDirect3DVertexDeclaration9* decl=0;IDirect3DVertexShader9* vs=0;
    IDirect3DPixelShader9* ps=0;IDirect3DPixelShader9* filter=0;IDirect3DTexture9* resolved=0;
    if(FAILED(dev->CreateVertexDeclaration(elements,&decl)) ||
       FAILED(dev->CreateVertexShader(reinterpret_cast<const DWORD*>(demo_vs),&vs)) ||
       FAILED(dev->CreatePixelShader(reinterpret_cast<const DWORD*>(demo_ps),&ps))){
        note("Scene resource creation failed");
        if(ps)ps->Release();if(vs)vs->Release();if(decl)decl->Release();
        dev->Release();d3d->Release();return 3;
    }
    bool canFilter=SUCCEEDED(dev->CreatePixelShader(reinterpret_cast<const DWORD*>(fxaa_texture),&filter)) &&
        SUCCEEDED(dev->CreateTexture(width,height,1,0,D3DFMT_X8R8G8B8,D3DPOOL_DEFAULT,&resolved,0));
    Completion completion[3];
    for(int i=0;i<3;++i)if(FAILED(dev->CreateQuery(D3DQUERYTYPE_EVENT,&completion[i].query)))canFilter=false;
    if(!canFilter)note("Filter resources unavailable; continuing with unfiltered scene");
    dev->SetVertexDeclaration(decl);dev->SetVertexShader(vs);
    dev->SetRenderState(D3DRS_ZENABLE,FALSE);dev->SetRenderState(D3DRS_CULLMODE,D3DCULL_NONE);
    Diagnostics diag("game:\\XenosBoost360.log","game:\\XenosBoost360.previous.log");
    bool logging=diag.boot(GetTickCount());
    if(!logging)note("Structured log unavailable");
    State state;state.request(cfg);
    WORD last=0;DWORD window=GetTickCount(),frames=0,generation=1;Benchmark bench;
    Settings previous=cfg;
    LPCWSTR choices[]={L"Enable",L"Disable",L"Cancel"};
    XOVERLAPPED dialog={0};MESSAGEBOX_RESULT result={0};bool pending=false;
    wchar_t description[300];
    while(true){
        XINPUT_STATE input={0};WORD buttons=0;
        if(XInputGetState(0,&input)==ERROR_SUCCESS)buttons=input.Gamepad.wButtons;
        WORD pressed=buttons&~last;last=buttons;bool changed=false;
        if(pending && XHasOverlappedIoCompleted(&dialog)) {
            DWORD transferred=0;DWORD rc=XGetOverlappedResult(&dialog,&transferred,FALSE);
            if(rc==ERROR_SUCCESS && result.dwButtonPressed<2){cfg.enabled=result.dwButtonPressed==0;changed=true;}
            pending=false;pressed=0;
        }
        if(!pending && (pressed&XINPUT_GAMEPAD_B))break;
        if(!pending && !bench.running()) {
            if(pressed&XINPUT_GAMEPAD_A){cfg.enabled=!cfg.enabled;changed=true;}
            if(pressed&XINPUT_GAMEPAD_DPAD_RIGHT){cfg.quality=static_cast<Quality>((cfg.quality+1)%3);changed=true;}
            if(pressed&XINPUT_GAMEPAD_DPAD_LEFT){cfg.quality=static_cast<Quality>((cfg.quality+2)%3);changed=true;}
            if(pressed&XINPUT_GAMEPAD_X){cfg.notifications=!cfg.notifications;changed=true;}
            if(pressed&XINPUT_GAMEPAD_BACK){cfg=Settings();cfg.notifications=false;changed=true;}
            if(pressed&XINPUT_GAMEPAD_START){if(canFilter)bench.begin(GetTickCount());else note("BENCHMARK unavailable: filter resources are not ready");}
            if((pressed&XINPUT_GAMEPAD_Y) && !bench.running()) {
                swprintf(description,L"Demo only. Requested AA: %s. Quality: %s.\nLeft/Right: quality. X: experimental notifications. Back: defaults. Start: benchmark.\nRender target: %lux%lu. Settings save automatically.",
                    cfg.enabled?L"On":L"Off",cfg.quality==Low?L"Low":cfg.quality==High?L"High":L"Medium",width,height);
                ZeroMemory(&dialog,sizeof(dialog));ZeroMemory(&result,sizeof(result));
                DWORD rc=XShowMessageBoxUI(0,L"XenosBoost360 Settings",description,3,choices,cfg.enabled?0:1,0,&result,&dialog);
                pending=rc==ERROR_IO_PENDING;
                if(rc==ERROR_SUCCESS && result.dwButtonPressed<2){cfg.enabled=result.dwButtonPressed==0;changed=true;}
                else if(!pending && rc!=ERROR_SUCCESS)note("Native settings dialog request failed");
            }
        }
        if(changed)persist(cfg);
        Settings current=bench.settings(cfg);
        if(current.enabled!=previous.enabled || current.quality!=previous.quality || current.notifications!=previous.notifications) {
            ++generation;state.request(current);previous=current;
            char line[120];sprintf(line,"Settings requested enabled=%d quality=%s notifications=%d",current.enabled,qualityName(current.quality),current.notifications);note(line);
        }
        DWORD now=GetTickCount();
        for(int i=0;i<3;++i)if(completion[i].pending) {
            BOOL done=FALSE;HRESULT rc=completion[i].query->GetData(&done,sizeof(done),0);
            if(rc==S_OK && done) {
                if(completion[i].generation==generation)toast(state.confirm(canFilter,completion[i].enabled));
                completion[i].pending=false;
            } else if(FAILED(rc) || now-completion[i].tick>2000) {
                if(canFilter)note("GPU completion unavailable or timed out; filter bypassed");
                canFilter=false;completion[i].pending=false;
            }
        }
        if(!canFilter){
            toast(state.confirm(false,false));
            if(bench.running()){bench.stage=-1;note("BENCHMARK invalidated: filter unavailable; partial results must be discarded");}
        }
        float opts[]={1.0f/width,1.0f/height,0,0};
        dev->SetTexture(0,0);dev->SetPixelShader(ps);dev->SetPixelShaderConstantF(0,opts,1);
        dev->Clear(0,0,D3DCLEAR_TARGET,0xff000000,1.0f,0);
        dev->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP,2,quad,sizeof(Vertex));
        bool submitted=current.enabled && canFilter;
        if(submitted) {
            QualityParameters q=qualityParameters(current.quality);
            float parameters[]={q.minimumContrast,q.relativeContrast,q.span,q.detailed};
            dev->Resolve(D3DRESOLVE_RENDERTARGET0,0,resolved,0,0,0,0,0,0,0);
            dev->SetPixelShader(filter);dev->SetTexture(0,resolved);
            dev->SetPixelShaderConstantF(1,parameters,1);
            dev->SetSamplerState(0,D3DSAMP_ADDRESSU,D3DTADDRESS_CLAMP);dev->SetSamplerState(0,D3DSAMP_ADDRESSV,D3DTADDRESS_CLAMP);
            dev->SetSamplerState(0,D3DSAMP_MINFILTER,D3DTEXF_LINEAR);dev->SetSamplerState(0,D3DSAMP_MAGFILTER,D3DTEXF_LINEAR);
            dev->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP,2,quad,sizeof(Vertex));dev->SetTexture(0,0);
        }
        // Event query confirms completion of GPU commands, not visible image quality.
        if(canFilter)for(int i=0;i<3;++i)if(!completion[i].pending) {
            HRESULT rc=completion[i].query->Issue(D3DISSUE_END);
            if(SUCCEEDED(rc)){completion[i].pending=true;completion[i].enabled=submitted;completion[i].generation=generation;completion[i].tick=now;}
            else {canFilter=false;note("GPU event submission failed; filter bypassed");}
            break;
        }
        dev->Present(0,0,0,0);++frames;now=GetTickCount();
        bench.update(now);
        if(logging && !diag.observe(now,0,current.enabled,state.status(),frames,now-window,-1)){logging=false;note("Structured log write failed");}
        if(now-window>=5000) {
            MEMORYSTATUS ms={0};ms.dwLength=sizeof(ms);GlobalMemoryStatus(&ms);
            char line[260];sprintf(line,"demo submitted_frames=%lu window_ms=%lu available_physical_bytes=%lu render_width=%lu render_height=%lu output_width=%lu output_height=%lu quality=%s gpu_us=unknown",
                frames,now-window,(unsigned long)ms.dwAvailPhys,width,height,video.dwDisplayWidth,video.dwDisplayHeight,qualityName(current.quality));
            note(line);window=now;frames=0;
        }
    }
    if(bench.running())note("BENCHMARK cancelled");
    if(logging)diag.finish(GetTickCount());
    // Finish submitted work before releasing the texture and query storage.
    dev->BlockUntilIdle();
    for(int i=0;i<3;++i)if(completion[i].query)completion[i].query->Release();
    if(resolved)resolved->Release();if(filter)filter->Release();
    ps->Release();vs->Release();decl->Release();dev->Release();d3d->Release();
    if(marked)remove("game:\\XenosBoost360.running");
    note("Demo ended cleanly");return 0;
}
