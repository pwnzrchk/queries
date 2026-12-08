#pragma once

#include <algorithm>
#include <cassert>
#include <climits>
#include <cstddef>
#include <memory>
#include <optional>
#include <utility>

namespace query {

class AVLtree {
private:
    struct AVLnode {
        int key_;
        int height_;
        int subtree_size_;
        std::unique_ptr<AVLnode> left_;
        std::unique_ptr<AVLnode> right_;

        AVLnode(int key,
                int height,
                int subtree_size,
                std::unique_ptr<AVLnode> left,
                std::unique_ptr<AVLnode> right);

        AVLnode(int key,
                int height,
                int subtree_size);

        AVLnode(int key,
                unsigned height);

        AVLnode(int key);
        AVLnode(const AVLnode& source);
        ~AVLnode() = default;
    };

    std::unique_ptr<AVLnode> root_;

    AVLtree(std::unique_ptr<AVLnode> root);
    int height(const AVLnode* node) const;

#if NULL
    int calc_subtree_height(AVLnode* root);
#endif

    int calc_subtree_size(AVLnode* root);
    int size(const AVLnode* node) const;
    int get_balance(const AVLnode* node) const;

    std::unique_ptr<AVLnode> RotateRight(std::unique_ptr<AVLnode> node);
    std::unique_ptr<AVLnode> RotateLeft (std::unique_ptr<AVLnode> node);

    std::unique_ptr<AVLnode> rebalance (std::unique_ptr<AVLnode> node);
    std::unique_ptr<AVLnode> insert    (std::unique_ptr<AVLnode>& root, int key);
    std::unique_ptr<AVLnode> delete_key(std::unique_ptr<AVLnode> root, int key);

    const std::unique_ptr<AVLnode>& min_value_node(const std::unique_ptr<AVLnode>& root) const;
    bool search(const AVLnode* root, int key);
    unsigned count_less(const int& elem, AVLnode* root) const;

public:
    AVLtree()
        : AVLtree(nullptr) {}

    AVLtree(const AVLtree& source);
    AVLtree& operator=(const AVLtree& rhs);
    AVLtree(AVLtree&&) noexcept = default;
    AVLtree& operator=(AVLtree&&) noexcept = default;

