#ifndef XENOSBOOST360_TELEMETRY_H
#define XENOSBOOST360_TELEMETRY_H
#include <stddef.h>

namespace xenosboost360 {
// Research fingerprint for the 17559 VdSwap entry reported by XenonFPS.
// A match is diagnostic evidence only: it does not install a hook or validate
// a framebuffer/command-stream ABI for image processing.
inline bool knownVdSwap17559(unsigned long address,const unsigned long* words,size_t count) {
    return address==0x800C8B90UL && words && count==4 &&
        words[0]==0x7D8802A6UL && words[1]==0x48044021UL &&
        words[2]==0x9421FF40UL && words[3]==0x3D608017UL;
}
struct Temperatures {
    unsigned validMask;
    unsigned centiC[4]; // CPU, GPU, eDRAM, chassis; never a control value
    Temperatures():validMask(0) { for(unsigned i=0;i<4;++i)centiC[i]=0; }
};
// SMC getter 0x07: four little-endian 8.8 Celsius values. Reject absent,
// truncated, unrelated and implausible data instead of displaying zero C.
inline Temperatures decodeTemperatures(const unsigned char* reply,size_t size) {
    Temperatures result;
    if(!reply || size!=16 || reply[0]!=0x07)return result;
    for(unsigned i=0;i<4;++i) {
        unsigned raw=reply[1+i*2]|(static_cast<unsigned>(reply[2+i*2])<<8);
        if(raw==0 || raw>150U*256U)continue;
        result.centiC[i]=(raw*100U+128U)/256U;result.validMask|=1U<<i;
    }
    return result;
}
// Bounded UTF-16 to UTF-8 conversion for native title-cache results. Reject
// missing terminators, lone surrogates and log-control characters. Never guess
// a game's name from its executable name or an unverified Title ID table.
inline bool titleNameUtf8(const unsigned short* input,size_t units,char* output,size_t capacity) {
    if(!output || !capacity)return false;
    output[0]=0;
    if(!input || !units)return false;
    size_t used=0;
    for(size_t i=0;i<units;++i) {
        unsigned long c=input[i];
        if(!c){output[used]=0;return used!=0;}
        if(c<32 || c==127){output[0]=0;return false;}
        if(c>=0xD800 && c<=0xDBFF) {
            if(i+1>=units || input[i+1]<0xDC00 || input[i+1]>0xDFFF){output[0]=0;return false;}
            c=0x10000+((c-0xD800)<<10)+(input[++i]-0xDC00);
        } else if(c>=0xDC00 && c<=0xDFFF){output[0]=0;return false;}
        // Keep the quoted log field unambiguous.
        if(c=='"')c='\'';
        if(c=='\\')c='/';
        unsigned n=c<0x80?1:c<0x800?2:c<0x10000?3:4;
        if(used+n>=capacity){output[0]=0;return false;}
        if(n==1)output[used++]=static_cast<char>(c);
        else {
            output[used++]=static_cast<char>((n==2?0xC0:n==3?0xE0:0xF0)|(c>>(6*(n-1))));
            for(unsigned part=n-1;part;--part)output[used++]=static_cast<char>(0x80|((c>>(6*(part-1)))&0x3F));
        }
    }
    output[0]=0;return false;
}
}
#endif
