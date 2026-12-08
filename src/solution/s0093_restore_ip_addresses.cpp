/**
 * File              : s0093_restore_ip_addresses.cpp
 * Project           : leetcode-cpp
 * Author            : Wei Tan <tanwei.winterreise@gmail.com>
 * Date              : 2026-12-01 23:32:51
 * Last Modified Date: 2026-12-08 13:19:38
 * Last Modified By  : Wei Tan <tanwei.winterreise@gmail.com>
 */

/**
 * [0093] Restore IP Addresses
 *
 * A valid IP address consists of exactly four integers separated by single
 * dots. Each integer is between 0 and 255 (inclusive) and cannot have leading
 * zeros. For example, "0.1.2.201" and "192.168.1.1" are valid IP addresses, but
 * "0.011.255.245", "192.168.1.312" and "192.168@1.1" are invalid IP addresses.
 * Given a string s containing only digits, return all possible valid IP
 * addresses that can be formed by inserting dots into s. You are not allowed to
 * reorder or remove any digits in s. You may return the valid IP addresses in
 * any order.
 *
 * Example 1:
 * Input: s = "25525511135"
 * Output: ["255.255.11.135","255.255.111.35"]
 * Example 2:
 * Input: s = "0000"
 * Output: ["0.0.0.0"]
 * Example 3:
 * Input: s = "101023"
 * Output: ["1.0.10.23","1.0.102.3","10.1.0.23","10.10.2.3","101.0.2.3"]
 *
 * Constraints:
 * 	1 <= s.length <= 20
 * 	s consists of digits only.
 *
 */

// problem: https://leetcode.com/problems/restore-ip-addresses/
// discuss: https://leetcode.com/problems/restore-ip-addresses/discuss/

#include <algorithm>
#include <string>
#include <vector>

using namespace std;

// submission codes start here

class Solution {
public:
    // cppcheck-suppress passedByValue
    vector<string> restoreIpAddresses(string s) {
        vector<string> results;
        const char* ptr = s.c_str();
        const int len = s.length();
        if (len == 12) {
            if (check(ptr, 3) &&
                check(ptr + 3, 3) &&
                check(ptr + 6, 3) &&
                check(ptr + 9, 3)) {
                s.insert(9, 1, '.');
                s.insert(6, 1, '.');
                s.insert(3, 1, '.');
                results.push_back(s);
            }
            return results;
        }
        if (len < 4 || len > 12) {
            return results;
        }

        int pos = 0;
        for (int n1 = max(1, len - 9); n1 < 4 && n1 < len - 2; ++n1) {
            if (check(ptr, n1)) {
                pos += n1;
                for (int n2 = max(1, len - 6 - pos);
                     n2 < 4 && n2 < len - pos - 1; ++n2) {
                    if (check(ptr + pos, n2)) {
                        pos += n2;
                        for (int n3 = max(1, len - 3 - pos);
                             n3 < 4 && n3 < len - pos; ++n3) {
                            if (check(ptr + pos, n3) &&
                                check(ptr + pos + n3, len - pos - n3)) {
                                s.insert(pos + n3, 1, '.');
                                s.insert(pos, 1, '.');
                                s.insert(pos - n2, 1, '.');
                                results.push_back(s);
                                s.erase(pos - n2, 1);
                                s.erase(pos, 1);
                                s.erase(pos + n3, 1);
                            }
                        }
                        pos -= n2;
                    }
                }
                pos -= n1;
            }
        }
        return results;
    }

private:
    bool check(const char* str, int n) {
        if (*str == '0' && n > 1) {
            return false;
        }
        if (n < 3) {
            return true;
        }
        if (*str > '2') {
            return false;
        }
        if (*str == '1') {
            return true;
        }
        int result = (str[1] - '0') * 10 + str[2] - '0';
        return result < 56;
    }
};

// submission codes end

#if defined(ENABLE_GTEST)
#include <gmock/gmock-matchers.h>
#include <gtest/gtest.h>

TEST(Problem0093, Example1) {
    Solution solution;

    auto s = "25525511135"s;

    vector<string> result = {"255.255.11.135", "255.255.111.35"};

    ASSERT_THAT(solution.restoreIpAddresses(s),
                ::testing::UnorderedElementsAreArray(result));
}

TEST(Problem0093, Example2) {
    Solution solution;

    auto s = "0000"s;

    vector<string> result = {"0.0.0.0"};

    ASSERT_THAT(solution.restoreIpAddresses(s),
                ::testing::UnorderedElementsAreArray(result));
}

TEST(Problem0093, Example3) {
    Solution solution;

    auto s = "101023"s;

    vector<string> result = {
        "1.0.10.23", "1.0.102.3", "10.1.0.23", "10.10.2.3", "101.0.2.3"};

    ASSERT_THAT(solution.restoreIpAddresses(s),
                ::testing::UnorderedElementsAreArray(result));
}

TEST(Problem0093, AdditionalCaseTooShort) {
    Solution solution;

    auto s = "123"s;

    vector<string> result = {};

    ASSERT_THAT(solution.restoreIpAddresses(s),
                ::testing::UnorderedElementsAreArray(result));
}

TEST(Problem0093, AdditionalCaseTooLong) {
    Solution solution;

    auto s = "1111111111111"s;

    vector<string> result = {};

    ASSERT_THAT(solution.restoreIpAddresses(s),
                ::testing::UnorderedElementsAreArray(result));
}

TEST(Problem0093, AdditionalCaseLengthTwelveValid) {
    Solution solution;

    auto s = "255255255255"s;

    vector<string> result = {"255.255.255.255"};

    ASSERT_THAT(solution.restoreIpAddresses(s),
                ::testing::UnorderedElementsAreArray(result));
}

TEST(Problem0093, AdditionalCaseLengthTwelveInvalid) {
    Solution solution;

    auto s = "256255255255"s;

    vector<string> result = {};

    ASSERT_THAT(solution.restoreIpAddresses(s),
                ::testing::UnorderedElementsAreArray(result));
}

TEST(Problem0093, AdditionalCaseThreeDigitBranches) {
    Solution solution;

    auto s = "192168111"s;

    vector<string> result = {
        "1.92.168.111", "19.2.168.111", "19.21.68.111", "19.216.8.111",
        "19.216.81.11", "192.1.68.111", "192.16.8.111", "192.16.81.11",
        "192.168.1.11", "192.168.11.1"};

    ASSERT_THAT(solution.restoreIpAddresses(s),
                ::testing::UnorderedElementsAreArray(result));
}

TEST(Problem0093, AdditionalCaseLeadingDigitOverTwoAndOver255) {
    Solution solution;

    auto s = "999256"s;

    vector<string> result = {"9.9.92.56", "9.99.2.56", "9.99.25.6",
                             "99.9.2.56", "99.9.25.6", "99.92.5.6"};

    ASSERT_THAT(solution.restoreIpAddresses(s),
                ::testing::UnorderedElementsAreArray(result));
}

TEST(Problem0093, AdditionalCaseLeadingZeroInvalid) {
    Solution solution;

    auto s = "010010"s;

    vector<string> result = {"0.10.0.10", "0.100.1.0"};

    ASSERT_THAT(solution.restoreIpAddresses(s),
                ::testing::UnorderedElementsAreArray(result));
}

#endif
