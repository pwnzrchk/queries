#ifndef VECTOR_HPP_
#define VECTOR_HPP_

#include <vector>
#include <print>
#include <format>

namespace vector {

class Vector {
private:
    std::vector<int> vector;
public:
    void insert(const int& x);

    int query(const int& l, const int& r) const;
    std::optional<int> min_i(const int& ind) const;
    int n_less_than_x(const int& x) const;

    void print()  { std::println("{}", vector); };
};

} //vector

#endif //VECTOR_HPP_
