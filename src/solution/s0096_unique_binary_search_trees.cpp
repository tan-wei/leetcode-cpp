/**
 * File              : s0096_unique_binary_search_trees.cpp
 * Project           : leetcode-cpp
 * Author            : Wei Tan <tanwei.winterreise@gmail.com>
 * Date              : 2026-12-04 20:38:32
 * Last Modified Date: 2026-12-08 13:02:26
 * Last Modified By  : Wei Tan <tanwei.winterreise@gmail.com>
 */

/**
 * [0096] Unique Binary Search Trees
 *
 * Given an integer n, return the number of structurally unique BST's (binary
 * search trees) which has exactly n nodes of unique values from 1 to n.
 *
 * Example 1:
 * Input: n = 3
 * Output: 5
 * Example 2:
 * Input: n = 1
 * Output: 1
 *
 * Constraints:
 * 	1 <= n <= 19
 *
 */

// problem: https://leetcode.com/problems/unique-binary-search-trees/
// discuss: https://leetcode.com/problems/unique-binary-search-trees/discuss/

#include <vector>

using namespace std;

// submission codes start here

class Solution {
public:
    int numTrees(int n) {
        vector<int> result;

        result.push_back(1);

        for (int i = 1; i <= n; ++i) {
            int t = 0;
            for (int j = 0; j < i; ++j) {
                t += result[j] * result[i - j - 1];
            }
            result.push_back(t);
        }

        return result.back();
    }
};

// submission codes end

#if defined(ENABLE_GTEST)
#include <gtest/gtest.h>

TEST(Problem0096, Example1) {
    Solution solution;

    auto n = 3;

    auto result = 5;

    ASSERT_EQ(solution.numTrees(n), result);
}

TEST(Problem0096, Example2) {
    Solution solution;

    auto n = 1;

    auto result = 1;

    ASSERT_EQ(solution.numTrees(n), result);
}

#endif
