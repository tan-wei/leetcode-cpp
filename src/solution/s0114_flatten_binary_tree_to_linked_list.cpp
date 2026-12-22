/**
 * File              : s0114_flatten_binary_tree_to_linked_list.cpp
 * Project           : leetcode-cpp
 * Author            : Wei Tan <tanwei.winterreise@gmail.com>
 * Date              : 2026-12-22 20:24:22
 * Last Modified Date: 2026-12-22 20:57:52
 * Last Modified By  : Wei Tan <tanwei.winterreise@gmail.com>
 */

/**
 * [0114] Flatten Binary Tree to Linked List
 *
 * Given the root of a binary tree, flatten the tree into a "linked list":
 * 	The "linked list" should use the same TreeNode class where the right child
 * pointer points to the next node in the list and the left child pointer is
 * always null. The "linked list" should be in the same order as a pre-order
 * traversal of the binary tree.
 *
 * Example 1:
 * Input: root = [1,2,5,3,4,null,6]
 * Output: [1,null,2,null,3,null,4,null,5,null,6]
 * Example 2:
 * Input: root = []
 * Output: []
 * Example 3:
 * Input: root = [0]
 * Output: [0]
 *
 * Constraints:
 * 	The number of nodes in the tree is in the range [0, 2000].
 * 	-100 <= Node.val <= 100
 *
 * Follow up: Can you flatten the tree in-place (with O(1) extra space)?
 */

// problem: https://leetcode.com/problems/flatten-binary-tree-to-linked-list/
// discuss:
// https://leetcode.com/problems/flatten-binary-tree-to-linked-list/discuss/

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
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left),
 * right(right) {}
 * };
 */
class Solution {
public:
    void flatten(TreeNode* root) {
        if (!root) {
            return;
        }

        TreeNode* cur = root;

        while (cur) {
            if (cur->left) {
                auto tmp = cur->left;
                while (tmp->right && tmp->right != cur) {
                    tmp = tmp->right;
                }
                if (tmp->right != cur) {
                    tmp->right = cur;
                    cur = cur->left;
                } else {
                    // move the left tree into right
                    tmp->right = cur->right;
                    cur->right = cur->left;
                    cur->left = nullptr;

                    // go ahead
                    cur = cur->right;
                }

            } else {
                cur = cur->right;
            }
        }
    }
};

// submission codes end

#if defined(ENABLE_GTEST)
#include <gtest/gtest.h>

// gtest utility headers
#include "../util/tree_gtest.h"

TEST(Problem0114, Example1) {
    Solution solution;

    auto root = util::to_tree("[1,2,5,3,4,null,6]");

    auto result = util::to_tree("[1,null,2,null,3,null,4,null,5,null,6]");

    solution.flatten(root);

    ASSERT_EQ_TREE(root, result);
}

TEST(Problem0114, Example2) {
    Solution solution;

    auto root = util::to_tree("[]");

    auto result = util::to_tree("[]");

    solution.flatten(root);

    ASSERT_EQ_TREE(root, result);
}

TEST(Problem0114, Example3) {
    Solution solution;

    auto root = util::to_tree("[0]");

    auto result = util::to_tree("[0]");

    solution.flatten(root);

    ASSERT_EQ_TREE(root, result);
}

TEST(Problem0114, AdditionalCaseOnlyLeftChild) {
    Solution solution;

    auto root = util::to_tree("[1,2]");

    auto result = util::to_tree("[1,null,2]");

    solution.flatten(root);

    ASSERT_EQ_TREE(root, result);
}

TEST(Problem0114, AdditionalCaseLeftSkewedTree) {
    Solution solution;

    auto root = util::to_tree("[1,2,null,3,null,4]");

    auto result = util::to_tree("[1,null,2,null,3,null,4]");

    solution.flatten(root);

    ASSERT_EQ_TREE(root, result);
}

TEST(Problem0114, AdditionalCaseRightSkewedTree) {
    Solution solution;

    auto root = util::to_tree("[1,null,2,null,3,null,4]");

    auto result = util::to_tree("[1,null,2,null,3,null,4]");

    solution.flatten(root);

    ASSERT_EQ_TREE(root, result);
}

TEST(Problem0114, AdditionalCaseLeftSubtreeWithRightSpine) {
    Solution solution;

    auto root = util::to_tree("[1,2,5,null,3,null,4]");

    auto result = util::to_tree("[1,null,2,null,3,null,5,null,4]");

    solution.flatten(root);

    ASSERT_EQ_TREE(root, result);
}

#endif
