/**
 * File              : s0097_interleaving_string.cpp
 * Project           : leetcode-cpp
 * Author            : Wei Tan <tanwei.winterreise@gmail.com>
 * Date              : 2026-12-05 12:15:03
 * Last Modified Date: 2026-12-08 13:02:26
 * Last Modified By  : Wei Tan <tanwei.winterreise@gmail.com>
 */

/**
 * [0097] Interleaving String
 *
 * Given strings s1, s2, and s3, find whether s3 is formed by an interleaving of
 * s1 and s2. An interleaving of two strings s and t is a configuration where s
 * and t are divided into n and m substrings respectively, such that: s = s1 +
 * s2 + ... + sn t = t1 + t2 + ... + tm |n - m| <= 1 The interleaving is s1 + t1
 * + s2 + t2 + s3 + t3 + ... or t1 + s1 + t2 + s2 + t3 + s3 + ... Note: a + b is
 * the concatenation of strings a and b.
 *
 * Example 1:
 * Input: s1 = "aabcc", s2 = "dbbca", s3 = "aadbbcbcac"
 * Output: true
 * Explanation: One way to obtain s3 is:
 * Split s1 into s1 = "aa" + "bc" + "c", and s2 into s2 = "dbbc" + "a".
 * Interleaving the two splits, we get "aa" + "dbbc" + "bc" + "a" + "c" =
 * "aadbbcbcac". Since s3 can be obtained by interleaving s1 and s2, we return
 * true.
 * Example 2:
 * Input: s1 = "aabcc", s2 = "dbbca", s3 = "aadbbbaccc"
 * Output: false
 * Explanation: Notice how it is impossible to interleave s2 with any
 * other string to obtain s3.
 * Example 3:
 * Input: s1 = "", s2 = "", s3 = ""
 * Output: true
 *
 * Constraints:
 * 	0 <= s1.length, s2.length <= 100
 * 	0 <= s3.length <= 200
 * 	s1, s2, and s3 consist of lowercase English letters.
 *
 * Follow up: Could you solve it using only O(s2.length) additional memory
 * space?
 *
 */

// problem: https://leetcode.com/problems/interleaving-string/
// discuss: https://leetcode.com/problems/interleaving-string/discuss/

#include <string>
#include <vector>

using namespace std;

// submission codes start here

class Solution {
public:
    // cppcheck-suppress passedByValue
    bool isInterleave(string s1, string s2, string s3) {
        int l1 = s1.length();
        int l2 = s2.length();
        int l3 = s3.length();

        if (l1 + l2 != l3) {
            return false;
        }

        vector<vector<int>> notebook(l1 + 1, vector<int>(l2 + 1, -1));

        return isInterleave(s1, s2, s3, 0, 0, notebook);
    }

private:
    bool isInterleave(const string& s1, const string& s2, const string& s3,
                      int i, int j, vector<vector<int>>& notebook) {
        if (notebook[i][j] != -1) {
            return notebook[i][j];
        }

        if (i == s1.length()) {
            notebook[i][j] = (s2.substr(j) == s3.substr(i + j));
            return notebook[i][j];
        }

        if (j == s2.length()) {
            notebook[i][j] = (s1.substr(i) == s3.substr(i + j));
            return notebook[i][j];
        }

        if (s1[i] == s3[i + j] && s2[j] == s3[i + j]) {
            if (isInterleave(s1, s2, s3, i + 1, j, notebook)) {
                notebook[i][j] = 1;
                return true;
            }

            if (isInterleave(s1, s2, s3, i, j + 1, notebook)) {
                notebook[i][j] = 1;
                return true;
            }

        } else if (s1[i] == s3[i + j]) {
            if (isInterleave(s1, s2, s3, i + 1, j, notebook)) {
                notebook[i][j] = 1;
                return true;
            }
        } else if (s2[j] == s3[i + j]) {
            if (isInterleave(s1, s2, s3, i, j + 1, notebook)) {
                notebook[i][j] = 1;
                return true;
            }
        }

        notebook[i][j] = 0;
        return false;
    }
};

// submission codes end

#if defined(ENABLE_GTEST)
#include <gtest/gtest.h>

TEST(Problem0097, Example1) {
    Solution solution;

    auto s1 = "aabcc"s;
    auto s2 = "dbbca"s;
    auto s3 = "aadbbcbcac"s;

    auto result = true;

    ASSERT_EQ(solution.isInterleave(s1, s2, s3), result);
}

