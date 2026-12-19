/**
 * File              : s0111_minimum_depth_of_binary_tree.cpp
 * Project           : leetcode-cpp
 * Author            : Wei Tan <tanwei.winterreise@gmail.com>
 * Date              : 2026-12-19 14:09:36
 * Last Modified Date: 2026-12-19 14:54:58
 * Last Modified By  : Wei Tan <tanwei.winterreise@gmail.com>
 */

/**
 * [0111] Minimum Depth of Binary Tree
 *
 * Given a binary tree, find its minimum depth.
 * The minimum depth is the number of nodes along the shortest path from the
 * root node down to the nearest leaf node. Note: A leaf is a node with no
 * children.
 *
 * Example 1:
 * Input: root = [3,9,20,null,null,15,7]
 * Output: 2
 * Example 2:
 * Input: root = [2,null,3,null,4,null,5,null,6]
 * Output: 5
 *
 * Constraints:
 * 	The number of nodes in the tree is in the range [0, 10^5].
 * 	-1000 <= Node.val <= 1000
 *
 */

// problem: https://leetcode.com/problems/minimum-depth-of-binary-tree/
// discuss: https://leetcode.com/problems/minimum-depth-of-binary-tree/discuss/

#include <algorithm>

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
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left),
 right(right) { return 0;
    }
 * };
 */
class Solution {
public:
    int minDepth(TreeNode* root) {
        if (!root) {
            return 0;
        }

        if (!root->left) {
            return 1 + minDepth(root->right);
        }

        if (!root->right) {
            return 1 + minDepth(root->left);
        }

        return 1 + min(minDepth(root->left), minDepth(root->right));
    }
};

// submission codes end

#if defined(ENABLE_GTEST)
#include <gtest/gtest.h>

// gtest utility headers
#include "../util/tree_gtest.h"

TEST(Problem0111, Example1) {
    Solution solution;

    auto root = util::to_tree("[3,9,20,null,null,15,7]");

    auto result = 2;

    ASSERT_EQ(solution.minDepth(root), result);
}

TEST(Problem0111, Example2) {
    Solution solution;

    auto root = util::to_tree("[2,null,3,null,4,null,5,null,6]");

    auto result = 5;

    ASSERT_EQ(solution.minDepth(root), result);
}

TEST(Problem0111, AdditionalCaseEmptyTree) {
    Solution solution;

    auto root = util::to_tree("[]");

    auto result = 0;

    ASSERT_EQ(solution.minDepth(root), result);
}

TEST(Problem0111, AdditionalCaseSingleNode) {
    Solution solution;

    auto root = util::to_tree("[1]");

    auto result = 1;

    ASSERT_EQ(solution.minDepth(root), result);
}

TEST(Problem0111, AdditionalCaseLeftSkewedTree) {
    Solution solution;

    auto root = util::to_tree("[1,2,null,3,null,4]");

    auto result = 4;

    ASSERT_EQ(solution.minDepth(root), result);
}

TEST(Problem0111, AdditionalCaseAsymmetricSubtrees) {
    Solution solution;

    auto root = util::to_tree("[1,2,3,4,null,null,5]");

    auto result = 3;

    ASSERT_EQ(solution.minDepth(root), result);
}

#endif
