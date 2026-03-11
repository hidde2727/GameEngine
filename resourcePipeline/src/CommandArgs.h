#ifndef ENGINE_RESOURCES_COMMMAND_ARGS_H
#define ENGINE_RESOURCES_COMMMAND_ARGS_H

#include "util/PCH.h"
#include "util/serialization/CommandArgs.h"

namespace Engine {

    struct CommandArgs {
        
        [[ Util::Command::Description("The directory to output to") ]]
        [[ Util::Command::ShortArg("o"). Util::Command::Arg("output") ]]
        std::string _output;

    };

}

#endif