TEST(Problem0097, Example2) {
    Solution solution;

    auto s1 = "aabcc"s;
    auto s2 = "bdbca"s;
    auto s3 = "aadbbbaccc"s;

    auto result = false;

    ASSERT_EQ(solution.isInterleave(s1, s2, s3), result);
}

TEST(Problem0097, Example3) {
    Solution solution;

    auto s1 = ""s;
    auto s2 = ""s;
    auto s3 = ""s;

    auto result = true;

    ASSERT_EQ(solution.isInterleave(s1, s2, s3), result);
}

TEST(Problem0097, AdditionalCaseS1EmptyOnlyS2) {
    Solution solution;

    auto s1 = ""s;
    auto s2 = "abc"s;
    auto s3 = "abc"s;

    auto result = true;

    ASSERT_EQ(solution.isInterleave(s1, s2, s3), result);
}

TEST(Problem0097, AdditionalCaseS2EmptyOnlyS1) {
    Solution solution;

    auto s1 = "abc"s;
    auto s2 = ""s;
    auto s3 = "abc"s;

    auto result = true;

    ASSERT_EQ(solution.isInterleave(s1, s2, s3), result);
}

TEST(Problem0097, AdditionalCaseLengthMismatch) {
    Solution solution;

    auto s1 = "a"s;
    auto s2 = "b"s;
    auto s3 = "abc"s;

    auto result = false;

    ASSERT_EQ(solution.isInterleave(s1, s2, s3), result);
}

TEST(Problem0097, AdditionalCaseSimpleAlternatingTrue) {
    Solution solution;

    auto s1 = "ab"s;
    auto s2 = "cd"s;
    auto s3 = "acbd"s;

    auto result = true;

    ASSERT_EQ(solution.isInterleave(s1, s2, s3), result);
}

TEST(Problem0097, AdditionalCaseSimpleAlternatingFalse) {
    Solution solution;

    auto s1 = "ab"s;
    auto s2 = "cd"s;
    auto s3 = "acdbx"s;

    auto result = false;

    ASSERT_EQ(solution.isInterleave(s1, s2, s3), result);
}

TEST(Problem0097, AdditionalCaseSameCharBranchChoice) {
    Solution solution;

    auto s1 = "aa"s;
    auto s2 = "aa"s;
    auto s3 = "aaaa"s;

    auto result = true;

    ASSERT_EQ(solution.isInterleave(s1, s2, s3), result);
}

TEST(Problem0097, AdditionalCaseOneCharEachMatch) {
    Solution solution;

    auto s1 = "a"s;
    auto s2 = "b"s;
    auto s3 = "ab"s;

    auto result = true;

    ASSERT_EQ(solution.isInterleave(s1, s2, s3), result);
}

TEST(Problem0097, AdditionalCaseOneCharEachMismatch) {
    Solution solution;

    auto s1 = "a"s;
    auto s2 = "b"s;
    auto s3 = "ba"s;

    auto result = true;

    ASSERT_EQ(solution.isInterleave(s1, s2, s3), result);
}

TEST(Problem0097, AdditionalCaseLeadingConflictSameCharButWrongPath) {
    Solution solution;

    auto s1 = "ab"s;
    auto s2 = "ac"s;
    auto s3 = "aabc"s;

    auto result = true;

    ASSERT_EQ(solution.isInterleave(s1, s2, s3), result);
}

TEST(Problem0097, AdditionalCaseDualMatchPickSecondPath) {
    Solution solution;

    auto s1 = "aac"s;
    auto s2 = "ab"s;
    auto s3 = "aaabc"s;

    auto result = true;

    ASSERT_EQ(solution.isInterleave(s1, s2, s3), result);
}

TEST(Problem0097, AdditionalCaseDualMatchNoValidPath) {
    Solution solution;

    auto s1 = "ab"s;
    auto s2 = "ac"s;
    auto s3 = "aabx"s;

    auto result = false;

    ASSERT_EQ(solution.isInterleave(s1, s2, s3), result);
}

TEST(Problem0097, AdditionalCaseLengthOkButCharMismatch) {
    Solution solution;

    auto s1 = "abc"s;
    auto s2 = "def"s;
    auto s3 = "abcedf"s;

    auto result = false;

    ASSERT_EQ(solution.isInterleave(s1, s2, s3), result);
}

#endif
