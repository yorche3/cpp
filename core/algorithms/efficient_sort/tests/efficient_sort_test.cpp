#include <gtest/gtest.h>

#include <algorithm>
#include <cstddef>
#include <functional>
#include <limits>
#include <memory>
#include <utility>
#include <vector>

#include "efficient_sort.h"

namespace {

using efficient_sort::Sequence;
using efficient_sort::test_support::RedBlackNode;
using efficient_sort::test_support::RedBlackTree;

struct SortCase {
    const char* name;
    Sequence standardInput;
    Sequence standardOutput;
};

const std::vector<SortCase>& sort_cases()
{
    static const std::vector<SortCase> cases = {
        {"unordered sequence", {12, 11, 13, 5, 6, 7}, {5, 6, 7, 11, 12, 13}},
        {"sequence with duplicates", {4, 10, 3, 5, 1, 4}, {1, 3, 4, 4, 5, 10}},
        {"all equal", {5, 5, 5}, {5, 5, 5}},
        {"ascending", {1, 2, 3, 4, 5}, {1, 2, 3, 4, 5}},
        {"reverse-ordered sequence", {9, 8, 7, 6, 5, 4}, {4, 5, 6, 7, 8, 9}},
        {"odd sized sequence", {3, 1, 2}, {1, 2, 3}},
        {"even sized sequence", {4, 2, 1, 3}, {1, 2, 3, 4}},
        {"sequence with negatives", {0, -5, 7, -2, 3}, {-5, -2, 0, 3, 7}},
        {"two elements descending", {2, 1}, {1, 2}},
        {"two elements ascending", {1, 2}, {1, 2}},
        {"two elements equal", {1, 1}, {1, 1}},
        {"repeated negatives", {-1, 0, -1}, {-1, -1, 0}},
        {"single element", {1}, {1}},
        {"empty sequence", {}, {}},
    };
    return cases;
}

using MutatingSort = std::function<Sequence*(Sequence*)>;
using CopyingSort = std::function<std::unique_ptr<Sequence>(const Sequence*)>;

void verify_sorted_permutation(const Sequence& actual, const SortCase& test_case, const char* subject)
{
    EXPECT_EQ(actual.size(), test_case.standardInput.size())
        << subject << " should preserve length in case: " << test_case.name;
    EXPECT_TRUE(std::is_sorted(actual.begin(), actual.end()))
        << subject << " should return ascending order in case: " << test_case.name;
    EXPECT_TRUE(std::is_permutation(actual.begin(), actual.end(), test_case.standardInput.begin(),
                                    test_case.standardInput.end()))
        << subject << " should preserve element frequencies in case: " << test_case.name;
    EXPECT_EQ(actual, test_case.standardOutput)
        << subject << " should return the expected sequence in case: " << test_case.name;
}

void verify_mutating_sort(const char* subject, const MutatingSort& sort)
{
    for (const SortCase& test_case : sort_cases()) {
        SCOPED_TRACE(test_case.name);
        Sequence working_copy = test_case.standardInput;
        Sequence* result = sort(&working_copy);

        ASSERT_EQ(result, &working_copy)
            << subject << " should return the input container in case: " << test_case.name;
        verify_sorted_permutation(working_copy, test_case, subject);
    }
}

void verify_copying_sort(const char* subject, const CopyingSort& sort)
{
    for (const SortCase& test_case : sort_cases()) {
        SCOPED_TRACE(test_case.name);
        const Sequence input_copy = test_case.standardInput;
        std::unique_ptr<Sequence> result = sort(&input_copy);

        ASSERT_NE(result, nullptr)
            << subject << " should return a sequence for present input in case: " << test_case.name;
        EXPECT_NE(result.get(), &input_copy)
            << subject << " should return a different container in case: " << test_case.name;
        EXPECT_EQ(input_copy, test_case.standardInput)
            << subject << " should not alter its input in case: " << test_case.name;
        verify_sorted_permutation(*result, test_case, subject);
    }
}

void verify_mutating_absence(const char* subject, const MutatingSort& sort)
{
    EXPECT_EQ(sort(nullptr), nullptr) << subject << " should return absent for absent input";

    for (const Sequence& present : {Sequence{}, Sequence{0}, Sequence{-1}}) {
        Sequence working_copy = present;
        Sequence* result = sort(&working_copy);
        EXPECT_EQ(result, &working_copy)
            << subject << " should keep present input distinct from absent";
        EXPECT_EQ(working_copy, present) << subject << " should keep a present trivial sequence";
    }
}

void verify_copying_absence(const char* subject, const CopyingSort& sort)
{
    EXPECT_EQ(sort(nullptr), nullptr) << subject << " should return absent for absent input";

    for (const Sequence& present : {Sequence{}, Sequence{0}, Sequence{-1}}) {
        std::unique_ptr<Sequence> result = sort(&present);
        ASSERT_NE(result, nullptr) << subject << " should keep present input distinct from absent";
        EXPECT_EQ(*result, present) << subject << " should keep a present trivial sequence";
    }
}

TEST(EfficientSortTests, quickSortCases)
{
    verify_mutating_sort("quick_sort", efficient_sort::quick_sort);
}

TEST(EfficientSortTests, quickSortAbsentInput)
{
    verify_mutating_absence("quick_sort", efficient_sort::quick_sort);
}

TEST(EfficientSortTests, heapSortCases)
{
    verify_mutating_sort("heap_sort", efficient_sort::heap_sort);
}

TEST(EfficientSortTests, heapSortAbsentInput)
{
    verify_mutating_absence("heap_sort", efficient_sort::heap_sort);
}

TEST(EfficientSortTests, mergeSortCases)
{
    verify_copying_sort("merge_sort", efficient_sort::merge_sort);
}

TEST(EfficientSortTests, mergeSortAbsentInput)
{
    verify_copying_absence("merge_sort", efficient_sort::merge_sort);
}

TEST(EfficientSortTests, redBlackTreeSortCases)
{
    verify_copying_sort("red_black_tree_sort", efficient_sort::red_black_tree_sort);
}

TEST(EfficientSortTests, redBlackTreeSortAbsentInput)
{
    verify_copying_absence("red_black_tree_sort", efficient_sort::red_black_tree_sort);
}

// Heap invariants through the declared test_support steps.

bool is_max_heap(const Sequence& arr, std::size_t n)
{
    for (std::size_t child = 1; child < n; ++child) {
        if (arr[(child - 1) / 2] < arr[child]) {
            return false;
        }
    }
    return true;
}

void verify_heap_layout(const Sequence& arr, std::size_t active, const char* name)
{
    EXPECT_TRUE(is_max_heap(arr, active)) << "Heap prefix should keep parent >= children in case: " << name;
    EXPECT_TRUE(std::is_sorted(arr.begin() + static_cast<std::ptrdiff_t>(active), arr.end()))
        << "Heap suffix should be sorted in case: " << name;
    if (active > 0 && active < arr.size()) {
        const int prefix_max = *std::max_element(arr.begin(), arr.begin() + static_cast<std::ptrdiff_t>(active));
        EXPECT_LE(prefix_max, arr[active]) << "Heap prefix values should be <= suffix values in case: " << name;
    }
}

TEST(EfficientSortTests, heapBuildAndExtractionInvariants)
{
    for (const SortCase& test_case : sort_cases()) {
        SCOPED_TRACE(test_case.name);
        Sequence arr = test_case.standardInput;
        const std::size_t size = arr.size();

        Sequence* built = efficient_sort::test_support::heap_build(&arr);
        ASSERT_EQ(built, &arr) << "heap_build should return the input container in case: " << test_case.name;
        EXPECT_TRUE(std::is_permutation(arr.begin(), arr.end(), test_case.standardInput.begin(),
                                        test_case.standardInput.end()))
            << "heap_build should preserve element frequencies in case: " << test_case.name;
        verify_heap_layout(arr, size, test_case.name);

        for (std::size_t active = size; active > 1; --active) {
            std::swap(arr[0], arr[active - 1]);
            Sequence* repaired = efficient_sort::test_support::sift_down(&arr, active - 1, 0);
            ASSERT_EQ(repaired, &arr)
                << "sift_down should return the input container in case: " << test_case.name;
            verify_heap_layout(arr, active - 1, test_case.name);
        }
        EXPECT_EQ(arr, test_case.standardOutput)
            << "Heap extraction should end with the expected sequence in case: " << test_case.name;
    }
}

TEST(EfficientSortTests, heapStepsRejectInvalidArguments)
{
    Sequence arr = {1, 2, 3};
    const Sequence original = arr;

    EXPECT_EQ(efficient_sort::test_support::heap_build(nullptr), nullptr)
        << "heap_build should return absent for absent input";
    EXPECT_EQ(efficient_sort::test_support::sift_down(nullptr, 0, 0), nullptr)
        << "sift_down should return absent for absent input";
    EXPECT_EQ(efficient_sort::test_support::sift_down(&arr, arr.size() + 1, 0), nullptr)
        << "sift_down should return absent when n exceeds the length";
    EXPECT_EQ(arr, original) << "sift_down should not mutate on invalid bounds (n)";
    EXPECT_EQ(efficient_sort::test_support::sift_down(&arr, arr.size(), arr.size()), nullptr)
        << "sift_down should return absent when root is out of bounds";
    EXPECT_EQ(arr, original) << "sift_down should not mutate on invalid bounds (root)";
}

// Red-black invariants read through the declared inspectors.

struct TreeStats {
    bool ok = true;
    int black_height = 0;
    std::size_t count_sum = 0;
};

// Duplicates share one node with a count, so keys are strictly ordered.
TreeStats check_node(const RedBlackNode* node, long long low, long long high, bool parent_red)
{
    using namespace efficient_sort::test_support;
    TreeStats stats;
    if (node == nullptr) {
        stats.black_height = 1;
        return stats;
    }
    const int key = rb_key(node);
    const bool red = rb_is_red(node);

    stats.ok = key > low && key < high && rb_count(node) > 0 && !(parent_red && red);
    const TreeStats l = check_node(rb_left(node), low, key, red);
    const TreeStats r = check_node(rb_right(node), key, high, red);
    stats.ok = stats.ok && l.ok && r.ok && l.black_height == r.black_height;
    stats.black_height = l.black_height + (red ? 0 : 1);
    stats.count_sum = rb_count(node) + l.count_sum + r.count_sum;
    return stats;
}

bool has_red_right_link(const RedBlackNode* node)
{
    using namespace efficient_sort::test_support;
    if (node == nullptr) {
        return false;
    }
    const RedBlackNode* right = rb_right(node);
    if (right != nullptr && rb_is_red(right)) {
        return true;
    }
    return has_red_right_link(rb_left(node)) || has_red_right_link(right);
}

void verify_tree_invariants(const RedBlackTree& tree, std::size_t insertions, const char* name)
{
    using namespace efficient_sort::test_support;
    const RedBlackNode* root = rb_root(tree);
    ASSERT_NE(root, nullptr) << "Tree should have a root after insertion in case: " << name;
    EXPECT_FALSE(rb_is_red(root)) << "Tree root should be black in case: " << name;

    const TreeStats stats = check_node(root, std::numeric_limits<long long>::min(),
                                       std::numeric_limits<long long>::max(), false);
    EXPECT_TRUE(stats.ok)
        << "Tree should keep BST order, no red-red links and equal black height in case: " << name;
    EXPECT_EQ(stats.count_sum, insertions)
        << "Tree positive counts should sum to the insertions in case: " << name;
    EXPECT_FALSE(has_red_right_link(root)) << "LLRB tree should have no red right links in case: " << name;
}

struct TreeCase {
    const char* name;
    Sequence insertions;
};

TEST(EfficientSortTests, redBlackEmptyTree)
{
    using namespace efficient_sort::test_support;
    RedBlackTree tree = rb_empty();

    EXPECT_EQ(rb_root(tree), nullptr) << "Empty tree should have no root";
    EXPECT_TRUE(rb_to_sequence(tree).empty()) << "Empty tree should emit an empty sequence";
}

TEST(EfficientSortTests, redBlackInvariantsAfterEachInsertion)
{
    using namespace efficient_sort::test_support;
    const std::vector<TreeCase> tree_cases = {
        {"left rotation [1, 2]", {1, 2}},
        {"right rotation and colors [3, 2, 1]", {3, 2, 1}},
        {"combined rotations [3, 1, 2]", {3, 1, 2}},
        {"propagation ascending", {1, 2, 3, 4, 5, 6, 7}},
        {"propagation descending", {7, 6, 5, 4, 3, 2, 1}},
        {"counters with duplicates", {2, 2, 1, 3, 2}},
        {"negatives and duplicates", {0, -5, 7, -2, 3, -5}},
    };

    for (const TreeCase& test_case : tree_cases) {
        SCOPED_TRACE(test_case.name);
        RedBlackTree tree = rb_empty();
        Sequence inserted;
        for (const int value : test_case.insertions) {
            rb_insert(tree, value);
            inserted.push_back(value);
            verify_tree_invariants(tree, inserted.size(), test_case.name);

            Sequence expected = inserted;
            std::sort(expected.begin(), expected.end());
            EXPECT_EQ(rb_to_sequence(tree), expected)
                << "Tree in-order emission should be sorted with duplicates in case: " << test_case.name;
        }
    }
}

}  // namespace
