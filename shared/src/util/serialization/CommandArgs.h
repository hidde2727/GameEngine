#ifndef ENGINE_UTIL_COMMAND_ARGS_H
#define ENGINE_UTIL_COMMAND_ARGS_H

#include "util/PCH.h"
#include "util/Reflection.h"

namespace Engine {
namespace Util {

    namespace Command {
        struct ArgStruct { char const* _arg = nullptr; };
        consteval ArgStruct Arg(std::string arg) {
            // TODO replace with std::define_static_string (does not compile for some reason right now)
            std::meta::info array = std::meta::reflect_constant_string(arg);
            return ArgStruct{
                std::meta::extract<const char*>(array)
            };
        }
        struct ShortArg { char _arg = 0; };
        struct PositionalArg {
            const int _order = 0;

            bool operator<(const PositionalArg other) {
                return _order < other._order;
            }
        };
        struct DefaultPositionalArg {};
        struct HelpStruct { char const* _description = nullptr; };
        consteval HelpStruct Help(std::string arg) {
            // TODO replace with std::define_static_string (does not compile for some reason right now)
            std::meta::info array = std::meta::reflect_constant_string(arg);
            return HelpStruct{
                std::meta::extract<const char*>(array)
            };
        }
    }

    /**
     * @brief Used to deserialize command args
     * Example input class:
     * ```
     * 
     *    struct CommandArgs {
     *        
     *        [[ =Util::Command::Help("The directory to output to") ]]
     *        [[ =Util::Command::PositionalArg(0) ]]
     *        std::string _output = "";
     *
     *        [[ =Util::Command::Help("If set, keeps the process running and processes resources if it sees file changes") ]]
     *        [[ =Util::Command::ShortArg('w'), =Util::Command::Arg("watch") ]]
     *        bool _watchDirectories = false;
     *
     *        [[ =Util::Command::Help("The input directories") ]]
     *        [[ =Util::Command::DefaultPositionalArg() ]]
     *        std::vector<std::string> _inputDirectories;
     *
     *    };
     * ```
     * 
     * @tparam T The class type to parse into
     */
    template<class T>
    class CommandArgsParser {
    public:

        std::optional<T> Parse(int c, char* v[]) {
            Init();
            std::vector<std::string_view> args(v+1, v+c);

            // Check for a help string
            for(int i = 0; i < args.size(); i++) {
                std::string_view str = args[i];
                if(str.size() == 2) {
                    if(str == "-?" || str == "-h") {
                        PrintHelpmessage(std::string(std::string_view(v[0])));
                        return std::nullopt;
                    }
                }
                if(str.size() == 6) {
                    if(str == "--help") {
                        PrintHelpmessage(std::string(std::string_view(v[0])));
                        return std::nullopt;
                    }
                }
            }

            // Parse the input
            for(int i = 0; i < args.size(); i++) {
                std::string str = std::string(args[i]);
                if(str.size() == 0) continue;
                if(str[0] != '-') {
                    // It is a positional arg
                    if(_positionalArgs.empty()) {
                        if(_defaultPositionalArg != nullptr)
                            _defaultPositionalArg->Set(str);
                        else
                            WARNING("[Util::CommandArgsParser] Received too many positional arguments ('" + str + "' is the first overflow)")
                    } else {
                        std::shared_ptr<Field> field = _positionalArgs.front();
                        _positionalArgs.pop();
                        field->Set(str);
                    }
                    continue;
                }
                if(str.size() == 1) {
                    WARNING("[Util::CommandArgsParser] Found a command argument starting with - but no characters aftwards ('" + str + "')")
                    continue;
                }

                if(str[0] == '-' && str[1] != '-' && str.size() > 2) {
                    // It is a compound boolean arg
                    for(int i = 1; i < str.size(); i++) {
                        std::shared_ptr<Field> field = _args["-" + str.substr(i,1)];
                        if(!field->IsBoolean()) {
                            WARNING("[Util::CommandArgsParser] Received a short arg that isn't boolean as a boolean arg ('-" + str.substr(i,1) + "')")
                        }
                        field->SetBoolean(true);
                    }
                    continue;
                }

                // Check if a value comes next:
                if(!_args.contains(str)) {
                    WARNING("[Util::CommandArgsParser] Could not find the arg '" + str + "'")
                    return std::nullopt;
                }
                std::shared_ptr<Field> field = _args[str];
                if(!field->IsBoolean()) {
                    // Get the proceding value
                    i++;
                    if(i >= args.size()) {
                        WARNING("[Util::CommandArgsParser] Received arg identifier '" + str + "', but no arg afterwards")
                        continue;
                    }
                    std::string value = std::string(args[i]);
                    if(value[0] == '-') {
                        WARNING("[Util::CommandArgParser] The arg " + str + " requires a value, but no value was specified")
                        i--;
                        continue;
                    }
                    field->Set(value);
                } else {
                    field->SetBoolean(true);
                }
            }
            return _output;
        }
    private:

