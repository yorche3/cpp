#include <gtest/gtest.h>

#include <functional>
#include <initializer_list>

#include "../include/distributed_sort.h"

namespace {

using distributed_sort::Sequence;
using SortFunction = Sequence* (*)(Sequence*);

const Sequence countingInput{4, 2, 2, 8, 3, 3, 1};
const Sequence countingOutput{1, 2, 2, 3, 3, 4, 8};
const Sequence radixInput{170, 45, 75, 90, 802, 24, 2, 66};
const Sequence radixOutput{2, 24, 45, 66, 75, 90, 170, 802};
const Sequence shellInput{12, 34, 54, 2, 3};
const Sequence shellOutput{2, 3, 12, 34, 54};
const Sequence countingZerosInput{0, 0, 1, 0};
const Sequence countingZerosOutput{0, 0, 0, 1};
const Sequence bucketInput{8, 2, 4, 1};
const Sequence bucketOutput{1, 2, 4, 8};
const Sequence bucketEqualInput{5, 5, 5, 5};
const Sequence bucketEqualOutput{5, 5, 5, 5};
const Sequence bucketSparseInput{2, 1, 0, 16};
const Sequence bucketSparseOutput{0, 1, 2, 16};
const Sequence bucketRadixInput{1000, 0, 10, 1000};
const Sequence bucketRadixOutput{0, 10, 1000, 1000};
const Sequence radixTensInput{21, 12, 11};
const Sequence radixTensOutput{11, 12, 21};
const Sequence radixZerosInput{0, 0};
const Sequence radixZerosOutput{0, 0};
const Sequence shellGapsInput{4, 0, 5, 1, 6, 2, 7, 3};
const Sequence shellGapsOutput{0, 1, 2, 3, 4, 5, 6, 7};
const Sequence emptyInput{};
const Sequence singleInput{5};
const Sequence duplicatesInput{3, 0, 3, 1};
const Sequence duplicatesOutput{0, 1, 3, 3};

struct NamedCase {
    const char* name;
    std::function<void()> verify;
};

void run_cases(std::initializer_list<NamedCase> cases)
{
    for (const NamedCase& test_case : cases) {
        SCOPED_TRACE(test_case.name);
        test_case.verify();
    }
}

void expect_sorted(SortFunction sort, const char* subject, const Sequence& input,
                   const Sequence& expected)
{
    Sequence working_copy = input;
    Sequence* result = sort(&working_copy);

    ASSERT_NE(result, nullptr) << subject << " should return a sequence for a valid input";
    EXPECT_EQ(*result, expected) << subject << " should return the values in ascending order";
}

void expect_common_cases(SortFunction sort, const char* subject)
{
    run_cases({
        {"empty sequence", [&] {
             Sequence working_copy = emptyInput;
             Sequence* result = sort(&working_copy);
             ASSERT_NE(result, nullptr) << subject << " should return an empty sequence, not failure";
             EXPECT_TRUE(result->empty()) << subject << " should keep an empty sequence empty";
         }},
        {"single-element sequence", [&] {
             expect_sorted(sort, subject, singleInput, singleInput);
         }},
        {"duplicates preserved", [&] {
             expect_sorted(sort, subject, duplicatesInput, duplicatesOutput);
         }},
        {"absent input", [&] {
             EXPECT_EQ(sort(nullptr), nullptr)
                 << subject << " should return the failure indicator for absent input";
         }},
    });
}

TEST(DistributedSortTests, countingSort)
{
    SortFunction sort = distributed_sort::counting_sort;
    run_cases({
        {"counting sort with duplicates", [&] {
             expect_sorted(sort, "counting_sort", countingInput, countingOutput);
         }},
        {"counting sort with zeros", [&] {
             expect_sorted(sort, "counting_sort", countingZerosInput, countingZerosOutput);
         }},
    });
    expect_common_cases(sort, "counting_sort");
}

TEST(DistributedSortTests, radixSort)
{
    SortFunction sort = distributed_sort::radix_sort;
    run_cases({
        {"radix sort classic example", [&] {
             expect_sorted(sort, "radix_sort", radixInput, radixOutput);
         }},
        {"radix sort shared with bucket", [&] {
             expect_sorted(sort, "radix_sort", bucketRadixInput, bucketRadixOutput);
         }},
        {"radix sort digit order", [&] {
             expect_sorted(sort, "radix_sort", radixTensInput, radixTensOutput);
         }},
        {"radix sort zeros", [&] {
             expect_sorted(sort, "radix_sort", radixZerosInput, radixZerosOutput);
         }},
    });
    expect_common_cases(sort, "radix_sort");
}

TEST(DistributedSortTests, shellSort)
{
    SortFunction sort = distributed_sort::shell_sort;
    run_cases({
        {"shell sort five elements", [&] {
             expect_sorted(sort, "shell_sort", shellInput, shellOutput);
         }},
        {"shell sort halving gaps", [&] {
             expect_sorted(sort, "shell_sort", shellGapsInput, shellGapsOutput);
         }},
    });
    expect_common_cases(sort, "shell_sort");
}

TEST(DistributedSortTests, bucketSort)
{
    SortFunction sort = distributed_sort::bucket_sort;
    run_cases({
        {"bucket sort distinct values", [&] {
             expect_sorted(sort, "bucket_sort", bucketInput, bucketOutput);
         }},
        {"bucket sort equal values", [&] {
             expect_sorted(sort, "bucket_sort", bucketEqualInput, bucketEqualOutput);
         }},
        {"bucket sort sparse maximum", [&] {
             expect_sorted(sort, "bucket_sort", bucketSparseInput, bucketSparseOutput);
         }},
        {"bucket sort shared with radix", [&] {
             expect_sorted(sort, "bucket_sort", bucketRadixInput, bucketRadixOutput);
         }},
    });
    expect_common_cases(sort, "bucket_sort");
}

} // namespace
