#ifndef SETWRAP_HPP_
#define SETWRAP_HPP_

#include <iterator>
#include <set>
#include <optional>

namespace query {

template <typename T, typename Cmp = std::less<T>> class SetWrapper {
private:
    std::set<T, Cmp> keys_;

public:
    void insert(const T& key);
    unsigned query(const T& l, const T& r) const;
    std::optional<T> min_i(const unsigned& ind) const;
    unsigned count_less_than_elem(const T& elem) const;

};

template <typename T, typename Cmp> void SetWrapper<T, Cmp>::insert(const T& key) {
    keys_.insert(key);
}

} // query

#endif // SETWRAP_HPP_
