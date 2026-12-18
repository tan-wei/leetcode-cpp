/**
 * File              : s0110_balanced_binary_tree.cpp
 * Project           : leetcode-cpp
 * Author            : Wei Tan <tanwei.winterreise@gmail.com>
 * Date              : 2026-12-18 10:33:31
 * Last Modified Date: 2026-12-18 13:08:00
 * Last Modified By  : Wei Tan <tanwei.winterreise@gmail.com>
 */

/**
 * [0110] Balanced Binary Tree
 *
 * Given a binary tree, determine if it is height-balanced.
 *
 * Example 1:
 * Input: root = [3,9,20,null,null,15,7]
 * Output: true
 * Example 2:
 * Input: root = [1,2,2,3,3,null,null,4,4]
 * Output: false
 * Example 3:
 * Input: root = []
 * Output: true
 *
 * Constraints:
 * 	The number of nodes in the tree is in the range [0, 5000].
 * 	-10^4 <= Node.val <= 10^4
 *
 */

// problem: https://leetcode.com/problems/balanced-binary-tree/
// discuss: https://leetcode.com/problems/balanced-binary-tree/discuss/

#include <algorithm>
#include <cmath>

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
    bool isBalanced(TreeNode* root) { return isBalancedDfsHelper(root) != -1; }

private:
    int isBalancedDfsHelper(TreeNode* root) {
        if (!root) {
            return 0;
        }

        auto left = isBalancedDfsHelper(root->left);
        if (left == -1) {
            return -1;
        }
        auto right = isBalancedDfsHelper(root->right);
        if (right == -1) {
            return -1;
        }

        if (abs(left - right) <= 1) {
            return max(left, right) + 1;
        }

        return -1;
    }
};

// submission codes end

#if defined(ENABLE_GTEST)
#include <gtest/gtest.h>

// gtest utility headers
#include "../util/tree_gtest.h"

TEST(Problem0110, Example1) {
    Solution solution;

    auto root = util::to_tree("[3,9,20,null,null,15,7]");

    auto result = true;

    ASSERT_EQ(solution.isBalanced(root), result);
}

TEST(Problem0110, Example2) {
    Solution solution;

    auto root = util::to_tree("[1,2,2,3,3,null,null,4,4]");

    auto result = false;

    ASSERT_EQ(solution.isBalanced(root), result);
}

TEST(Problem0110, Example3) {
    Solution solution;

    auto root = util::to_tree("[]");

    auto result = true;

    ASSERT_EQ(solution.isBalanced(root), result);
}

TEST(Problem0110, AdditionalCaseSingleNode) {
    Solution solution;

    auto root = util::to_tree("[1]");

    auto result = true;

    ASSERT_EQ(solution.isBalanced(root), result);
}

TEST(Problem0110, AdditionalCaseLeftSkewedUnbalanced) {
    Solution solution;

    auto root = util::to_tree("[1,2,null,3,null,4]");

    auto result = false;

    ASSERT_EQ(solution.isBalanced(root), result);
}

TEST(Problem0110, AdditionalCaseRightSkewedUnbalanced) {
    Solution solution;

    auto root = util::to_tree("[1,null,2,null,3,null,4]");

    auto result = false;

    ASSERT_EQ(solution.isBalanced(root), result);
}

TEST(Problem0110, AdditionalCaseUnbalancedInRightSubtree) {
    Solution solution;

    auto root = util::to_tree("[1,2,3,null,null,null,4,null,5]");

    auto result = false;

    ASSERT_EQ(solution.isBalanced(root), result);
}

TEST(Problem0110, AdditionalCaseTwoNodesBalanced) {
    Solution solution;

    auto root = util::to_tree("[1,2]");

    auto result = true;

    ASSERT_EQ(solution.isBalanced(root), result);
}

#endif
