#pragma once

#include <iterator>
#include <set>
#include <optional>

namespace query {

class SetWrapper {
private:
    std::set<int, std::less<int>> keys_;

public:
    void insert(const int key);
    unsigned query(const int& l,
                   const int& r) const;
    std::optional<int> min_i(const unsigned& ind) const;
    unsigned count_less_than_elem(const int& elem) const;

};

} // query
