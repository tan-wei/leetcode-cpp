/**
 * File              : s0123_best_time_to_buy_and_sell_stock_iii.cpp
 * Project           : leetcode-cpp
 * Author            : Wei Tan <tanwei.winterreise@gmail.com>
 * Date              : 2026-12-31 15:28:27
 * Last Modified Date: 2026-12-31 17:06:53
 * Last Modified By  : Wei Tan <tanwei.winterreise@gmail.com>
 */

/**
 * [0123] Best Time to Buy and Sell Stock III
 *
 * You are given an array prices where prices[i] is the price of a given stock
 * on the i^th day.
 *
 * Find the maximum profit you can achieve. You may complete at most two
 * transactions.
 *
 * Note: You may not engage in multiple transactions simultaneously (i.e., you
 * must sell the stock before you buy again).
 *
 * Example 1:
 *
 * Input: prices = [3,3,5,0,0,3,1,4]
 * Output: 6
 * Explanation: Buy on day 4 (price = 0) and sell on day 6 (price = 3), profit =
 * 3-0 = 3.
 * Then buy on day 7 (price = 1) and sell on day 8 (price = 4), profit = 4-1 =
 * 3.
 *
 * Example 2:
 *
 * Input: prices = [1,2,3,4,5]
 * Output: 4
 * Explanation: Buy on day 1 (price = 1) and sell on day 5 (price = 5), profit =
 * 5-1 = 4.
 * Note that you cannot buy on day 1, buy on day 2 and sell them later, as you
 * are engaging multiple transactions at the same time. You must sell before
 * buying again.
 *
 * Example 3:
 *
 * Input: prices = [7,6,4,3,1]
 * Output: 0
 * Explanation: In this case, no transaction is done, i.e. max profit = 0.
 *
 * Constraints:
 *
 *     1 <= prices.length <= 10^5
 *     0 <= prices[i] <= 10^5
 */

// problem: https://leetcode.com/problems/best-time-to-buy-and-sell-stock-iii/
// discuss: https://leetcode.com/problems/best-time-to-buy-and-sell-stock-iii/discuss/

#include <algorithm>
#include <limits>
#include <vector>

using namespace std;

// submission codes start here

class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int sell1 = 0;
        int sell2 = 0;
        int buy1 = numeric_limits<int>::min();
        int buy2 = numeric_limits<int>::min();

        for (int i = 0; i < prices.size(); i++) {
            buy1 = max(buy1, -prices[i]);
            sell1 = max(sell1, buy1 + prices[i]);
            buy2 = max(buy2, sell1 - prices[i]);
            sell2 = max(sell2, buy2 + prices[i]);
        }

        return sell2;
    }
};

// submission codes end

#if defined(ENABLE_GTEST)
#include <gtest/gtest.h>

TEST(Problem0123, Example1) {
    Solution solution;

    vector<int> prices = {3, 3, 5, 0, 0, 3, 1, 4};

    auto result = 6;

    ASSERT_EQ(solution.maxProfit(prices), result);
}

TEST(Problem0123, Example2) {
    Solution solution;

    vector<int> prices = {1, 2, 3, 4, 5};

    auto result = 4;

    ASSERT_EQ(solution.maxProfit(prices), result);
}

TEST(Problem0123, Example3) {
    Solution solution;

    vector<int> prices = {7, 6, 4, 3, 1};

    auto result = 0;

    ASSERT_EQ(solution.maxProfit(prices), result);
}

TEST(Problem0123, AdditionalCaseEmptyPrices) {
    Solution solution;

    vector<int> prices = {};

    auto result = 0;

    ASSERT_EQ(solution.maxProfit(prices), result);
}

TEST(Problem0123, AdditionalCaseSingleDay) {
    Solution solution;

    vector<int> prices = {5};

    auto result = 0;

    ASSERT_EQ(solution.maxProfit(prices), result);
}

TEST(Problem0123, AdditionalCaseZeroPriceBoundary) {
    Solution solution;

    vector<int> prices = {0, 5, 0, 5};

    auto result = 10;

    ASSERT_EQ(solution.maxProfit(prices), result);
}

TEST(Problem0123, AdditionalCaseAllEqualPrices) {
    Solution solution;

    vector<int> prices = {4, 4, 4, 4};

    auto result = 0;

    ASSERT_EQ(solution.maxProfit(prices), result);
}

TEST(Problem0123, AdditionalCaseOverlappingTwoTransactions) {
    Solution solution;

    vector<int> prices = {1, 2, 4, 2, 5, 7, 2, 4, 9, 0};

    auto result = 13;

    ASSERT_EQ(solution.maxProfit(prices), result);
}

TEST(Problem0123, AdditionalCaseMaxPriceBoundary) {
    Solution solution;

    vector<int> prices = {0, 100'000, 0, 100'000};

    auto result = 200'000;

    ASSERT_EQ(solution.maxProfit(prices), result);
}

#endif
