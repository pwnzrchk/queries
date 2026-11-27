#pragma once

#include <algorithm>
#include <cstddef>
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
        std::size_t subtree_size_{};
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
        ++node.subtree_size_;
    }

    static std::size_t count_smaller_in_subtree(const Node* current, int elem) {
        std::size_t smaller_keys = 0;

        while (current != nullptr) {
            std::size_t slot = 0;
            while (slot < current->key_count_ && current->keys_[slot] < elem) {
                smaller_keys += 1;
                const auto& left_child = current->kids_[slot];
                if (left_child != nullptr)
                    smaller_keys += left_child->subtree_size_;
                ++slot;
            }

            current = current->kids_[slot].get();
        }

        return smaller_keys;
    }

public:
    void insert(const int key) {
        if (root_ == nullptr) {
            root_ = std::make_unique<Node>();
            root_->key_count_ += 1;
            root_->keys_[0] = key;
            root_->subtree_size_ = 1;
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
    unsigned count_less_than_elem(const int& elem) const {
        return static_cast<unsigned>(count_smaller_in_subtree(root_.get(), elem));
    }
};

} // namespace query
