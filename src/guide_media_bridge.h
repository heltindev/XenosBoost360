#ifndef XENOSBOOST360_GUIDE_MEDIA_BRIDGE_H
#define XENOSBOOST360_GUIDE_MEDIA_BRIDGE_H
// Included by resident.cpp. SDK types, XAM ordinals and worker mailbox are
// shared with the resident. Host calls all three exports on the owning XUI
// thread. No global message filters, fixed addresses or scene replacement.
#include "guide_layout.h"
namespace guide_media {
static HXUIOBJ parent=0,button=0;
static DWORD ownerThread=0;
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
typedef void (APIENTRY *PropLife)(XUIElementPropVal*);
typedef HRESULT (APIENTRY *PropString)(XUIElementPropVal*,LPCWSTR);
static Create create;static Object destroy,unlinkElement;static Pair add;
static Id id;static Child child;static Valid valid;static Bounds bounds;
static Position position;static GetPosition getPosition;static GetObject firstChild,nextChild;static Navigation navigation;static Outer outer;static Send send;
static PropId propId;static PropSet propSet;static PropLife construct,destruct;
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
    XB_UI(PropSet,propSet,0x37C);XB_UI(PropLife,construct,0x379);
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
    if(SUCCEEDED(hr))hr=setText(obj,L"XenosBoost360");
    if(SUCCEEDED(hr))hr=add(mediaParent,obj);
    if(FAILED(hr)){destroy(obj);return hr;}
    if(!reachable(obj)) {
        HRESULT detached=unlinkElement(obj);
        if(SUCCEEDED(detached))destroy(obj);
        return FAILED(detached)?detached:E_FAIL;
    }
    parent=mediaParent;button=obj;ownerThread=GetCurrentThreadId();
    InterlockedExchange(&guideBridgeAttached,1);
    return S_OK;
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
    if(!epoch)return FALSE;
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
// No stock lifecycle hook is installed here; the host must forward this event.
extern "C" __declspec(dllexport) HRESULT WINAPI XenosBoostGuideSceneReady(HXUIOBJ guideMain,LPCWSTR visual) {
    using namespace guide_media;
    using namespace xenosboost360;
    if(!InterlockedCompareExchange(&guideBridgeReady,0,0) || stopRequested || !guideMain || !visual || !*visual)return E_INVALIDARG;
    if(!bind() || !valid(guideMain))return E_FAIL;
    HXUIOBJ tabs=0,media=0,anchor=0;
    if(FAILED(child(guideMain,L"Tabscene",&tabs)) || !tabs ||
       FAILED(child(tabs,L"Tab3",&media)) || !media ||
       FAILED(child(media,L"btnPlaylist",&anchor)) || !anchor)return E_FAIL;
    if(button)return isOwner() && media==parent?S_FALSE:E_FAIL;
    GuideRect reference,row,occupied[128];float w=0,h=0;unsigned count=0;
    if(!rectangle(anchor,reference) || !getBounds(media,w,h))return E_FAIL;
    HXUIOBJ element=0;
    if(FAILED(firstChild(media,&element)))return E_FAIL;
    while(element) {
        if(count>=128 || !rectangle(element,occupied[count]))return E_FAIL;
        ++count;HXUIOBJ next=0;
        if(FAILED(nextChild(element,&next)) || next==element)return E_FAIL;
        element=next;
    }
    if(!findGuideRow(w,h,reference,occupied,count,row))return E_FAIL;
    return XenosBoostGuideAttach(media,row.x,row.y,row.w,row.h,visual);
}
#endif
