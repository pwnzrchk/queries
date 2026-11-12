#include "vector.hpp"

#include <algorithm>
#include <optional>

namespace vector {

void Vector::insert(const int& x) {
    if (vector.empty()) {
        vector.insert(vector.begin(), x);
        return;
    }
    const auto it = std::lower_bound(vector.begin(), vector.end(), x);

    if (it == vector.end()) vector.insert(it, x);
    else if(x != *it)       vector.insert(it, x);

}

int Vector::query(const int& l, const int& r) const {
    if (vector.empty() || l >= r) return 0; 

    const auto begin = vector.begin();
    const auto end   = vector.end();

    auto lower_bound = std::lower_bound(begin, end, l);
    
    if (lower_bound == end) return 0;
    else if(*lower_bound == l) ++lower_bound;

    auto upper_bound = std::upper_bound(lower_bound, end, r);

    return upper_bound - lower_bound;
}

std::optional<int> Vector::min_i(const int& ind) const {
    if (ind <= 0 || vector.size() < static_cast<size_t>(ind)) return std::nullopt;
    return *(vector.begin() + ind - 1);
}

int Vector::n_less_than_x(const int& x) const {
    if (vector.empty()) return 0;

    const auto begin = vector.begin();
    const auto end   = vector.end();

    auto lower_bound = std::lower_bound(begin, end, x);
    
    return lower_bound - begin;
}

} //vector
