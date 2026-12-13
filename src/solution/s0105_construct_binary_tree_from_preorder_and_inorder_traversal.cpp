/**
 * File              :
 * s0105_construct_binary_tree_from_preorder_and_inorder_traversal.cpp
 * s0105_construct_binary_tree_from_preorder_and_inorder_traversal.cpp Project
 * : leetcode-cpp Author            : Wei Tan <tanwei.winterreise@gmail.com>
 * Date              : 2026-12-13 09:38:34
 * Last Modified Date: 2026-12-13 10:29:21
 * Last Modified By  : Wei Tan <tanwei.winterreise@gmail.com>
 */

/**
 * [0105] Construct Binary Tree from Preorder and Inorder Traversal
 *
 * Given two integer arrays preorder and inorder where preorder is the preorder
 * traversal of a binary tree and inorder is the inorder traversal of the same
 * tree, construct and return the binary tree.
 *
 * Example 1:
 * Input: preorder = [3,9,20,15,7], inorder = [9,3,15,20,7]
 * Output: [3,9,20,null,null,15,7]
 * Example 2:
 * Input: preorder = [-1], inorder = [-1]
 * Output: [-1]
 *
 * Constraints:
 * 	1 <= preorder.length <= 3000
 * 	inorder.length == preorder.length
 * 	-3000 <= preorder[i], inorder[i] <= 3000
 * 	preorder and inorder consist of unique values.
 * 	Each value of inorder also appears in preorder.
 * 	preorder is guaranteed to be the preorder traversal of the tree.
 * 	inorder is guaranteed to be the inorder traversal of the tree.
 *
 */

// problem:
// https://leetcode.com/problems/construct-binary-tree-from-preorder-and-inorder-traversal/
// discuss:
// https://leetcode.com/problems/construct-binary-tree-from-preorder-and-inorder-traversal/discuss/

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
        return nullptr;
    }
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {
        return nullptr;
    }
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left),
 right(right) { return nullptr;
    }
 * };
 */
class Solution {
public:
    TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
        if (preorder.size() == 0) {
            return nullptr;
        }

        if (preorder.size() == 1) {
            return new TreeNode(preorder[0]);
        }

        int root_val = preorder[0];
        TreeNode* root = new TreeNode(root_val);

        auto left_tree_iter_end =
            find(inorder.begin(), inorder.end(), root_val);
        vector<int> left_inorder(inorder.begin(), left_tree_iter_end);
        vector<int> right_inorder(left_tree_iter_end + 1, inorder.end());
        vector<int> left_preorder(
            preorder.begin() + 1, preorder.begin() + 1 + left_inorder.size());
        vector<int> right_preorder(
            preorder.begin() + 1 + left_inorder.size(), preorder.end());

        root->left = buildTree(left_preorder, left_inorder);
        root->right = buildTree(right_preorder, right_inorder);

        return root;
    }
};

// submission codes end

#if defined(ENABLE_GTEST)
#include <gtest/gtest.h>

// gtest utility headers
#include "../util/tree_gtest.h"

TEST(Problem0105, Example1) {
    Solution solution;

    vector<int> preorder = {3, 9, 20, 15, 7};
    vector<int> inorder = {9, 3, 15, 20, 7};

    auto result = util::to_tree("[3,9,20,null,null,15,7]");

    ASSERT_EQ_TREE(solution.buildTree(preorder, inorder), result);
}

TEST(Problem0105, Example2) {
    Solution solution;

    vector<int> preorder = {-1};
    vector<int> inorder = {-1};

    auto result = util::to_tree("[-1]");

    ASSERT_EQ_TREE(solution.buildTree(preorder, inorder), result);
}

TEST(Problem0105, AdditionalCaseLeftSkewedTree) {
    Solution solution;

    vector<int> preorder = {1, 2, 3, 4};
    vector<int> inorder = {4, 3, 2, 1};

    auto result = util::to_tree("[1,2,null,3,null,4]");

    ASSERT_EQ_TREE(solution.buildTree(preorder, inorder), result);
}

TEST(Problem0105, AdditionalCaseRightSkewedTree) {
    Solution solution;

    vector<int> preorder = {1, 2, 3, 4};
    vector<int> inorder = {1, 2, 3, 4};

    auto result = util::to_tree("[1,null,2,null,3,null,4]");

    ASSERT_EQ_TREE(solution.buildTree(preorder, inorder), result);
}

TEST(Problem0105, AdditionalCaseCompleteThreeLevels) {
    Solution solution;

    vector<int> preorder = {1, 2, 4, 5, 3, 6, 7};
    vector<int> inorder = {4, 2, 5, 1, 6, 3, 7};

    auto result = util::to_tree("[1,2,3,4,5,6,7]");

    ASSERT_EQ_TREE(solution.buildTree(preorder, inorder), result);
}

TEST(Problem0105, AdditionalCaseAsymmetricSubtrees) {
    Solution solution;

    vector<int> preorder = {1, 2, 4, 3, 6, 12, 7, 15};
    vector<int> inorder = {4, 2, 1, 12, 6, 3, 7, 15};

    auto result = util::to_tree("[1,2,3,4,null,6,7,null,null,12,null,null,15]");

    ASSERT_EQ_TREE(solution.buildTree(preorder, inorder), result);
}

#endif
