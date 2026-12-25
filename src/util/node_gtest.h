#ifndef LEETCODE_UTIL_NODE_GTEST_H
#define LEETCODE_UTIL_NODE_GTEST_H

#include "node.h"

#include <gtest/gtest.h>

#include <cctype>
#include <string>
#include <string_view>

// GTest printer for Node* -- enables readable output on EXPECT_* failure
inline void PrintTo(const util::Node* h, std::ostream* os) {
    *os << util::to_string(h);
}

// GTest predicate formatter -- used internally by EXPECT_EQ_NODE
// and ASSERT_EQ_NODE macros below. Compares the LeetCode next-pointer
// level-order serialization (e.g. "[1,#,2,3,#,4,5,7,#]"), so expected trees
// built via util::to_node("[1,#,2,3,#,4,5,7,#]") work even when LeetCode's
// output omits null placeholders.
inline ::testing::AssertionResult node_equal(
    const char* a_expr, const char* b_expr, const util::Node* a,
    const util::Node* b) {
    std::string actual_str = util::to_string(a);
    std::string expected_str = util::to_string(b);
    if (actual_str != expected_str) {
        return ::testing::AssertionFailure()
               << "Mismatch in next-pointer level order:\n"
               << a_expr << " = " << actual_str << "\n"
               << b_expr << " = " << expected_str;
    }
    return ::testing::AssertionSuccess();
}

// Overload allowing direct comparison against an expected serialized string.
inline ::testing::AssertionResult node_equal(
    const char* a_expr, const char* b_expr, const util::Node* a,
    std::string_view expected) {
    std::string actual_str = util::to_string(a);
    std::string expected_str(expected);
    std::erase_if(expected_str,
                  [](unsigned char c) { return std::isspace(c) != 0; });
    if (actual_str != expected_str) {
        return ::testing::AssertionFailure()
               << "Mismatch in next-pointer level order:\n"
               << a_expr << " = " << actual_str << "\n"
               << b_expr << " = " << expected_str;
    }
    return ::testing::AssertionSuccess();
}

// Convenience macros so tests can write:
//   EXPECT_EQ_NODE(result, expected);
// instead of the verbose:
//   EXPECT_PRED_FORMAT2(node_equal, result, expected);
#define EXPECT_EQ_NODE(actual, expected) \
    EXPECT_PRED_FORMAT2(node_equal, actual, expected)
#define ASSERT_EQ_NODE(actual, expected) \
    ASSERT_PRED_FORMAT2(node_equal, actual, expected)

#endif // LEETCODE_UTIL_NODE_GTEST_H
