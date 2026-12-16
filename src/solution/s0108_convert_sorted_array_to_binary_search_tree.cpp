/**
 * File              : s0108_convert_sorted_array_to_binary_search_tree.cpp
 * Project           : leetcode-cpp
 * Author            : Wei Tan <tanwei.winterreise@gmail.com>
 * Date              : 2026-12-16 10:10:17
 * Last Modified Date: 2026-12-16 19:06:47
 * Last Modified By  : Wei Tan <tanwei.winterreise@gmail.com>
 */

/**
 * [0108] Convert Sorted Array to Binary Search Tree
 *
 * Given an integer array nums where the elements are sorted in ascending order,
 * convert it to a height-balanced binary search tree.
 *
 * Example 1:
 * Input: nums = [-10,-3,0,5,9]
 * Output: [0,-3,9,-10,null,5]
 * Explanation: [0,-10,5,null,-3,null,9] is also accepted:
 * Example 2:
 * Input: nums = [1,3]
 * Output: [3,1]
 * Explanation: [1,null,3] and [3,1] are both height-balanced BSTs.
 *
 * Constraints:
 * 	1 <= nums.length <= 10^4
 * 	-10^4 <= nums[i] <= 10^4
 * 	nums is sorted in a strictly increasing order.
 *
 */

// problem:
// https://leetcode.com/problems/convert-sorted-array-to-binary-search-tree/
// discuss:
// https://leetcode.com/problems/convert-sorted-array-to-binary-search-tree/discuss/

#include <vector>

// Utility headers
#include "../util/tree.h"

using namespace std;
using util::TreeNode;

// submission codes start here

/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {
        return nullptr;
    }
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {
        return nullptr;
    }
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left),
 right(right) { return nullptr;
    }
 * };
 */
class Solution {
public:
    TreeNode* sortedArrayToBST(vector<int>& nums) {
        if (nums.size() == 0) {
            return nullptr;
        }

        if (nums.size() == 1) {
            return new TreeNode(nums[0]);
        }

        TreeNode* root = new TreeNode(nums[nums.size() / 2]);
        vector<int> left_tree_nums(
            nums.begin(), nums.begin() + nums.size() / 2);
        vector<int> right_tree_nums(
            nums.begin() + nums.size() / 2 + 1, nums.end());
        root->left = sortedArrayToBST(left_tree_nums);
        root->right = sortedArrayToBST(right_tree_nums);

        return root;
    }
};

// submission codes end

#if defined(ENABLE_GTEST)
#include <gtest/gtest.h>

// gtest utility headers
#include "../util/tree_gtest.h"

namespace {

bool isValidHeightBalancedBST(TreeNode* root, const vector<int>& expected) {
    vector<int> inorder;

    function<int(TreeNode*)> check = [&](TreeNode* node) -> int {
        if (!node) {
            return 0;
        }
        int left_height = check(node->left);
        if (left_height == -1) {
            return -1;
        }
        inorder.push_back(node->val);
        int right_height = check(node->right);
        if (right_height == -1 || abs(left_height - right_height) > 1) {
            return -1;
        }
        return max(left_height, right_height) + 1;
    };

    return check(root) != -1 && inorder == expected;
}

} // namespace

TEST(Problem0108, Example1) {
    Solution solution;

    vector<int> nums = {-10, -3, 0, 5, 9};

    auto root = solution.sortedArrayToBST(nums);

    ASSERT_TRUE(isValidHeightBalancedBST(root, nums));
}

TEST(Problem0108, Example2) {
    Solution solution;

    vector<int> nums = {1, 3};

    auto root = solution.sortedArrayToBST(nums);

    ASSERT_TRUE(isValidHeightBalancedBST(root, nums));
}

TEST(Problem0108, AdditionalCaseSingleElement) {
    Solution solution;

    vector<int> nums = {42};

    auto root = solution.sortedArrayToBST(nums);

    ASSERT_TRUE(isValidHeightBalancedBST(root, nums));
}

TEST(Problem0108, AdditionalCaseThreeElements) {
    Solution solution;

    vector<int> nums = {1, 2, 3};

    auto root = solution.sortedArrayToBST(nums);

    ASSERT_TRUE(isValidHeightBalancedBST(root, nums));
}

TEST(Problem0108, AdditionalCaseEvenLengthFourElements) {
    Solution solution;

    vector<int> nums = {1, 2, 3, 4};

    auto root = solution.sortedArrayToBST(nums);

    ASSERT_TRUE(isValidHeightBalancedBST(root, nums));
}

TEST(Problem0108, AdditionalCaseCompleteSevenElements) {
    Solution solution;

    vector<int> nums = {-5, -2, 0, 1, 4, 8, 12};

    auto root = solution.sortedArrayToBST(nums);

    ASSERT_TRUE(isValidHeightBalancedBST(root, nums));
}

TEST(Problem0108, AdditionalCaseNegativeAndBoundaryValues) {
    Solution solution;

    vector<int> nums = {-10'000, -5'000, -100, -1, 0, 1, 100, 5'000, 10'000};

    auto root = solution.sortedArrayToBST(nums);

    ASSERT_TRUE(isValidHeightBalancedBST(root, nums));
}

TEST(Problem0108, AdditionalCaseValidatorRejectsUnbalanced) {
    auto left_unbalanced = util::to_tree("[4,3,null,2,null,1]");
    auto right_unbalanced = util::to_tree("[1,null,2,null,3,null,4]");

    ASSERT_FALSE(isValidHeightBalancedBST(left_unbalanced, {1, 2, 3, 4}));
    ASSERT_FALSE(isValidHeightBalancedBST(right_unbalanced, {1, 2, 3, 4}));
}

#endif
