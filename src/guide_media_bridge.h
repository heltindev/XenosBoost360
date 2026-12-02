#ifndef XENOSBOOST360_GUIDE_MEDIA_BRIDGE_H
#define XENOSBOOST360_GUIDE_MEDIA_BRIDGE_H
// Included by resident.cpp. SDK types, XAM ordinals and worker mailbox are
// shared with the resident. Host calls all three exports on the owning XUI
// thread. The optional auto-host uses a chained SDK filter, never fixed addresses or scene replacement.
#include "guide_layout.h"
namespace guide_media {
static HXUIOBJ parent=0,button=0;
static DWORD ownerThread=0;
static volatile LONG lastNativeStage=0,lastNativeResult=0;
static HRESULT nativeResult(LONG stage,HRESULT hr) {
    InterlockedExchange(&lastNativeResult,(LONG)hr);
    InterlockedExchange(&lastNativeStage,stage);
    return hr;
}
typedef HRESULT (APIENTRY *Create)(LPCWSTR,HXUIOBJ*);
typedef HRESULT (APIENTRY *Object)(HXUIOBJ);
typedef HRESULT (APIENTRY *Pair)(HXUIOBJ,HXUIOBJ);
typedef HRESULT (APIENTRY *Id)(HXUIOBJ,LPCWSTR*);
typedef HRESULT (APIENTRY *Child)(HXUIOBJ,LPCWSTR,HXUIOBJ*);
typedef BOOL (APIENTRY *Valid)(HXUIOBJ);
typedef HRESULT (APIENTRY *Bounds)(HXUIOBJ,float,float);
typedef HRESULT (APIENTRY *Position)(HXUIOBJ,const D3DXVECTOR3*);
typedef HRESULT (APIENTRY *GetPosition)(HXUIOBJ,D3DXVECTOR3*);
typedef HRESULT (APIENTRY *GetObject)(HXUIOBJ,HXUIOBJ*);
typedef HXUIOBJ (APIENTRY *Navigation)(HXUIOBJ,XUI_CONTROL_NAVIGATE,BOOL,BOOL);
typedef HXUIOBJ (APIENTRY *Outer)(HXUIOBJ);
typedef HRESULT (APIENTRY *Send)(HXUIOBJ,XUIMessage*);
typedef HRESULT (APIENTRY *PropId)(HXUIOBJ,LPCWSTR,DWORD*);
typedef HRESULT (APIENTRY *PropSet)(HXUIOBJ,DWORD,DWORD,const XUIElementPropVal*);
typedef HRESULT (APIENTRY *PropGet)(HXUIOBJ,DWORD,DWORD,XUIElementPropVal*);
typedef void (APIENTRY *PropLife)(XUIElementPropVal*);
typedef HRESULT (APIENTRY *PropString)(XUIElementPropVal*,LPCWSTR);
static Create create;static Object destroy,unlinkElement;static Pair add;
static Id id;static Child child;static Valid valid;static Bounds bounds;
static Position position;static GetPosition getPosition;static GetObject firstChild,nextChild;static Navigation navigation;static Outer outer;static Send send;
static PropId propId;static PropSet propSet;static PropGet propGet;static PropLife construct,destruct;static GetObject getParent;
static PropString propString;
static bool bind() {
#define XB_UI(type,name,ordinal) name=(type)resolve("xam.xex",ordinal);if(!name)return false
    XB_UI(Create,create,0x325);XB_UI(Object,destroy,0x326);
    XB_UI(Object,unlinkElement,0x384);XB_UI(Pair,add,0x328);
    XB_UI(Id,id,0x32E);XB_UI(Child,child,0x32A);
    XB_UI(Valid,valid,0x368);XB_UI(Bounds,bounds,0x336);
    XB_UI(Position,position,0x3B1);XB_UI(Outer,outer,0x33F);
    XB_UI(Send,send,0x35F);XB_UI(PropId,propId,0x348);
    XB_UI(GetPosition,getPosition,0x3DF);XB_UI(GetObject,firstChild,0x32B);
    XB_UI(GetObject,nextChild,0x330);XB_UI(Navigation,navigation,0x396);
    XB_UI(PropSet,propSet,0x37C);XB_UI(PropGet,propGet,0x347);XB_UI(GetObject,getParent,0x331);XB_UI(PropLife,construct,0x379);
    XB_UI(PropLife,destruct,0x37A);XB_UI(PropString,propString,0x37B);
#undef XB_UI
    return true;
}
static HRESULT setString(HXUIOBJ obj,LPCWSTR key,LPCWSTR value) {
    DWORD property=0;HRESULT hr=propId(obj,key,&property);
    if(FAILED(hr))return hr;
    __declspec(align(16)) BYTE storage[sizeof(XUIElementPropVal)];
    XUIElementPropVal* v=(XUIElementPropVal*)storage;
    construct(v);hr=propString(v,value);
    if(SUCCEEDED(hr))hr=propSet(obj,property,0,v);
    destruct(v);return hr;
}
static bool readString(HXUIOBJ obj,LPCWSTR key,wchar_t* out,unsigned cap) {
    DWORD property=0;if(!cap || FAILED(propId(obj,key,&property)))return false;
    __declspec(align(16)) BYTE storage[sizeof(XUIElementPropVal)];
    XUIElementPropVal* v=(XUIElementPropVal*)storage;construct(v);
    bool ok=false;
    if(SUCCEEDED(propGet(obj,property,0,v)) && v->type==XUI_EPT_STRING && v->szVal) {
        unsigned i=0;for(;i+1<cap && v->szVal[i];++i)out[i]=v->szVal[i];
        out[i]=0;ok=i!=0 && v->szVal[i]==0;
    }
    destruct(v);return ok;
}
static HRESULT setText(HXUIOBJ obj,LPCWSTR text) {
    XUIMessage msg;XUIMessageSetSourceText data;
    XuiMessageSetSourceText(&msg,&data,0,0,FALSE,text);
    return send(outer(obj),&msg);
}
static bool isOwner() {return ownerThread && ownerThread==GetCurrentThreadId();}
static bool getBounds(HXUIOBJ obj,float& w,float& h) {
    XUIMessage msg;struct XUIMessageGetBounds data;
    XuiMessageGetBounds(&msg,&data);
    if(FAILED(send(obj,&msg)) || !msg.bHandled)return false;
    w=data.fWidth;h=data.fHeight;return true;
}
static bool rectangle(HXUIOBJ obj,xenosboost360::GuideRect& r) {
    D3DXVECTOR3 pos;
    if(FAILED(getPosition(obj,&pos)) || !getBounds(obj,r.w,r.h))return false;
    r.x=pos.x;r.y=pos.y;return xenosboost360::guideRectValid(r);
}
static bool reachable(HXUIOBJ obj) {
    // Check reciprocal links using the native navigation resolver. Do not
    // rewrite stock NavUp/NavDown links or grab global controller input.
    HXUIOBJ above=navigation(obj,XUI_CONTROL_NAVIGATE_UP,TRUE,TRUE);
    HXUIOBJ below=navigation(obj,XUI_CONTROL_NAVIGATE_DOWN,TRUE,TRUE);
    return (above && above!=obj && navigation(above,XUI_CONTROL_NAVIGATE_DOWN,TRUE,TRUE)==obj) ||
           (below && below!=obj && navigation(below,XUI_CONTROL_NAVIGATE_UP,TRUE,TRUE)==obj);
}
}
// ABI v1: caller supplies a real Tab3 Media parent, a verified unoccupied
// rectangle and a compatible native button visual. The caller must wire the
// scene lifecycle and normal XUI notify path, and arrange focus navigation.
// Returns S_FALSE if already attached to that same scene.
extern "C" __declspec(dllexport) HRESULT WINAPI XenosBoostGuideAttach(
    HXUIOBJ mediaParent,float x,float y,float width,float height,LPCWSTR visual) {
    using namespace guide_media;
    if(!InterlockedCompareExchange(&guideBridgeReady,0,0) || stopRequested ||
       !mediaParent || !visual || !*visual || !(x>=0 && y>=0 && width>0 && height>0 &&
       x+width<=4096 && y+height<=4096))return E_INVALIDARG;
    if(button)return isOwner() && mediaParent==parent?S_FALSE:E_FAIL;
    if(!bind() || !valid(mediaParent))return E_FAIL;
    LPCWSTR name=0;
    if(FAILED(id(mediaParent,&name)) || !name || wcscmp(name,L"Tab3"))return E_INVALIDARG;
    HXUIOBJ duplicate=0;
    if(SUCCEEDED(child(mediaParent,L"XenosBoost360Entry",&duplicate)) && duplicate)return E_FAIL;
    HXUIOBJ obj=0;HRESULT hr=create(L"XuiButton",&obj);
    if(FAILED(hr) || !obj)return FAILED(hr)?hr:E_FAIL;
    hr=setString(obj,L"Id",L"XenosBoost360Entry");
    if(SUCCEEDED(hr))hr=setString(obj,L"Visual",visual);
    if(SUCCEEDED(hr))hr=bounds(obj,width,height);
    D3DXVECTOR3 pos(x,y,0);
    if(SUCCEEDED(hr))hr=position(obj,&pos);
    if(FAILED(hr)){destroy(obj);return nativeResult(20,hr);}
    // Attach before setting source text: the native visual may need its parent context.
    hr=add(mediaParent,obj);
    if(FAILED(hr)){destroy(obj);return nativeResult(21,hr);}
    hr=setText(obj,L"XenosBoost360");
    if(FAILED(hr) || !reachable(obj)) {
        HRESULT detached=unlinkElement(obj);
        if(SUCCEEDED(detached))destroy(obj);
        else {
            // Track our child even on failed rollback; do not create duplicates.
            parent=mediaParent;button=obj;ownerThread=GetCurrentThreadId();
            InterlockedExchange(&guideBridgeAttached,0);
            return nativeResult(24,detached);
        }
        return nativeResult(FAILED(hr)?22:23,FAILED(hr)?hr:E_FAIL);
    }
    parent=mediaParent;button=obj;ownerThread=GetCurrentThreadId();
    InterlockedExchange(&guideBridgeAttached,1);
    return nativeResult(25,S_OK);
}
// Call from the host's normal parent notification path, before stock
// handling. Only our own XN_PRESS is consumed, never global A-button input.
extern "C" __declspec(dllexport) BOOL WINAPI XenosBoostGuideNotify(HXUIOBJ mediaParent,XUIMessage* msg) {
    using namespace guide_media;
    if(!isOwner() || mediaParent!=parent || !button || !msg ||
       !InterlockedCompareExchange(&guideBridgeReady,0,0) || stopRequested ||
       msg->dwMessage!=XM_NOTIFY || !msg->pvData || msg->cbData<sizeof(XUINotify))return FALSE;
    const XUINotify* event=(const XUINotify*)msg->pvData;
    if(event->dwNotify!=XN_PRESS || event->hObjSource!=button || !valid(button))return FALSE;
    const DWORD epoch=activeEpoch;
    if(!epoch || !InterlockedCompareExchange(&guideInputEnabled,0,0))return FALSE;
    InterlockedExchange(&guidePressEpoch,(LONG)epoch);
    msg->bHandled=TRUE;return TRUE;
}
// Host must call before destroying its parent scene. Never detach from an
// arbitrary worker thread or touch another plugin's children.
extern "C" __declspec(dllexport) HRESULT WINAPI XenosBoostGuideDetach(HXUIOBJ mediaParent) {
    using namespace guide_media;
    if(!button)return S_FALSE;
    if(!isOwner() || mediaParent!=parent)return E_INVALIDARG;
    if(valid(button)) {
        HRESULT hr=unlinkElement(button);if(FAILED(hr))return hr;
        hr=destroy(button);if(FAILED(hr))return hr;
    }
    parent=0;button=0;ownerThread=0;
    InterlockedExchange(&guideBridgeAttached,0);
    return S_OK;
}
// Host calls on GuideMain scene initialization after its controls and visual
// are ready. Resolve Media Tab3, inspect actual children and select a free row.
// The optional automatic host below forwards a verified focus notification.
extern "C" __declspec(dllexport) HRESULT WINAPI XenosBoostGuideSceneReady(HXUIOBJ guideMain,LPCWSTR visual) {
    using namespace guide_media;
    using namespace xenosboost360;
    if(!InterlockedCompareExchange(&guideBridgeReady,0,0) || stopRequested || !guideMain || !visual || !*visual)return E_INVALIDARG;
    if(!bind() || !valid(guideMain))return nativeResult(10,E_FAIL);
    HXUIOBJ tabs=0,media=0,anchor=0;
    if(FAILED(child(guideMain,L"Tabscene",&tabs)) || !tabs)return nativeResult(11,E_FAIL);
    if(FAILED(child(tabs,L"Tab3",&media)) || !media)return nativeResult(12,E_FAIL);
    if(FAILED(child(media,L"btnPlaylist",&anchor)) || !anchor)return nativeResult(13,E_FAIL);
    if(button)return isOwner() && media==parent?S_FALSE:E_FAIL;
    GuideRect reference,row,occupied[128];float w=0,h=0;unsigned count=0;
    if(!rectangle(anchor,reference) || !getBounds(media,w,h))return nativeResult(14,E_FAIL);
    HXUIOBJ element=0;
    if(FAILED(firstChild(media,&element)))return E_FAIL;
    while(element) {
        if(count>=128 || !rectangle(element,occupied[count]))return E_FAIL;
        ++count;HXUIOBJ next=0;
        if(FAILED(nextChild(element,&next)) || next==element)return E_FAIL;
        element=next;
    }
    if(!findGuideRow(w,h,reference,occupied,count,row))return nativeResult(15,E_FAIL);
    return XenosBoostGuideAttach(media,row.x,row.y,row.w,row.h,visual);
}
// Narrow host adapter: invoke only on the owning HUD/XUI thread, after the
// original GuideMain creation and visual initialization have completed.
// No import patch or stock HUD callback installation is performed here.
extern "C" __declspec(dllexport) HRESULT WINAPI XenosBoostGuideOnSceneCreated(LPCWSTR scenePath,HXUIOBJ scene) {
    using namespace guide_media;
    if(!xenosboost360::isGuideMainScene(scenePath))return S_FALSE;
    if(!InterlockedCompareExchange(&guideBridgeReady,0,0) || stopRequested || !scene)return nativeResult(1,E_INVALIDARG);
    if(!bind() || !valid(scene))return nativeResult(2,E_FAIL);
    HXUIOBJ tabs=0,media=0,anchor=0;
    if(FAILED(child(scene,L"Tabscene",&tabs)) || !tabs || FAILED(child(tabs,L"Tab3",&media)) || !media ||
       FAILED(child(media,L"btnPlaylist",&anchor)) || !anchor)return nativeResult(3,E_FAIL);
    wchar_t visual[128];
    if(!readString(anchor,L"Visual",visual,128))return nativeResult(4,E_FAIL);
    return XenosBoostGuideSceneReady(scene,visual);
}
// Experimental XAM filter host. A filter can be context-local and the SDK
// callback timing is not verified on 17559 hardware. No arbitrary memory writes.
// Keep this in the explicitly experimental image until hardware evidence exists.
namespace guide_media {
typedef PFN_MESSAGE_FILTER (APIENTRY *SetFilter)(PFN_MESSAGE_FILTER);
static PFN_MESSAGE_FILTER previousFilter=0;
static volatile LONG filterBusy=0,filterInstalled=0,filterFaulted=0;
static volatile LONG autoStatus=0;
static HXUIOBJ lastAttempt=0;
static bool named(HXUIOBJ obj,LPCWSTR expected) {
    LPCWSTR name=0;return obj && valid(obj) && SUCCEEDED(id(obj,&name)) && name && !wcscmp(name,expected);
}
static bool discover(HXUIOBJ source,HXUIOBJ& root,HXUIOBJ& media,HXUIOBJ& anchor) {
    HXUIOBJ node=source;
    for(unsigned i=0;node && i<12;++i) {
        if(named(node,L"Tab3")) {
            HXUIOBJ tabs=0,check=0;
            if(FAILED(getParent(node,&tabs)) || !named(tabs,L"Tabscene") ||
               FAILED(getParent(tabs,&root)) || !root ||
               FAILED(child(root,L"Tabscene",&check)) || check!=tabs ||
               FAILED(child(tabs,L"Tab3",&check)) || check!=node ||
               FAILED(child(node,L"btnPlaylist",&anchor)) || !anchor)return false;
            media=node;return true;
        }
        HXUIOBJ next=0;if(!valid(node) || FAILED(getParent(node,&next)) || next==node)return false;
        node=next;
    }
    return false;
}
static void forgetScene() {
    parent=0;button=0;ownerThread=0;lastAttempt=0;
    InterlockedExchange(&guideBridgeAttached,0);
    InterlockedExchange(&guidePressEpoch,0);
    InterlockedExchange(&autoStatus,4);
}
static void observe(HXUIOBJ obj,XUIMessage* msg) {
    if(!msg || !InterlockedCompareExchange(&guideBridgeReady,0,0) || stopRequested || InterlockedCompareExchange(&filterFaulted,0,0))return;
    if(ownerThread && !isOwner())return;
    if(msg->dwMessage==XM_DESTROY) {
        // The XUI owner destroys its own subtree. Do not unlink during destroy.
        if(obj==parent || obj==button){forgetScene();}
        else if(obj==lastAttempt)lastAttempt=0;
        return;
    }
    if(msg->bHandled || !InterlockedCompareExchange(&guideInputEnabled,0,0))return;
    if(msg->dwMessage!=XM_NOTIFY || !msg->pvData || msg->cbData<sizeof(XUINotify))return;
    const XUINotify* n=(const XUINotify*)msg->pvData;
    if(button && n->dwNotify==XN_PRESS) {
        if(obj==parent && XenosBoostGuideNotify(parent,msg))InterlockedExchange(&autoStatus,3);
        return;
    }
    if(n->dwNotify!=XN_SET_FOCUS || button || !uiActive || !guideInvoked ||
       !uiActive() || !guideInvoked())return;
    if(!bind())return;
    HXUIOBJ root=0,media=0,anchor=0;
    if(!discover(n->hObjSource,root,media,anchor) || obj!=media || lastAttempt==media)return;
    lastAttempt=media;
    wchar_t visual[128];
    if(!readString(anchor,L"Visual",visual,128)){InterlockedExchange(&autoStatus,-1);return;}
    HRESULT hr=XenosBoostGuideSceneReady(root,visual);
    InterlockedExchange(&autoStatus,SUCCEEDED(hr)?2:-2);
}
static HRESULT APIENTRY filter(HXUIOBJ obj,XUIMessage* msg) {
    // Preserve the prior filter's result/handled state, including other plugins.
    HRESULT hr=previousFilter?previousFilter(obj,msg):S_OK;
    if(FAILED(hr) || InterlockedCompareExchange(&filterBusy,1,0)!=0)return hr;
    __try { observe(obj,msg); }
    __except(EXCEPTION_EXECUTE_HANDLER) {
        InterlockedExchange(&filterFaulted,1);
        InterlockedExchange(&guideInputEnabled,0);
        InterlockedExchange(&guideBridgeAttached,0);
        InterlockedExchange(&guidePressEpoch,0);
        InterlockedExchange(&autoStatus,-3);
    }
    InterlockedExchange(&filterBusy,0);
    return hr;
}
static bool installAutoHost() {
    SetFilter set=(SetFilter)resolve("xam.xex",0x3A6);
    if(!set || !bind())return false;
    // Install once per boot-resident lifetime. Never remove blindly: another
    // plugin may install its own filter later. Stopping makes ours pass-through.
    previousFilter=set(filter);
    if(previousFilter==filter)previousFilter=0;
    InterlockedExchange(&filterInstalled,1);return true;
}
}
#endif
