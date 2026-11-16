#include "application.hpp"

#include <variant>
#include <istream>
#include <vector>
#include <optional>
#include <iostream>
#include <sstream>

using Commands = std::variant<utils::Insert, utils::Query, utils::MinI, utils::NumberLess>;

namespace utils {

namespace {
std::optional<std::vector<Commands>> parse(std::istream& input,
                                           std::string* error) {
    if (error)
        error->clear();
    const auto fail = [error](const char* message) -> std::optional<std::vector<Commands>> {
        if (error)
            *error = message;
        return std::nullopt;
    };

    if (!input)
        return fail("invalid input stream\n");

    std::vector<Commands> commands;
    while (true) {
        char kind{};
        int value_fst{};
        int value_scd{};
        if (!(input >> kind)) {
            if (input.eof())
                return commands;
            else
                return fail("incorrect argument\n");
        } else {
            switch (kind) {
            case 'k':
                if (input >> value_fst)
                    commands.emplace_back(Insert{value_fst});
                else
                    return fail("invalid argument after k\n");
                break;
            case 'q':
                if (input >> value_fst && input >> value_scd)
                    commands.emplace_back(Query{value_fst, value_scd});
                else
                    return fail("invalid arguments after q\n");
                break;
            case 'm':
                if (input >> value_fst)
                    commands.emplace_back(MinI{value_fst});
                else
                    return fail("invalid argument after m\n");
                break;
            case 'n':
                if (input >> value_fst)
                    commands.emplace_back(NumberLess{value_fst});
                else
                    return fail("invalid argument after n\n");
                break;
            default:
                return fail("incorrect argument\n");
            }
        }
    }
};
} //namespace

void Application::run(std::istream& input) {
    std::string message;
    const auto commands = parse(input, &message);

    if (!commands) {
        std::cerr << message;
        return;
    }
};

} // namespace utils
