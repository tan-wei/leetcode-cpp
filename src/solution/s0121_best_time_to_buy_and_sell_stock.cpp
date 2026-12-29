/**
 * File              : s0121_best_time_to_buy_and_sell_stock.cpp
 * Project           : leetcode-cpp
 * Author            : Wei Tan <tanwei.winterreise@gmail.com>
 * Date              : 2026-12-29 18:55:36
 * Last Modified Date: 2026-12-29 19:32:32
 * Last Modified By  : Wei Tan <tanwei.winterreise@gmail.com>
 */

/**
 * [0121] Best Time to Buy and Sell Stock
 *
 * You are given an array prices where prices[i] is the price of a given stock
 * on the i^th day.
 *
 * You want to maximize your profit by choosing a single day to buy one stock
 * and choosing a different day in the future to sell that stock.
 *
 * Return the maximum profit you can achieve from this transaction. If you
 * cannot achieve any profit, return 0.
 *
 * Example 1:
 *
 * Input: prices = [7,1,5,3,6,4]
 * Output: 5
 * Explanation: Buy on day 2 (price = 1) and sell on day 5 (price = 6), profit =
 * 6-1 = 5.
 * Note that buying on day 2 and selling on day 1 is not allowed because you
 * must buy before you sell.
 *
 * Example 2:
 *
 * Input: prices = [7,6,4,3,1]
 * Output: 0
 * Explanation: In this case, no transactions are done and the max profit = 0.
 *
 * Constraints:
 *
 *     1 <= prices.length <= 10^5
 *     0 <= prices[i] <= 10^4
 */

// problem: https://leetcode.com/problems/best-time-to-buy-and-sell-stock/
// discuss: https://leetcode.com/problems/best-time-to-buy-and-sell-stock/discuss/

#include <algorithm>
#include <vector>

using namespace std;

// submission codes start here

class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int min_price = prices.front();
        int max_profit = 0;

        for (int price : prices) {
            min_price = min(min_price, price);
            max_profit = max(max_profit, price - min_price);
        }

        return max_profit;
    }
};

// submission codes end

#if defined(ENABLE_GTEST)
#include <gtest/gtest.h>

TEST(Problem0121, Example1) {
    Solution solution;

    vector<int> prices = {7, 1, 5, 3, 6, 4};

    auto result = 5;

    ASSERT_EQ(solution.maxProfit(prices), result);
}

TEST(Problem0121, Example2) {
    Solution solution;

    vector<int> prices = {7, 6, 4, 3, 1};

    auto result = 0;

    ASSERT_EQ(solution.maxProfit(prices), result);
}

TEST(Problem0121, AdditionalCaseSingleDay) {
    Solution solution;

    vector<int> prices = {5};

    auto result = 0;

    ASSERT_EQ(solution.maxProfit(prices), result);
}

TEST(Problem0121, AdditionalCaseAllEqual) {
    Solution solution;

    vector<int> prices = {3, 3, 3, 3};

    auto result = 0;

    ASSERT_EQ(solution.maxProfit(prices), result);
}

TEST(Problem0121, AdditionalCaseMonotonicIncreasing) {
    Solution solution;

    vector<int> prices = {1, 2, 3, 4, 5};

    auto result = 4;

    ASSERT_EQ(solution.maxProfit(prices), result);
}

TEST(Problem0121, AdditionalCaseZeroPrices) {
    Solution solution;

    vector<int> prices = {0, 0, 10'000};

    auto result = 10'000;

    ASSERT_EQ(solution.maxProfit(prices), result);
}

#endif
