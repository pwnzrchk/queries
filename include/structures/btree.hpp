#pragma once

#include <algorithm>
#include <optional>
#include <array>
#include <memory>

namespace query {

template <std::size_t T = 32> class BTree {
private:
    static_assert(T >= 2,
                  "BTree minimum degree must be >= 2");
    struct Node {
        std::size_t key_count_{};
        std::array<int, T> keys_{};
        std::array<std::unique_ptr<Node>, T + 1> kids_{};
    };

    std::unique_ptr<Node> root_;

    void insert_into_nonfull_leaf(Node& node,
                                  const int& key) {
        auto begin = node.keys_.begin();
        auto end = begin + node.key_count_;
        auto pos = std::lower_bound(begin, end, key);

        if (pos != end && *pos == key)
            return;

        std::move_backward(pos, end, end + 1);
        node.keys_[pos - begin] = key;
        ++node.key_count_;
    }

public:
    void insert(const int key) {
        if (!root_) {
            root_ = std::make_unique<Node>();
            ++root_->key_count_;
            root_->keys_[0] = key;
            return;
        }

        const auto current_key_count = root_->key_count_;
        if (current_key_count < T) {
            insert_into_nonfull_leaf(*root_, key);
        } else {
        }
    }
    unsigned query(const int& l,
                   const int& r) const;
    std::optional<int> min_i(const unsigned& ind) const;
    unsigned count_less_than_elem(const int& elem) const;
};

} // namespace query
