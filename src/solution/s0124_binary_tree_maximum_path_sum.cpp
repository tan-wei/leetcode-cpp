/**
 * File              : s0124_binary_tree_maximum_path_sum.cpp
 * Project           : leetcode-cpp
 * Author            : Wei Tan <tanwei.winterreise@gmail.com>
 * Date              : 2027-01-01 15:43:49
 * Last Modified Date: 2027-01-01 23:40:55
 * Last Modified By  : Wei Tan <tanwei.winterreise@gmail.com>
 */

/**
 * [0124] Binary Tree Maximum Path Sum
 *
 * A path in a binary tree is a sequence of nodes where each pair of adjacent
 * nodes in the sequence has an edge connecting them. A node can only appear in
 * the sequence at most once. Note that the path does not need to pass through
 * the root.
 *
 * The path sum of a path is the sum of the node's values in the path.
 *
 * Given the root of a binary tree, return the maximum path sum of any non-empty
 * path.
 *
 * Example 1:
 *
 * Input: root = [1,2,3]
 * Output: 6
 * Explanation: The optimal path is 2 -> 1 -> 3 with a path sum of 2 + 1 + 3 =
 * 6.
 *
 * Example 2:
 *
 * Input: root = [-10,9,20,null,null,15,7]
 * Output: 42
 * Explanation: The optimal path is 15 -> 20 -> 7 with a path sum of 15 + 20 + 7
 * = 42.
 *
 * Constraints:
 *
 *     The number of nodes in the tree is in the range [1, 3 * 10^4].
 *     -1000 <= Node.val <= 1000
 */

// problem: https://leetcode.com/problems/binary-tree-maximum-path-sum/
// discuss: https://leetcode.com/problems/binary-tree-maximum-path-sum/discuss/

#include <algorithm>
#include <limits>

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
        return 0;
    }
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {
        return 0;
    }
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {
        return 0;
    }
 * };
 */
class Solution {
public:
    int maxPathSum(TreeNode* root) {
        int max_in_the_tree = numeric_limits<int>::min();
        maxPathSum(root, max_in_the_tree);
        return max_in_the_tree;
    }

private:
    int maxPathSum(TreeNode* root, int& max_in_the_tree) {
        // return the max sum path including the current root node
        if (root == nullptr) {
            return 0;
        }

        int left_sum = maxPathSum(root->left, max_in_the_tree);
        int right_sum = maxPathSum(root->right, max_in_the_tree);
        int root_val = root->val;

        if (left_sum < 0) {
            left_sum = 0;
        }

        if (right_sum < 0) {
            right_sum = 0;
        }

        if (left_sum + right_sum + root_val > max_in_the_tree) {
            max_in_the_tree = left_sum + right_sum + root_val;
        }

        return root_val += max(left_sum, right_sum);
    }
};

// submission codes end

#if defined(ENABLE_GTEST)
#include <gtest/gtest.h>

// gtest utility headers
#include "../util/tree_gtest.h"

TEST(Problem0124, Example1) {
    Solution solution;

    auto root = util::to_tree("[1,2,3]");

    auto result = 6;

    ASSERT_EQ(solution.maxPathSum(root), result);
}

TEST(Problem0124, Example2) {
    Solution solution;

    auto root = util::to_tree("[-10,9,20,null,null,15,7]");

    auto result = 42;

    ASSERT_EQ(solution.maxPathSum(root), result);
}

TEST(Problem0124, AdditionalCaseSingleNegativeNode) {
    Solution solution;

    auto root = util::to_tree("[-3]");

    auto result = -3;

    ASSERT_EQ(solution.maxPathSum(root), result);
}

TEST(Problem0124, AdditionalCaseAllNegativeTree) {
    Solution solution;

    auto root = util::to_tree("[-2,-1,-3]");

    auto result = -1;

    ASSERT_EQ(solution.maxPathSum(root), result);
}

TEST(Problem0124, AdditionalCaseLeftSkewedWithNegativeRoot) {
    Solution solution;

    auto root = util::to_tree("[-5,4,null,2,null,1]");

    auto result = 7;

    ASSERT_EQ(solution.maxPathSum(root), result);
}

TEST(Problem0124, AdditionalCaseRightSkewedPartialGain) {
    Solution solution;

    auto root = util::to_tree("[2,null,-1,null,5]");

    auto result = 6;

    ASSERT_EQ(solution.maxPathSum(root), result);
}

TEST(Problem0124, AdditionalCaseBoundaryValues) {
    Solution solution;

    auto root = util::to_tree("[1000,-1000,1000]");

    auto result = 2'000;

    ASSERT_EQ(solution.maxPathSum(root), result);
}

#endif
