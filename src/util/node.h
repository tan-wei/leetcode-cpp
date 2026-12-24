#ifndef LEETCODE_UTIL_NODE_H
#define LEETCODE_UTIL_NODE_H

#include <algorithm>
#include <cctype>
#include <iterator>
#include <optional>
#include <queue>
#include <sstream>
#include <string>
#include <unordered_set>
#include <vector>

namespace util {

struct Node {
    int val;
    Node* left;
    Node* right;
    Node* next;

    Node()
        : val(0)
        , left(nullptr)
        , right(nullptr)
        , next(nullptr) {}

    explicit Node(int x)
        : val(x)
        , left(nullptr)
        , right(nullptr)
        , next(nullptr) {}

    Node(int x, Node* l, Node* r, Node* n)
        : val(x)
        , left(l)
        , right(r)
        , next(n) {}
};

namespace detail {

inline std::vector<std::string> split_node_tokens(const std::string& s) {
    std::vector<std::string> tokens;
    std::string t;
    for (char c : s) {
        if (c == '[' || c == ']') {
            continue;
        }
        t.push_back(c);
    }
    std::istringstream ss(t);
    std::string item;
    while (std::getline(ss, item, ',')) {
        size_t a = 0;
        while (a < item.size() &&
               std::isspace(static_cast<unsigned char>(item[a]))) {
            ++a;
        }
        size_t b = item.size();
        while (b > a && std::isspace(static_cast<unsigned char>(item[b - 1]))) {
            --b;
        }
        std::string tok = item.substr(a, b - a);
        if (!tok.empty()) {
            tokens.push_back(std::move(tok));
        }
    }
    return tokens;
}

inline std::optional<int> parse_node_value(const std::string& tok) {
    if (tok.empty() || tok == "null") {
        return std::nullopt;
    }
    try {
        return std::stoi(tok);
    } catch (...) {
        return std::nullopt;
    }
}

// Build a Node tree with next pointers from '#' level-delimited tokens, e.g.
// "[1,#,2,3,#,4,5,6,7,#]" or "[1,#,2,3,#,4,5,null,7,#]"
inline Node* to_connected_node_from_tokens(
    const std::vector<std::string>& tokens) {
    std::vector<std::vector<Node*>> levels;
    std::vector<Node*> current_level;
    for (const auto& tok : tokens) {
        if (tok == "#") {
            if (!current_level.empty()) {
                levels.push_back(std::move(current_level));
                current_level.clear();
            }
            continue;
        }
        auto val = parse_node_value(tok);
        current_level
            .push_back(val.has_value() ? new Node(val.value()) : nullptr);
    }
    if (!current_level.empty()) {
        levels.push_back(std::move(current_level));
    }
    if (levels.empty() || levels[0].empty() || levels[0][0] == nullptr) {
        return nullptr;
    }

    // Link next pointers within each level (skipping null placeholders)
    for (const auto& level : levels) {
        Node* prev = nullptr;
        for (Node* node : level) {
            if (!node) {
                continue;
            }
            if (prev) {
                prev->next = node;
            }
            node->next = nullptr;
            prev = node;
        }
    }

    // Link left/right children between consecutive levels
    for (size_t d = 0; d + 1 < levels.size(); ++d) {
        const auto& parents = levels[d];
        const auto& children = levels[d + 1];
        size_t child_idx = 0;
        for (Node* parent : parents) {
            if (!parent) {
                continue;
            }
            if (child_idx < children.size()) {
                parent->left = children[child_idx++];
            }
            if (child_idx < children.size()) {
                parent->right = children[child_idx++];
            }
        }
    }
    return levels[0][0];
}

} // namespace detail

// Build a Node tree from a level-order vector of optional<int> (next = nullptr)
inline Node* to_node(const std::vector<std::optional<int>>& vals) {
    if (vals.empty() || !vals[0].has_value()) {
        return nullptr;
    }
    Node* root = new Node(vals[0].value());
    std::queue<Node*> q;
    q.push(root);
    size_t i = 1;
    while (!q.empty() && i < vals.size()) {
        Node* node = q.front();
        q.pop();
        if (vals[i].has_value()) {
            node->left = new Node(vals[i].value());
            q.push(node->left);
        }
        ++i;
        if (i < vals.size()) {
            if (vals[i].has_value()) {
                node->right = new Node(vals[i].value());
                q.push(node->right);
            }
            ++i;
        }
    }
    return root;
}

// Build a Node tree from a LeetCode string:
// - Without '#': e.g. "[1,2,3,4,5,6,7]" -> builds tree with next = nullptr
// - With '#':    e.g. "[1,#,2,3,#,4,5,6,7,#]" -> builds tree with next links
inline Node* to_node(const std::string& s) {
    auto tokens = detail::split_node_tokens(s);
    if (tokens.empty()) {
        return nullptr;
    }
    if (std::ranges::any_of(tokens, [](const std::string& tok) {
            return tok == "#";
        })) {
        return detail::to_connected_node_from_tokens(tokens);
    }
    std::vector<std::optional<int>> vals;
    vals.reserve(tokens.size());
    std::ranges::transform(
        tokens, std::back_inserter(vals), detail::parse_node_value);
    return to_node(vals);
}

// Populate each level's next pointers from left to right and return root
inline Node* connect_node(Node* root) {
    if (!root) {
        return nullptr;
    }
    std::queue<Node*> q;
    q.push(root);
    while (!q.empty()) {
        size_t level_size = q.size();
        Node* prev = nullptr;
        for (size_t i = 0; i < level_size; ++i) {
            Node* cur = q.front();
            q.pop();
            if (prev) {
                prev->next = cur;
            }
            cur->next = nullptr;
            prev = cur;
            if (cur->left) {
                q.push(cur->left);
            }
            if (cur->right) {
                q.push(cur->right);
            }
        }
    }
    return root;
}

// Serialize a Node tree in LeetCode's next-pointer level-order format, e.g.
// "[1,#,2,3,#,4,5,6,7,#]", where '#' marks the end of each level.
inline std::string to_string(const Node* root) {
    if (!root) {
        return "[]";
    }
    std::ostringstream ss;
    ss << '[';
    bool first = true;
    std::unordered_set<const Node*> visited;
    const Node* level_start = root;
    while (level_start) {
        const Node* next_level_start = nullptr;
        for (const Node* cur = level_start; cur; cur = cur->next) {
            if (!visited.insert(cur).second) {
                if (!first) {
                    ss << ',';
                }
                ss << "...(cycle)]";
                return ss.str();
            }
            if (!first) {
                ss << ',';
            }
            ss << cur->val;
            first = false;
            if (!next_level_start) {
                if (cur->left) {
                    next_level_start = cur->left;
                } else if (cur->right) {
                    next_level_start = cur->right;
                }
            }
        }
        ss << ",#";
        level_start = next_level_start;
    }
    ss << ']';
    return ss.str();
}

inline void free_node(Node* root) {
    if (!root) {
        return;
    }
    std::queue<Node*> q;
    q.push(root);
    while (!q.empty()) {
        Node* n = q.front();
        q.pop();
        if (n->left) {
            q.push(n->left);
        }
        if (n->right) {
            q.push(n->right);
        }
        delete n;
    }
}

} // namespace util

#endif // LEETCODE_UTIL_NODE_H
