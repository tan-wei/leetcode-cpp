/**
 * File              : s0065_valid_number.cpp
 * Project           : leetcode-cpp
 * Author            : Wei Tan <tanwei.winterreise@gmail.com>
 * Date              : 2026-11-03 21:06:39
 * Last Modified Date: 2026-12-08 13:19:38
 * Last Modified By  : Wei Tan <tanwei.winterreise@gmail.com>
 */

/**
 * [0065] Valid Number
 *
 * Given a string s, return whether s is a valid number.
 * For example, all the following are valid numbers: "2", "0089", "-0.1",
 * "+3.14", "4.", "-.9", "2e10", "-90E3", "3e+7", "+6e-1", "53.5e93",
 * "-123.456e789", while the following are not valid numbers: "abc", "1a", "1e",
 * "e3", "99e2.5", "--6", "-+3", "95a54e53". Formally, a valid number is defined
 * using one of the following definitions: An integer number followed by an
 * optional exponent. A decimal number followed by an optional exponent. An
 * integer number is defined with an optional sign '-' or '+' followed by
 * digits. A decimal number is defined with an optional sign '-' or '+' followed
 * by one of the following definitions: Digits followed by a dot '.'. Digits
 * followed by a dot '.' followed by digits. A dot '.' followed by digits. An
 * exponent is defined with an exponent notation 'e' or 'E' followed by an
 * integer number. The digits are defined as one or more digits.
 *
 * Example 1:
 * Input: s = "0"
 * Output: true
 * Example 2:
 * Input: s = "e"
 * Output: false
 * Example 3:
 * Input: s = "."
 * Output: false
 *
 * Constraints:
 * 	1 <= s.length <= 20
 * 	s consists of only English letters (both uppercase and lowercase), digits
 * (0-9), plus '+', minus '-', or dot '.'.
 *
 */

// problem: https://leetcode.com/problems/valid-number/
// discuss: https://leetcode.com/problems/valid-number/discuss/

#include <cctype>
#include <string>

using namespace std;

// submission codes start here

class Solution {
public:
    // cppcheck-suppress passedByValue
    bool isNumber(string s) {
        auto result = false;
        auto exp = false;
        auto sign = false;
        auto dec = false;
        for (int i = 0, n = s.length(); i < n; ++i) {
            const char& ch = s[i];
            if (isdigit(ch)) {
                result = true;
            } else if (ch == 'e' || ch == 'E') {
                if (exp || !result) {
                    return false;
                } else {
                    exp = true, result = false, sign = false, dec = false;
                }
            } else if (ch == '+' || ch == '-') {
                if (sign || result || dec) {
                    return false;
                } else {
                    sign = true;
                }
            } else if (ch == '.') {
                if (dec || exp) {
                    return false;
                } else {
                    dec = true;
                }
            } else {
                return false;
            }
        }

        return result;
    }
};

// submission codes end

#if defined(ENABLE_GTEST)
#include <gtest/gtest.h>

TEST(Problem0065, Example1) {
    Solution solution;

    auto s = "0"s;

    auto result = true;

    ASSERT_EQ(solution.isNumber(s), result);
}

TEST(Problem0065, Example2) {
    Solution solution;

    auto s = "e"s;

    auto result = false;

    ASSERT_EQ(solution.isNumber(s), result);
}

TEST(Problem0065, Example3) {
    Solution solution;

    auto s = "."s;

    auto result = false;

    ASSERT_EQ(solution.isNumber(s), result);
}

TEST(Problem0065, AdditionalCaseValidIntegerSingleDigit) {
    Solution solution;

    auto s = "2"s;

    auto result = true;

    ASSERT_EQ(solution.isNumber(s), result);
}

TEST(Problem0065, AdditionalCaseValidIntegerLeadingZeros) {
    Solution solution;

    auto s = "0089"s;

    auto result = true;

    ASSERT_EQ(solution.isNumber(s), result);
}

TEST(Problem0065, AdditionalCaseValidNegativeDecimal) {
    Solution solution;

    auto s = "-0.1"s;

    auto result = true;

    ASSERT_EQ(solution.isNumber(s), result);
}

