#pragma once

#include <algorithm>
#include <cstddef>
#include <optional>
#include <array>
#include <utility>
#include <memory>
#include <vector>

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

        Node() = default;

        Node(const Node& source)
            : key_count_(source.key_count_),
              subtree_size_(source.subtree_size_) {
            std::copy_n(source.keys_.begin(), key_count_, keys_.begin());

            if (source.kids_[0] == nullptr)
                return;

            for (std::size_t i = 0; i <= key_count_; ++i)
                kids_[i] = std::make_unique<Node>(*source.kids_[i]);
        }
    };
    using PathEntry = std::pair<Node*, std::size_t>;

    struct Split {
        int promoted_key;
        std::unique_ptr<Node> right;
    };

    struct InsertLocation {
        Node* leaf{};
        std::size_t index{};
        std::vector<PathEntry> path;
    };

    std::unique_ptr<Node> root_;

    InsertLocation find_leaf_for_insert(int key) {
        auto current_node = root_.get();
        std::vector<PathEntry> path;
        std::size_t index{};

        while (true) {
            auto begin = current_node->keys_.begin();
            auto end = begin + current_node->key_count_;
            auto pos = std::lower_bound(begin, end, key);

            if (pos != end && *pos == key)
                return {};

            index = pos - begin;
            if (current_node->kids_[0] == nullptr)
                break;

            path.emplace_back(current_node, index);
            current_node = current_node->kids_[index].get();
        }

        return {current_node, index, std::move(path)};
    }

    static void update_size(Node& node) {
        node.subtree_size_ = node.key_count_;

        for (std::size_t i = 0; i <= node.key_count_; ++i)
            if (node.kids_[i] != nullptr)
                node.subtree_size_ += node.kids_[i]->subtree_size_;
    }

    static void insert_into_nonfull_leaf(Node& node,
                                         std::size_t index,
                                         const int& key) {
        auto begin = node.keys_.begin();
        auto end = begin + node.key_count_;
        auto pos = begin + index;

        std::move_backward(pos, end, end + 1);
        node.keys_[index] = key;
        node.key_count_ += 1;
        node.subtree_size_ += 1;
    }

    static std::size_t rank_in_subtree(const Node* current,
                                       int elem,
                                       bool include_equal) {
        std::size_t rank = 0;

        while (current != nullptr) {
            std::size_t slot = 0;
            while (slot < current->key_count_ &&
                   (current->keys_[slot] < elem || (include_equal && current->keys_[slot] == elem))) {
                rank += 1;
                const auto& left_child = current->kids_[slot];
                if (left_child != nullptr)
                    rank += left_child->subtree_size_;

                slot += 1;
            }

            current = current->kids_[slot].get();
        }

        return rank;
    }

    static std::vector<std::unique_ptr<Node>> prepare_split_nodes(const std::vector<PathEntry>& path) {
        std::size_t nodes_needed = 1;
        auto ancestor = path.rbegin();
        while (ancestor != path.rend() && ancestor->first->key_count_ == T) {
            ++nodes_needed;
            ++ancestor;
        }
        if (ancestor == path.rend())
            ++nodes_needed;

        std::vector<std::unique_ptr<Node>> prepared;
        prepared.reserve(nodes_needed);
        for (std::size_t i = 0; i < nodes_needed; ++i)
            prepared.push_back(std::make_unique<Node>());

        return prepared;
    }

    Split split_full_leaf(Node& node,
                          std::size_t index,
                          int key,
                          std::unique_ptr<Node> right) {
        auto begin = node.keys_.begin();
        auto end = begin + T;
        auto pos = begin + index;

        std::array<int, T + 1> merged{};

        auto merged_begin = merged.begin();
        auto merged_end = merged.end();

        auto dest_copy = std::copy(begin, pos, merged_begin);
        *dest_copy = key;
        std::copy(pos, end, dest_copy + 1);

        auto mid = T / 2;
        auto middle = merged_begin + mid;
        std::copy(merged_begin, middle, node.keys_.begin());
        node.key_count_ = mid;

        std::copy(middle + 1, merged_end, right->keys_.begin());
        right->key_count_ = T - mid;
        node.subtree_size_ = node.key_count_;
        right->subtree_size_ = right->key_count_;

        return {*middle, std::move(right)};
    }

    void grow_root(Split& split,
                   std::unique_ptr<Node> new_root) {
        new_root->keys_[0] = split.promoted_key;
        new_root->key_count_ = 1;
        new_root->kids_[0] = std::move(root_);
        new_root->kids_[1] = std::move(split.right);
        update_size(*new_root);

        root_ = std::move(new_root);
    }

    void insert_split_into_parent(Node& parent,
                                  std::size_t i,
                                  Split& split) {
        auto begin_keys = parent.keys_.begin();
        auto end_keys = begin_keys + parent.key_count_;

        auto begin_kids = parent.kids_.begin();
        auto end_kids = begin_kids + parent.key_count_ + 1;

        std::move_backward(begin_keys + i, end_keys, end_keys + 1);
        parent.keys_[i] = split.promoted_key;

        std::move_backward(begin_kids + i + 1, end_kids, end_kids + 1);
        parent.kids_[i + 1] = std::move(split.right);

        parent.key_count_ += 1;
        update_size(parent);
    }

    Split split_full_internal(Node& parent,
                              std::size_t i,
                              Split& child_split,
                              std::unique_ptr<Node> right) {
        std::array<int, T + 1> merged_keys{};
        std::array<std::unique_ptr<Node>, T + 2> merged_kids{};

        auto keys_end = std::copy(parent.keys_.begin(), parent.keys_.end(), merged_keys.begin());
        auto key_pos = merged_keys.begin() + i;
        std::move_backward(key_pos, keys_end, keys_end + 1);
        *key_pos = child_split.promoted_key;

        auto kids_end = std::move(parent.kids_.begin(), parent.kids_.end(), merged_kids.begin());
        auto kid_pos = merged_kids.begin() + i + 1;
        std::move_backward(kid_pos, kids_end, kids_end + 1);
        *kid_pos = std::move(child_split.right);

        auto mid = T / 2;
        auto kids_middle = merged_kids.begin() + mid + 1;
        std::move(merged_kids.begin(), kids_middle, parent.kids_.begin());
        std::move(kids_middle, merged_kids.end(), right->kids_.begin());

        auto keys_middle = merged_keys.begin() + mid;
        std::copy(merged_keys.begin(), keys_middle, parent.keys_.begin());
        std::copy(keys_middle + 1, merged_keys.end(), right->keys_.begin());

        right->key_count_ = T - mid;
        parent.key_count_ = mid;

        update_size(parent);
        update_size(*right);

        return {*keys_middle, std::move(right)};
    }

    std::size_t size(const Node* node) const {
        if (node == nullptr)
            return 0;

        return node->subtree_size_;
    }


