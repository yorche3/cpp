cc_library(
    name = "distributed_sort_lib",
    srcs = ["src/distributed_sort.cpp"],
    hdrs = ["include/distributed_sort.h"],
    strip_include_prefix = "include",
    visibility = ["//visibility:public"],
)

cc_test(
    name = "distributed_sort_tests",
    size = "small",
    srcs = ["tests/distributed_sort_test.cpp"],
    deps = [
        ":distributed_sort_lib",
        "@com_google_googletest//:gtest_main",
    ],
)
