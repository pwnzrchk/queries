#include "../include/structures/avl_tree.hpp"
#include <iostream>
#include <optional>

namespace query {

void AVLtree::insert(int key) {
    root_ = insert(std::move(root_), key);
    if (root_ == nullptr)
        //TODO - how to handle errors?

    return;
}

std::optional<int> AVLtree::min_i(const unsigned& ind) const {
    AVLnode* current = root_.get();
    unsigned size = size(current->left_.get()) + 1;

    do {
        if (current == nullptr)
            return std::nullopt;

        if(size(current) < ind) {
            current = current->right_.get();
            continue;
        }
        if (size(current) > ind) {
            current = current->left_.get();
            continue;
        }

        return current->key_;
    } while(true);

    return std::nullopt;
}

unsigned AVLtree::count_less_than_elem(const int& elem) const {
    return AVLtree::count_less(elem, root_.get());
}


unsigned AVLtree::query(const int &l, const int &r) const {
    unsigned left_rest  = count_less_than_elem(l);
    unsigned right_rest = count_less_than_elem(r);

    return right_rest - left_rest;
}



} //query
