#ifndef XENOSBOOST360_DIAGNOSTIC_REPORT_H
#define XENOSBOOST360_DIAGNOSTIC_REPORT_H
#include "configuration.h"

namespace xenosboost360 {
struct ReportSource { const char* label;const char* path; };
// Worker-only snapshot. At most 12 sources, each limited to its last 64 KiB.
// The old report survives any failed write; source files are never modified.
inline bool exportDiagnosticReport(const char* destination,const char* summary,
                                   const ReportSource* sources,size_t count) {
    if(!destination || !summary || !sources || count>12 || strlen(summary)>8192)return false;
    char temp[260];if(!config_detail::suffix(destination,".tmp",temp))return false;
    // A report must not overwrite one of the files it is collecting.
    for(size_t i=0;i<count;++i)
        if(!sources[i].path || !sources[i].label ||
           strcmp(destination,sources[i].path)==0 || strcmp(temp,sources[i].path)==0)return false;
    FILE* out=fopen(temp,"wb");if(!out)return false;
    bool ok=fprintf(out,"XenosBoost360 diagnostic report\n%s\n",summary)>=0;
    char buffer[2048];
    for(size_t i=0;i<count && ok;++i) {
        ok=fprintf(out,"\n=== %s ===\n",sources[i].label)>=0;
        if(!ok)break;
        errno=0;FILE* in=fopen(sources[i].path,"rb");
        if(!in){ok=fprintf(out,"[%s]\n",errno==ENOENT?"missing":"unreadable")>=0;continue;}
        if(fseek(in,0,SEEK_END)!=0){fclose(in);ok=false;break;}
        long size=ftell(in);
        if(size<0 || fseek(in,size>65536L?size-65536L:0,SEEK_SET)!=0){fclose(in);ok=false;break;}
        if(size>65536L)ok=fprintf(out,"[truncated: last 65536 bytes; first line may be partial]\n")>=0;
        // Bound bytes even if another process appends while this snapshot runs.
        long left=size>65536L?65536L:size;
        while(left>0 && ok) {
            size_t wanted=left>static_cast<long>(sizeof(buffer))?sizeof(buffer):static_cast<size_t>(left);
            size_t got=fread(buffer,1,wanted,in);
            if(got!=wanted){ok=false;break;}
            ok=fwrite(buffer,1,got,out)==got;left-=static_cast<long>(got);
        }
        if(ferror(in))ok=false;
        if(fclose(in)!=0)ok=false;
    }
    if(fflush(out)!=0)ok=false;
    if(fclose(out)!=0)ok=false;
    if(!ok || !config_detail::replace(temp,destination)){remove(temp);return false;}
    return true;
}
}
#endif
