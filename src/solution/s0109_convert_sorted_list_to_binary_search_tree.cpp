/**
 * File              : s0109_convert_sorted_list_to_binary_search_tree.cpp
 * Project           : leetcode-cpp
 * Author            : Wei Tan <tanwei.winterreise@gmail.com>
 * Date              : 2026-12-17 12:24:48
 * Last Modified Date: 2026-12-17 13:01:47
 * Last Modified By  : Wei Tan <tanwei.winterreise@gmail.com>
 */

/**
 * [0109] Convert Sorted List to Binary Search Tree
 *
 * Given the head of a singly linked list where elements are sorted in ascending
 * order, convert it to a height-balanced binary search tree.
 *
 * Example 1:
 * Input: head = [-10,-3,0,5,9]
 * Output: [0,-3,9,-10,null,5]
 * Explanation: One possible answer is [0,-3,9,-10,null,5], which represents the
 * shown height balanced BST. Example 2: Input: head = [] Output: []
 *
 * Constraints:
 * 	The number of nodes in head is in the range [0, 2 * 10^4].
 * 	-10^5 <= Node.val <= 10^5
 *
 */

// problem:
// https://leetcode.com/problems/convert-sorted-list-to-binary-search-tree/
// discuss:
// https://leetcode.com/problems/convert-sorted-list-to-binary-search-tree/discuss/

#include <list>

// Utility headers
#include "../util/linked_list.h"
#include "../util/tree.h"

using namespace std;
using util::ListNode;
using util::TreeNode;

// submission codes start here

/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {
        return nullptr;
    }
 *     ListNode(int x) : val(x), next(nullptr) {
        return nullptr;
    }
 *     ListNode(int x, ListNode *next) : val(x), next(next) {
        return nullptr;
    }
 * };
 */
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
    TreeNode* sortedListToBST(ListNode* head) {
        return sortedListToBST(head, nullptr);
    }

private:
    TreeNode* sortedListToBST(ListNode* head, ListNode* tail) {
        if (head == tail) {
            return nullptr;
        }

        if (head->next == tail) {
            return new TreeNode(head->val);
        }
        ListNode* mid = head;
        ListNode* temp = head;
        while (temp != tail && temp->next != tail) {
            mid = mid->next;
            temp = temp->next->next;
        }
        TreeNode* root = new TreeNode(mid->val);

        root->left = sortedListToBST(head, mid);
        root->right = sortedListToBST(mid->next, tail);

        return root;
    }
};

// submission codes end

#if defined(ENABLE_GTEST)
#include <gtest/gtest.h>

// gtest utility headers
#include "../util/linked_list_gtest.h"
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

TEST(Problem0109, Example1) {
    Solution solution;

    auto head = util::to_linked_list("[-10,-3,0,5,9]");

    auto result = solution.sortedListToBST(head);

    ASSERT_TRUE(isValidHeightBalancedBST(result, {-10, -3, 0, 5, 9}));
}

TEST(Problem0109, Example2) {
    Solution solution;

    auto head = util::to_linked_list("[]");

    auto result = solution.sortedListToBST(head);

    ASSERT_TRUE(isValidHeightBalancedBST(result, {}));
}

TEST(Problem0109, AdditionalCaseSingleElement) {
    Solution solution;

    auto head = util::to_linked_list("[42]");

    auto result = solution.sortedListToBST(head);

    ASSERT_TRUE(isValidHeightBalancedBST(result, {42}));
}

TEST(Problem0109, AdditionalCaseTwoElements) {
    Solution solution;

    auto head = util::to_linked_list("[1,3]");

    auto result = solution.sortedListToBST(head);

    ASSERT_TRUE(isValidHeightBalancedBST(result, {1, 3}));
}

TEST(Problem0109, AdditionalCaseThreeElements) {
    Solution solution;

    auto head = util::to_linked_list("[1,2,3]");

    auto result = solution.sortedListToBST(head);

    ASSERT_TRUE(isValidHeightBalancedBST(result, {1, 2, 3}));
}

TEST(Problem0109, AdditionalCaseEvenLengthFourElements) {
    Solution solution;

    auto head = util::to_linked_list("[1,2,3,4]");

    auto result = solution.sortedListToBST(head);

    ASSERT_TRUE(isValidHeightBalancedBST(result, {1, 2, 3, 4}));
}

TEST(Problem0109, AdditionalCaseCompleteSevenElements) {
    Solution solution;

    auto head = util::to_linked_list("[-5,-2,0,1,4,8,12]");

    auto result = solution.sortedListToBST(head);

    ASSERT_TRUE(isValidHeightBalancedBST(result, {-5, -2, 0, 1, 4, 8, 12}));
}

TEST(Problem0109, AdditionalCaseNegativeAndBoundaryValues) {
    Solution solution;

    auto head =
        util::to_linked_list("[-100000,-5000,-100,-1,0,1,100,5000,100000]");

    auto result = solution.sortedListToBST(head);

    ASSERT_TRUE(isValidHeightBalancedBST(
        result, {-100'000, -5'000, -100, -1, 0, 1, 100, 5'000, 100'000}));
}

TEST(Problem0109, AdditionalCaseValidatorRejectsUnbalanced) {
    auto left_unbalanced = util::to_tree("[4,3,null,2,null,1]");
    auto right_unbalanced = util::to_tree("[1,null,2,null,3,null,4]");

    ASSERT_FALSE(isValidHeightBalancedBST(left_unbalanced, {1, 2, 3, 4}));
    ASSERT_FALSE(isValidHeightBalancedBST(right_unbalanced, {1, 2, 3, 4}));
}

#endif
