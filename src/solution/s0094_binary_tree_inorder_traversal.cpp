/**
 * File              : s0094_binary_tree_inorder_traversal.cpp
 * Project           : leetcode-cpp
 * Author            : Wei Tan <tanwei.winterreise@gmail.com>
 * Date              : 2026-12-02 19:51:05
 * Last Modified Date: 2026-12-02 20:06:36
 * Last Modified By  : Wei Tan <tanwei.winterreise@gmail.com>
 */

/**
 * [0094] Binary Tree Inorder Traversal
 *
 * Given the root of a binary tree, return the inorder traversal of its nodes'
 * values.
 *
 * Example 1:
 * Input: root = [1,null,2,3]
 * Output: [1,3,2]
 * Explanation:
 * Example 2:
 * Input: root = [1,2,3,4,5,null,8,null,null,6,7,9]
 * Output: [4,2,6,5,7,1,3,9,8]
 * Explanation:
 * Example 3:
 * Input: root = []
 * Output: []
 * Example 4:
 * Input: root = [1]
 * Output: [1]
 *
 * Constraints:
 * 	The number of nodes in the tree is in the range [0, 100].
 * 	-100 <= Node.val <= 100
 *
 * Follow up: Recursive solution is trivial, could you do it iteratively?
 */

// problem: https://leetcode.com/problems/binary-tree-inorder-traversal/
// discuss: https://leetcode.com/problems/binary-tree-inorder-traversal/discuss/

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
    vector<int> inorderTraversal(TreeNode* root) {
        vector<int> result;
        TreeNode* cur = root;

        while (cur) {
            if (cur->left) {
                auto tmp = cur->left;
                while (tmp->right && tmp->right != cur) {
                    tmp = tmp->right;
                }

                if (tmp->right == nullptr) {
                    tmp->right = cur;
                    cur = cur->left;
                } else {
                    result.push_back(cur->val);
                    tmp->right = nullptr;
                    cur = cur->right;
                }
            } else {
                result.push_back(cur->val);
                cur = cur->right;
            }
        }

        return result;
    }
};

// submission codes end

#if defined(ENABLE_GTEST)
#include <gtest/gtest.h>

// gtest utility headers
#include "../util/tree_gtest.h"

TEST(Problem0094, Example1) {
    Solution solution;

    auto root = util::to_tree("[1,null,2,3]");

    vector<int> result = {1, 3, 2};

    EXPECT_EQ(solution.inorderTraversal(root), result);
}

TEST(Problem0094, Example2) {
    Solution solution;

    auto root = util::to_tree("[1,2,3,4,5,null,8,null,null,6,7,9]");

    vector<int> result = {4, 2, 6, 5, 7, 1, 3, 9, 8};

    EXPECT_EQ(solution.inorderTraversal(root), result);
}

TEST(Problem0094, Example3) {
    Solution solution;

    auto root = util::to_tree("[]");

    vector<int> result = {};

    EXPECT_EQ(solution.inorderTraversal(root), result);
}

TEST(Problem0094, Example4) {
    Solution solution;

    auto root = util::to_tree("[1]");

    vector<int> result = {1};

    EXPECT_EQ(solution.inorderTraversal(root), result);
}

TEST(Problem0094, AdditionalCaseLeftSkewedTree) {
    Solution solution;

    auto root = util::to_tree("[3,2,null,1]");

    vector<int> result = {1, 2, 3};

    EXPECT_EQ(solution.inorderTraversal(root), result);
}

TEST(Problem0094, AdditionalCaseLeftSubtreeWithRightChild) {
    Solution solution;

    auto root = util::to_tree("[4,2,null,1,3]");

    vector<int> result = {1, 2, 3, 4};

    EXPECT_EQ(solution.inorderTraversal(root), result);
}

#endif
