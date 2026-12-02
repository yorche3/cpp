cc_library(
    name = "efficient_sort_lib",
    srcs = ["src/efficient_sort.cpp"],
    hdrs = ["include/efficient_sort.h"],
    strip_include_prefix = "include",
    visibility = ["//visibility:public"],
)

cc_test(
    name = "efficient_sort_tests",
    size = "small",
    srcs = ["tests/efficient_sort_test.cpp"],
    deps = [
        ":efficient_sort_lib",
        "@com_google_googletest//:gtest_main",
    ],
)
