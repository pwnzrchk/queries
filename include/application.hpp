#ifndef APPLICATION_HPP_
#define APPLICATION_HPP_

#include <istream>
#include <vector>
#include <istream>
#include <iostream>
#include <variant>
#include <optional>
#include <span>
#include <string>

namespace utils {

struct Insert {
    int x;
};

struct Query {
    int l;
    int r;
};

struct MinI {
    int i;
};

struct NumberLess {
    int x;
};

using Commands = std::variant<Insert, Query, MinI, NumberLess>;

namespace detail {

std::optional<std::vector<Commands>> parse(std::istream& input,
                                           std::string* error);

}

template <typename StructT> class Application {
private:
    StructT structure_;
    std::vector<std::optional<int>> answers_;

public:
    void print_answers() const {
        std::string output;
        for (const auto answer : answers_) {
            if (answer)
                output += std::to_string(*answer);
            else
                output += "ERROR";
            output += '\n';
        }
        std::cout << output;
    }
    void execute(std::span<const Commands> commands) {
        const auto choose = [&]<typename T>(const T& command) {
            if constexpr (std::is_same_v<T, Insert>)
                structure_.insert(command.x);
            else if constexpr (std::is_same_v<T, Query>)
                answers_.push_back(static_cast<int>(structure_.query(command.l, command.r)));
            else if constexpr (std::is_same_v<T, MinI>)
                answers_.push_back(structure_.min_i(command.i));
            else if constexpr (std::is_same_v<T, NumberLess>)
                answers_.push_back(static_cast<int>(structure_.count_less_than_elem(command.x)));
        };
        for (const auto& token : commands)
            std::visit(choose, token);
    }

    void run(std::istream& input) {
        std::string message;
        const auto commands = detail::parse(input, &message);

        if (!commands) {
            std::cerr << message;
            return;
        }

        execute(*commands);
        print_answers();
    }
};

} // namespace utils

#endif //APPLICATION_HPP_
