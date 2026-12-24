/**
 * File              : s0115_distinct_subsequences.cpp
 * Project           : leetcode-cpp
 * Author            : Wei Tan <tanwei.winterreise@gmail.com>
 * Date              : 2026-12-23 14:07:36
 * Last Modified Date: 2026-12-23 15:30:39
 * Last Modified By  : Wei Tan <tanwei.winterreise@gmail.com>
 */

/**
 * [0115] Distinct Subsequences
 *
 * Given two strings s and t, return the number of distinct subsequences of s
 * which equals t. The test cases are generated so that the answer fits on a
 * 32-bit signed integer.
 *
 * Example 1:
 * Input: s = "rabbbit", t = "rabbit"
 * Output: 3
 * Explanation:
 * As shown below, there are 3 ways you can generate "rabbit" from s.
 * rabbbit
 * rabbbit
 * rabbbit
 * Example 2:
 * Input: s = "babgbag", t = "bag"
 * Output: 5
 * Explanation:
 * As shown below, there are 5 ways you can generate "bag" from s.
 * babgbag
 * babgbag
 * babgbag
 * babgbag
 * babgbag
 *
 * Constraints:
 * 	1 <= s.length, t.length <= 1000
 * 	s and t consist of English letters.
 *
 */

// problem: https://leetcode.com/problems/distinct-subsequences/
// discuss: https://leetcode.com/problems/distinct-subsequences/discuss/

#include <string>
#include <vector>

using namespace std;

// submission codes start here

class Solution {
public:
    // cppcheck-suppress passedByValue
    int numDistinct(string s, string t) {
        if (t.empty()) {
            return 1;
        }

        if (s.empty()) {
            return 0;
        }

        vector<vector<int>> notebook(s.length(), vector<int>(t.length(), -1));

        return numDistinct(s, t, 0, 0, notebook);
    }

private:
    int numDistinct(const string& s, const string& t, int i, int j,
                    vector<vector<int>>& notebook) {
        if (j == t.length()) {
            // found
            return 1;
        }

        if (i == s.length()) {
            // not found
            return 0;
        }

        if (notebook[i][j] != -1) {
            return notebook[i][j];
        }

        // find t[j] from s[i]
        int result = 0;
        for (int index = i; index < s.length(); index++) {
            if (t[j] == s[index]) {
                int temp = numDistinct(s, t, index + 1, j + 1, notebook);
                if (temp == 0) {
                    break;
                }
                result += temp;
            }
        }
        notebook[i][j] = result;
        return result;
    }
};

// submission codes end

#if defined(ENABLE_GTEST)
#include <gtest/gtest.h>

TEST(Problem0115, Example1) {
    Solution solution;

    auto s = "rabbbit"s;
    auto t = "rabbit"s;

    auto result = 3;

    ASSERT_EQ(solution.numDistinct(s, t), result);
}

TEST(Problem0115, Example2) {
    Solution solution;

    auto s = "babgbag"s;
    auto t = "bag"s;

    auto result = 5;

    ASSERT_EQ(solution.numDistinct(s, t), result);
}

TEST(Problem0115, AdditionalCaseEmptyTarget) {
    Solution solution;

    auto s = "abc"s;
    auto t = ""s;

    auto result = 1;

    ASSERT_EQ(solution.numDistinct(s, t), result);
}

TEST(Problem0115, AdditionalCaseEmptySource) {
    Solution solution;

    auto s = ""s;
    auto t = "abc"s;

    auto result = 0;

    ASSERT_EQ(solution.numDistinct(s, t), result);
}

TEST(Problem0115, AdditionalCaseSourceExhaustedBeforeTarget) {
    Solution solution;

    auto s = "ab"s;
    auto t = "abc"s;

    auto result = 0;

    ASSERT_EQ(solution.numDistinct(s, t), result);
}

TEST(Problem0115, AdditionalCaseEarlyBreakOnZeroSubproblem) {
    Solution solution;

    auto s = "abbc"s;
    auto t = "abd"s;

    auto result = 0;

    ASSERT_EQ(solution.numDistinct(s, t), result);
}

TEST(Problem0115, AdditionalCaseMemoizationHit) {
    Solution solution;

    auto s = "aaaa"s;
    auto t = "aa"s;

    auto result = 6;

    ASSERT_EQ(solution.numDistinct(s, t), result);
}

#endif
