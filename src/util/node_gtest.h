#ifndef LEETCODE_UTIL_NODE_GTEST_H
#define LEETCODE_UTIL_NODE_GTEST_H

#include "node.h"

#include <gtest/gtest.h>

#include <unordered_map>
#include <utility>
#include <vector>

// GTest printer for Node* -- enables readable output on EXPECT_* failure
inline void PrintTo(const util::Node* h, std::ostream* os) {
    *os << util::to_string(h);
}

namespace util::detail {

inline ::testing::AssertionResult node_structure_equal(
    const char* a_expr, const char* b_expr, const util::Node* root_a,
    const util::Node* root_b, const util::Node* a, const util::Node* b,
    std::unordered_map<const util::Node*, const util::Node*>& mapping,
    std::vector<std::pair<const util::Node*, const util::Node*>>& pairs) {
    if (a == nullptr && b == nullptr) {
        return ::testing::AssertionSuccess();
    }
    if (a == nullptr || b == nullptr) {
        return ::testing::AssertionFailure()
               << "One tree is null, the other is not:\n"
               << a_expr << " = " << util::to_string(root_a) << "\n"
               << b_expr << " = " << util::to_string(root_b);
    }
    if (a->val != b->val) {
        return ::testing::AssertionFailure()
               << "Mismatch at node value:\n"
               << a_expr << " = " << util::to_string(root_a) << "\n"
               << b_expr << " = " << util::to_string(root_b);
    }
    mapping.emplace(a, b);
    pairs.emplace_back(a, b);
    auto left_result = node_structure_equal(
        a_expr, b_expr, root_a, root_b, a->left, b->left, mapping, pairs);
    if (!left_result) {
        return left_result;
    }
    return node_structure_equal(
        a_expr, b_expr, root_a, root_b, a->right, b->right, mapping, pairs);
}

} // namespace util::detail

// GTest predicate formatter -- used internally by EXPECT_EQ_NODE
// and ASSERT_EQ_NODE macros below. Checks both tree structure/values and
// exact next-pointer correspondence.
inline ::testing::AssertionResult node_equal(
    const char* a_expr, const char* b_expr, const util::Node* a,
    const util::Node* b) {
    std::unordered_map<const util::Node*, const util::Node*> mapping;
    std::vector<std::pair<const util::Node*, const util::Node*>> pairs;
    auto struct_result = util::detail::node_structure_equal(
        a_expr, b_expr, a, b, a, b, mapping, pairs);
    if (!struct_result) {
        return struct_result;
    }
    for (const auto& [na, nb] : pairs) {
        if (na->next == nullptr && nb->next == nullptr) {
            continue;
        }
        auto it = mapping.find(na->next);
        if (na->next == nullptr ||
            nb->next == nullptr ||
            it == mapping.end() ||
            it->second != nb->next) {
            return ::testing::AssertionFailure()
                   << "Mismatch at next pointer for node with val " << na->val
                   << ":\n"
                   << a_expr << " = " << util::to_string(a) << "\n"
                   << b_expr << " = " << util::to_string(b);
        }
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
