#include "structures/vector.hpp"

#include <algorithm>

namespace query {

void Vector::insert(const int key) {
    if (vector_.empty()) {
        vector_.insert(vector_.begin(), key);
        return;
    }
    const auto it = std::lower_bound(vector_.begin(), vector_.end(), key);

    if (it == vector_.end())
        vector_.insert(it, key);
    else if(key != *it)
        vector_.insert(it, key);
}

void Vector::erase(int key) {
    auto it = std::lower_bound(vector_.begin(), vector_.end(), key);
    if (it != vector_.end() && *it == key)
        vector_.erase(it);
}

unsigned Vector::distance(int l, int r) const {
    if (vector_.empty() || l >= r)
        return 0;

    const auto begin = vector_.begin();
    const auto end   = vector_.end();
    auto lower_bound = std::lower_bound(begin, end, l);

    if (lower_bound == end)
        return 0;
    else if(*lower_bound == l)
        ++lower_bound;

    auto upper_bound = std::upper_bound(lower_bound, end, r);

    return upper_bound - lower_bound;
}

std::optional<int> Vector::min_i(unsigned ind) const {
    if (ind <= 0 || vector_.size() < static_cast<size_t>(ind))
        return std::nullopt;
    return *(vector_.begin() + ind - 1);
}

unsigned Vector::count_less_than_elem(int elem) const {
    if (vector_.empty())
        return 0;

    const auto begin = vector_.begin();
    const auto end   = vector_.end();
    auto lower_bound = std::lower_bound(begin, end, elem);

    return lower_bound - begin;
}

} //query
