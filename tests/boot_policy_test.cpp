#include "../src/boot_policy.h"
#include <cassert>
#include <cstring>
#include <cstdio>
using namespace xenosboost360;
int main(){
    assert(!strcmp(bootFolder(0),"Hdd1:\\APLICATIVOS\\XenosBoost360"));
    assert(!strcmp(bootFolder(1),"Hdd:\\APLICATIVOS\\XenosBoost360"));
    for(unsigned i=0;i<6;++i)assert(bootFolder(i) && strlen(bootFolder(i))<100);
    assert(!bootFolder(6));
    assert(canAppendBootLog(0,256));
    assert(canAppendBootLog(MaxLogBytes-1,1));
    assert(!canAppendBootLog(MaxLogBytes,1));
    assert(!canAppendBootLog(MaxLogBytes+1,0));
    assert(BootDelayMs>=10000 && MaxStorageAttempts==3);
    puts("Boot diagnostic path, bounded log and retry policy tests passed");
    return 0;
}
