/**
 * File              :
 * s0106_construct_binary_tree_from_inorder_and_postorder_traversal.cpp
 * s0106_construct_binary_tree_from_inorder_and_postorder_traversal.cpp Project
 * : leetcode-cpp Author            : Wei Tan <tanwei.winterreise@gmail.com>
 * Date              : 2026-12-14 08:59:58
 * Last Modified Date: 2026-12-14 09:02:56
 * Last Modified By  : Wei Tan <tanwei.winterreise@gmail.com>
 */

/**
 * [0106] Construct Binary Tree from Inorder and Postorder Traversal
 *
 * Given two integer arrays inorder and postorder where inorder is the inorder
 * traversal of a binary tree and postorder is the postorder traversal of the
 * same tree, construct and return the binary tree.
 *
 * Example 1:
 * Input: inorder = [9,3,15,20,7], postorder = [9,15,7,20,3]
 * Output: [3,9,20,null,null,15,7]
 * Example 2:
 * Input: inorder = [-1], postorder = [-1]
 * Output: [-1]
 *
 * Constraints:
 * 	1 <= inorder.length <= 3000
 * 	postorder.length == inorder.length
 * 	-3000 <= inorder[i], postorder[i] <= 3000
 * 	inorder and postorder consist of unique values.
 * 	Each value of postorder also appears in inorder.
 * 	inorder is guaranteed to be the inorder traversal of the tree.
 * 	postorder is guaranteed to be the postorder traversal of the tree.
 *
 */

// problem:
// https://leetcode.com/problems/construct-binary-tree-from-inorder-and-postorder-traversal/
// discuss:
// https://leetcode.com/problems/construct-binary-tree-from-inorder-and-postorder-traversal/discuss/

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
    TreeNode* buildTree(vector<int>& inorder, vector<int>& postorder) {
        if (postorder.size() == 0) {
            return nullptr;
        }

        if (postorder.size() == 1) {
            return new TreeNode(postorder[0]);
        }

        int root_val = postorder.back();
        TreeNode* root = new TreeNode(root_val);

        auto left_tree_iter_end =
            find(inorder.begin(), inorder.end(), root_val);
        vector<int> left_inorder(inorder.begin(), left_tree_iter_end);
        vector<int> right_inorder(left_tree_iter_end + 1, inorder.end());
        vector<int> left_postorder(
            postorder.begin(), postorder.begin() + left_inorder.size());
        vector<int> right_postorder(
            postorder.begin() + left_inorder.size(), postorder.end() - 1);

        root->left = buildTree(left_inorder, left_postorder);
        root->right = buildTree(right_inorder, right_postorder);

        return root;
    }
};

// submission codes end

#if defined(ENABLE_GTEST)
#include <gtest/gtest.h>

// gtest utility headers
#include "../util/tree_gtest.h"

TEST(Problem0106, Example1) {
    Solution solution;

    vector<int> inorder = {9, 3, 15, 20, 7};
    vector<int> postorder = {9, 15, 7, 20, 3};

    auto result = util::to_tree("[3,9,20,null,null,15,7]");

    ASSERT_EQ_TREE(solution.buildTree(inorder, postorder), result);
}

TEST(Problem0106, Example2) {
    Solution solution;

    vector<int> inorder = {9, 3, 15, 20, 7};
    vector<int> postorder = {9, 15, 7, 20, 3};

    auto result = util::to_tree("[3,9,20,null,null,15,7]");

    ASSERT_EQ_TREE(solution.buildTree(inorder, postorder), result);
}

TEST(Problem0106, AdditionalCaseLeftSkewedTree) {
    Solution solution;

    vector<int> inorder = {4, 3, 2, 1};
    vector<int> postorder = {4, 3, 2, 1};

    auto result = util::to_tree("[1,2,null,3,null,4]");

    ASSERT_EQ_TREE(solution.buildTree(inorder, postorder), result);
}

TEST(Problem0106, AdditionalCaseRightSkewedTree) {
    Solution solution;

    vector<int> inorder = {1, 2, 3, 4};
    vector<int> postorder = {4, 3, 2, 1};

    auto result = util::to_tree("[1,null,2,null,3,null,4]");

    ASSERT_EQ_TREE(solution.buildTree(inorder, postorder), result);
}

TEST(Problem0106, AdditionalCaseCompleteThreeLevels) {
    Solution solution;

    vector<int> inorder = {4, 2, 5, 1, 6, 3, 7};
    vector<int> postorder = {4, 5, 2, 6, 7, 3, 1};

    auto result = util::to_tree("[1,2,3,4,5,6,7]");

    ASSERT_EQ_TREE(solution.buildTree(inorder, postorder), result);
}

TEST(Problem0106, AdditionalCaseAsymmetricSubtrees) {
    Solution solution;

    vector<int> inorder = {4, 2, 1, 12, 6, 3, 7, 15};
    vector<int> postorder = {4, 2, 12, 6, 15, 7, 3, 1};

    auto result = util::to_tree("[1,2,3,4,null,6,7,null,null,12,null,null,15]");

    ASSERT_EQ_TREE(solution.buildTree(inorder, postorder), result);
}

#endif
