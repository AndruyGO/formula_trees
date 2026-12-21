#include "modules/simplifier.hpp"
#include <string>
#include <vector>
#include <utility>

bool isZero(const TokenNode& node) {
    return node.type == NodeType::Number && node.value.Sign() == 0;
}

bool isOne(const TokenNode& node) {
    return node.type == NodeType::Number && node.value.IsOne();
}

bool isZeroExpr(const std::vector<TokenNode>& expr) {
    return expr.size() == 1 && isZero(expr[0]);
}

bool isOneExpr(const std::vector<TokenNode>& expr) {
    return expr.size() == 1 && isOne(expr[0]);
}

std::pair<std::vector<TokenNode>, size_t> ParseExpr(const std::vector<TokenNode>& tokens, size_t pos) {
    if (pos >= tokens.size()) {
        return {{}, tokens.size()};
    }

    const TokenNode& token = tokens[pos];

    if (token.type == NodeType::Number || token.type == NodeType::Variable) {
        return {{token}, pos + 1};
    }

    if (token.type == NodeType::Function) {
        auto [arg, nextPos] = ParseExpr(tokens, pos + 1);
        if (arg.empty()) {
            return {{}, tokens.size()};
        }

        arg.push_back(token);
        return {arg, nextPos};
    }

    if (token.type == NodeType::Operation) {
        auto [left, posAfterLeft] = ParseExpr(tokens, pos + 1);
        if (left.empty()) {
            return {{}, tokens.size()};
        }
        
        auto [right, posAfterRight] = ParseExpr(tokens, posAfterLeft);
        if (right.empty()) {
            return {{}, tokens.size()};
        }

        std::vector<TokenNode> result;
        if (token.name == "+" && isZeroExpr(left)) {
            result = right;
        } else if (token.name == "+" && isZeroExpr(right)) {
            result = left;
        } else if (token.name == "*" && isOneExpr(left)) {
            result = right;
        } else if (token.name == "*" && isOneExpr(right)) {
            result = left;
        } else {
            result = left;
            result.insert(result.end(), right.begin(), right.end());
            result.push_back(token);
        }
        return {result, posAfterRight};
    }
    return {{}, tokens.size()};
}

NodePtr SimplifyNode(NodePtr node) {
    if (node == nullptr) {
        return nullptr;
    }

    if (node->children.size() == 0) {
        return TreeNode::Clone(*node);
    }

    std::vector<NodePtr> newChildren;
    newChildren.reserve(node->children.size());
    for (size_t i = 0; i < node->children.size(); ++i) {
        newChildren.push_back(SimplifyNode(node->children[i]));
    }

    if (node->type == NodeType::Operation && newChildren.size() == 2) {
        NodePtr left = newChildren[0];
        NodePtr right = newChildren[1];
        std::string op = node->name;

        if (op == "+") {
            if (isZero(*left)) {
                return right;
            }
            if (isZero(*right)) {
                return left;
            }
        } else if (op == "*") {
            if (isOne(*left)) {
                return right;
            }
            if (isOne(*right)) {
                return left;
            }
        }
    }

    return std::make_shared<TreeNode>(node->type, node->name, newChildren);
}

TreeContainer Simplify(const TreeContainer& tree) {
    NodePtr newRoot = SimplifyNode(tree.GetRoot());
    return TreeContainer(newRoot);
}

SuffixContainer SimplifySuffix(const SuffixContainer& suffix) {
    auto [expr, pos] = ParseExpr(suffix.expression, 0);
    if (pos != suffix.expression.size() || expr.empty()) {
        return suffix;
    }
    return SuffixContainer(expr);
}