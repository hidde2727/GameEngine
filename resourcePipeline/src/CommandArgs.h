#ifndef ENGINE_RESOURCES_COMMMAND_ARGS_H
#define ENGINE_RESOURCES_COMMMAND_ARGS_H

#include "util/PCH.h"
#include "util/serialization/CommandArgs.h"

namespace Engine {

    struct CommandArgs {
        
        [[ =Util::Command::Help("The directory to output to") ]]
        [[ =Util::Command::ShortArg('o'), =Util::Command::Arg("output") ]]
        std::string _output = "";

        [[ =Util::Command::Help("If set, keeps the process running and processes resources if it sees file changes") ]]
        [[ =Util::Command::ShortArg('w'), =Util::Command::Arg("watch") ]]
        bool _watchDirectories = false;

        [[ =Util::Command::Help("The input directories") ]]
        [[ =Util::Command::DefaultPositionalArg() ]]
        std::vector<std::string> _inputDirectories;

        static CommandArgs Load(int c, char* v[]);

    };

}

#endif