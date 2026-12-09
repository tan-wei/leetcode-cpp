/**
 * File              : s0101_symmetric_tree.cpp
 * Project           : leetcode-cpp
 * Author            : Wei Tan <tanwei.winterreise@gmail.com>
 * Date              : 2026-12-09 21:49:14
 * Last Modified Date: 2026-12-09 22:23:22
 * Last Modified By  : Wei Tan <tanwei.winterreise@gmail.com>
 */

/**
 * [0101] Symmetric Tree
 *
 * Given the root of a binary tree, check whether it is a mirror of itself
 * (i.e., symmetric around its center).
 *
 * Example 1:
 * Input: root = [1,2,2,3,4,4,3]
 * Output: true
 * Example 2:
 * Input: root = [1,2,2,null,3,null,3]
 * Output: false
 *
 * Constraints:
 * 	The number of nodes in the tree is in the range [1, 1000].
 * 	-100 <= Node.val <= 100
 *
 * Follow up: Could you solve it both recursively and iteratively?
 */

// problem: https://leetcode.com/problems/symmetric-tree/
// discuss: https://leetcode.com/problems/symmetric-tree/discuss/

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
    bool isSymmetric(TreeNode* root) {
        if (!root) {
            return true;
        }

        return isSymmetric(root->left, root->right);
    }

private:
    bool isSymmetric(TreeNode* p, TreeNode* q) {
        if (!p && !q) {
            return true;
        } else if (!p || !q) {
            return false;
        }

        if (p->val != q->val) {
            return false;
        }

        return isSymmetric(p->left, q->right) && isSymmetric(p->right, q->left);
    }
};

// submission codes end

#if defined(ENABLE_GTEST)
#include <gtest/gtest.h>

// gtest utility headers
#include "../util/tree_gtest.h"

TEST(Problem0101, Example1) {
    Solution solution;

    auto root = util::to_tree("[1,2,2,3,4,4,3]");

    auto result = true;

    ASSERT_EQ(solution.isSymmetric(root), result);
}

TEST(Problem0101, Example2) {
    Solution solution;

    auto root = util::to_tree("[1,2,2,null,3,null,3]");

    auto result = false;

    ASSERT_EQ(solution.isSymmetric(root), result);
}

TEST(Problem0101, AdditionalCaseEmptyTree) {
    Solution solution;

    auto root = util::to_tree("[]");

    auto result = true;

    ASSERT_EQ(solution.isSymmetric(root), result);
}

TEST(Problem0101, AdditionalCaseSingleNode) {
    Solution solution;

    auto root = util::to_tree("[1]");

    auto result = true;

    ASSERT_EQ(solution.isSymmetric(root), result);
}

TEST(Problem0101, AdditionalCaseOneChildMissing) {
    Solution solution;

    auto root = util::to_tree("[1,2,null]");

    auto result = false;

    ASSERT_EQ(solution.isSymmetric(root), result);
}

TEST(Problem0101, AdditionalCaseValueMismatch) {
    Solution solution;

    auto root = util::to_tree("[1,2,3]");

    auto result = false;

    ASSERT_EQ(solution.isSymmetric(root), result);
}

TEST(Problem0101, AdditionalCaseInnerMirrorMismatch) {
    Solution solution;

    auto root = util::to_tree("[1,2,2,3,4,3,4]");

    auto result = false;

    ASSERT_EQ(solution.isSymmetric(root), result);
}

#endif
