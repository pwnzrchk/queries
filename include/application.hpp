#ifndef APPLICATION_HPP_
#define APPLICATION_HPP_

#include <istream>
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

struct StructT {
    //Vector;
    //SetWrapper; ...
};

class Application {
private:
    StructT structure_;

public:
    void run(std::istream& input);
};

} // namespace utils

#endif //APPLICATION_HPP_
