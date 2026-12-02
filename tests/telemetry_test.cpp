#include "../src/telemetry.h"
#include <cassert>
#include <cstring>
#include <cstdio>
using namespace xenosboost360;
int main() {
    unsigned long entry[]={0x7D8802A6UL,0x48044021UL,0x9421FF40UL,0x3D608017UL};
    assert(knownVdSwap17559(0x800C8B90UL,entry,4));
    assert(!knownVdSwap17559(0x800C8B94UL,entry,4));
    assert(!knownVdSwap17559(0x800C8B90UL,entry,3));
    entry[1]=0;assert(!knownVdSwap17559(0x800C8B90UL,entry,4));
    unsigned char reply[16]={0x07,128,65,64,70,0,60,192,35};
    Temperatures t=decodeTemperatures(reply,sizeof(reply));
    assert(t.validMask==15 && t.centiC[0]==6550 && t.centiC[1]==7025 && t.centiC[3]==3575);
    assert(decodeTemperatures(reply,8).validMask==0);
    assert(decodeTemperatures(0,16).validMask==0);
    reply[0]=0x01;assert(decodeTemperatures(reply,16).validMask==0);
    reply[0]=0x07;reply[1]=0;reply[2]=0;reply[4]=200;
    t=decodeTemperatures(reply,16);assert(t.validMask==12); // absent CPU, invalid GPU
    char name[128];unsigned short ascii[]={'H','a','l','o',' ', '4',0};
    assert(titleNameUtf8(ascii,7,name,sizeof(name)) && strcmp(name,"Halo 4")==0);
    unsigned short unicode[]={0x00E9,0xD83D,0xDE80,0};
    assert(titleNameUtf8(unicode,4,name,sizeof(name)));
    assert(strcmp(name,"\xC3\xA9\xF0\x9F\x9A\x80")==0);
    unsigned short controls[]={'x','\n',0},lone[]={0xD800,0},unterminated[]={'A','B'};
    assert(!titleNameUtf8(controls,3,name,sizeof(name)) && name[0]==0);
    assert(!titleNameUtf8(lone,2,name,sizeof(name)));
    assert(!titleNameUtf8(unterminated,2,name,sizeof(name)));
    assert(!titleNameUtf8(ascii,7,name,4) && name[0]==0);
    unsigned short quoted[]={'A','"','\\','B',0};
    assert(titleNameUtf8(quoted,5,name,sizeof(name)) && strcmp(name,"A'/B")==0);
    puts("SMC validation and bounded native title-name conversion tests passed");
}
