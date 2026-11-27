#pragma once

#include <algorithm>
#include <cstddef>
#include <memory>
#include <optional>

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

    void insert(int key);
    unsigned query(const int& l,
                   const int& r) const;
    std::optional<int> min_i(const unsigned& ind) const;
    unsigned count_less_than_elem(const int& elem) const;
};

} // namespace query
