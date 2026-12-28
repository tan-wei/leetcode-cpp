/**
 * File              : s0120_triangle.cpp
 * Project           : leetcode-cpp
 * Author            : Wei Tan <tanwei.winterreise@gmail.com>
 * Date              : 2026-12-28 11:58:31
 * Last Modified Date: 2026-12-28 16:54:32
 * Last Modified By  : Wei Tan <tanwei.winterreise@gmail.com>
 */

/**
 * [0120] Triangle
 *
 * Given a triangle array, return the minimum path sum from top to bottom.
 * For each step, you may move to an adjacent number of the row below. More
 * formally, if you are on index i on the current row, you may move to either
 * index i or index i + 1 on the next row.
 *
 * Example 1:
 * Input: triangle = [[2],[3,4],[6,5,7],[4,1,8,3]]
 * Output: 11
 * Explanation: The triangle looks like:
 *    2
 *   3 4
 *  6 5 7
 * 4 1 8 3
 * The minimum path sum from top to bottom is 2 + 3 + 5 + 1 = 11 (underlined
 * above).
 * Example 2:
 * Input: triangle = [[-10]]
 * Output: -10
 *
 * Constraints:
 * 	1 <= triangle.length <= 200
 * 	triangle[0].length == 1
 * 	triangle[i].length == triangle[i - 1].length + 1
 * 	-10^4 <= triangle[i][j] <= 10^4
 *
 * Follow up: Could you do this using only O(n) extra space, where n is the
 * total number of rows in the triangle?
 */

// problem: https://leetcode.com/problems/triangle/
// discuss: https://leetcode.com/problems/triangle/discuss/

#include <vector>

using namespace std;

// submission codes start here

class Solution {
public:
    int minimumTotal(vector<vector<int>>& triangle) {
        vector<int> dp = triangle.back();

        for (int i = triangle.size() - 2; i >= 0; i--) {
            for (int j = 0; j < triangle[i].size(); j++) {
                dp[j] = triangle[i][j] + min(dp[j], dp[j + 1]);
            }
        }

        return dp[0];
    }
};

// submission codes end

#if defined(ENABLE_GTEST)
#include <gtest/gtest.h>

TEST(Problem0120, Example1) {
    Solution solution;

    vector<vector<int>> triangle = {{2}, {3, 4}, {6, 5, 7}, {4, 1, 8, 3}};

    auto result = 11;

    ASSERT_EQ(solution.minimumTotal(triangle), result);
}

TEST(Problem0120, Example2) {
    Solution solution;

    vector<vector<int>> triangle = {{-10}};

    auto result = -10;

    ASSERT_EQ(solution.minimumTotal(triangle), result);
}

TEST(Problem0120, AdditionalCaseTwoRows) {
    Solution solution;

    vector<vector<int>> triangle = {{1}, {2, 3}};

    auto result = 3;

    ASSERT_EQ(solution.minimumTotal(triangle), result);
}

TEST(Problem0120, AdditionalCaseNegativeAndPositiveMix) {
    Solution solution;

    vector<vector<int>> triangle = {{-1}, {2, 3}, {1, -1, -3}, {4, 2, 1, 3}};

    auto result = 0;

    ASSERT_EQ(solution.minimumTotal(triangle), result);
}

TEST(Problem0120, AdditionalCaseTieBranches) {
    Solution solution;

    vector<vector<int>> triangle = {{5}, {5, 5}, {5, 5, 5}};

    auto result = 15;

    ASSERT_EQ(solution.minimumTotal(triangle), result);
}

TEST(Problem0120, AdditionalCaseMaxConstraintRows) {
    Solution solution;

    constexpr std::size_t kRows = 200;
    vector<vector<int>> triangle;
    triangle.reserve(kRows);
    for (std::size_t i = 0; i < kRows; ++i) {
        triangle.emplace_back(i + 1, 1);
    }

    ASSERT_EQ(solution.minimumTotal(triangle), static_cast<int>(kRows));
}

#endif
