#pragma once

#include <cstddef>
#include <memory>
#include <optional>

namespace query {

class AVLtree final {
private:
    struct AVLnode final {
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

    int calc_subtree_size(AVLnode* root);
    int size(const AVLnode* node) const;
    int get_balance(const AVLnode* node) const;

    std::unique_ptr<AVLnode> RotateRight(std::unique_ptr<AVLnode> node);
    std::unique_ptr<AVLnode> RotateLeft (std::unique_ptr<AVLnode> node);

    std::unique_ptr<AVLnode> rebalance (std::unique_ptr<AVLnode> node);
    // Keep ownership in the tree until allocation succeeds, rebalance while return back
    std::unique_ptr<AVLnode> insert    (std::unique_ptr<AVLnode>& root, int key);
    std::unique_ptr<AVLnode> delete_key(std::unique_ptr<AVLnode> root, int key);

    const std::unique_ptr<AVLnode>& min_value_node(const std::unique_ptr<AVLnode>& root) const;
    bool search(const AVLnode* root, int key);
    unsigned count_less(int elem, AVLnode* root) const;

public:
    AVLtree();

    AVLtree(const AVLtree& source);
    AVLtree& operator=(const AVLtree& rhs);
    AVLtree(AVLtree&&) noexcept = default;
    AVLtree& operator=(AVLtree&&) noexcept = default;

    void insert(int key);
    void erase(int key);

    // Counts keys in (left, right]
    unsigned distance(int left, int right) const;
    std::optional<int> min_i(unsigned ind) const;
    unsigned count_less_than_elem(int elem) const;
};

} // namespace query
