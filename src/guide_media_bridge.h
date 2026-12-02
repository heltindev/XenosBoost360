#ifndef XENOSBOOST360_GUIDE_MEDIA_BRIDGE_H
#define XENOSBOOST360_GUIDE_MEDIA_BRIDGE_H
// Included by resident.cpp. SDK types, XAM ordinals and worker mailbox are
// shared with the resident. Host calls all three exports on the owning XUI
// thread. No global message filters, fixed addresses or scene replacement.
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
typedef HXUIOBJ (APIENTRY *Outer)(HXUIOBJ);
typedef HRESULT (APIENTRY *Send)(HXUIOBJ,XUIMessage*);
typedef HRESULT (APIENTRY *PropId)(HXUIOBJ,LPCWSTR,DWORD*);
typedef HRESULT (APIENTRY *PropSet)(HXUIOBJ,DWORD,DWORD,const XUIElementPropVal*);
typedef void (APIENTRY *PropLife)(XUIElementPropVal*);
typedef HRESULT (APIENTRY *PropString)(XUIElementPropVal*,LPCWSTR);
static Create create;static Object destroy,unlinkElement;static Pair add;
static Id id;static Child child;static Valid valid;static Bounds bounds;
static Position position;static Outer outer;static Send send;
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
#endif
