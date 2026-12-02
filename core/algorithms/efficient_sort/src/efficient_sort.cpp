#include "efficient_sort.h"

#include <algorithm>
#include <utility>

namespace efficient_sort {

namespace {

// Quick sort (Hoare, middle pivot). The returned bound j satisfies
// low <= j < high, so it is a boundary, not the pivot's final position.
std::size_t partition(Sequence& arr, std::size_t low, std::size_t high)
{
    const int pivot = arr[low + (high - low) / 2];
    std::size_t i = low;
    std::size_t j = high;
    while (true) {
        while (i < high && arr[i] < pivot) ++i;
        while (j > low && arr[j] > pivot) --j;
        if (i >= j) return j;
        std::swap(arr[i], arr[j]);
        ++i;
        --j;
    }
}

// Recurse on the smaller side and loop on the larger one: depth stays O(log n).
void quick_help(Sequence& arr, std::size_t low, std::size_t high)
{
    while (low < high) {
        const std::size_t p = partition(arr, low, high);
        if (p - low < high - p - 1) {
            quick_help(arr, low, p);
            low = p + 1;
        } else {
            quick_help(arr, p + 1, high);
            high = p;
        }
    }
}

// Merge sort: split at div(n, 2) and merge. The left run wins the ties, so the
// merge is stable.
void merge_runs(Sequence& arr, Sequence& buf, std::size_t lo, std::size_t mid, std::size_t hi)
{
    std::size_t i = lo;
    std::size_t j = mid + 1;
    std::size_t k = lo;
    while (i <= mid && j <= hi) {
        if (arr[i] <= arr[j]) {
            buf[k++] = arr[i++];
        } else {
            buf[k++] = arr[j++];
        }
    }
    while (i <= mid) buf[k++] = arr[i++];
    while (j <= hi) buf[k++] = arr[j++];
    for (std::size_t l = lo; l <= hi; ++l) {
        arr[l] = buf[l];
    }
}

void merge_rec(Sequence& arr, Sequence& buf, std::size_t lo, std::size_t hi)
{
    if (lo < hi) {
        const std::size_t mid = lo + (hi - lo) / 2;
        merge_rec(arr, buf, lo, mid);
        merge_rec(arr, buf, mid + 1, hi);
        merge_runs(arr, buf, lo, mid, hi);
    }
}

}  // namespace

Sequence* quick_sort(Sequence* arr)
{
    if (arr == nullptr) return nullptr;
    if (arr->size() > 1) {
        quick_help(*arr, 0, arr->size() - 1);
    }
    return arr;
}

std::unique_ptr<Sequence> merge_sort(const Sequence* arr)
{
    if (arr == nullptr) return nullptr;
    // copy_sequence: the result is a new container and the input is untouched.
    auto result = std::make_unique<Sequence>(*arr);
    if (result->size() > 1) {
        Sequence buffer(result->size());
        merge_rec(*result, buffer, 0, result->size() - 1);
    }
    return result;
}

namespace {

// sift_down(arr, n, root): while root < div(n, 2) the node descends through the
// larger child; the active heap is [0, n).
void sift_down_impl(Sequence& arr, std::size_t n, std::size_t root)
{
    std::size_t current = root;
    while (current < n / 2) {
        const std::size_t left = 2 * current + 1;
        const std::size_t right = left + 1;
        const std::size_t largest = (right < n && arr[right] > arr[left]) ? right : left;
        if (arr[current] >= arr[largest]) break;
        std::swap(arr[current], arr[largest]);
        current = largest;
    }
}

// Bottom-up build: for i = div(n, 2) - 1 down to 0, sift_down(arr, n, i).
void heap_build_impl(Sequence& arr)
{
    const std::size_t n = arr.size();
    for (std::size_t i = n / 2; i > 0; --i) {
        sift_down_impl(arr, n, i - 1);
    }
}

}  // namespace

Sequence* heap_sort(Sequence* arr)
{
    if (arr == nullptr) return nullptr;
    const std::size_t n = arr->size();
    if (n <= 1) return arr;
    heap_build_impl(*arr);
    // Extraction: the maximum (root) moves to the end of the active range.
    for (std::size_t end = n - 1; end > 0; --end) {
        std::swap((*arr)[0], (*arr)[end]);
        sift_down_impl(*arr, end, 0);
    }
    return arr;
}

namespace test_support {

// Test surface: both steps return the input pointer, or nullptr for absent
// input or invalid bounds (0 <= root < n <= size), without mutating anything.
Sequence* heap_build(Sequence* arr)
{
    if (arr == nullptr) return nullptr;
    heap_build_impl(*arr);
    return arr;
}

Sequence* sift_down(Sequence* arr, std::size_t n, std::size_t root)
{
    if (arr == nullptr || n == 0 || n > arr->size() || root >= n) return nullptr;
    sift_down_impl(*arr, n, root);
    return arr;
}

class RedBlackNode {
public:
    explicit RedBlackNode(int value) : key_(value), count_(1), is_red_(true) {}

