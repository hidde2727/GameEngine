#include "Application.h"

namespace Engine {

    int Application::Run(int c, char* v[]) {
        std::vector<std::string_view> argsVector(v, v+c);
        LOG(argsVector);
        CommandArgs args = CommandArgs::Load(c, v);
        LOG("DING DONG")
        LOG(args)
        return 0;
    }

}