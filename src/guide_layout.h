#ifndef XENOSBOOST360_GUIDE_LAYOUT_H
#define XENOSBOOST360_GUIDE_LAYOUT_H
namespace xenosboost360 {
// Exact basename check; reject unrelated scenes instead of attaching to them.
inline bool isGuideMainScene(const wchar_t* path) {
    if(!path)return false;
    const wchar_t* name=path;
    for(const wchar_t* c=path;*c;++c)if(*c==L'/' || *c==L'\\' || *c==L'#')name=c+1;
    const wchar_t expected[]=L"guidemain.xur";
    for(unsigned i=0;i<sizeof(expected)/sizeof(expected[0]);++i){
        wchar_t c=name[i];if(c>=L'A' && c<=L'Z')c+=L'a'-L'A';
        if(c!=expected[i])return false;if(!c)return true;
    }
    return false;
}
struct GuideRect {float x,y,w,h;};
inline bool guideRectValid(const GuideRect& r) {
    return r.x>=0 && r.y>=0 && r.w>0 && r.h>0 && r.x+r.w<=4096 && r.y+r.h<=4096;
}
inline bool guideOverlap(const GuideRect& a,const GuideRect& b) {
    return a.x<b.x+b.w && b.x<a.x+a.w && a.y<b.y+b.h && b.y<a.y+a.h;
}
// Only use a truly empty row of the same size as a known Media control.
// Never move existing controls or assume a free slot.
inline bool findGuideRow(float width,float height,const GuideRect& anchor,
                        const GuideRect* occupied,unsigned count,GuideRect& row) {
    if(!guideRectValid(anchor) || !(width>0 && height>0 && width<=4096 && height<=4096) ||
       !occupied || !count || count>128 || anchor.x+anchor.w>width || anchor.y+anchor.h>height)return false;
    for(unsigned i=0;i<count;++i)if(!guideRectValid(occupied[i]))return false;
    for(unsigned step=1;step<=32;++step)for(unsigned direction=0;direction<2;++direction) {
        GuideRect trial=anchor;
        trial.y=anchor.y+(direction?1.0f:-1.0f)*step*anchor.h;
        if(!guideRectValid(trial) || trial.y+trial.h>height)continue;
        bool free=true;
        for(unsigned j=0;j<count;++j)if(guideOverlap(trial,occupied[j])){free=false;break;}
        if(free){row=trial;return true;}
    }
    return false;
}
}
#endif