    int key_;
    std::size_t count_;
    bool is_red_;
    std::unique_ptr<RedBlackNode> left_;
    std::unique_ptr<RedBlackNode> right_;
};

namespace {

// is_red(node): NIL is false and no field of NIL is read.
bool is_red(const std::unique_ptr<RedBlackNode>& node)
{
    return node != nullptr && node->is_red_;
}

// llrb_rotate_left(node): child = node.right; node.right = child.left;
// child.left = node; child.color = node.color; node.color = red.
std::unique_ptr<RedBlackNode> rotate_left(std::unique_ptr<RedBlackNode> node)
{
    const bool node_was_red = node->is_red_;
    std::unique_ptr<RedBlackNode> child = std::move(node->right_);
    node->right_ = std::move(child->left_);
    child->left_ = std::move(node);
    child->is_red_ = node_was_red;
    child->left_->is_red_ = true;
    return child;
}

// llrb_rotate_right(node): mirror of the left rotation.
std::unique_ptr<RedBlackNode> rotate_right(std::unique_ptr<RedBlackNode> node)
{
    const bool node_was_red = node->is_red_;
    std::unique_ptr<RedBlackNode> child = std::move(node->left_);
    node->left_ = std::move(child->right_);
    child->right_ = std::move(node);
    child->is_red_ = node_was_red;
    child->right_->is_red_ = true;
    return child;
}

// llrb_flip_colors(node): the node and both children alternate their colour;
// insertion guarantees both children exist and are red.
void flip_colors(RedBlackNode& node)
{
    node.is_red_ = !node.is_red_;
    if (node.left_ != nullptr) node.left_->is_red_ = !node.left_->is_red_;
    if (node.right_ != nullptr) node.right_->is_red_ = !node.right_->is_red_;
}

// llrb_insert(node, value): a duplicate only grows count, and the three repair
// rules run in order because a rotation can expose the next one. The returned
// root may be red, so a completed insertion blackens it.
std::unique_ptr<RedBlackNode> llrb_insert(std::unique_ptr<RedBlackNode> node, int value)
{
    if (node == nullptr) {
        return std::make_unique<RedBlackNode>(value);
    }
    if (value < node->key_) {
        node->left_ = llrb_insert(std::move(node->left_), value);
    } else if (value > node->key_) {
        node->right_ = llrb_insert(std::move(node->right_), value);
    } else {
        ++node->count_;
    }
    if (is_red(node->right_) && !is_red(node->left_)) {
        node = rotate_left(std::move(node));
    }
    if (is_red(node->left_) && is_red(node->left_->left_)) {
        node = rotate_right(std::move(node));
    }
    if (is_red(node->left_) && is_red(node->right_)) {
        flip_colors(*node);
    }
    return node;
}

// append_in_order(node, result): in-order emission with count repetitions, so
// building the output costs O(n) instead of repeated whole-list concatenation.
void emit_in_order(const RedBlackNode* node, Sequence& out)
{
    if (node == nullptr) return;
    emit_in_order(node->left_.get(), out);
    out.insert(out.end(), node->count_, node->key_);
    emit_in_order(node->right_.get(), out);
}

}  // namespace

RedBlackTree::RedBlackTree() = default;
RedBlackTree::~RedBlackTree() = default;
RedBlackTree::RedBlackTree(RedBlackTree&&) noexcept = default;

RedBlackTree rb_empty()
{
    return RedBlackTree();
}

void rb_insert(RedBlackTree& tree, int value)
{
    tree.root_ = llrb_insert(std::move(tree.root_), value);
    tree.root_->is_red_ = false;
}

Sequence rb_to_sequence(const RedBlackTree& tree)
{
    Sequence out;
    emit_in_order(rb_root(tree), out);
    return out;
}

const RedBlackNode* rb_root(const RedBlackTree& tree)
{
    return tree.root_.get();
}

// The inspectors document a non-null node; these guards only keep a stray null
// read from becoming undefined behaviour.
int rb_key(const RedBlackNode* node)
{
    return node == nullptr ? 0 : node->key_;
}

std::size_t rb_count(const RedBlackNode* node)
{
    return node == nullptr ? 0 : node->count_;
}

bool rb_is_red(const RedBlackNode* node)
{
    return node != nullptr && node->is_red_;
}

const RedBlackNode* rb_left(const RedBlackNode* node)
{
    return node == nullptr ? nullptr : node->left_.get();
}

const RedBlackNode* rb_right(const RedBlackNode* node)
{
    return node == nullptr ? nullptr : node->right_.get();
}

}  // namespace test_support

std::unique_ptr<Sequence> red_black_tree_sort(const Sequence* arr)
{
    if (arr == nullptr) return nullptr;
    auto result = std::make_unique<Sequence>();
    test_support::RedBlackTree tree = test_support::rb_empty();
    for (const int value : *arr) {
        test_support::rb_insert(tree, value);
    }
    *result = test_support::rb_to_sequence(tree);
    return result;
}

}  // namespace efficient_sort
