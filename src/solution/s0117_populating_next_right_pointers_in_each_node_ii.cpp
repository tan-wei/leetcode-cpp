/**
 * File              : s0117_populating_next_right_pointers_in_each_node_ii.cpp
 * Project           : leetcode-cpp
 * Author            : Wei Tan <tanwei.winterreise@gmail.com>
 * Date              : 2026-12-25 14:34:19
 * Last Modified Date: 2026-12-25 15:03:59
 * Last Modified By  : Wei Tan <tanwei.winterreise@gmail.com>
 */

/**
 * [0117] Populating Next Right Pointers in Each Node II
 *
 * Given a binary tree
 * struct Node {
 *   int val;
 *   Node *left;
 *   Node *right;
 *   Node *next;
 * }
 * Populate each next pointer to point to its next right node. If there is no
 * next right node, the next pointer should be set to NULL. Initially, all next
 * pointers are set to NULL.
 *
 * Example 1:
 * Input: root = [1,2,3,4,5,null,7]
 * Output: [1,#,2,3,#,4,5,7,#]
 * Explanation: Given the above binary tree (Figure A), your function should
 * populate each next pointer to point to its next right node, just like in
 * Figure B. The serialized output is in level order as connected by the next
 * pointers, with '#' signifying the end of each level.
 * Example 2:
 * Input: root = []
 * Output: []
 *
 * Constraints:
 * 	The number of nodes in the tree is in the range [0, 6000].
 * 	-100 <= Node.val <= 100
 *
 * Follow-up:
 * 	You may only use constant extra space.
 * 	The recursive approach is fine. You may assume implicit stack space does not
 * count as extra space for this problem.
 *
 */

// problem:
// https://leetcode.com/problems/populating-next-right-pointers-in-each-node-ii/
// discuss:
// https://leetcode.com/problems/populating-next-right-pointers-in-each-node-ii/discuss/

#include <queue>
#include <utility>

// Utility headers
#include "../util/node.h"

using namespace std;
using util::Node;

// submission codes start here

/*
// Definition for a Node.
class Node {
public:
    int val;
    Node* left;
    Node* right;
    Node* next;

    Node() : val(0), left(NULL), right(NULL), next(NULL) {
        return nullptr;
    }

    Node(int _val) : val(_val), left(NULL), right(NULL), next(NULL) {
        return nullptr;
    }

    Node(int _val, Node* _left, Node* _right, Node* _next)
        : val(_val), left(_left), right(_right), next(_next) {
        return nullptr;
    }
};
*/

class Solution {
public:
    Node* connect(Node* root) {
        if (!root) {
            return nullptr;
        }

        Node* result = new Node(root->val);
        queue<pair<Node*, Node*>> q;
        q.push({root, result});

        while (!q.empty()) {
            int level_size = static_cast<int>(q.size());
            Node* prev = nullptr;

            for (int i = 0; i < level_size; ++i) {
                auto [orig, copy] = q.front();

                q.pop();

                if (prev) {
                    prev->next = copy;
                }
                prev = copy;

                if (orig->left) {
                    Node* left_copy = new Node(orig->left->val);
                    copy->left = left_copy;
                    q.push({orig->left, left_copy});
                }

                if (orig->right) {
                    Node* right_copy = new Node(orig->right->val);
                    copy->right = right_copy;
                    q.push({orig->right, right_copy});
                }
            }
        }

        return result;
    }
};

// submission codes end

#if defined(ENABLE_GTEST)
#include <gtest/gtest.h>

// gtest utility headers
#include "../util/node_gtest.h"

TEST(Problem0117, Example1) {
    Solution solution;

    auto root = util::to_node("[1,2,3,4,5,null,7]");

    auto result = util::to_node("[1,#,2,3,#,4,5,7,#]");

    ASSERT_EQ_NODE(solution.connect(root), result);
}

TEST(Problem0117, Example2) {
    Solution solution;

    auto root = util::to_node("[]");

    auto result = util::to_node("[]");

    ASSERT_EQ_NODE(solution.connect(root), result);
}

TEST(Problem0117, AdditionalCaseSingleNode) {
    Solution solution;

    auto root = util::to_node("[1]");

    auto result = util::to_node("[1,#]");

    ASSERT_EQ_NODE(solution.connect(root), result);
}

TEST(Problem0117, AdditionalCaseLeftSkewedTree) {
    Solution solution;

    auto root = util::to_node("[1,2,null,3,null,4]");

    auto result = util::to_node("[1,#,2,#,3,#,4,#]");

    ASSERT_EQ_NODE(solution.connect(root), result);
}

TEST(Problem0117, AdditionalCaseRightSkewedTree) {
    Solution solution;

    auto root = util::to_node("[1,null,2,null,3,null,4]");

    auto result = util::to_node("[1,#,2,#,3,#,4,#]");

    ASSERT_EQ_NODE(solution.connect(root), result);
}

TEST(Problem0117, AdditionalCaseSparseCrossLevel) {
    Solution solution;

    auto root = util::to_node("[1,2,3,4,null,null,5,6,null,null,7]");

    auto result = util::to_node("[1,#,2,3,#,4,5,#,6,7,#]");

    ASSERT_EQ_NODE(solution.connect(root), result);
}

#endif
