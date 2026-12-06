/**
 * File              : s0098_validate_binary_search_tree.cpp
 * Project           : leetcode-cpp
 * Author            : Wei Tan <tanwei.winterreise@gmail.com>
 * Date              : 2026-12-06 17:51:49
 * Last Modified Date: 2026-12-06 18:28:49
 * Last Modified By  : Wei Tan <tanwei.winterreise@gmail.com>
 */

/**
 * [0098] Validate Binary Search Tree
 *
 * Given the root of a binary tree, determine if it is a valid binary search
 * tree (BST). A valid BST is defined as follows: The left subtree of a node
 * contains only nodes with keys strictly less than the node's key. The right
 * subtree of a node contains only nodes with keys strictly greater than the
 * node's key. Both the left and right subtrees must also be binary search
 * trees.
 *
 * Example 1:
 * Input: root = [2,1,3]
 * Output: true
 * Example 2:
 * Input: root = [5,1,4,null,null,3,6]
 * Output: false
 * Explanation: The root node's value is 5 but its right child's value is 4.
 *
 * Constraints:
 * 	The number of nodes in the tree is in the range [1, 10^4].
 * 	-2^31 <= Node.val <= 2^31 - 1
 *
 */

// problem: https://leetcode.com/problems/validate-binary-search-tree/
// discuss: https://leetcode.com/problems/validate-binary-search-tree/discuss/

#include <stack>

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
    bool isValidBST(TreeNode* root) {
        if (root == nullptr) {
            return true;
        }

        TreeNode* cur = root;
        const TreeNode* pre = nullptr;
        stack<TreeNode*> stk;

        while (!stk.empty() || cur) {
            if (cur) {
                stk.push(cur);
                cur = cur->left;
            } else {
                cur = stk.top();

                if (pre) {
                    if (pre->val >= cur->val) {
                        return false;
                    }
                }
                pre = cur;
                stk.pop();
                cur = cur->right;
            }
        }

        return true;
    }
};

// submission codes end

#if defined(ENABLE_GTEST)
#include <gtest/gtest.h>

// gtest utility headers
#include "../util/tree_gtest.h"

TEST(Problem0098, Example1) {
    Solution solution;

    auto root = util::to_tree("[2,1,3]");

    auto result = true;

    EXPECT_EQ(solution.isValidBST(root), result);
}

TEST(Problem0098, Example2) {
    Solution solution;

    auto root = util::to_tree("[5,1,4,null,null,3,6]");

    auto result = false;

    EXPECT_EQ(solution.isValidBST(root), result);
}

TEST(Problem0098, AdditionalCaseSingleNode) {
    Solution solution;

    auto root = util::to_tree("[10]");

    auto result = true;

    EXPECT_EQ(solution.isValidBST(root), result);
}

TEST(Problem0098, AdditionalCaseLeftViolation) {
    Solution solution;

    auto root = util::to_tree("[3,4,null]");

    auto result = false;

    EXPECT_EQ(solution.isValidBST(root), result);
}

TEST(Problem0098, AdditionalCaseRightViolation) {
    Solution solution;

    auto root = util::to_tree("[3,null,2]");

    auto result = false;

    EXPECT_EQ(solution.isValidBST(root), result);
}

TEST(Problem0098, AdditionalCaseDuplicateValue) {
    Solution solution;

    auto root = util::to_tree("[2,2,2]");

    auto result = false;

    EXPECT_EQ(solution.isValidBST(root), result);
}

TEST(Problem0098, AdditionalCaseDeepValidBST) {
    Solution solution;

    auto root = util::to_tree("[5,3,7,2,4,6,8]");

    auto result = true;

    EXPECT_EQ(solution.isValidBST(root), result);
}

TEST(Problem0098, AdditionalCaseCrossViolation) {
    Solution solution;

    auto root = util::to_tree("[5,3,8,2,6,null,9]");

    auto result = false;

    EXPECT_EQ(solution.isValidBST(root), result);
}

TEST(Problem0098, AdditionalCaseIntMinBoundary) {
    Solution solution;

    auto root = util::to_tree("[-2147483648]");

    auto result = true;

    EXPECT_EQ(solution.isValidBST(root), result);
}

TEST(Problem0098, AdditionalCaseIntMaxBoundary) {
    Solution solution;

    auto root = util::to_tree("[2147483647]");

    auto result = true;

    EXPECT_EQ(solution.isValidBST(root), result);
}

TEST(Problem0098, AdditionalCaseInOrderNotStrictlyIncrease) {
    Solution solution;

    auto root = util::to_tree("[4,2,5,1,2]");

    auto result = false;

    EXPECT_EQ(solution.isValidBST(root), result);
}

TEST(Problem0098, AdditionalCaseInOrderEqualTriggerReturnFalse) {
    Solution solution;

    auto root = util::to_tree("[2,1,2]");

    auto result = false;

    EXPECT_EQ(solution.isValidBST(root), result);
}

TEST(Problem0098, AdditionalCaseInOrderDecreasing) {
    Solution solution;

    auto root = util::to_tree("[3,4,null,5]");

    auto result = false;

    EXPECT_EQ(solution.isValidBST(root), result);
}

TEST(Problem0098, AdditionalCaseCrossLevelViolation) {
    Solution solution;

    auto root = util::to_tree("[3,1,4,null,null,2]");

    auto result = false;

    EXPECT_EQ(solution.isValidBST(root), result);
}

#endif
