#include <algorithm>
#include <memory>

namespace query {

struct AVLnode {
    int key_;
    int height_;
    std::unique_ptr<AVLnode> left_;
    std::unique_ptr<AVLnode> right_;


    AVLnode(int key,
            unsigned height,
            std::unique_ptr<AVLnode> left,
            std::unique_ptr<AVLnode> right) : key_(key), height_(height), left_(std::move(left)), right_(std::move(right)) {}
    AVLnode(int key, unsigned height)
        : AVLnode(key, height, nullptr, nullptr) {}
    AVLnode(int key)
        : AVLnode(key, 1) {}

    ~AVLnode() = default;
};

class AVLtree {
private:
    std::unique_ptr<AVLnode> root_;

    int height(const AVLnode* node) const {
        if (node == nullptr)
            return 0;

        return node->height_;
    }

    int GetBalancedFactor(const AVLnode* node) const {
        if (node == nullptr)
            return 0;

        return height(node->left_.get()) - height(node->right_.get());
    }

    std::unique_ptr<AVLnode> RotateRight(std::unique_ptr<AVLnode> node) {
        if (node == nullptr)
            return nullptr;

        auto new_root    = std::move(node->left_);
        node->left_      = std::move(new_root->right_);
        new_root->right_ = std::move(node);

        new_root->right_->height_ = std::max(height(new_root->right_->left_.get()), height(new_root->right_->right_.get())) + 1;
        new_root->height_         = std::max(height(new_root->left_.get()), height(new_root->right_.get())) + 1;

        return new_root;
    }

    std::unique_ptr<AVLnode> RotateLeft(std::unique_ptr<AVLnode> node) {
        if (node == nullptr)
            return nullptr;

        auto new_root   = std::move(node->right_);
        node->right_    = std::move(new_root->left_);
        new_root->left_ = std::move(node);

        new_root->left_->height_ = std::max(height(new_root->left_->left_.get()), height(new_root->left_->right_.get())) + 1;
        new_root->height_        = std::max(height(new_root->left_.get()), height(new_root->right_.get())) + 1;

        return new_root;
    }

    std::unique_ptr<AVLnode> rebalance(std::unique_ptr<AVLnode> node) {
        int balance = GetBalancedFactor(node.get());
        if (balance > 1) {
            if (GetBalancedFactor(node->left_.get()) >= 0)
                return RotateRight(std::move(node));
            else {
                node->left_ = RotateLeft(std::move(node->left_));
                return RotateRight(std::move(node));
            }
        } else if (balance < -1) {
            if (GetBalancedFactor(node->right_.get()) <= 0)
                return RotateLeft(std::move(node));
            else {
                node->right_ = RotateRight(std::move(node->right_));
                return RotateLeft(std::move(node));
            }
        }

        return node;
    }

    std::unique_ptr<AVLnode> insert(std::unique_ptr<AVLnode> root,
                                    int key) {
        if (root == nullptr)
            return std::make_unique<AVLnode>(key);

        if (key < root.get()->key_)
            root.get()->left_ = insert(std::move(root.get()->left_), key);
        else if (key > root.get()->key_)
            root.get()->right_ = insert(std::move(root.get()->right_), key);

        root->height_ = std::max(height(root->left_.get()), height(root->right_.get())) + 1;

        return rebalance(std::move(root));
    }

public:


};

} //query
