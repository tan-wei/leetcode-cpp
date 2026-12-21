/**
 * File              : s0113_path_sum_ii.cpp
 * Project           : leetcode-cpp
 * Author            : Wei Tan <tanwei.winterreise@gmail.com>
 * Date              : 2026-12-21 20:07:56
 * Last Modified Date: 2026-12-21 20:40:44
 * Last Modified By  : Wei Tan <tanwei.winterreise@gmail.com>
 */

/**
 * [0113] Path Sum II
 *
 * Given the root of a binary tree and an integer targetSum, return all
 * root-to-leaf paths where the sum of the node values in the path equals
 * targetSum. Each path should be returned as a list of the node values, not
 * node references. A root-to-leaf path is a path starting from the root and
 * ending at any leaf node. A leaf is a node with no children.
 *
 * Example 1:
 * Input: root = [5,4,8,11,null,13,4,7,2,null,null,5,1], targetSum = 22
 * Output: [[5,4,11,2],[5,8,4,5]]
 * Explanation: There are two paths whose sum equals targetSum:
 * 5 + 4 + 11 + 2 = 22
 * 5 + 8 + 4 + 5 = 22
 * Example 2:
 * Input: root = [1,2,3], targetSum = 5
 * Output: []
 * Example 3:
 * Input: root = [1,2], targetSum = 0
 * Output: []
 *
 * Constraints:
 * 	The number of nodes in the tree is in the range [0, 5000].
 * 	-1000 <= Node.val <= 1000
 * 	-1000 <= targetSum <= 1000
 *
 */

// problem: https://leetcode.com/problems/path-sum-ii/
// discuss: https://leetcode.com/problems/path-sum-ii/discuss/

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
    vector<vector<int>> pathSum(TreeNode* root, int targetSum) {
        vector<vector<int>> result = pathSumReverse(root, targetSum);
        for (auto& path : result) {
            reverse(path.begin(), path.end());
        }
        return result;
    }

private:
    vector<vector<int>> pathSumReverse(TreeNode* root, int targetSum) {
        if (!root) {
            return {};
        }

        if (!root->left && !root->right) {
            if (targetSum == root->val) {
                return {{root->val}};
            }
        }

        vector<vector<int>> result;
        if (root->left) {
            auto left_path = pathSumReverse(root->left, targetSum - root->val);
            for (auto path : left_path) {
                path.push_back(root->val);
                result.push_back(path);
            }
        }

        if (root->right) {
            auto right_path =
                pathSumReverse(root->right, targetSum - root->val);
            for (auto path : right_path) {
                path.push_back(root->val);
                result.push_back(path);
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

TEST(Problem0113, Example1) {
    Solution solution;

    auto root = util::to_tree("[5,4,8,11,null,13,4,7,2,null,null,5,1]");
    auto targetSum = 22;

    vector<vector<int>> result = {{5, 4, 11, 2}, {5, 8, 4, 5}};

    ASSERT_EQ(solution.pathSum(root, targetSum), result);
}

TEST(Problem0113, Example2) {
    Solution solution;

    auto root = util::to_tree("[1,2,3]");
    auto targetSum = 5;

    vector<vector<int>> result = {};

    ASSERT_EQ(solution.pathSum(root, targetSum), result);
}

TEST(Problem0113, Example3) {
    Solution solution;

    auto root = util::to_tree("[1,2]");
    auto targetSum = 0;

    vector<vector<int>> result = {};

    ASSERT_EQ(solution.pathSum(root, targetSum), result);
}

TEST(Problem0113, AdditionalCaseEmptyTree) {
    Solution solution;

    auto root = util::to_tree("[]");
    auto targetSum = 0;

    vector<vector<int>> result = {};

    ASSERT_EQ(solution.pathSum(root, targetSum), result);
}

TEST(Problem0113, AdditionalCaseSingleNodeMatch) {
    Solution solution;

    auto root = util::to_tree("[5]");
    auto targetSum = 5;

    vector<vector<int>> result = {{5}};

    ASSERT_EQ(solution.pathSum(root, targetSum), result);
}

TEST(Problem0113, AdditionalCaseSingleNodeMismatch) {
    Solution solution;

    auto root = util::to_tree("[5]");
    auto targetSum = 0;

    vector<vector<int>> result = {};

    ASSERT_EQ(solution.pathSum(root, targetSum), result);
}

TEST(Problem0113, AdditionalCaseOnlyRightChildMatch) {
    Solution solution;

    auto root = util::to_tree("[1,null,2]");
    auto targetSum = 3;

    vector<vector<int>> result = {{1, 2}};

    ASSERT_EQ(solution.pathSum(root, targetSum), result);
}

TEST(Problem0113, AdditionalCaseNegativeValues) {
    Solution solution;

    auto root = util::to_tree("[-2,null,-3]");
    auto targetSum = -5;

    vector<vector<int>> result = {{-2, -3}};

    ASSERT_EQ(solution.pathSum(root, targetSum), result);
}

#endif
