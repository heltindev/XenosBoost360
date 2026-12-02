#ifndef XENOSBOOST360_QUALITY_H
#define XENOSBOOST360_QUALITY_H
#include "settings.h"
namespace xenosboost360 {
struct QualityParameters { float minimumContrast, relativeContrast, span, detailed; };
inline QualityParameters qualityParameters(Quality quality) {
    QualityParameters p={0.0312f,0.125f,8.0f,1.0f};
    if(quality==Low){p.minimumContrast=0.0625f;p.relativeContrast=0.25f;p.span=4;p.detailed=0;}
    else if(quality==High){p.minimumContrast=0.0156f;p.relativeContrast=0.063f;p.span=12;}
    return p;
}
inline const char* qualityName(Quality q) { return q==Low?"Low":q==High?"High":"Medium"; }
// Limit the standalone render target to 720p; a 1080p output is scaled by presentation.
// Full 1080p render targets need a verified eDRAM tiling path.
inline void demoResolution(unsigned long outputWidth,unsigned long outputHeight,
                           unsigned long& width,unsigned long& height) {
    width=1280;height=720;
    if(outputWidth>=640 && outputHeight>=480 && outputWidth<=1280 && outputHeight<=720) {
        width=outputWidth;height=outputHeight;
    }
}
}
#endif
