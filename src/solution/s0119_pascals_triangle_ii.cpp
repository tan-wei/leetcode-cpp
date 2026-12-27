/**
 * File              : s0119_pascals_triangle_ii.cpp
 * Project           : leetcode-cpp
 * Author            : Wei Tan <tanwei.winterreise@gmail.com>
 * Date              : 2026-12-27 10:46:47
 * Last Modified Date: 2026-12-27 13:21:16
 * Last Modified By  : Wei Tan <tanwei.winterreise@gmail.com>
 */

/**
 * [0119] Pascal's Triangle II
 *
 * Given an integer rowIndex, return the rowIndex^th (0-indexed) row of the
 * Pascal's triangle. In Pascal's triangle, each number is the sum of the two
 * numbers directly above it as shown:
 *
 * Example 1:
 * Input: rowIndex = 3
 * Output: [1,3,3,1]
 * Example 2:
 * Input: rowIndex = 0
 * Output: [1]
 * Example 3:
 * Input: rowIndex = 1
 * Output: [1,1]
 *
 * Constraints:
 * 	0 <= rowIndex <= 33
 *
 * Follow up: Could you optimize your algorithm to use only O(rowIndex) extra
 * space?
 *
 */

// problem: https://leetcode.com/problems/pascals-triangle-ii/
// discuss: https://leetcode.com/problems/pascals-triangle-ii/discuss/

#include <vector>

using namespace std;

// submission codes start here

class Solution {
public:
    vector<int> getRow(int rowIndex) {
        if (rowIndex == 0) {
            return {1};
        }

        if (rowIndex == 1) {
            return {1, 1};
        }

        vector<int> n_1th_row = getRow(rowIndex - 1);
        vector<int> nth_row = {1};

        for (int i = 1; i < rowIndex; i++) {
            nth_row.push_back(n_1th_row[i - 1] + n_1th_row[i]);
        }

        nth_row.push_back(1);

        return nth_row;
    }
};

// submission codes end

#if defined(ENABLE_GTEST)
#include <gtest/gtest.h>

TEST(Problem0119, Example1) {
    Solution solution;

    auto rowIndex = 3;

    vector<int> result = {1, 3, 3, 1};

    ASSERT_EQ(solution.getRow(rowIndex), result);
}

TEST(Problem0119, Example2) {
    Solution solution;

    auto rowIndex = 0;

    vector<int> result = {1};

    ASSERT_EQ(solution.getRow(rowIndex), result);
}

TEST(Problem0119, Example3) {
    Solution solution;

    auto rowIndex = 1;

    vector<int> result = {1, 1};

    ASSERT_EQ(solution.getRow(rowIndex), result);
}

TEST(Problem0119, AdditionalCaseRow2) {
    Solution solution;

    auto rowIndex = 2;

    vector<int> result = {1, 2, 1};

    ASSERT_EQ(solution.getRow(rowIndex), result);
}

TEST(Problem0119, AdditionalCaseRow4) {
    Solution solution;

    auto rowIndex = 4;

    vector<int> result = {1, 4, 6, 4, 1};

    ASSERT_EQ(solution.getRow(rowIndex), result);
}

TEST(Problem0119, AdditionalCaseRow5) {
    Solution solution;

    auto rowIndex = 5;

    vector<int> result = {1, 5, 10, 10, 5, 1};

    ASSERT_EQ(solution.getRow(rowIndex), result);
}

#endif
