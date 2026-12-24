/**
 * File              : s0116_populating_next_right_pointers_in_each_node.cpp
 * Project           : leetcode-cpp
 * Author            : Wei Tan <tanwei.winterreise@gmail.com>
 * Date              : 2026-12-24 14:00:14
 * Last Modified Date: 2026-12-24 18:28:47
 * Last Modified By  : Wei Tan <tanwei.winterreise@gmail.com>
 */

/**
 * [0116] Populating Next Right Pointers in Each Node
 *
 * You are given a perfect binary tree where all leaves are on the same level,
 * and every parent has two children. The binary tree has the following
 * definition: struct Node { int val; Node *left; Node *right; Node *next;
 * }
 * Populate each next pointer to point to its next right node. If there is no
 * next right node, the next pointer should be set to NULL. Initially, all next
 * pointers are set to NULL.
 *
 * Example 1:
 * Input: root = [1,2,3,4,5,6,7]
 * Output: [1,#,2,3,#,4,5,6,7,#]
 * Explanation: Given the above perfect binary tree (Figure A), your function
 * should populate each next pointer to point to its next right node, just like
 * in Figure B. The serialized output is in level order as connected by the next
 * pointers, with '#' signifying the end of each level. Example 2: Input: root =
 * [] Output: []
 *
 * Constraints:
 * 	The number of nodes in the tree is in the range [0, 2^12 - 1].
 * 	-1000 <= Node.val <= 1000
 *
 * Follow-up:
 * 	You may only use constant extra space.
 * 	The recursive approach is fine. You may assume implicit stack space does not
 * count as extra space for this problem.
 *
 */

// problem:
// https://leetcode.com/problems/populating-next-right-pointers-in-each-node/
// discuss:
// https://leetcode.com/problems/populating-next-right-pointers-in-each-node/discuss/

#include <iostream>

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

TEST(Problem0116, Example1) {
    Solution solution;

    auto root = util::to_node("[1,2,3,4,5,6,7]");

    auto result = util::to_node("[1,#,2,3,#,4,5,6,7,#]");

    ASSERT_EQ_NODE(solution.connect(root), result);
}

TEST(Problem0116, Example2) {
    Solution solution;

    auto root = util::to_node("[]");

    auto result = util::to_node("[]");

    ASSERT_EQ_NODE(solution.connect(root), result);
}

TEST(Problem0116, AdditionalCaseSingleNode) {
    Solution solution;

    auto root = util::to_node("[1]");

    auto result = util::to_node("[1,#]");

    ASSERT_EQ_NODE(solution.connect(root), result);
}

TEST(Problem0116, AdditionalCaseTwoLevels) {
    Solution solution;

    auto root = util::to_node("[1,2,3]");

    auto result = util::to_node("[1,#,2,3,#]");

    ASSERT_EQ_NODE(solution.connect(root), result);
}

TEST(Problem0116, AdditionalCaseFourLevels) {
    Solution solution;

    auto root = util::to_node("[1,2,3,4,5,6,7,8,9,10,11,12,13,14,15]");

    auto result =
        util::to_node("[1,#,2,3,#,4,5,6,7,#,8,9,10,11,12,13,14,15,#]");

    ASSERT_EQ_NODE(solution.connect(root), result);
}

#endif
