#include "../src/configuration.h"
#include "../src/quality.h"
#include <cassert>
#include <string>
using namespace xenosboost360;
static void put(const char* path,const char* data) {
    FILE* f=fopen(path,"wb");assert(f);assert(fputs(data,f)>=0);assert(fclose(f)==0);
}
static void clear(const char* path) {
    remove(path);std::string p(path);remove((p+".bak").c_str());remove((p+".tmp").c_str());
    remove((p+".bak.tmp").c_str());
}
int main() {
    const char* path="config_test.ini";clear(path);
    Settings cfg;cfg.notifications=false;
    assert(loadConfiguration(path,cfg)==ConfigMissing);
    assert(!cfg.enabled && !cfg.notifications);
    cfg.enabled=true;cfg.quality=High;cfg.openOnGuide=false;cfg.startupNotification=false;cfg.profile=PerformanceProfile;
    assert(saveConfiguration(path,cfg));
    Settings loaded;assert(loadConfiguration(path,loaded)==ConfigLoaded);
    assert(loaded.enabled && loaded.quality==High && !loaded.notifications);
    assert(!loaded.openOnGuide && !loaded.startupNotification);
    assert(loaded.profile==PerformanceProfile);
    cfg.enabled=false;cfg.quality=Low;cfg.profile=QualityProfile;
    assert(saveConfiguration(path,cfg));
    assert(loadConfiguration(path,loaded)==ConfigLoaded && !loaded.enabled && loaded.quality==Low);
    assert(loaded.profile==QualityProfile);
    put(path,"[Graphics]\nEnabled=true\nQuality=Banana\n[Interface]\nNotifications=false\n");
    assert(loadConfiguration(path,loaded)==ConfigRecovered && loaded.quality==High);
    assert(loaded.profile==PerformanceProfile);
    cfg.quality=Medium;assert(saveConfiguration(path,cfg));
    remove(path);
    assert(loadConfiguration(path,loaded)==ConfigRecovered && loaded.quality==High);
    clear(path);
    put(path,"[Graphics]\nEnabled=true\nQuality=High\n");
    loaded.enabled=false;assert(loadConfiguration(path,loaded)==ConfigInvalid && !loaded.enabled);
    put(path,"[Graphics]\nEnabled=true\nEnabled=false\nQuality=High\n[Interface]\nNotifications=true\n");
    assert(loadConfiguration(path,loaded)==ConfigInvalid);
    put(path,"\xEF\xBB\xBF[Graphics]\r\n enabled = 1 ; comment\r\nQuality=low\r\n[Interface]\nNotifications=0\n[Future]\nOption=value\n");
    assert(loadConfiguration(path,loaded)==ConfigLoaded && loaded.enabled && loaded.quality==Low);
    assert(loaded.profile==OriginalProfile); // old INIs stay compatible
    const std::string valid="[Graphics]\nEnabled=false\nQuality=Medium\n[Interface]\nNotifications=true\n[Performance]\n";
    put(path,(valid+"Profile=pErFoRmAnCe\n").c_str());
    assert(loadConfiguration(path,loaded)==ConfigLoaded && loaded.profile==PerformanceProfile);
    put(path,(valid+"Profile=Quality\nProfile=Original\n").c_str());
    assert(loadConfiguration(path,loaded)==ConfigInvalid && loaded.profile==PerformanceProfile);
    put(path,(valid+"Profile=Turbo\n").c_str());
    assert(loadConfiguration(path,loaded)==ConfigInvalid && loaded.profile==PerformanceProfile);
    put(path,("[Graphics]\nEnabled="+std::string(300,'x')).c_str());
    assert(loadConfiguration(path,loaded)==ConfigInvalid);
    clear(path);
    assert(!saveConfiguration("missing-config-test-directory/settings.ini",cfg));
    char titlePath[260];
    assert(titleConfigurationPath(".",0x545408A7UL,titlePath));
    assert(std::string(titlePath)=="./545408A7.ini");
    clear(titlePath);
    assert(!titleConfigurationPath(".",0,titlePath));
    assert(saveConfiguration(path,cfg));
    Settings title;title.enabled=true;title.quality=High;title.profile=PerformanceProfile;
    assert(titleConfigurationPath(".",0x545408A7UL,titlePath));
    assert(saveConfiguration(titlePath,title));
    assert(loadTitleConfiguration(path,".",0x545408A7UL,loaded)==ConfigLoaded);
    assert(loaded.enabled && loaded.quality==High);
    assert(loaded.profile==PerformanceProfile);
    assert(loadTitleConfiguration(path,".",0x12345678UL,loaded)==ConfigLoaded);
    assert(!loaded.enabled && loaded.quality==Medium);
    assert(loaded.profile==QualityProfile);
    put(titlePath,"corrupt");
    assert(loadTitleConfiguration(path,".",0x545408A7UL,loaded)==ConfigInvalid);
    assert(!loaded.enabled && loaded.quality==Medium);
    assert(loaded.profile==QualityProfile); // corrupt title must not leak another profile
    clear(titlePath);clear(path);
    cfg.profile=static_cast<GameProfile>(99);
    assert(!saveConfiguration(path,cfg));
    assert(qualityParameters(Low).span<qualityParameters(Medium).span);
    assert(qualityParameters(High).minimumContrast<qualityParameters(Medium).minimumContrast);
    unsigned long width,height;demoResolution(1920,1080,width,height);
    assert(width==1280 && height==720);
    demoResolution(640,480,width,height);assert(width==640 && height==480);
    demoResolution(0,0,width,height);assert(width==1280 && height==720);
    puts("Configuration, recovery, per-title profiles and quality tests passed");
    return 0;
}
