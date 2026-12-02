#include "efficient_sort.h"

namespace efficient_sort {

Sequence* quick_sort(Sequence*) {
    return nullptr;
}

std::unique_ptr<Sequence> merge_sort(const Sequence*) {
    return nullptr;
}

Sequence* heap_sort(Sequence*) {
    return nullptr;
}

std::unique_ptr<Sequence> red_black_tree_sort(const Sequence*) {
    return nullptr;
}

namespace test_support {

Sequence* heap_build(Sequence*) {
    return nullptr;
}

Sequence* sift_down(Sequence*, std::size_t, std::size_t) {
    return nullptr;
}

class RedBlackNode {
public:
    explicit RedBlackNode(int value)
        : key_(value), count_(1), is_red_(true), left_(nullptr), right_(nullptr) {}

    int key_;
    std::size_t count_;
    bool is_red_;
    std::unique_ptr<RedBlackNode> left_;
    std::unique_ptr<RedBlackNode> right_;
};

RedBlackTree::RedBlackTree() = default;
RedBlackTree::~RedBlackTree() = default;
RedBlackTree::RedBlackTree(RedBlackTree&&) noexcept = default;

RedBlackTree rb_empty() {
    return RedBlackTree();
}

void rb_insert(RedBlackTree&, int) {}

Sequence rb_to_sequence(const RedBlackTree&) {
    return {};
}

const RedBlackNode* rb_root(const RedBlackTree&) {
    return nullptr;
}

int rb_key(const RedBlackNode*) {
    return 0;
}

std::size_t rb_count(const RedBlackNode*) {
    return 0;
}

bool rb_is_red(const RedBlackNode*) {
    return false;
}

const RedBlackNode* rb_left(const RedBlackNode*) {
    return nullptr;
}

const RedBlackNode* rb_right(const RedBlackNode*) {
    return nullptr;
}

}  // namespace test_support

}  // namespace efficient_sort
