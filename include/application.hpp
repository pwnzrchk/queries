#ifndef APPLICATION_HPP_
#define APPLICATION_HPP_

#include <istream>
#include <vector>
#include <istream>
#include <iostream>
#include <variant>
#include <optional>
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

std::optional<std::vector<Commands>>
parse(std::istream& input, std::string* error);

}

template<typename StructT>
class Application {
private:
    StructT structure_;
    std::vector<int> answers_;
public:
    void run(std::istream& input) {
        std::string message;
        const auto commands = detail::parse(input, &message);
        
        if (!commands) {
            std::cerr << message;
            return;
        }

        #if 0
        const auto choose = [&]<typename T>(const T& command) {
                if constexpr (std::is_same_v<T, Insert>) {
                    structure_.insert(command.x);
                } else if constexpr (std::is_same_v<T, Query>) {
                    structure_.query(command.l, command.r);
                    ++answers_;
                } else if constexpr (std::is_same_v<T, MinI>) {
                    structure_.min_i(command.i);
                    ++answers_;
                } else if constexpr (std::is_same_v<T, NumberLess>) {
                    ++answers_;
                    structure_.number_less_than_elem(command.x);
                }
        };
        for (const auto& token : *commands) {
            std::visit(choose, token);
        }
        #endif
};
};

} // namespace utils

#endif //APPLICATION_HPP_
