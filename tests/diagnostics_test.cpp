#include "../src/diagnostics.h"
#include <cassert>
#include <fstream>
#include <sstream>
#include <string>
using namespace xenosboost360;
static std::string read(const char* path) {
    std::ifstream f(path);
    std::ostringstream out; out << f.rdbuf(); return out.str();
}
int main() {
    const char* path="diagnostics_test.log";
    const char* old="diagnostics_test.previous.log";
    remove(path); remove(old);
    Diagnostics d(path,old);
    assert(d.boot(0));
    assert(d.observe(100,0x12345678UL,false,Disabled));
    assert(d.observe(101,0x12345678UL,false,Disabled));
    assert(d.observe(200,0x12345678UL,true,Unsupported));
    assert(d.observe(5100,0x12345678UL,true,Unsupported));
    assert(d.observe(5200,0x87654321UL,true,Pending));
    assert(d.observe(5300,0x87654321UL,true,Active));
    assert(d.observe(10200,0x87654321UL,true,Active,150,5000,1200));
    assert(d.error(10300,0x80004005UL));
    assert(d.finish(10400));
    std::string s=read(path);
    assert(s.find("event=title_observed title_id=12345678")!=std::string::npos);
    assert(s.find("event=title_end title_id=12345678")!=std::string::npos);
    assert(s.find("event=title_observed title_id=87654321")!=std::string::npos);
    assert(s.find("status=unsupported")!=std::string::npos);
    assert(s.find("frames=150 window_ms=5000 gpu_us=1200")!=std::string::npos);
    assert(s.find("gpu_us=-1")!=std::string::npos);
    assert(s.find("error=80004005")!=std::string::npos);
    assert(s.find("tick_ms=101 ")==std::string::npos);
    assert(s.find("event=title_end title_id=87654321")!=std::string::npos);
    FILE* f=fopen(path,"ab"); assert(f);
    for(int i=0;i<1024;++i) { char buf[1024]={0}; assert(fwrite(buf,1,sizeof(buf),f)==sizeof(buf)); }
    fclose(f);
    assert(d.boot(11000));
    assert(read(old).find("event=title_observed")!=std::string::npos);
    assert(read(path).find("event=boot")!=std::string::npos);
    remove(path); remove(old);
    Diagnostics bad("missing-test-directory/diagnostics.log",old);
    assert(!bad.boot(0));
    std::puts("Diagnostics tests passed");
}
