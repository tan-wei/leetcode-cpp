/**
 * File              : s0095_unique_binary_search_trees_ii.cpp
 * Project           : leetcode-cpp
 * Author            : Wei Tan <tanwei.winterreise@gmail.com>
 * Date              : 2026-12-03 20:34:27
 * Last Modified Date: 2026-12-03 20:57:58
 * Last Modified By  : Wei Tan <tanwei.winterreise@gmail.com>
 */

/**
 * [0095] Unique Binary Search Trees II
 *
 * Given an integer n, return all the structurally unique BST's (binary search
 * trees), which has exactly n nodes of unique values from 1 to n. Return the
 * answer in any order.
 *
 * Example 1:
 * Input: n = 3
 * Output:
 * [[1,null,2,null,3],[1,null,3,2],[2,1,3],[3,1,null,null,2],[3,2,null,1]]
 * Example 2:
 * Input: n = 1
 * Output: [[1]]
 *
 * Constraints:
 * 	1 <= n <= 8
 *
 */

// problem: https://leetcode.com/problems/unique-binary-search-trees-ii/
// discuss: https://leetcode.com/problems/unique-binary-search-trees-ii/discuss/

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
    vector<TreeNode*> generateTrees(int n) {
        if (n <= 0) {
            return vector<TreeNode*>{};
        }
        return generateTrees(1, n);
    }

private:
    vector<TreeNode*> generateTrees(int from, int to) {
        vector<TreeNode*> result;

        // cppcheck-suppress knownConditionTrueFalse
        if (to - from < 0) {
            result.push_back(nullptr);
        } else if (to - from == 0) {
            result.push_back(new TreeNode(from));
        } else {
            for (int i = from; i <= to; i++) {
                vector<TreeNode*> l = generateTrees(from, i - 1);
                vector<TreeNode*> r = generateTrees(i + 1, to);

                for (int j = 0; j < l.size(); j++) {
                    for (int k = 0; k < r.size(); k++) {
                        TreeNode* h = new TreeNode(i);
                        h->left = l[j];
                        h->right = r[k];
                        result.push_back(h);
                    }
                }
            }
        }

        return result;
    }
};

// submission codes end

#if defined(ENABLE_GTEST)
#include <gmock/gmock-matchers.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <string>

// gtest utility headers
#include "../util/tree_gtest.h"

vector<string> toStrings(const vector<TreeNode*>& trees) {
    vector<string> out(trees.size());

    std::transform(trees.begin(), trees.end(), out.begin(),
                   [](TreeNode* root) { return util::to_string(root); });

    return out;
}

TEST(Problem0095, Example1) {
    Solution solution;

    auto n = 3;

    vector<string> result = {"[1,null,2,null,3]", "[1,null,3,2]", "[2,1,3]",
                             "[3,1,null,null,2]", "[3,2,null,1]"};

    EXPECT_THAT(toStrings(solution.generateTrees(n)),
                ::testing::UnorderedElementsAreArray(result));
}

TEST(Problem0095, Example2) {
    Solution solution;

    auto n = 1;

    vector<string> result = {"[1]"};

    EXPECT_THAT(toStrings(solution.generateTrees(n)),
                ::testing::UnorderedElementsAreArray(result));
}

TEST(Problem0095, AdditionalCaseTwoNodes) {
    Solution solution;

    auto n = 2;

    vector<string> result = {"[1,null,2]", "[2,1]"};

    EXPECT_THAT(toStrings(solution.generateTrees(n)),
                ::testing::UnorderedElementsAreArray(result));
}

TEST(Problem0095, AdditionalCaseZeroNodes) {
    Solution solution;

    auto n = 0;

    vector<string> result = {};

    EXPECT_THAT(toStrings(solution.generateTrees(n)),
                ::testing::UnorderedElementsAreArray(result));
}

#endif
