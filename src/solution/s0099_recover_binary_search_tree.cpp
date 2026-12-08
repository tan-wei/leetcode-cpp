/**
 * File              : s0099_recover_binary_search_tree.cpp
 * Project           : leetcode-cpp
 * Author            : Wei Tan <tanwei.winterreise@gmail.com>
 * Date              : 2026-12-07 21:39:31
 * Last Modified Date: 2026-12-08 13:02:26
 * Last Modified By  : Wei Tan <tanwei.winterreise@gmail.com>
 */

/**
 * [0099] Recover Binary Search Tree
 *
 * You are given the root of a binary search tree (BST), where the values of
 * exactly two nodes of the tree were swapped by mistake. Recover the tree
 * without changing its structure.
 *
 * Example 1:
 * Input: root = [1,3,null,null,2]
 * Output: [3,1,null,null,2]
 * Explanation: 3 cannot be a left child of 1 because 3 > 1. Swapping 1 and 3
 * makes the BST valid. Example 2: Input: root = [3,1,4,null,null,2] Output:
 * [2,1,4,null,null,3] Explanation: 2 cannot be in the right subtree of 3
 * because 2 < 3. Swapping 2 and 3 makes the BST valid.
 *
 * Constraints:
 * 	The number of nodes in the tree is in the range [2, 1000].
 * 	-2^31 <= Node.val <= 2^31 - 1
 *
 * Follow up: A solution using O(n) space is pretty straight-forward. Could you
 * devise a constant O(1) space solution?
 */

// problem: https://leetcode.com/problems/recover-binary-search-tree/
// discuss: https://leetcode.com/problems/recover-binary-search-tree/discuss/

#include <stack>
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
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left),
 * right(right) {}
 * };
 */
class Solution {
public:
    void recoverTree(TreeNode* root) {
        if (root == nullptr) {
            return;
        }

        TreeNode* cur = root;
        stack<TreeNode*> stk;
        vector<TreeNode*> nodes;

        while (!stk.empty() || cur) {
            if (cur) {
                stk.push(cur);
                cur = cur->left;
            } else {
                cur = stk.top();
                nodes.push_back(cur);
                stk.pop();
                cur = cur->right;
            }
        }

        // find the mistake element
        vector<int> mistake_elements;
        for (int i = 0; i + 1 < nodes.size(); i++) {
            if (nodes[i]->val > nodes[i + 1]->val) {
                mistake_elements.push_back(i);
            }
        }

        if (mistake_elements.size() == 1) {
            // swap i and i+1
            int i = mistake_elements[0];
            swap(nodes[i]->val, nodes[i + 1]->val);
        } else if (mistake_elements.size() == 2) {
            // swap i and j+1
            int i = mistake_elements[0];
            int j = mistake_elements[1];
            swap(nodes[i]->val, nodes[j + 1]->val);
        }
    }
};

// submission codes end

#if defined(ENABLE_GTEST)
#include <gtest/gtest.h>

// gtest utility headers
#include "../util/tree_gtest.h"

TEST(Problem0099, Example1) {
    Solution solution;

    auto root = util::to_tree("[1,3,null,null,2]");

    auto result = util::to_tree("[3,1,null,null,2]");

    solution.recoverTree(root);

    ASSERT_EQ_TREE(root, result);
}

TEST(Problem0099, Example2) {
    Solution solution;

    auto root = util::to_tree("[3,1,4,null,null,2]");

    auto result = util::to_tree("[2,1,4,null,null,3]");

    solution.recoverTree(root);

    ASSERT_EQ_TREE(root, result);
}

TEST(Problem0099, AdditionalCaseNullRoot) {
    Solution solution;

    auto root = util::to_tree("[]");

    auto result = util::to_tree("[]");

    solution.recoverTree(root);

    ASSERT_EQ_TREE(root, result);
}

TEST(Problem0099, AdditionalCaseTwoNodesLeftChild) {
    Solution solution;

    auto root = util::to_tree("[1,2]");

    auto result = util::to_tree("[2,1]");

    solution.recoverTree(root);

    ASSERT_EQ_TREE(root, result);
}

TEST(Problem0099, AdditionalCaseTwoNodesRightChild) {
    Solution solution;

    auto root = util::to_tree("[2,null,1]");

    auto result = util::to_tree("[1,null,2]");

    solution.recoverTree(root);

    ASSERT_EQ_TREE(root, result);
}

TEST(Problem0099, AdditionalCaseNonAdjacentLeaves) {
    Solution solution;

    auto root = util::to_tree("[2,3,1]");

    auto result = util::to_tree("[2,1,3]");

    solution.recoverTree(root);

    ASSERT_EQ_TREE(root, result);
}

TEST(Problem0099, AdditionalCaseAdjacentInLeftSubtree) {
    Solution solution;

    auto root = util::to_tree("[4,2,5,3,1]");

    auto result = util::to_tree("[4,2,5,1,3]");

    solution.recoverTree(root);

    ASSERT_EQ_TREE(root, result);
}

TEST(Problem0099, AdditionalCaseCrossSubtreesNonAdjacent) {
    Solution solution;

    auto root = util::to_tree("[4,2,6,1,7,5,3]");

    auto result = util::to_tree("[4,2,6,1,3,5,7]");

    solution.recoverTree(root);

    ASSERT_EQ_TREE(root, result);
}

TEST(Problem0099, AdditionalCaseLeftSkewedTree) {
    Solution solution;

    auto root = util::to_tree("[4,1,null,2,null,3]");

    auto result = util::to_tree("[4,3,null,2,null,1]");

    solution.recoverTree(root);

    ASSERT_EQ_TREE(root, result);
}

TEST(Problem0099, AdditionalCaseRightSkewedTree) {
    Solution solution;

    auto root = util::to_tree("[1,null,3,null,2,null,4]");

    auto result = util::to_tree("[1,null,2,null,3,null,4]");

    solution.recoverTree(root);

    ASSERT_EQ_TREE(root, result);
}

TEST(Problem0099, AdditionalCaseExtremeValues) {
    Solution solution;

    auto root = util::to_tree("[0,2147483647,-2147483648]");

    auto result = util::to_tree("[0,-2147483648,2147483647]");

    solution.recoverTree(root);

    ASSERT_EQ_TREE(root, result);
}

#endif
