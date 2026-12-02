#include "../src/guide_layout.h"
#include <cassert>
#include <cstdio>
using namespace xenosboost360;
int main(){
    assert(isGuideMainScene(L"GuideMain.xur"));
    assert(isGuideMainScene(L"memory://skin#GUIDEMAIN.XUR"));
    assert(isGuideMainScene(L"file://game:/hud/GuideMain.xur"));
    assert(!isGuideMainScene(L"GuideMain.xur.backup"));
    assert(!isGuideMainScene(L"OtherGuideMain.xur"));
    assert(!isGuideMainScene(0));
    GuideRect anchor={10,40,100,20},row;
    GuideRect used[]={{10,0,100,20},{10,40,100,20},{10,60,100,20}};
    assert(findGuideRow(120,80,anchor,used,3,row));
    assert(row.y==20 && row.x==10 && row.w==100);
    GuideRect full[]={{0,0,120,80}};
    assert(!findGuideRow(120,80,anchor,full,1,row));
    GuideRect collision[]={{5,19,110,22},{10,40,100,20},{10,60,100,20},{10,0,100,20}};
    assert(!findGuideRow(120,80,anchor,collision,4,row));
    assert(!findGuideRow(90,80,anchor,used,3,row));
    GuideRect invalid[]={{-1,0,100,20}};
    assert(!findGuideRow(120,80,anchor,invalid,1,row));
    assert(!findGuideRow(120,80,anchor,used,129,row));
    puts("Guide free-row layout policy tests passed");
    return 0;
}
