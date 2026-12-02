#include "../src/diagnostic_report.h"
#include <cassert>
#include <fstream>
#include <sstream>
#include <string>
using namespace xenosboost360;
static std::string read(const char* path) {
    std::ifstream f(path,std::ios::binary);std::ostringstream s;s<<f.rdbuf();return s.str();
}
int main() {
    const char* source="report_source.txt",*dest="report_test.txt";
    remove(source);remove(dest);remove("report_absent.txt");
    FILE* f=fopen(source,"wb");assert(f);fputs("first-marker\n",f);
    for(unsigned i=0;i<70000;++i)fputc('x',f);
    fputs("\nlast-marker\n",f);fclose(f);
    ReportSource sources[]={{"current log",source},{"missing log","report_absent.txt"}};
    assert(exportDiagnosticReport(dest,"game_fps=unknown",sources,2));
    std::string s=read(dest);
    assert(s.find("game_fps=unknown")!=std::string::npos);
    assert(s.find("first-marker")==std::string::npos && s.find("last-marker")!=std::string::npos);
    assert(s.find("[truncated:")!=std::string::npos && s.find("[missing]")!=std::string::npos);
    assert(s.size()<66500 && read(source).size()>70000);
    ReportSource conflict[]={{"self",dest}};
    assert(!exportDiagnosticReport(dest,"bad",conflict,1) && read(dest)==s);
    assert(!exportDiagnosticReport("missing-report-directory/out.txt","bad",sources,2));
    assert(!exportDiagnosticReport(dest,"bad",sources,13) && read(dest)==s);
    remove(source);remove(dest);
    puts("Bounded report export, missing sources and destination protection tests passed");
}
