#ifndef ENGINE_UTIL_COMMAND_ARGS_H
#define ENGINE_UTIL_COMMAND_ARGS_H

#include "util/PCH.h"
#include "util/Reflection.h"

namespace Engine {
namespace Util {

    namespace Command {
        constexpr struct ArgStruct {
            ArgStruct() {}
            ArgStruct(const std::string arg) {
                _arg = arg;
            }
            std::string _arg = "";
        } Arg;
        constexpr struct ShortArgStruct {
            ShortArgStruct() {}
            ShortArgStruct(const char arg) {
                _arg = arg;
            }
            char _arg = 0;
        } ShortArg;
        constexpr struct DefaultArgStruct {
            DefaultArgStruct() {}
            DefaultArgStruct(const int order) {
                _order = order;
            }
            int _order = 0;
        } DefaultArg;
        constexpr struct DescriptionStruct {
            DescriptionStruct() {}
            DescriptionStruct(const std::string description) {
                _description = description;
            }
            std::string _description = "";
        } Description;
    }

    class CommandArgsParser {
    public:

        template<class T>
        T Parse(int c, char* v[]) {
            T output;
            int defaultArgCount = 0;
            // Parse the input
            for(int i = 0; i < c; i++) {
                std::string_view str = std::string_view(v[i]);
                if(str.size() == 0) continue;
                if(str[0] != '-') {
                    // it is a default arg
                    ParseDefaultArg(str, defaultArgCount++, output);
                }
                if(str.size() == 1) {
                    WARNING("[Util::CommandArgsParser] Found a command argument starting with - but no characters aftwards")
                    continue;
                }
                if(str[1] == '-') {
                    // It is a long arg
                    i++;
                    if(i >= c) {
                        WARNING("[Util::CommandArgsParser] Received arg identifier, but no arg afterwards")
                        continue;
                    }
                    std::string_view arg = std::string_view(v[i]);
                    if(arg[0] == '-') {
                        // There is an arg afterwards, so this is a boolean arg
                        i--;
                        ParseLongArg(str.substr(2), "", output);
                        continue;
                    }
                    std::string_view arg = std::string_view(v[i]);
                    ParseLongArg(str.substr(2), arg, output);
                } else {
                    if(str.size() > 2) {
                        // It is a boolean arg
                        for(int i = 1; i < str.size(); i++) {
                            ParseShortArg("" + str[i], "", output);
                        }
                        continue;
                    }
                    // It is a short arg
                    i++;
                    if(i >= c) {
                        WARNING("[Util::CommandArgsParser] Received arg identifier, but no arg afterwards")
                        continue;
                    }
                    std::string_view arg = std::string_view(v[i]);
                    if(arg[0] == '-') {
                        // There is an arg afterwards, so this is a boolean arg
                        i--;
                        ParseShortArg("" + str[1], "", output);
                        continue;
                    }
                    ParseShortArg(arg[1], arg, output);
                }
            }

            return output;
        }
    private:
        template<class T>
        void ParseShortArg(const char argName, const std::string_view value, T& t) {
            template for(constexpr auto memberInfo : std::meta::nonstatic_data_members_of(^^t)) {
                template for(constexpr auto annotation : std::meta::anotations_of(memberInfo)) {
                    if(std::meta::type_of(annotation) != ^^Command::ShortArgStruct) continue;
                    Command::ShortArgStruct arg = std::meta::extract(annotation);
                    if(arg._arg == 0) {
                        // check the first letter of the member variable name
                        if(std::meta::identifier_of(annotation)[0] != argName) continue;
                    } else if(argname != arg._arg) continue;
                    SetValue(t.[: memberInfo :], value);
                    return;
                }
            }
        }

        template<class T>
        void ParseLongArg(const std::string_view argName, const std::string_view value, T& t) {
            template for(constexpr auto memberInfo : std::meta::nonstatic_data_members_of(^^t)) {
                template for(constexpr auto annotation : std::meta::anotations_of(memberInfo)) {
                    if(std::meta::type_of(annotation) != ^^Command::ArgStruct) continue;
                    Command::ArgStruct arg = std::meta::extract(annotation);
                    if(arg._arg.empty()) {
                        // check variable name
                        if(std::meta::identifier_of(annotation) != argName) continue;
                    } else if(argname == std::string_view(arg._arg)) continue;
                    SetValue(t.[: memberInfo :], value);
                    return;
                }
            }            
        }

        template<class T> requires (!IntegralType<T> && !(IterableSTL<T> && InsertableSTL<T>))
        void SetValue(T& t, const std::string_view value) {
            static_assert("[Util::CommandArgsParser] Cannot parse a class with args that aren't of basic types");
        }
        template<FundamentalType T>
        void SetValue(T& number, const std::string_view v) {
            auto [ptr, ec] = std::from_chars(v.data(), v.data() + v.size(), number);
            if (ec == std::errc::invalid_argument)
                THROW("[Util::CommandArgsParser] Trying to deserialize a number, but did not receive one")
            else if (ec == std::errc::result_out_of_range)
                THROW("[Util::CommandArgsParser] Trying to deserialize a number, but received a number that is too large")
            else if(ptr != NULL && ptr[0] != '\0')
                THROW("[Util::CommandArgsParser] Trying to deserialize a number, but received a number followed by some string '" + std::string(ptr) + "'")
        }
        void SetValue(bool& number, const std::string_view v) {
            if(v == "false") number = false;
            else number = true;
        }
        template<class T> requires IterableSTL<T> && InsertableSTL<T>
        void SetValue(T& t, const std::string_view v) {
            if constexpr (requires { typename T::mapped_type; }) {
                static_asssert("[Util::CommandArgsParser] A map type cannot be parsed");
            } else {
                typename std::remove_cv_t<typename T::value_type> value;
                SetValue(value, v);
                t.insert(t.end(), std::move(value));
            }
        }
        void SetValue(std::string& t, const std::string_view v) {
            t = std::string(v.data(), v.size());
        }
    };

}
}

#endif