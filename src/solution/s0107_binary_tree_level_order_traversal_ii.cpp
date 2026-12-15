/**
 * File              : s0107_binary_tree_level_order_traversal_ii.cpp
 * Project           : leetcode-cpp
 * Author            : Wei Tan <tanwei.winterreise@gmail.com>
 * Date              : 2026-12-15 07:53:26
 * Last Modified Date: 2026-12-15 11:00:14
 * Last Modified By  : Wei Tan <tanwei.winterreise@gmail.com>
 */

/**
 * [0107] Binary Tree Level Order Traversal II
 *
 * Given the root of a binary tree, return the bottom-up level order traversal
 * of its nodes' values. (i.e., from left to right, level by level from leaf to
 * root).
 *
 * Example 1:
 * Input: root = [3,9,20,null,null,15,7]
 * Output: [[15,7],[9,20],[3]]
 * Example 2:
 * Input: root = [1]
 * Output: [[1]]
 * Example 3:
 * Input: root = []
 * Output: []
 *
 * Constraints:
 * 	The number of nodes in the tree is in the range [0, 2000].
 * 	-1000 <= Node.val <= 1000
 *
 */

// problem: https://leetcode.com/problems/binary-tree-level-order-traversal-ii/
// discuss:
// https://leetcode.com/problems/binary-tree-level-order-traversal-ii/discuss/

#include <algorithm>
#include <vector>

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
        return {};
    }
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {
        return {};
    }
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left),
 right(right) { return {};
    }
 * };
 */
class Solution {
public:
    vector<vector<int>> levelOrderBottom(TreeNode* root) {
        vector<vector<int>> level_order = levelOrderTop(root);
        vector<vector<int>> result(level_order.rbegin(), level_order.rend());
        return result;
    }

private:
    vector<vector<int>> levelOrderTop(TreeNode* root) {
        if (!root) {
            return {};
        }

        vector<vector<int>> result;
        vector<TreeNode*> nodes;
        nodes.push_back(root);

        while (!nodes.empty()) {
            vector<TreeNode*> next_level_nodes;
            vector<int> this_level_val;
            for (auto node : nodes) {
                this_level_val.push_back(node->val);
                if (node->left) {
                    next_level_nodes.push_back(node->left);
                }
                if (node->right) {
                    next_level_nodes.push_back(node->right);
                }
            }

            result.push_back(this_level_val);
            swap(nodes, next_level_nodes);
        }

        return result;
    }
};

// submission codes end

#if defined(ENABLE_GTEST)
#include <gtest/gtest.h>

// gtest utility headers
#include "../util/tree_gtest.h"

TEST(Problem0107, Example1) {
    Solution solution;

    auto root = util::to_tree("[3,9,20,null,null,15,7]");

    vector<vector<int>> result = {{15, 7}, {9, 20}, {3}};

    ASSERT_EQ(solution.levelOrderBottom(root), result);
}

TEST(Problem0107, Example2) {
    Solution solution;

    auto root = util::to_tree("[1]");

    vector<vector<int>> result = {{1}};

    ASSERT_EQ(solution.levelOrderBottom(root), result);
}

TEST(Problem0107, Example3) {
    Solution solution;

    auto root = util::to_tree("[]");

    vector<vector<int>> result = {};

    ASSERT_EQ(solution.levelOrderBottom(root), result);
}

TEST(Problem0107, AdditionalCaseLeftSkewedTree) {
    Solution solution;

    auto root = util::to_tree("[1,2,null,3,null,4]");

    vector<vector<int>> result = {{4}, {3}, {2}, {1}};

    ASSERT_EQ(solution.levelOrderBottom(root), result);
}

TEST(Problem0107, AdditionalCaseRightSkewedTree) {
    Solution solution;

    auto root = util::to_tree("[1,null,2,null,3,null,4]");

    vector<vector<int>> result = {{4}, {3}, {2}, {1}};

    ASSERT_EQ(solution.levelOrderBottom(root), result);
}

TEST(Problem0107, AdditionalCaseCompleteThreeLevels) {
    Solution solution;

    auto root = util::to_tree("[1,2,3,4,5,6,7]");

    vector<vector<int>> result = {{4, 5, 6, 7}, {2, 3}, {1}};

    ASSERT_EQ(solution.levelOrderBottom(root), result);
}

TEST(Problem0107, AdditionalCaseAsymmetricSubtrees) {
    Solution solution;

    auto root = util::to_tree("[1,2,3,4,null,6,7,null,null,12,null,null,15]");

    vector<vector<int>> result = {{12, 15}, {4, 6, 7}, {2, 3}, {1}};

    ASSERT_EQ(solution.levelOrderBottom(root), result);
}

#endif