        void PrintHelpmessage(const std::string programName) {
            std::string arguments = "[-?|-h|--help]";
            struct FieldHelp {
                std::vector<std::string> _argNames;
                std::string _typeName;
                bool _isBooleanField = false;
                size_t _length = 0;
            };
            std::map<std::string, FieldHelp> fields;
            for(const auto& [key, value] : _args) {
                std::string fieldName = std::string(value->GetFieldName());
                fields[fieldName]._argNames.push_back(key);
                fields[fieldName]._isBooleanField = value->IsBoolean();
                fields[fieldName]._typeName = std::string(value->GetTypeName());
            }
            size_t maxLength = 0;
            // Normal args
            for(auto& [key, value] : fields) {
                arguments += " [";
                for(const auto& argName : value._argNames) {
                    arguments += argName + "|";
                    value._length += argName.size() + 2;
                }
                arguments[arguments.size() - 1] = ' '; // Undo the last |
                arguments += "<" + key + ">]";
                value._length +=  key.size() + 2;
                maxLength = max(maxLength, value._length);
            }
            // Positional arg info
            while(!_positionalArgs.empty()) {
                std::shared_ptr<Field> field = _positionalArgs.front();
                _positionalArgs.pop();
                
                std::string key = std::string(field->GetFieldName());
                arguments += " <" + key + ">";
                maxLength = max(maxLength, key.size()+4);
            }
            // Default positional arg info
            if(_defaultPositionalArg != nullptr) {
                std::string key = std::string(_defaultPositionalArg->GetFieldName());
                arguments += " <" + key + ">";
                maxLength = max(maxLength,key.size()+4);
            }

            std::cout << SetInfoColor() << "USAGE:\n  " + programName + " " + arguments;

            std::cout << "\nOPTIONS, ARGUMENTS:\n   -?, -h, --help\n";
            arguments.clear();
            // Normal args
            for(const auto& [key, value] : fields) {
                arguments += "   ";
                for(const auto& argName : value._argNames) {
                    arguments += argName + ", ";
                }
                arguments[arguments.size() - 2] = ' '; // Undo the last ,
                arguments += "<" + key + ">";
                arguments.insert(arguments.end(), maxLength - value._length + 2, ' ');
                arguments += std::string(_helpMessages[key]) + "\n";
            }
            // Positional arg info
            while(!_positionalArgs.empty()) {
                std::shared_ptr<Field> field = _positionalArgs.front();
                _positionalArgs.pop();
                
                std::string key = std::string(field->GetFieldName());
                arguments += "   <" + key + ">";
                arguments.insert(arguments.end(), maxLength - key.size(), ' ');
                arguments += std::string(_helpMessages[key]) + "\n";
            }
            // Default positional arg info
            if(_defaultPositionalArg != nullptr) {
                std::string key = std::string(_defaultPositionalArg->GetFieldName());
                arguments += "   <" + key + ">";
                arguments.insert(arguments.end(), maxLength - key.size(), ' ');
                arguments += std::string(_helpMessages[key]) + "\n";
            }
            std::cout << arguments << "\n\n\n" << ResetLogColor();
        }

        void Init() {
            _args.clear();
            _defaultPositionalArg = nullptr;
            std::queue<std::shared_ptr<Field>> empty;
            std::swap( _positionalArgs, empty );
            _positionalArgsTemp.clear();

            constexpr auto memberTypes = std::define_static_array(std::meta::nonstatic_data_members_of(^^T, std::meta::access_context::current()));
            template for(constexpr auto memberInfo : memberTypes) {
                template for(constexpr auto annotation : std::define_static_array(std::meta::annotations_of(memberInfo))) {
                    if constexpr (std::meta::parent_of(std::meta::type_of(annotation)) != ^^Command) continue;
                    else InitField<memberInfo>(std::meta::extract<typename [: std::meta::type_of(annotation) :] >(annotation));
                }
            }

            size_t _currentArg = 0;
            for(const auto [key, value] : _positionalArgsTemp) {
                if (_currentArg != key) THROW("[Util::CommandArgParser] DefaultArgs aren't in a continuos range")
                _currentArg++;
                _positionalArgs.push(value);
            }
        }
        template<std::meta::info MemberInfo>
        void InitField(Command::HelpStruct arg) {
            _helpMessages[ std::meta::identifier_of(MemberInfo) ] = arg._description;
        }
        template<std::meta::info MemberInfo>
        void InitField(Command::ShortArg arg) {
            std::string argName = "- ";
            if(arg._arg == 0) {
                // use the first letter of the member variable name
                argName[1] = std::meta::identifier_of(MemberInfo)[0];
            } else {
                argName[1] = arg._arg;
            }
            FieldImpl<typename [: std::meta::type_of(MemberInfo) :]> field(
                _output.[: MemberInfo :],
                std::meta::identifier_of(MemberInfo)
            );
            _args[argName] = std::static_pointer_cast<Field>(
                std::make_shared<typename [: std::meta::type_of(^^field) :]>(std::move(field))
            );
        }
        template<std::meta::info MemberInfo>
        void InitField(Command::ArgStruct arg) {
            std::string argName;
            if(arg._arg == nullptr) {
                // use the member variable name
                argName = "--" + std::string(std::meta::identifier_of(MemberInfo));
            } else {
                argName = "--" + std::string(arg._arg);
            }
            FieldImpl<typename [: std::meta::type_of(MemberInfo) :]> field(
                _output.[: MemberInfo :],
                std::meta::identifier_of(MemberInfo)
            );
            _args[argName] = std::static_pointer_cast<Field>(
                std::make_shared<typename [: std::meta::type_of(^^field) :]>(std::move(field))
            );
        }
        template<std::meta::info MemberInfo>
        void InitField(Command::PositionalArg arg) {
            FieldImpl<typename [: std::meta::type_of(MemberInfo) :]> field(
                _output.[: MemberInfo :],
                std::meta::identifier_of(MemberInfo)
            );
            _positionalArgsTemp[arg._order] = std::static_pointer_cast<Field>(
                std::make_shared<typename [: std::meta::type_of(^^field) :]>(std::move(field))
            );
        }
        template<std::meta::info MemberInfo>
        void InitField(Command::DefaultPositionalArg arg) {
            if(_defaultPositionalArg) THROW("[Util::CommandArgParser] A command cannot have more than one default positional arg")
            constexpr std::meta::info type = std::meta::type_of(MemberInfo);
            static_assert(std::meta::has_template_arguments(type), "[Util::CommandArgParser] DefaultPositionalArg must be a std::vector");
            static_assert(std::meta::template_of(type) == ^^std::vector, "[Util::CommandArgParser] DefaultPositionalArg must be a std::vector");
            VectorField<typename [: std::meta::template_arguments_of(type)[0] :]> field(
                _output.[: MemberInfo :],
                std::meta::identifier_of(MemberInfo)
            );
            _defaultPositionalArg = std::static_pointer_cast<Field>(
                std::make_shared<typename [: std::meta::type_of(^^field) :]>(std::move(field))
            );
        }