TEST(Problem0065, AdditionalCaseValidPositiveDecimalWithSign) {
    Solution solution;

    auto s = "+3.14"s;

    auto result = true;

    ASSERT_EQ(solution.isNumber(s), result);
}

TEST(Problem0065, AdditionalCaseValidDecimalEndingWithDot) {
    Solution solution;

    auto s = "4."s;

    auto result = true;

    ASSERT_EQ(solution.isNumber(s), result);
}

TEST(Problem0065, AdditionalCaseValidDecimalStartingWithDotAndSign) {
    Solution solution;

    auto s = "-.9"s;

    auto result = true;

    ASSERT_EQ(solution.isNumber(s), result);
}

TEST(Problem0065, AdditionalCaseValidScientificNotationLowercase) {
    Solution solution;

    auto s = "2e10"s;

    auto result = true;

    ASSERT_EQ(solution.isNumber(s), result);
}

TEST(Problem0065,
     AdditionalCaseValidScientificNotationUppercaseWithNegativeSign) {
    Solution solution;

    auto s = "-90E3"s;

    auto result = true;

    ASSERT_EQ(solution.isNumber(s), result);
}

TEST(Problem0065, AdditionalCaseValidScientificNotationWithExponentSign) {
    Solution solution;

    auto s = "3e+7"s;

    auto result = true;

    ASSERT_EQ(solution.isNumber(s), result);
}

TEST(Problem0065,
     AdditionalCaseValidScientificNotationWithBaseSignAndNegativeExponent) {
    Solution solution;

    auto s = "+6e-1"s;

    auto result = true;

    ASSERT_EQ(solution.isNumber(s), result);
}

TEST(Problem0065, AdditionalCaseValidComplexDecimalAndExponent) {
    Solution solution;

    auto s = "53.5e93"s;

    auto result = true;

    ASSERT_EQ(solution.isNumber(s), result);
}

TEST(Problem0065, AdditionalCaseValidLongDecimalAndLargeExponent) {
    Solution solution;

    auto s = "-123.456e789"s;

    auto result = true;

    ASSERT_EQ(solution.isNumber(s), result);
}

TEST(Problem0065, AdditionalCaseInvalidAlphabeticString) {
    Solution solution;

    auto s = "abc"s;

    auto result = false;

    ASSERT_EQ(solution.isNumber(s), result);
}

TEST(Problem0065, AdditionalCaseInvalidNumberWithTrailingLetter) {
    Solution solution;

    auto s = "1a"s;

    auto result = false;

    ASSERT_EQ(solution.isNumber(s), result);
}

TEST(Problem0065, AdditionalCaseInvalidIncompleteExponent1) {
    Solution solution;

    auto s = "1e"s;

    auto result = false;

    ASSERT_EQ(solution.isNumber(s), result);
}

TEST(Problem0065, AdditionalCaseInvalidIncompleteExponent2) {
    Solution solution;

    auto s = "e3"s;

    auto result = false;

    ASSERT_EQ(solution.isNumber(s), result);
}

TEST(Problem0065, AdditionalCaseInvalidDecimalExponent) {
    Solution solution;

    auto s = "99e2.5"s;

    auto result = false;

    ASSERT_EQ(solution.isNumber(s), result);
}

TEST(Problem0065, AdditionalCaseInvalidDoubleSigns) {
    Solution solution;

    auto s = "--6"s;

    auto result = false;

    ASSERT_EQ(solution.isNumber(s), result);
}

TEST(Problem0065, AdditionalCaseInvalidConflictingSigns) {
    Solution solution;

    auto s = "-+3"s;

    auto result = false;

    ASSERT_EQ(solution.isNumber(s), result);
}

TEST(Problem0065, AdditionalCaseInvalidEmbeddedLetters) {
    Solution solution;

    auto s = "95a54e53"s;

    auto result = false;

    ASSERT_EQ(solution.isNumber(s), result);
}

TEST(Problem0065, AdditionalCaseInvalidMultipleDots) {
    Solution solution;

    auto s = ".."s;

    auto result = false;

    ASSERT_EQ(solution.isNumber(s), result);
}

#endif
