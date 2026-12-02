// Standalone visual prototype. Never load as a DashLaunch plugin.
#include <xtl.h>
#include <d3d9.h>
#include <stdio.h>
#include "diagnostics.h"
#include "../build/demo_vs.h"
#include "../build/demo_ps.h"
#include "../build/fxaa_texture.h"

struct Vertex { float x,y,z,w,u,v; };
static const Vertex quad[]={
    {-1,1,0,1,0,0},{1,1,0,1,1,0},
    {-1,-1,0,1,0,1},{1,-1,0,1,1,1}
};
static void note(const char* s) {
    FILE* f=fopen("game:\\XenosAA_demo.txt","a");
    if(f){fprintf(f,"%s\n",s); fclose(f);}
}
// Optional, explicitly requested notification experiment; no system patches.
typedef void (WINAPI *NotifyFn)(DWORD,DWORD,ULONGLONG,const wchar_t*,void*);
static void toast(const wchar_t* message) {
    HMODULE xam=GetModuleHandleA("xam.xex");
    NotifyFn fn=xam?reinterpret_cast<NotifyFn>(GetProcAddress(xam,reinterpret_cast<LPCSTR>(656))):0;
    if(fn){fn(0,0xFF,0,message,0);note("Native toast requested (delivery unverified)");}
    else note("Native notification export unavailable");
}
int main() {
    note("XenosAA standalone demo starting. A toggles AA; Y opens native settings dialog; X toggles experimental native toasts; B exits.");
    IDirect3D9* d3d=Direct3DCreate9(D3D_SDK_VERSION);
    if(!d3d){note("Direct3DCreate9 failed");return 1;}
    D3DPRESENT_PARAMETERS pp={0};
    pp.BackBufferWidth=1280; pp.BackBufferHeight=720;
    pp.BackBufferFormat=D3DFMT_X8R8G8B8;
    pp.BackBufferCount=1; pp.SwapEffect=D3DSWAPEFFECT_DISCARD;
    pp.PresentationInterval=D3DPRESENT_INTERVAL_ONE;
    IDirect3DDevice9* dev=0;
    if(FAILED(d3d->CreateDevice(0,D3DDEVTYPE_HAL,0,D3DCREATE_HARDWARE_VERTEXPROCESSING,&pp,&dev))){
        note("CreateDevice failed");d3d->Release();return 2;
    }
    D3DVERTEXELEMENT9 elements[]={
      {0,0,D3DDECLTYPE_FLOAT4,D3DDECLMETHOD_DEFAULT,D3DDECLUSAGE_POSITION,0},
      {0,16,D3DDECLTYPE_FLOAT2,D3DDECLMETHOD_DEFAULT,D3DDECLUSAGE_TEXCOORD,0},
      D3DDECL_END()
    };
    IDirect3DVertexDeclaration9* decl=0;
    IDirect3DVertexShader9* vs=0;
    IDirect3DPixelShader9* ps=0;
    IDirect3DPixelShader9* filter=0;
    IDirect3DTexture9* resolved=0;
    if(FAILED(dev->CreateVertexDeclaration(elements,&decl)) ||
       FAILED(dev->CreateVertexShader(reinterpret_cast<const DWORD*>(demo_vs),&vs)) ||
       FAILED(dev->CreatePixelShader(reinterpret_cast<const DWORD*>(demo_ps),&ps)) ||
       FAILED(dev->CreatePixelShader(reinterpret_cast<const DWORD*>(fxaa_texture),&filter)) ||
       FAILED(dev->CreateTexture(1280,720,1,0,D3DFMT_X8R8G8B8,D3DPOOL_DEFAULT,&resolved,0))){
        note("Shader or declaration creation failed");
        if(resolved)resolved->Release();if(filter)filter->Release();
        if(ps)ps->Release();if(vs)vs->Release();if(decl)decl->Release();
        dev->Release();d3d->Release();return 3;
    }
    dev->SetVertexDeclaration(decl);dev->SetVertexShader(vs);dev->SetPixelShader(ps);
    dev->SetRenderState(D3DRS_ZENABLE,FALSE);
    dev->SetRenderState(D3DRS_CULLMODE,D3DCULL_NONE);
    xenosaa::Diagnostics diag("game:\\XenosAA.log","game:\\XenosAA.previous.log");
    diag.boot(GetTickCount());
    bool enabled=false, applied=false, notify=false; WORD last=0; DWORD start=GetTickCount(), frames=0;
    note("Demo target resolution: 1280x720; other game metadata unavailable");
    LPCWSTR choices[]={L"Enable",L"Disable",L"Cancel"};
    XOVERLAPPED dialog={0}; MESSAGEBOX_RESULT result={0}; bool pending=false;
    while(true){
        XINPUT_STATE input={0};
        WORD buttons=0;
        if(XInputGetState(0,&input)==ERROR_SUCCESS)buttons=input.Gamepad.wButtons;
        if(pending && XHasOverlappedIoCompleted(&dialog)) {
            DWORD transferred=0; DWORD rc=XGetOverlappedResult(&dialog,&transferred,FALSE);
            if(rc==ERROR_SUCCESS && result.dwButtonPressed<2)enabled=result.dwButtonPressed==0;
            pending=false;last=buttons;
        }
        if(!pending && (buttons&XINPUT_GAMEPAD_Y) && !(last&XINPUT_GAMEPAD_Y)) {
            ZeroMemory(&dialog,sizeof(dialog));ZeroMemory(&result,sizeof(result));
            DWORD rc=XShowMessageBoxUI(0,L"XenosAA Settings",L"Experimental anti-aliasing for this demo only.",3,choices,enabled?0:1,0,&result,&dialog);
            pending=rc==ERROR_IO_PENDING;
            if(rc==ERROR_SUCCESS && result.dwButtonPressed<2)enabled=result.dwButtonPressed==0;
            else if(!pending && rc!=ERROR_SUCCESS)note("Native settings dialog request failed");
        }
        if(!pending && (buttons&XINPUT_GAMEPAD_B) && !(last&XINPUT_GAMEPAD_B))break;
        if(!pending && (buttons&XINPUT_GAMEPAD_A) && !(last&XINPUT_GAMEPAD_A))enabled=!enabled;
        if(!pending && (buttons&XINPUT_GAMEPAD_X) && !(last&XINPUT_GAMEPAD_X)) {
            notify=!notify; note(notify?"Experimental toasts enabled":"Experimental toasts disabled");
            if(notify)toast(L"XenosAA: Demo notifications enabled");
        }
        last=buttons;
        float opts[]={1.0f/1280,1.0f/720,0,0};
        dev->SetTexture(0,0);dev->SetPixelShader(ps);
        dev->SetPixelShaderConstantF(0,opts,1);
        dev->Clear(0,0,D3DCLEAR_TARGET,0xff000000,1.0f,0);
        dev->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP,2,quad,sizeof(Vertex));
        if(enabled){
            dev->Resolve(D3DRESOLVE_RENDERTARGET0,0,resolved,0,0,0,0,0,0,0);
            dev->SetPixelShader(filter);dev->SetTexture(0,resolved);
            dev->SetSamplerState(0,D3DSAMP_ADDRESSU,D3DTADDRESS_CLAMP);
            dev->SetSamplerState(0,D3DSAMP_ADDRESSV,D3DTADDRESS_CLAMP);
            dev->SetSamplerState(0,D3DSAMP_MINFILTER,D3DTEXF_LINEAR);
            dev->SetSamplerState(0,D3DSAMP_MAGFILTER,D3DTEXF_LINEAR);
            dev->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP,2,quad,sizeof(Vertex));
            dev->SetTexture(0,0);
        }
        dev->Present(0,0,0,0);
        if(applied!=enabled){applied=enabled;note(applied?"Demo AA submitted on":"Demo AA submitted off");
            if(notify)toast(applied?L"XenosAA: Demo anti-aliasing on":L"XenosAA: Demo anti-aliasing off");}
        ++frames;
        DWORD now=GetTickCount();
        diag.observe(now,0,enabled,applied?xenosaa::Active:xenosaa::Disabled,frames,now-start,-1);
        if(now-start>=5000){
            MEMORYSTATUS ms={0}; ms.dwLength=sizeof(ms); GlobalMemoryStatus(&ms);
            char line[160]; sprintf(line,"demo tick_ms=%lu submitted_frames=%lu elapsed_ms=%lu available_physical_bytes=%lu",now,frames,now-start,(unsigned long)ms.dwAvailPhys);
            note(line);start=now;frames=0;
        }
    }
    diag.finish(GetTickCount());note("Demo ended");
    resolved->Release();filter->Release();ps->Release();vs->Release();decl->Release();dev->Release();d3d->Release();
    return 0;
}
