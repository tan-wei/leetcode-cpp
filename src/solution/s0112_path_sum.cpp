/**
 * File              : s0112_path_sum.cpp
 * Project           : leetcode-cpp
 * Author            : Wei Tan <tanwei.winterreise@gmail.com>
 * Date              : 2026-12-20 10:37:19
 * Last Modified Date: 2026-12-20 13:11:16
 * Last Modified By  : Wei Tan <tanwei.winterreise@gmail.com>
 */

/**
 * [0112] Path Sum
 *
 * Given the root of a binary tree and an integer targetSum, return true if the
 * tree has a root-to-leaf path such that adding up all the values along the
 * path equals targetSum. A leaf is a node with no children.
 *
 * Example 1:
 * Input: root = [5,4,8,11,null,13,4,7,2,null,null,null,1], targetSum = 22
 * Output: true
 * Explanation: The root-to-leaf path with the target sum is shown.
 * Example 2:
 * Input: root = [1,2,3], targetSum = 5
 * Output: false
 * Explanation: There are two root-to-leaf paths in the tree:
 * (1 --> 2): The sum is 3.
 * (1 --> 3): The sum is 4.
 * There is no root-to-leaf path with sum = 5.
 * Example 3:
 * Input: root = [], targetSum = 0
 * Output: false
 * Explanation: Since the tree is empty, there are no root-to-leaf paths.
 *
 * Constraints:
 * 	The number of nodes in the tree is in the range [0, 5000].
 * 	-1000 <= Node.val <= 1000
 * 	-1000 <= targetSum <= 1000
 *
 */

// problem: https://leetcode.com/problems/path-sum/
// discuss: https://leetcode.com/problems/path-sum/discuss/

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
    bool hasPathSum(TreeNode* root, int targetSum) {
        if (!root) {
            return false;
        }

        if (!root->left && !root->right) {
            return targetSum == root->val;
        }

        if (root->left && hasPathSum(root->left, targetSum - root->val)) {
            return true;
        }

        if (root->right && hasPathSum(root->right, targetSum - root->val)) {
            return true;
        }

        return false;
    }
};

// submission codes end

#if defined(ENABLE_GTEST)
#include <gtest/gtest.h>

// gtest utility headers
#include "../util/tree_gtest.h"

TEST(Problem0112, Example1) {
    Solution solution;

    auto root = util::to_tree("[5,4,8,11,null,13,4,7,2,null,null,null,1]");
    auto targetSum = 22;

    auto result = true;

    ASSERT_EQ(solution.hasPathSum(root, targetSum), result);
}

TEST(Problem0112, Example2) {
    Solution solution;

    auto root = util::to_tree("[1,2,3]");
    auto targetSum = 5;

    auto result = false;

    ASSERT_EQ(solution.hasPathSum(root, targetSum), result);
}

TEST(Problem0112, Example3) {
    Solution solution;

    auto root = util::to_tree("[]");
    auto targetSum = 0;

    auto result = false;

    ASSERT_EQ(solution.hasPathSum(root, targetSum), result);
}

TEST(Problem0112, AdditionalCaseSingleNodeMatch) {
    Solution solution;

    auto root = util::to_tree("[5]");
    auto targetSum = 5;

    auto result = true;

    ASSERT_EQ(solution.hasPathSum(root, targetSum), result);
}

TEST(Problem0112, AdditionalCaseSingleNodeMismatch) {
    Solution solution;

    auto root = util::to_tree("[5]");
    auto targetSum = 0;

    auto result = false;

    ASSERT_EQ(solution.hasPathSum(root, targetSum), result);
}

TEST(Problem0112, AdditionalCaseRightSubtreeMatch) {
    Solution solution;

    auto root = util::to_tree("[1,2,3]");
    auto targetSum = 4;

    auto result = true;

    ASSERT_EQ(solution.hasPathSum(root, targetSum), result);
}

TEST(Problem0112, AdditionalCaseOnlyLeftChild) {
    Solution solution;

    auto root = util::to_tree("[1,2]");
    auto targetSum = 1;

    auto result = false;

    ASSERT_EQ(solution.hasPathSum(root, targetSum), result);
}

TEST(Problem0112, AdditionalCaseOnlyRightChild) {
    Solution solution;

    auto root = util::to_tree("[1,null,2]");
    auto targetSum = 3;

    auto result = true;

    ASSERT_EQ(solution.hasPathSum(root, targetSum), result);
}

TEST(Problem0112, AdditionalCaseNegativeValues) {
    Solution solution;

    auto root = util::to_tree("[-2,null,-3]");
    auto targetSum = -5;

    auto result = true;

    ASSERT_EQ(solution.hasPathSum(root, targetSum), result);
}

#endif
