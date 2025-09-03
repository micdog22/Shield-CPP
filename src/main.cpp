#include "Security.h"
#include "KeyAdminValidate.h"
#include <iostream>
#include <unordered_map>
#include <string>

int main(int argc, char** argv){
    if (Security::DebuggerDetected()){
        std::cerr << "[seguranca] depurador detectado — encerrando.\n";
        return 10;
    }
    if (!Security::SelfIntegrityOK()){
        std::cerr << "[seguranca] falha de integridade (self.crc32 nao confere).\n";
        return 11;
    }

    std::unordered_map<std::string,std::string> args;
    for (int i=1;i<argc;++i){
        std::string a = argv[i];
        if (a.rfind("--",0)==0 && i+1<argc) args[a]=argv[++i];
    }

    if (args.count("--cliente_hash") && args.count("--software_id") && args.count("--key")){
        auto base = args.count("--base") ? args["--base"] : "https://keyadmin.online";
        auto r = KeyAdmin::Validate(base, args["--cliente_hash"], args["--software_id"], args["--key"]);
        std::cout << "[KeyAdmin HTTP " << r.status << "]\n" << r.body << "\n";
        if (r.body.find("\"ok\":true")!=std::string::npos || r.body.find("\"success\":true")!=std::string::npos){
            std::cout << "Licenca OK — siga para iniciar seu app.\n";
            return 0;
        } else {
            std::cerr << "Licenca invalida.\n";
            return 12;
        }
    } else {
        std::cout << "Checagens locais OK. (Sem parametros de KeyAdmin)\n";
    }
    return 0;
}
