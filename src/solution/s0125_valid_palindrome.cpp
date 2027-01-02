/**
 * File              : s0125_valid_palindrome.cpp
 * Project           : leetcode-cpp
 * Author            : Wei Tan <tanwei.winterreise@gmail.com>
 * Date              : 2027-01-02 09:20:48
 * Last Modified Date: 2027-01-02 12:39:29
 * Last Modified By  : Wei Tan <tanwei.winterreise@gmail.com>
 */

/**
 * [0125] Valid Palindrome
 *
 * A phrase is a palindrome if, after converting all uppercase letters into
 * lowercase letters and removing all non-alphanumeric characters, it reads the
 * same forward and backward. Alphanumeric characters include letters and
 * numbers.
 *
 * Given a string s, return true if it is a palindrome, or false otherwise.
 *
 * Example 1:
 *
 * Input: s = "A man, a plan, a canal: Panama"
 * Output: true
 * Explanation: "amanaplanacanalpanama" is a palindrome.
 *
 * Example 2:
 *
 * Input: s = "race a car"
 * Output: false
 * Explanation: "raceacar" is not a palindrome.
 *
 * Example 3:
 *
 * Input: s = " "
 * Output: true
 * Explanation: s is an empty string "" after removing non-alphanumeric
 * characters.
 * Since an empty string reads the same forward and backward, it is a
 * palindrome.
 *
 * Constraints:
 *
 *     1 <= s.length <= 2 * 10^5
 *     s consists only of printable ASCII characters.
 */

// problem: https://leetcode.com/problems/valid-palindrome/
// discuss: https://leetcode.com/problems/valid-palindrome/discuss/

#include <cctype>
#include <cstddef>
#include <string>
#include <string_view>

using namespace std;

// submission codes start here

class Solution {
public:
    // cppcheck-suppress passedByValue
    bool isPalindrome(string s) {
        const string_view view{s};
        if (view.size() <= 1) {
            return true;
        }

        size_t front = 0;
        size_t back = view.size() - 1;

        const auto to_alnum_lower = [](unsigned char ch) -> unsigned char {
            return static_cast<unsigned char>(tolower(ch));
        };

        while (front < back) {
            const auto left_ch = static_cast<unsigned char>(view[front]);
            if (isalnum(left_ch) == 0) {
                ++front;
                continue;
            }

            const auto right_ch = static_cast<unsigned char>(view[back]);
            if (isalnum(right_ch) == 0) {
                --back;
                continue;
            }

            if (to_alnum_lower(left_ch) != to_alnum_lower(right_ch)) {
                return false;
            }

            ++front;
            --back;
        }

        return true;
    }
};

// submission codes end

#if defined(ENABLE_GTEST)
#include <gtest/gtest.h>

TEST(Problem0125, Example1) {
    Solution solution;

    auto s = "A man, a plan, a canal: Panama"s;

    auto result = true;

    ASSERT_EQ(solution.isPalindrome(s), result);
}

TEST(Problem0125, Example2) {
    Solution solution;

    auto s = "race a car"s;

    auto result = false;

    ASSERT_EQ(solution.isPalindrome(s), result);
}

TEST(Problem0125, Example3) {
    Solution solution;

    auto s = " "s;

    auto result = true;

    ASSERT_EQ(solution.isPalindrome(s), result);
}

TEST(Problem0125, AdditionalCaseEmptyString) {
    Solution solution;

    auto s = ""s;

    auto result = true;

    ASSERT_EQ(solution.isPalindrome(s), result);
}

TEST(Problem0125, AdditionalCaseSingleChar) {
    Solution solution;

    auto s = "a"s;

    auto result = true;

    ASSERT_EQ(solution.isPalindrome(s), result);
}

TEST(Problem0125, AdditionalCaseOnlyPunctuation) {
    Solution solution;

    auto s = ".,!?"s;

    auto result = true;

    ASSERT_EQ(solution.isPalindrome(s), result);
}

TEST(Problem0125, AdditionalCaseAlphanumericDigits) {
    Solution solution;

    auto s = "0P"s;

    auto result = false;

    ASSERT_EQ(solution.isPalindrome(s), result);
}

TEST(Problem0125, AdditionalCaseNumericPalindromeWithNoise) {
    Solution solution;

    auto s = "1a2b2a1"s;

    auto result = true;

    ASSERT_EQ(solution.isPalindrome(s), result);
}

#endif