    void insert(int key);
    unsigned query(const int& l,
                   const int& r) const;
    std::optional<int> min_i(const unsigned& ind) const;
    unsigned count_less_than_elem(const int& elem) const;
};

inline AVLtree::AVLnode::AVLnode(int key,
                          int height,
                          int subtree_size,
                          std::unique_ptr<AVLnode> left,
                          std::unique_ptr<AVLnode> right)
    : key_(key),
      height_(height),
      subtree_size_(subtree_size),
      left_(std::move(left)),
      right_(std::move(right)) {}

inline AVLtree::AVLnode::AVLnode(int key,
                          int height,
                          int subtree_size)
    : AVLnode(key,
              height,
              subtree_size,
              nullptr,
              nullptr) {}

inline AVLtree::AVLnode::AVLnode(int key,
                          unsigned height)
    : AVLnode(key,
              height,
              1,
              nullptr,
              nullptr) {}

inline AVLtree::AVLnode::AVLnode(int key)
    : AVLnode(key, 1, 1) {}

inline AVLtree::AVLnode::AVLnode(const AVLnode& source)
    : key_(source.key_),
      height_(source.height_),
      subtree_size_(source.subtree_size_),
      left_(source.left_ ? std::make_unique<AVLnode>(*source.left_) : nullptr),
      right_(source.right_ ? std::make_unique<AVLnode>(*source.right_) : nullptr) {}

inline AVLtree::AVLtree(std::unique_ptr<AVLnode> root)
    : root_(std::move(root)) {}

inline AVLtree::AVLtree(const AVLtree& source)
    : root_(source.root_ ? std::make_unique<AVLnode>(*source.root_) : nullptr) {}

inline AVLtree& AVLtree::operator=(const AVLtree& rhs) {
    if (this != &rhs) {
        AVLtree copy(rhs);
        root_ = std::move(copy.root_);
    }

    return *this;
}

inline int AVLtree::height(const AVLnode* node) const {
    if (node == nullptr)
        return 0;

    return node->height_;
}

#if NULL
inline int AVLtree::calc_subtree_height(AVLnode* root) {
    root->height_ = std::max(height(root->left_.get()), height(root->right_.get())) + 1;
}
#endif

inline int AVLtree::calc_subtree_size(AVLnode* root) {
    if (root == nullptr)
        return 0;
    root->subtree_size_ = calc_subtree_size(root->left_.get()) + calc_subtree_size(root->right_.get()) + 1;

    return root->subtree_size_;
}

inline int AVLtree::size(const AVLnode* node) const {
    if (node == nullptr)
        return 0;

    return node->subtree_size_;
}

inline int AVLtree::get_balance(const AVLnode* node) const {
    if (node == nullptr)
        return 0;

    return height(node->left_.get()) - height(node->right_.get());
}

inline std::unique_ptr<AVLtree::AVLnode> AVLtree::RotateRight(std::unique_ptr<AVLnode> node) {
    if (node == nullptr)
        return nullptr;
    assert(node->left_);

    auto new_root    = std::move(node->left_); //TODO - chech if nullptr needed (?)
    node->left_      = std::move(new_root->right_);
    new_root->right_ = std::move(node);

    new_root->right_->subtree_size_ = size(new_root->right_->right_.get()) + size(new_root->right_->left_.get()) + 1;
    new_root->subtree_size_         = size(new_root->right_.get()) + size(new_root->left_.get()) + 1;

    new_root->right_->height_ = std::max(height(new_root->right_->left_.get()), height(new_root->right_->right_.get())) + 1;
    new_root->height_         = std::max(height(new_root->left_.get()), height(new_root->right_.get())) + 1;

    return new_root;
}

inline std::unique_ptr<AVLtree::AVLnode> AVLtree::RotateLeft(std::unique_ptr<AVLnode> node) {
    if (node == nullptr)
        return nullptr;
    assert(node->right_);

    auto new_root   = std::move(node->right_);
    node->right_    = std::move(new_root->left_);
    new_root->left_ = std::move(node);

    new_root->left_->subtree_size_ = size(new_root->left_->right_.get()) + size(new_root->left_->left_.get()) + 1;
    new_root->subtree_size_        = size(new_root->right_.get()) + size(new_root->left_.get()) + 1;

    new_root->left_->height_ = std::max(height(new_root->left_->left_.get()), height(new_root->left_->right_.get())) + 1;
    new_root->height_        = std::max(height(new_root->left_.get()), height(new_root->right_.get())) + 1;

    return new_root;
}

inline std::unique_ptr<AVLtree::AVLnode> AVLtree::rebalance(std::unique_ptr<AVLnode> node) {
    int balance = get_balance(node.get());
    if (balance > 1) {
        if (get_balance(node->left_.get()) >= 0)
            return RotateRight(std::move(node));
        else {
            node->left_ = RotateLeft(std::move(node->left_));
            return RotateRight(std::move(node));
        }
    } else if (balance < -1) {
        if (get_balance(node->right_.get()) <= 0)
            return RotateLeft(std::move(node));
        else {
            node->right_ = RotateRight(std::move(node->right_));
            return RotateLeft(std::move(node));
        }
    }

    return node;
}

inline std::unique_ptr<AVLtree::AVLnode> AVLtree::insert(std::unique_ptr<AVLnode>& root,
                                                  int key) {
    if (root == nullptr)
        return std::make_unique<AVLnode>(key);

    if (key < root.get()->key_)
        root.get()->left_ = insert(root->left_, key);
    else if (key > root.get()->key_)
        root.get()->right_ = insert(root->right_, key);

    root->height_ = std::max(height(root->left_.get()), height(root->right_.get())) + 1;
    root->subtree_size_ = size(root->left_.get()) + size(root->right_.get()) + 1;

    return rebalance(std::move(root));
}

inline const std::unique_ptr<AVLtree::AVLnode>& AVLtree::min_value_node(const std::unique_ptr<AVLnode>& root) const {
    if (root == nullptr || root->left_ == nullptr)
        return root;

    return min_value_node(root->left_);
}

inline std::unique_ptr<AVLtree::AVLnode> AVLtree::delete_key(std::unique_ptr<AVLnode> root,
                                                      int key) {
    if (root == nullptr)
        return nullptr;

    if (key < root->key_)
        root->left_ = delete_key(std::move(root->left_), key);
    else if (key > root->key_)
        root->right_ = delete_key(std::move(root->right_), key);
    else {
        if (root->left_ == nullptr)
            return std::move(root->right_);
        if (root->right_ == nullptr)
            return std::move(root->left_);

        const auto& successor = min_value_node(root->right_);
        const int successor_key = successor->key_;

        root->key_   = successor_key;
        root->right_ = delete_key(std::move(root->right_), successor_key);
    }

    if (root == nullptr)
        return nullptr;

    root->subtree_size_ = size(root->left_.get()) + size(root->right_.get()) + 1;
    root->height_       = std::max(height(root->left_.get()), height(root->right_.get())) + 1;
    return rebalance(std::move(root));
}

inline bool AVLtree::search(const AVLnode* root,
                     int key) {
    if (root == nullptr)
        return false;

    if (root->key_ == key)
        return true;

    if (key < root->key_)
        return search(root->left_.get(), key);
    return search(root->right_.get(), key);
}


inline void AVLtree::insert(int key) {
    root_ = insert(root_, key);
    if (root_ == nullptr)
        //TODO - how to handle errors?

    return;
}

inline std::optional<int> AVLtree::min_i(const unsigned& ind) const {
    AVLnode* current = root_.get();
    if (ind == 0 || current == nullptr)
        return std::nullopt;

    unsigned pos = ind;
    do {
        unsigned elems = size(current->left_.get()) + 1;

        if (current == nullptr)
            return std::nullopt;

        if(pos < elems) {
            current = current->left_.get();
            continue;
        }
        if(elems < pos) {
            pos -= elems;
            current = current->right_.get();
            continue;
        }

        return current->key_;
    } while(current != nullptr);

    return std::nullopt;
}

inline unsigned AVLtree::count_less(const int& elem,
                             AVLnode* root) const {
    if (root == nullptr)
        return 0;

    AVLnode* current = root;
    unsigned count = 0;

    while (current != nullptr) {
        if (elem < current->key_) {
            current = current->left_.get();
            continue;
        }
        if (elem > current->key_) {
            count += size(current->left_.get()) + 1;
            current = current->right_.get();
            continue;
        }

        if (current->key_ == elem)
            return count + size(current->left_.get());
    }
    return count;
}

inline unsigned AVLtree::count_less_than_elem(const int& elem) const {
    return AVLtree::count_less(elem, root_.get());
}


inline unsigned AVLtree::query(const int& left, const int& right) const {
    if (left >= right)
        return 0;

    unsigned left_rest  = count_less_than_elem(left + 1);
    unsigned right_rest = right == INT_MAX
                        ? size(root_.get())
                        : count_less_than_elem(right + 1);

    return right_rest - left_rest;
}

} // namespace query
