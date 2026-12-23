#pragma once

#include <iterator>
#include <set>
#include <optional>

namespace query {

class SetWrapper final {
private:
    std::set<int, std::less<int>> keys_;

public:
    void insert(const int key);
    void erase(int key);

    // Counts keys in (left, right]
    unsigned distance(int left, int right) const;
    std::optional<int> min_i(unsigned ind) const;
    unsigned count_less_than_elem(int elem) const;

};

} // query
