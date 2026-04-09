#pragma once
#include <map>
#include <string>
namespace edge {
class CliArgs {
public:
    CliArgs(int argc, char** argv){ for(int i=1;i<argc;++i){ std::string k=argv[i]; if(k.rfind("--",0)==0){ if(i+1<argc && std::string(argv[i+1]).rfind("--",0)!=0) args_[k]=argv[++i]; else args_[k]="true"; }}}
    std::string get(const std::string& k, const std::string& d="") const { auto it=args_.find(k); return it==args_.end()?d:it->second; }
    bool has(const std::string& k) const { return args_.count(k); }
private:
    std::map<std::string,std::string> args_;
};
}
