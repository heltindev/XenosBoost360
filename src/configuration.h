#ifndef XENOSBOOST360_CONFIGURATION_H
#define XENOSBOOST360_CONFIGURATION_H
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include "settings.h"
#if defined(_XBOX)
#include <xtl.h>
#elif defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#endif

namespace xenosboost360 {
enum ConfigResult { ConfigLoaded, ConfigRecovered, ConfigMissing, ConfigInvalid, ConfigIoError };
namespace config_detail {
inline char* trim(char* s) {
    while (*s && isspace(static_cast<unsigned char>(*s))) ++s;
    char* end=s+strlen(s);
    while(end>s && isspace(static_cast<unsigned char>(end[-1]))) --end;
    *end=0; return s;
}
inline bool equal(const char* a,const char* b) {
    while(*a && *b) {
        if(tolower(static_cast<unsigned char>(*a++))!=tolower(static_cast<unsigned char>(*b++)))return false;
    }
    return *a==*b;
}
inline bool boolean(const char* s,bool& value) {
    if(equal(s,"true") || equal(s,"1")){value=true;return true;}
    if(equal(s,"false") || equal(s,"0")){value=false;return true;}
    return false;
}
inline bool suffix(const char* path,const char* tail,char (&out)[260]) {
    if(!path || !*path || strlen(path)+strlen(tail)>=sizeof(out))return false;
    strcpy(out,path);strcat(out,tail);return true;
}
inline ConfigResult read(const char* path,Settings& result) {
    FILE* f=fopen(path,"rb");
    if(!f) {
        // Distinguish inaccessible storage from a missing file when errno is available.
        return errno==ENOENT ? ConfigMissing : ConfigIoError;
    }
    char data[8193]; size_t count=fread(data,1,sizeof(data),f);
    bool failed=ferror(f)!=0; if(fclose(f)!=0)failed=true;
    if(failed)return ConfigIoError;
    if(count==sizeof(data) || memchr(data,0,count))return ConfigInvalid;
    data[count]=0;
    char section[48]={0}; unsigned seen=0; Settings next;
    char* line=data;
    // UTF-8 BOM is accepted; arbitrary binary/UTF-16 input is rejected.
    if(count>=3 && static_cast<unsigned char>(data[0])==0xEF &&
       static_cast<unsigned char>(data[1])==0xBB && static_cast<unsigned char>(data[2])==0xBF)line+=3;
    while(*line) {
        char* end=strchr(line,'\n'); if(end)*end=0;
        char* s=trim(line);
        if(strlen(s)>255)return ConfigInvalid;
        if(*s && *s!=';' && *s!='#') {
            char* comment=strpbrk(s,";#");if(comment)*comment=0;s=trim(s);
            if(*s=='[') {
                char* close=strchr(s,']');
                if(!close || *trim(close+1) || static_cast<size_t>(close-s-1)>=sizeof(section))return ConfigInvalid;
                *close=0;strcpy(section,trim(s+1));
            } else {
                char* split=strchr(s,'=');if(!split)return ConfigInvalid;
                *split=0;char* key=trim(s);char* value=trim(split+1);unsigned bit=0;
                if(equal(section,"Graphics") && equal(key,"Enabled")) {
                    bit=1;if(!boolean(value,next.enabled))return ConfigInvalid;
                } else if(equal(section,"Graphics") && equal(key,"Quality")) {
                    bit=2;
                    if(equal(value,"Low"))next.quality=Low;
                    else if(equal(value,"Medium"))next.quality=Medium;
                    else if(equal(value,"High"))next.quality=High;
                    else return ConfigInvalid;
                } else if(equal(section,"Interface") && equal(key,"Notifications")) {
                    bit=4;if(!boolean(value,next.notifications))return ConfigInvalid;
                } else if(equal(section,"Plugin") && equal(key,"OpenOnGuide")) {
                    bit=8;if(!boolean(value,next.openOnGuide))return ConfigInvalid;
                } else if(equal(section,"Plugin") && equal(key,"StartupNotification")) {
                    bit=16;if(!boolean(value,next.startupNotification))return ConfigInvalid;
                } else if(equal(section,"Performance") && equal(key,"Profile")) {
                    bit=32;
                    if(equal(value,"Original"))next.profile=OriginalProfile;
                    else if(equal(value,"Performance"))next.profile=PerformanceProfile;
                    else if(equal(value,"Quality"))next.profile=QualityProfile;
                    else return ConfigInvalid;
                } else if(equal(section,"Diagnostics") && equal(key,"ReadTemperatures")) {
                    bit=64;if(!boolean(value,next.readTemperatures))return ConfigInvalid;
                }
                if(bit && (seen&bit))return ConfigInvalid;
                seen|=bit;
            }
        }
        if(!end)break;line=end+1;
    }
    // Required v1 fields must be present; later sections are optional.
    if((seen&7)!=7)return ConfigInvalid;
    result=next;return ConfigLoaded;
}
inline bool replace(const char* from,const char* to) {
#if defined(_WIN32) || defined(_XBOX)
    for(unsigned attempt=0;attempt<5;++attempt) {
        if(MoveFileExA(from,to,MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)!=FALSE)return true;
#if defined(_WIN32) && !defined(_XBOX)
        // Host scanners can briefly hold a just-closed INI. Retry sharing/lock
        // conflicts only; permanent I/O errors still fail immediately.
        DWORD error=GetLastError();
        if((error!=ERROR_SHARING_VIOLATION && error!=ERROR_LOCK_VIOLATION) || attempt==4)return false;
        Sleep(10);
#else
        return false;
#endif
    }
    return false;
#else
    return rename(from,to)==0;
#endif
}
inline bool write(const char* path,const Settings& value) {
    char temp[260];if(!suffix(path,".tmp",temp))return false;
    FILE* f=fopen(temp,"wb");if(!f)return false;
    const char* quality=value.quality==Low?"Low":value.quality==High?"High":"Medium";
    int n=fprintf(f,"; XenosBoost360 configuration\n[Graphics]\nEnabled=%s\nQuality=%s\n\n[Interface]\nNotifications=%s\n\n[Plugin]\nOpenOnGuide=%s\nStartupNotification=%s\n\n[Performance]\nProfile=%s\n\n[Diagnostics]\nReadTemperatures=%s\n",
        value.enabled?"true":"false",quality,value.notifications?"true":"false",
        value.openOnGuide?"true":"false",value.startupNotification?"true":"false",gameProfileName(value.profile),value.readTemperatures?"true":"false");
    bool ok=n>=0;if(fflush(f)!=0)ok=false;if(fclose(f)!=0)ok=false;
    if(!ok){remove(temp);return false;}
    Settings verified;
    if(read(temp,verified)!=ConfigLoaded){remove(temp);return false;}
    if(!replace(temp,path)){remove(temp);return false;}
    return true;
}
} // namespace config_detail

// Single storage owner only. Paths and .bak/.tmp siblings must share a volume.
inline ConfigResult loadConfiguration(const char* path,Settings& value) {
    char backup[260];if(!config_detail::suffix(path,".bak",backup))return ConfigInvalid;
    Settings next;
    ConfigResult result=config_detail::read(path,next);
    if(result==ConfigLoaded){value=next;return result;}
    ConfigResult old=config_detail::read(backup,next);
    if(old==ConfigLoaded){value=next;return ConfigRecovered;}
    if(result==ConfigMissing && old!=ConfigMissing)return old;
    return result;
}
inline bool saveConfiguration(const char* path,const Settings& value) {
    if(value.quality<Low || value.quality>High)return false;
    if(value.profile<OriginalProfile || value.profile>QualityProfile)return false;
    char backup[260];if(!config_detail::suffix(path,".bak",backup))return false;
    Settings previous;
    ConfigResult result=config_detail::read(path,previous);
    if(result==ConfigIoError)return false;
    // Preserve the last known good backup if the primary was interrupted/corrupted.
    if(result==ConfigLoaded && !config_detail::write(backup,previous))return false;
    return config_detail::write(path,value);
}
inline bool titleConfigurationPath(const char* directory,unsigned long title,char (&out)[260]) {
    if(!directory || !*directory || !title || title>0xFFFFFFFFUL || strlen(directory)>230)return false;
    const size_t size=strlen(directory);
    sprintf(out,"%s%s%08lX.ini",directory,
        directory[size-1]=='/' || directory[size-1]=='\\'?"":"/",title);
    return true;
}
// Remove only this application's exact title profile and its recovery siblings.
// The caller owns storage and must reject stale UI jobs before calling.
inline bool resetTitleConfiguration(const char* directory,unsigned long title) {
    char path[260];if(!titleConfigurationPath(directory,title,path))return false;
    const char* tails[]={".tmp",".bak.tmp",".bak",""};
    bool ok=true;
    for(unsigned i=0;i<4;++i) {
        char item[260];if(!config_detail::suffix(path,tails[i],item))return false;
        errno=0;if(remove(item)!=0 && errno!=ENOENT)ok=false;
    }
    return ok;
}
inline bool saveScopedConfiguration(const char* global,const char* titles,
                                    unsigned long title,bool editGlobal,const Settings& value) {
    if(editGlobal)return saveConfiguration(global,value);
    char path[260];return titleConfigurationPath(titles,title,path) && saveConfiguration(path,value);
}
// Title profiles are complete settings snapshots, falling back to the global file.
inline ConfigResult loadTitleConfiguration(const char* global,const char* titles,
                                           unsigned long title,Settings& value) {
    Settings globalValue=value;
    ConfigResult base=loadConfiguration(global,globalValue);
    value=globalValue;
    char path[260];if(!titleConfigurationPath(titles,title,path))return base;
    Settings specific=globalValue;ConfigResult result=loadConfiguration(path,specific);
    if(result==ConfigLoaded || result==ConfigRecovered)value=specific;
    return result==ConfigMissing?base:result;
}
inline ConfigResult loadScopedConfiguration(const char* global,const char* titles,
                                             unsigned long title,bool editGlobal,Settings& value) {
    value=Settings();
    return editGlobal?loadConfiguration(global,value):loadTitleConfiguration(global,titles,title,value);
}
} // namespace xenosboost360
#endif
