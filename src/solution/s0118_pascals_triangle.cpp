/**
 * File              : s0118_pascals_triangle.cpp
 * Project           : leetcode-cpp
 * Author            : Wei Tan <tanwei.winterreise@gmail.com>
 * Date              : 2026-12-26 12:50:19
 * Last Modified Date: 2026-12-26 13:14:29
 * Last Modified By  : Wei Tan <tanwei.winterreise@gmail.com>
 */

/**
 * [0118] Pascal's Triangle
 *
 * You are given an integer numRows.
 * Return the first numRows of Pascal's triangle.
 * In Pascal's triangle, each number is the sum of the two numbers directly
 * above it and the first and last number on each row must be equal to 1, as
 * shown below:
 *
 * Example 1:
 * Input: numRows = 5
 * Output: [[1],[1,1],[1,2,1],[1,3,3,1],[1,4,6,4,1]]
 * Example 2:
 * Input: numRows = 1
 * Output: [[1]]
 *
 * Constraints:
 * 	1 <= numRows <= 30
 *
 */

// problem: https://leetcode.com/problems/pascals-triangle/
// discuss: https://leetcode.com/problems/pascals-triangle/discuss/

#include <cstddef>
#include <utility>
#include <vector>

using namespace std;

// submission codes start here

class Solution {
public:
    vector<vector<int>> generate(int numRows) {
        if (numRows <= 0) {
            return {};
        }

        vector<vector<int>> result;
        result.reserve(static_cast<size_t>(numRows));
        result.emplace_back(1, 1);

        for (int row_idx = 1; row_idx < numRows; ++row_idx) {
            const auto& prev_row = result.back();
            vector<int> row(static_cast<size_t>(row_idx) + 1, 1);
            for (int col_idx = 1; col_idx < row_idx; ++col_idx) {
                row[static_cast<size_t>(col_idx)] =
                    prev_row[static_cast<size_t>(col_idx) - 1] +
                    prev_row[static_cast<size_t>(col_idx)];
            }
            result.emplace_back(std::move(row));
        }

        return result;
    }
};

// submission codes end

#if defined(ENABLE_GTEST)
#include <gtest/gtest.h>

TEST(Problem0118, Example1) {
    Solution solution;

    auto numRows = 5;

    vector<vector<int>> result = {
        {1}, {1, 1}, {1, 2, 1}, {1, 3, 3, 1}, {1, 4, 6, 4, 1}};

    ASSERT_EQ(solution.generate(numRows), result);
}

TEST(Problem0118, Example2) {
    Solution solution;

    auto numRows = 1;

    vector<vector<int>> result = {{1}};

    ASSERT_EQ(solution.generate(numRows), result);
}

TEST(Problem0118, AdditionalCaseZeroRows) {
    Solution solution;

    auto numRows = 0;

    vector<vector<int>> result = {};

    ASSERT_EQ(solution.generate(numRows), result);
}

TEST(Problem0118, AdditionalCaseNegativeRows) {
    Solution solution;

    auto numRows = -1;

    vector<vector<int>> result = {};

    ASSERT_EQ(solution.generate(numRows), result);
}

TEST(Problem0118, AdditionalCaseTwoRows) {
    Solution solution;

    auto numRows = 2;

    vector<vector<int>> result = {{1}, {1, 1}};

    ASSERT_EQ(solution.generate(numRows), result);
}

TEST(Problem0118, AdditionalCaseMaxConstraintRows) {
    Solution solution;

    auto numRows = 30;

    auto result = solution.generate(numRows);

    ASSERT_EQ(result.size(), 30U);
    ASSERT_EQ(result.front(), vector<int>{1});
    ASSERT_EQ(result.back().front(), 1);
    ASSERT_EQ(result.back().back(), 1);
    ASSERT_EQ(result.back()[1], 29);
    ASSERT_EQ(result.back()[2], 406);
}

#endif
