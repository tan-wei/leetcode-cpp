/**
 * File              : s0091_decode_ways.cpp
 * Project           : leetcode-cpp
 * Author            : Wei Tan <tanwei.winterreise@gmail.com>
 * Date              : 2026-11-29 08:50:42
 * Last Modified Date: 2026-12-08 13:02:26
 * Last Modified By  : Wei Tan <tanwei.winterreise@gmail.com>
 */

/**
 * [0091] Decode Ways
 *
 * You have intercepted a secret message encoded as a string of numbers. The
 * message is decoded via the following mapping: "1" -> 'A' "2" -> 'B'
 * ...
 * "25" -> 'Y'
 * "26" -> 'Z'
 * However, while decoding the message, you realize that there are many
 * different ways you can decode the message because some codes are contained in
 * other codes ("2" and "5" vs "25"). For example, "11106" can be decoded into:
 * 	"AAJF" with the grouping (1, 1, 10, 6)
 * 	"KJF" with the grouping (11, 10, 6)
 * 	The grouping (1, 11, 06) is invalid because "06" is not a valid code (only
 * "6" is valid). Note: there may be strings that are impossible to decode.
 * Given a string s containing only digits, return the number of ways to decode
 * it. If the entire string cannot be decoded in any valid way, return 0. The
 * test cases are generated so that the answer fits in a 32-bit integer.
 *
 * Example 1:
 * Input: s = "12"
 * Output: 2
 * Explanation:
 * "12" could be decoded as "AB" (1 2) or "L" (12).
 * Example 2:
 * Input: s = "226"
 * Output: 3
 * Explanation:
 * "226" could be decoded as "BZ" (2 26), "VF" (22 6), or "BBF" (2 2 6).
 * Example 3:
 * Input: s = "06"
 * Output: 0
 * Explanation:
 * "06" cannot be mapped to "F" because of the leading zero ("6" is different
 * from "06"). In this case, the string is not a valid encoding, so return 0.
 *
 * Constraints:
 * 	1 <= s.length <= 100
 * 	s contains only digits and may contain leading zero(s).
 *
 */

// problem: https://leetcode.com/problems/decode-ways/
// discuss: https://leetcode.com/problems/decode-ways/discuss/

#include <string>
#include <vector>

using namespace std;

// submission codes start here

class Solution {
public:
    // cppcheck-suppress passedByValue
    int numDecodings(string s) { // Handle the leading '0's
        if (s.empty() || s[0] == '0') {
            return 0;
        }

        vector<int> dp(s.size() + 1);
        dp[0] = 1;
        dp[1] = 1;

        for (int i = 1; i < s.size(); i++) {
            int val = (s[i - 1] - '0') * 10 + (s[i] - '0');

            // Handle cases with 2 potential decoding ways e.g. "12"
            if (val <= 26 && val >= 10) {
                dp[i + 1] += dp[i - 1];
            }

            // Handle cases like "10" or "20"
            if (s[i] != '0') {
                dp[i + 1] += dp[i];
            }

            // Handling illegal cases like "32", "27" etc
            if (dp[i + 1] == 0) {
                return 0;
            }
        }

        return dp[s.size()];
    }
};

// submission codes end

#if defined(ENABLE_GTEST)
#include <gtest/gtest.h>

TEST(Problem0091, Example1) {
    Solution solution;

    auto s = "12"s;

    auto result = 2;

    ASSERT_EQ(solution.numDecodings(s), result);
}

TEST(Problem0091, Example2) {
    Solution solution;

    auto s = "226"s;

    auto result = 3;

    ASSERT_EQ(solution.numDecodings(s), result);
}

TEST(Problem0091, Example3) {
    Solution solution;

    auto s = "06"s;

    auto result = 0;

    ASSERT_EQ(solution.numDecodings(s), result);
}

TEST(Problem0091, AdditionalCaseSingleNonZeroDigit) {
    Solution solution;

    auto s = "5"s;

    auto result = 1;

    ASSERT_EQ(solution.numDecodings(s), result);
}

TEST(Problem0091, AdditionalCaseSingleZero) {
    Solution solution;

    auto s = "0"s;

    auto result = 0;

    ASSERT_EQ(solution.numDecodings(s), result);
}

TEST(Problem0091, AdditionalCaseValidTen) {
    Solution solution;

    auto s = "10"s;

    auto result = 1;

    ASSERT_EQ(solution.numDecodings(s), result);
}

TEST(Problem0091, AdditionalCaseValidTwenty) {
    Solution solution;

    auto s = "20"s;

    auto result = 1;

    ASSERT_EQ(solution.numDecodings(s), result);
}

TEST(Problem0091, AdditionalCaseInvalidThirty) {
    Solution solution;

    auto s = "30"s;

    auto result = 0;

    ASSERT_EQ(solution.numDecodings(s), result);
}

TEST(Problem0091, AdditionalCaseBoundaryTwentySix) {
    Solution solution;

    auto s = "26"s;

    auto result = 2;

    ASSERT_EQ(solution.numDecodings(s), result);
}

TEST(Problem0091, AdditionalCaseLargerThanTwentySix) {
    Solution solution;

    auto s = "27"s;

    auto result = 1;

    ASSERT_EQ(solution.numDecodings(s), result);
}

TEST(Problem0091, AdditionalCaseMiddleDoubleZero) {
    Solution solution;

    auto s = "100"s;

    auto result = 0;

    ASSERT_EQ(solution.numDecodings(s), result);
}

TEST(Problem0091, AdditionalCaseMultipleValidSplits) {
    Solution solution;

    auto s = "11106"s;

    auto result = 2;

    ASSERT_EQ(solution.numDecodings(s), result);
}

TEST(Problem0091, AdditionalCaseAllOne) {
    Solution solution;

    auto s = "111"s;

    auto result = 3;

    ASSERT_EQ(solution.numDecodings(s), result);
}

TEST(Problem0091, AdditionalCaseZeroAfterValidSegment) {
    Solution solution;

    auto s = "1203"s;

    auto result = 1;

    ASSERT_EQ(solution.numDecodings(s), result);
}

TEST(Problem0091, AdditionalCaseDoubleZero) {
    Solution solution;

    auto s = "00"s;

    auto result = 0;

    ASSERT_EQ(solution.numDecodings(s), result);
}

TEST(Problem0091, AdditionalCaseLongValid1212) {
    Solution solution;

    auto s = "1212"s;

    auto result = 5;

    ASSERT_EQ(solution.numDecodings(s), result);
}

#endif
