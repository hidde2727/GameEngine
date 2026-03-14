#include "CommandArgs.h"
#include "util/serialization/CommandArgs.h"

namespace Engine {
    CommandArgs CommandArgs::Load(int c, char* v[]) {
        Util::CommandArgsParser<CommandArgs> parser;
        return parser.Parse(c, v).value_or(CommandArgs());
    }
}