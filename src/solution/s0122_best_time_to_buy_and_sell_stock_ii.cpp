/**
 * File              : s0122_best_time_to_buy_and_sell_stock_ii.cpp
 * Project           : leetcode-cpp
 * Author            : Wei Tan <tanwei.winterreise@gmail.com>
 * Date              : 2026-12-30 10:39:45
 * Last Modified Date: 2026-12-30 19:59:52
 * Last Modified By  : Wei Tan <tanwei.winterreise@gmail.com>
 */

/**
 * [0122] Best Time to Buy and Sell Stock II
 *
 * You are given an integer array prices where prices[i] is the price of a given
 * stock on the i^th day.
 *
 * On each day, you may decide to buy and/or sell the stock. You can only hold
 * at most one share of the stock at any time. However, you can sell and buy the
 * stock multiple times on the same day, ensuring you never hold more than one
 * share of the stock.
 *
 * Find and return the maximum profit you can achieve.
 *
 * Example 1:
 *
 * Input: prices = [7,1,5,3,6,4]
 * Output: 7
 * Explanation: Buy on day 2 (price = 1) and sell on day 3 (price = 5), profit =
 * 5-1 = 4.
 * Then buy on day 4 (price = 3) and sell on day 5 (price = 6), profit = 6-3 =
 * 3.
 * Total profit is 4 + 3 = 7.
 *
 * Example 2:
 *
 * Input: prices = [1,2,3,4,5]
 * Output: 4
 * Explanation: Buy on day 1 (price = 1) and sell on day 5 (price = 5), profit =
 * 5-1 = 4.
 * Total profit is 4.
 *
 * Example 3:
 *
 * Input: prices = [7,6,4,3,1]
 * Output: 0
 * Explanation: There is no way to make a positive profit, so we never buy the
 * stock to achieve the maximum profit of 0.
 *
 * Constraints:
 *
 *     1 <= prices.length <= 3 * 10^4
 *     0 <= prices[i] <= 10^4
 */

// problem: https://leetcode.com/problems/best-time-to-buy-and-sell-stock-ii/
// discuss: https://leetcode.com/problems/best-time-to-buy-and-sell-stock-ii/discuss/

#include <algorithm>
#include <vector>

using namespace std;

// submission codes start here

class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int max_profit = 0;

        for (size_t i = 1; i < prices.size(); ++i) {
            max_profit += max(0, prices[i] - prices[i - 1]);
        }

        return max_profit;
    }
};

// submission codes end

#if defined(ENABLE_GTEST)
#include <gtest/gtest.h>

TEST(Problem0122, Example1) {
    Solution solution;

    vector<int> prices = {7, 1, 5, 3, 6, 4};

    auto result = 7;

    ASSERT_EQ(solution.maxProfit(prices), result);
}

TEST(Problem0122, Example2) {
    Solution solution;

    vector<int> prices = {1, 2, 3, 4, 5};

    auto result = 4;

    ASSERT_EQ(solution.maxProfit(prices), result);
}

TEST(Problem0122, Example3) {
    Solution solution;

    vector<int> prices = {7, 6, 4, 3, 1};

    auto result = 0;

    ASSERT_EQ(solution.maxProfit(prices), result);
}

TEST(Problem0122, AdditionalCaseSingleDay) {
    Solution solution;

    vector<int> prices = {5};

    auto result = 0;

    ASSERT_EQ(solution.maxProfit(prices), result);
}

TEST(Problem0122, AdditionalCaseAllEqual) {
    Solution solution;

    vector<int> prices = {3, 3, 3, 3};

    auto result = 0;

    ASSERT_EQ(solution.maxProfit(prices), result);
}

TEST(Problem0122, AdditionalCaseZeroPrices) {
    Solution solution;

    vector<int> prices = {0, 0, 10'000, 0, 10'000};

    auto result = 20'000;

    ASSERT_EQ(solution.maxProfit(prices), result);
}

#endif
