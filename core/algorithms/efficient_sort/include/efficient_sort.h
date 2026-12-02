#ifndef EFFICIENT_SORT_H
#define EFFICIENT_SORT_H

#include <cstddef>
#include <memory>
#include <vector>

namespace efficient_sort {

using Sequence = std::vector<int>;

// Quick and heap return the input pointer; merge and tree sort return owned copies.
// nullptr represents an absent input or result, distinct from an empty sequence.
Sequence* quick_sort(Sequence* arr);
std::unique_ptr<Sequence> merge_sort(const Sequence* arr);
Sequence* heap_sort(Sequence* arr);
std::unique_ptr<Sequence> red_black_tree_sort(const Sequence* arr);

namespace test_support {

// These steps return nullptr for absent input or invalid bounds, without mutation.
Sequence* heap_build(Sequence* arr);
Sequence* sift_down(Sequence* arr, std::size_t n, std::size_t root);

class RedBlackNode;

class RedBlackTree {
public:
    RedBlackTree();
    ~RedBlackTree();
    RedBlackTree(const RedBlackTree&) = delete;
    RedBlackTree& operator=(const RedBlackTree&) = delete;
    RedBlackTree(RedBlackTree&&) noexcept;

private:
    friend void rb_insert(RedBlackTree& tree, int value);
    friend const RedBlackNode* rb_root(const RedBlackTree& tree);
    std::unique_ptr<RedBlackNode> root_;
};

RedBlackTree rb_empty();
void rb_insert(RedBlackTree& tree, int value);
Sequence rb_to_sequence(const RedBlackTree& tree);
const RedBlackNode* rb_root(const RedBlackTree& tree);
// Node inspectors require a non-null node; child pointers may be nullptr.
int rb_key(const RedBlackNode* node);
std::size_t rb_count(const RedBlackNode* node);
bool rb_is_red(const RedBlackNode* node);
const RedBlackNode* rb_left(const RedBlackNode* node);
const RedBlackNode* rb_right(const RedBlackNode* node);

}  // namespace test_support

}  // namespace efficient_sort

#endif  // EFFICIENT_SORT_H
