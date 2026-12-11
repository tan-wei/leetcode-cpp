/**
 * File              : s0103_binary_tree_zigzag_level_order_traversal.cpp
 * Project           : leetcode-cpp
 * Author            : Wei Tan <tanwei.winterreise@gmail.com>
 * Date              : 2026-12-11 21:04:19
 * Last Modified Date: 2026-12-11 22:09:08
 * Last Modified By  : Wei Tan <tanwei.winterreise@gmail.com>
 */

/**
 * [0103] Binary Tree Zigzag Level Order Traversal
 *
 * Given the root of a binary tree, return the zigzag level order traversal of
 * its nodes' values. (i.e., from left to right, then right to left for the next
 * level and alternate between).
 *
 * Example 1:
 * Input: root = [3,9,20,null,null,15,7]
 * Output: [[3],[20,9],[15,7]]
 * Example 2:
 * Input: root = [1]
 * Output: [[1]]
 * Example 3:
 * Input: root = []
 * Output: []
 *
 * Constraints:
 * 	The number of nodes in the tree is in the range [0, 2000].
 * 	-100 <= Node.val <= 100
 *
 */

// problem:
// https://leetcode.com/problems/binary-tree-zigzag-level-order-traversal/
// discuss:
// https://leetcode.com/problems/binary-tree-zigzag-level-order-traversal/discuss/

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
    vector<vector<int>> zigzagLevelOrder(TreeNode* root) {
        if (!root) {
            return {};
        }

        vector<vector<int>> result;
        vector<TreeNode*> nodes;
        nodes.push_back(root);
        bool orien_left = true;

        while (!nodes.empty()) {
            vector<TreeNode*> next_level_nodes;
            vector<int> this_level_val;
            if (orien_left == true) {
                for (auto iter = nodes.begin(); iter != nodes.end(); ++iter) {
                    this_level_val.push_back((*iter)->val);
                    if ((*iter)->left) {
                        next_level_nodes.push_back((*iter)->left);
                    }
                    if ((*iter)->right) {
                        next_level_nodes.push_back((*iter)->right);
                    }
                }
            } else {
                for (auto iter = nodes.rbegin(); iter != nodes.rend(); ++iter) {
                    this_level_val.push_back((*iter)->val);
                }

                for (auto iter = nodes.begin(); iter != nodes.end(); ++iter) {
                    if ((*iter)->left) {
                        next_level_nodes.push_back((*iter)->left);
                    }
                    if ((*iter)->right) {
                        next_level_nodes.push_back((*iter)->right);
                    }
                }
            }

            orien_left = !orien_left;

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

TEST(Problem0103, Example1) {
    Solution solution;

    auto root = util::to_tree("[3,9,20,null,null,15,7]");

    vector<vector<int>> result = {{3}, {20, 9}, {15, 7}};

    ASSERT_EQ(solution.zigzagLevelOrder(root), result);
}

TEST(Problem0103, Example2) {
    Solution solution;

    auto root = util::to_tree("[1]");

    vector<vector<int>> result = {{1}};

    ASSERT_EQ(solution.zigzagLevelOrder(root), result);
}

TEST(Problem0103, Example3) {
    Solution solution;

    auto root = util::to_tree("[]");

    vector<vector<int>> result = {};

    ASSERT_EQ(solution.zigzagLevelOrder(root), result);
}

TEST(Problem0103, AdditionalCaseLeftSkewedTree) {
    Solution solution;

    auto root = util::to_tree("[1,2,null,3,null,4]");

    vector<vector<int>> result = {{1}, {2}, {3}, {4}};

    ASSERT_EQ(solution.zigzagLevelOrder(root), result);
}

TEST(Problem0103, AdditionalCaseRightSkewedTree) {
    Solution solution;

    auto root = util::to_tree("[1,null,2,null,3,null,4]");

    vector<vector<int>> result = {{1}, {2}, {3}, {4}};

    ASSERT_EQ(solution.zigzagLevelOrder(root), result);
}

TEST(Problem0103, AdditionalCaseCompleteThreeLevels) {
    Solution solution;

    auto root = util::to_tree("[1,2,3,4,5,6,7]");

    vector<vector<int>> result = {{1}, {3, 2}, {4, 5, 6, 7}};

    ASSERT_EQ(solution.zigzagLevelOrder(root), result);
}

TEST(Problem0103, AdditionalCaseFourLevelsZigzag) {
    Solution solution;

    auto root =
        util::to_tree("[1,2,3,4,null,6,7,8,null,null,null,12,13,14,15]");

    vector<vector<int>> result = {
        {1}, {3, 2}, {4, 6, 7}, {13, 12, 8}, {14, 15}};

    ASSERT_EQ(solution.zigzagLevelOrder(root), result);
}

#endif