public:
    BTree() = default;

    BTree(const BTree& source)
        : root_(source.root_ ? std::make_unique<Node>(*source.root_) : nullptr) {}

    BTree& operator=(const BTree& rhs) {
        if (this != &rhs) {
            BTree copy(rhs);
            root_ = std::move(copy.root_);
        }

        return *this;
    }

    BTree(BTree&&) noexcept = default;
    BTree& operator=(BTree&&) noexcept = default;

    void insert(const int key) {
        if (root_ == nullptr) {
            root_ = std::make_unique<Node>();
            root_->key_count_ += 1;
            root_->keys_[0] = key;
            root_->subtree_size_ = 1;
            return;
        }

        auto [current_node, index, path] = find_leaf_for_insert(key);
        if (!current_node)
            return;

        const auto current_key_count = current_node->key_count_;
        if (current_key_count < T) {
            insert_into_nonfull_leaf(*current_node, index, key);
            for (const auto& entry : path)
                ++entry.first->subtree_size_;
        } else {
            // Allocate every node needed by the split before changing the tree
            auto prepared = prepare_split_nodes(path);
            auto take_node = [&prepared] {
                auto node = std::move(prepared.back());
                prepared.pop_back();
                return node;
            };

            auto split = split_full_leaf(*current_node, index, key, take_node());
            while (!path.empty()) {
                auto [parent, i] = path.back();
                path.pop_back();
                if (parent->key_count_ < T) {
                    insert_split_into_parent(*parent, i, split);
                    for (const auto& entry : path)
                        ++entry.first->subtree_size_;
                    return;
                } else {
                    split = split_full_internal(*parent, i, split, take_node());
                }
            }
            grow_root(split, take_node());
        }
    }

    unsigned query(const int& left,
                   const int& right) const {
        if (left >= right)
            return 0;

        const auto left_rank = rank_in_subtree(root_.get(), left, true);
        const auto right_rank = rank_in_subtree(root_.get(), right, true);
        return static_cast<unsigned>(right_rank - left_rank);
    }

    std::optional<int> min_i(const unsigned& ind) const {
        auto current = root_.get();
        if (ind == 0 || current == nullptr)
            return std::nullopt;

        std::size_t pos = ind;

        do {
            std::size_t i = 0;
            std::size_t elems = size(current->kids_[i].get());

            while (elems + 1 < pos && i < current->key_count_) {
                pos -= elems + 1;
                i += 1;
                elems = size(current->kids_[i].get());
            }

            if (i < current->key_count_ && elems + 1 == pos)
                return current->keys_[i];

            current = current->kids_[i].get();
        } while (current != nullptr);

        return std::nullopt;
    }

    unsigned count_less_than_elem(const int& elem) const {
        return static_cast<unsigned>(rank_in_subtree(root_.get(), elem, false));
    }
};

} // namespace query
