/**
 * File              : s0102_binary_tree_level_order_traversal.cpp
 * Project           : leetcode-cpp
 * Author            : Wei Tan <tanwei.winterreise@gmail.com>
 * Date              : 2026-12-10 20:01:59
 * Last Modified Date: 2026-12-10 22:21:40
 * Last Modified By  : Wei Tan <tanwei.winterreise@gmail.com>
 */

/**
 * [0102] Binary Tree Level Order Traversal
 *
 * Given the root of a binary tree, return the level order traversal of its
 * nodes' values. (i.e., from left to right, level by level).
 *
 * Example 1:
 * Input: root = [3,9,20,null,null,15,7]
 * Output: [[3],[9,20],[15,7]]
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

// problem: https://leetcode.com/problems/binary-tree-level-order-traversal/
// discuss:
// https://leetcode.com/problems/binary-tree-level-order-traversal/discuss/

#include <utility>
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
    vector<vector<int>> levelOrder(TreeNode* root) {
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

TEST(Problem0102, Example1) {
    Solution solution;

    auto root = util::to_tree("[3,9,20,null,null,15,7]");

    vector<vector<int>> result = {{3}, {9, 20}, {15, 7}};

    ASSERT_EQ(solution.levelOrder(root), result);
}

TEST(Problem0102, Example2) {
    Solution solution;

    auto root = util::to_tree("[1]");

    vector<vector<int>> result = {{1}};

    ASSERT_EQ(solution.levelOrder(root), result);
}

TEST(Problem0102, Example3) {
    Solution solution;

    auto root = util::to_tree("[]");

    vector<vector<int>> result = {};

    ASSERT_EQ(solution.levelOrder(root), result);
}

TEST(Problem0102, AdditionalCaseLeftSkewed) {
    Solution solution;

    auto root = util::to_tree("[1,2,null,3,null,4]");

    vector<vector<int>> result = {{1}, {2}, {3}, {4}};

    ASSERT_EQ(solution.levelOrder(root), result);
}

TEST(Problem0102, AdditionalCaseRightSkewed) {
    Solution solution;

    auto root = util::to_tree("[1,null,2,null,3,null,4]");

    vector<vector<int>> result = {{1}, {2}, {3}, {4}};

    ASSERT_EQ(solution.levelOrder(root), result);
}

TEST(Problem0102, AdditionalCaseMixedChildren) {
    Solution solution;

    auto root = util::to_tree("[1,2,3,4,null,null,5,6,null,null,7]");

    vector<vector<int>> result = {{1}, {2, 3}, {4, 5}, {6, 7}};

    ASSERT_EQ(solution.levelOrder(root), result);
}

#endif
