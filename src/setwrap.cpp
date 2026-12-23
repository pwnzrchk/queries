#include "structures/setwrap.hpp"

#include <iterator>
#include <optional>

namespace query {

void SetWrapper::insert(const int key) {
    keys_.insert(key);
    return;
}

void SetWrapper::erase(int key) {
    keys_.erase(key);
}

unsigned SetWrapper::distance(int left, int right) const {
    if (left >= right)
        return 0;
    const auto start  = keys_.upper_bound(left);
    const auto finish = keys_.upper_bound(right);
    return std::distance(start, finish);
}

std::optional<int> SetWrapper::min_i(unsigned ind) const {
    if (keys_.size() < ind || ind == 0)
        return std::nullopt;

    return *std::next(keys_.cbegin(), ind - 1);
}

unsigned SetWrapper::count_less_than_elem(int elem) const {
    if (keys_.empty())
        return 0;

    const auto itt = keys_.lower_bound(elem);
    const auto begin = keys_.begin();

    return std::distance(begin, itt);
}


} //query
