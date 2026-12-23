#pragma once

#include <vector>
#include <print>
#include <format>
#include <optional>

namespace query {

class Vector final {
private:
    std::vector<int> vector_;

public:
    void insert(const int key);
    void erase(int key);

    // Counts keys in (left, right]
    unsigned distance(int left, int right) const;
    std::optional<int> min_i(unsigned ind) const;
    unsigned count_less_than_elem(int elem) const;

    void print() { std::println("{}", vector_); };
};

} //query