        class Field {
        public:
            virtual bool IsBoolean() = 0;
            virtual bool IsString() = 0;
            virtual void SetBoolean(const bool boolean) = 0;
            virtual void Set(const std::string value) = 0;
            virtual std::string_view GetFieldName() = 0;
            virtual std::string_view GetTypeName() = 0;
        };
        template<class Q> requires (FundamentalType<Q> || IsType<Q, std::string>)
        class FieldImpl : public Field {
        public:
            FieldImpl(Q& field, const std::string_view fieldName) : _field(field), _fieldName(fieldName) {}

            bool IsBoolean() override { return IsType<Q, bool>; }
            bool IsString() override { return IsType<Q, std::string>; }
            void SetBoolean(const bool boolean) override {
                if constexpr (!IsType<Q, bool>) THROW("[Util::CommandArgsParser] Cannot call SetBoolean on a non-boolean field")
                else _field = boolean;
            }
            void Set(const std::string value) override {
                if constexpr(IsType<Q, std::string>) { _field = value; return; }
                std::stringstream ss;
                ss << value;
                try {
                    ss >> _field;
                } catch(...) {
                    WARNING("[Util::CommandArgsParser] Failed to parse command arg because value is of wrong type")
                }
            }
            std::string_view GetFieldName() override {
                return _fieldName;
            }
            std::string_view GetTypeName() override {
                if constexpr(FundamentalType<Q>) return std::meta::display_string_of(^^Q);
                else return "string";
            }
            Q& _field;
            const std::string_view _fieldName;
        };
        template<class Q> requires (FundamentalType<Q> || IsType<Q, std::string>)
        class VectorField : public Field {
        public:
            VectorField(std::vector<Q>& field, const std::string_view fieldName) : _field(field), _fieldName(fieldName) {}

            bool IsBoolean() override { return IsType<Q, bool>; }
            bool IsString() override { return IsType<Q, std::string>; }
            void SetBoolean(const bool boolean) override {
                if constexpr (!IsType<Q, bool>) THROW("[Util::CommandArgsParser] Cannot call SetBoolean on a non-boolean field")
                else _field.push_back(boolean);
            }
            void Set(const std::string value) override {
                if constexpr(IsType<Q, std::string>) { _field.push_back(value); return; }
                std::stringstream ss;
                ss << value;
                Q field;
                try {
                    ss >> field;
                } catch(...) {
                    WARNING("[Util::CommandArgsParser] Failed to parse command arg because value is of wrong type")
                }
                _field.push_back(field);
            }
            std::string_view GetFieldName() override {
                return _fieldName;
            }
            std::string_view GetTypeName() override {
                if constexpr(FundamentalType<Q>) return std::meta::display_string_of(^^Q);
                else return "string";
            }
            std::vector<Q>& _field;
            const std::string_view _fieldName;
        };

        std::map<std::string, std::shared_ptr<Field>> _args;
        std::queue<std::shared_ptr<Field>> _positionalArgs;
        std::map<int, std::shared_ptr<Field>> _positionalArgsTemp;
        std::shared_ptr<Field> _defaultPositionalArg = nullptr;
        std::map<std::string_view, std::string_view> _helpMessages;
        T _output;
    };

}
}

#endif