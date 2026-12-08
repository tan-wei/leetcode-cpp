/**
 * File              : s0100_same_tree.cpp
 * Project           : leetcode-cpp
 * Author            : Wei Tan <tanwei.winterreise@gmail.com>
 * Date              : 2026-12-08 21:17:43
 * Last Modified Date: 2026-12-08 21:57:26
 * Last Modified By  : Wei Tan <tanwei.winterreise@gmail.com>
 */

/**
 * [0100] Same Tree
 *
 * Given the roots of two binary trees p and q, write a function to check if
 * they are the same or not. Two binary trees are considered the same if they
 * are structurally identical, and the nodes have the same value.
 *
 * Example 1:
 * Input: p = [1,2,3], q = [1,2,3]
 * Output: true
 * Example 2:
 * Input: p = [1,2], q = [1,null,2]
 * Output: false
 * Example 3:
 * Input: p = [1,2,1], q = [1,1,2]
 * Output: false
 *
 * Constraints:
 * 	The number of nodes in both trees is in the range [0, 100].
 * 	-10^4 <= Node.val <= 10^4
 *
 */

// problem: https://leetcode.com/problems/same-tree/
// discuss: https://leetcode.com/problems/same-tree/discuss/

#include <iostream>

// Utility headers
#include "../util/tree.h"

using namespace std;
using util::TreeNode;

// submission codes start here

/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {
        return false;
    }
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {
        return false;
    }
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left),
 right(right) { return false;
    }
 * };
 */
class Solution {
public:
    bool isSameTree(TreeNode* p, TreeNode* q) {
        if (!p || !q) {
            return p == q;
        }

        return p->val == q->val &&
               isSameTree(p->left, q->left) &&
               isSameTree(p->right, q->right);
    }
};

// submission codes end

#if defined(ENABLE_GTEST)
#include <gtest/gtest.h>

// gtest utility headers
#include "../util/tree_gtest.h"

TEST(Problem0100, Example1) {
    Solution solution;

    auto p = util::to_tree("[1,2,3]");
    auto q = util::to_tree("[1,2,3]");

    auto result = true;

    ASSERT_EQ(solution.isSameTree(p, q), result);
}

TEST(Problem0100, Example2) {
    Solution solution;

    auto p = util::to_tree("[1,2]");
    auto q = util::to_tree("[1,null,2]");

    auto result = false;

    ASSERT_EQ(solution.isSameTree(p, q), result);
}

TEST(Problem0100, Example3) {
    Solution solution;

    auto p = util::to_tree("[1,2,1]");
    auto q = util::to_tree("[1,1,2]");

    auto result = false;

    ASSERT_EQ(solution.isSameTree(p, q), result);
}

#endif
