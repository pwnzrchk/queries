#pragma once

#include <vector>
#include <print>
#include <format>
#include <optional>

namespace query {

class Vector {
private:
    std::vector<int> vector_;

public:
    void insert(const int key);
    unsigned query(const int& l,
                   const int& r) const;
    std::optional<int> min_i(const unsigned& ind) const;
    unsigned count_less_than_elem(const int& elem) const;

    void print() { std::println("{}", vector_); };
};

} //query

