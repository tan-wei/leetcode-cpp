/**
 * File              : s0092_reverse_linked_list_ii.cpp
 * Project           : leetcode-cpp
 * Author            : Wei Tan <tanwei.winterreise@gmail.com>
 * Date              : 2026-11-30 19:50:50
 * Last Modified Date: 2026-11-30 21:38:18
 * Last Modified By  : Wei Tan <tanwei.winterreise@gmail.com>
 */

/**
 * [0092] Reverse Linked List II
 *
 * Given the head of a singly linked list and two integers left and right where
 * left <= right, reverse the nodes of the list from position left to position
 * right, and return the reversed list.
 *
 * Example 1:
 * Input: head = [1,2,3,4,5], left = 2, right = 4
 * Output: [1,4,3,2,5]
 * Example 2:
 * Input: head = [5], left = 1, right = 1
 * Output: [5]
 *
 * Constraints:
 * 	The number of nodes in the list is n.
 * 	1 <= n <= 500
 * 	-500 <= Node.val <= 500
 * 	1 <= left <= right <= n
 *
 * Follow up: Could you do it in one pass?
 */

// problem: https://leetcode.com/problems/reverse-linked-list-ii/
// discuss: https://leetcode.com/problems/reverse-linked-list-ii/discuss/

#include <list>

// Utility headers
#include "../util/linked_list.h"

using namespace std;
using util::ListNode;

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
class Solution {
public:
    ListNode* reverseBetween(ListNode* head, int left, int right) {
        if (left == right) {
            // do not change anything
            return head;
        }

        ListNode dummy(0);
        dummy.next = head;
        ListNode* cur = head;
        ListNode* node_m_1 = &dummy;

        // find the m-th node
        while (--left) {
            if (left == 1) {
                node_m_1 = cur;
            }
            // should check cur valid here, but assume m is valid here
            cur = cur->next;
            --right;
        }
        ListNode* node_m = cur;
        ListNode* former_node = cur;
        cur = cur->next;
        --right;

        while (--right) {
            ListNode* next_node = cur->next;
            cur->next = former_node;
            former_node = cur;
            cur = next_node;
        }

        ListNode* node_n = cur;
        node_m_1->next = node_n;
        node_m->next = cur->next;
        node_n->next = former_node;

        return dummy.next;
    }
};

// submission codes end

#if defined(ENABLE_GTEST)
#include <gtest/gtest.h>

// gtest utility headers
#include "../util/linked_list_gtest.h"

TEST(Problem0092, Example1) {
    Solution solution;

    auto head = util::to_linked_list("[1,2,3,4,5]");
    auto left = 2;
    auto right = 4;

    auto result = util::to_linked_list("[1,4,3,2,5]");

    EXPECT_EQ_LINKED_LIST(solution.reverseBetween(head, left, right), result);
}

TEST(Problem0092, Example2) {
    Solution solution;

    auto head = util::to_linked_list("[5]");
    auto left = 1;
    auto right = 1;

    auto result = util::to_linked_list("[5]");

    EXPECT_EQ_LINKED_LIST(solution.reverseBetween(head, left, right), result);
}

TEST(Problem0092, AdditionalCaseReverseEntireList) {
    Solution solution;

    auto head = util::to_linked_list("[1,2,3,4]");
    auto left = 1;
    auto right = 4;

    auto result = util::to_linked_list("[4,3,2,1]");

    EXPECT_EQ_LINKED_LIST(solution.reverseBetween(head, left, right), result);
}

TEST(Problem0092, AdditionalCaseReverseAdjacentFromHead) {
    Solution solution;

    auto head = util::to_linked_list("[1,2,3]");
    auto left = 1;
    auto right = 2;

    auto result = util::to_linked_list("[2,1,3]");

    EXPECT_EQ_LINKED_LIST(solution.reverseBetween(head, left, right), result);
}

TEST(Problem0092, AdditionalCaseReverseAdjacentInMiddle) {
    Solution solution;

    auto head = util::to_linked_list("[1,2,3,4]");
    auto left = 2;
    auto right = 3;

    auto result = util::to_linked_list("[1,3,2,4]");

    EXPECT_EQ_LINKED_LIST(solution.reverseBetween(head, left, right), result);
}

TEST(Problem0092, AdditionalCaseEqualLeftRightGreaterThanOne) {
    Solution solution;

    auto head = util::to_linked_list("[1,2,3]");
    auto left = 2;
    auto right = 2;

    auto result = util::to_linked_list("[1,2,3]");

    EXPECT_EQ_LINKED_LIST(solution.reverseBetween(head, left, right), result);
}

TEST(Problem0092, AdditionalCaseReverseFromThirdToFifth) {
    Solution solution;

    auto head = util::to_linked_list("[1,2,3,4,5]");
    auto left = 3;
    auto right = 5;

    auto result = util::to_linked_list("[1,2,5,4,3]");

    EXPECT_EQ_LINKED_LIST(solution.reverseBetween(head, left, right), result);
}

#endif
