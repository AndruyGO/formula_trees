#include "modules/simplifier.hpp"
#include <string>
#include <vector>

bool Simplifier::isZero(const TokenNide& node) {
    return node.type == NodeType::Number && node.value.Sigh() == 0;
}

bool Simplifier::isOne(const TokenNode& node) {
    return node.type == NodeType::Number && node.value.IsOne();
}

bool Simplifier::isZeroExpr(const std::vector<TokenNode>& expr) {
    return expr.size() == 1 && isZero(expr[0]);
}

bool Simplifier::isOneExpr(const std::vector<TokenNode>& expr) {
    return expr.size() == 1 && isOne(expr[0]);
}

NodePtr Simplifier::SimplifyNode(NodePtr node) {
    if (node == nullptr) {
        return nullptr;
    }

    if (node->children.size() == 0) {
        return TreeNode::Clone(*node);
    }

    std::vector<NodePtr> newChildren;
    for (size_t i = 0; i < node->children.size(); ++i) {
        newChildren.push_back(SimplifyNode(node->children[i]));
    }

    if (node->type == NodeType::Operation && newChildren.size() == 2) {
        NodePtr left = newChildren[0];
        NodePtr right = newChildren[1];
        std::strong op = node->name;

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
        } else if (op == "/" || op == "^") {
            if (isOne(*right)) {
                return left;
            }
        }
    }

    return std::make_shared<TreeNode>(node->type, node->name, newChildren);
}

TreeContainer Simplifier::SimplifyTree(const TreeContainer& tree) {
    NodePtr newRoot = SimplifyNode(tree.root);
    return TreeContainer(newRoot);
}

SuffixContainer Simplifier::SimplifySuffix(const SuffixContainer& suffix) {
    std::vector<std::vector<TokenNode>> stack;
    std::vector<TokenNode> tokens = suffix.expression;
    for (size_t i = 0; i < tokens.size(); i++) {
        TokenNode token = tokens[i];

        if (token.type == NodeType::Number || token.type == NodeType::Variable) {
            std::vector<TokenNode> expr;
            expr.push_back(token);
            stack.push_back(expr);
        } else if (token.type == NodeType::Function) {
            if (stack.size() < 1) {
                return suffix;
            }
            std::vector<TokenNode> arg = stack.back();
            stack.pop_back();
            arg.push_back(token);
            stack.push_back(arg);
        } else {
            if (stack.size() < 2) {
                return suffix;
            }
            std::vector<TokenNode> right = stack.back();
            stack.pop_back();
            std::vector<TokenNode> left = stack.back();
            stack.pop_back();

            std::string op = token.name;
            std::vector<TokenNode> result;

            if (op == "+" && isZeroExpr(left)) {
                result = right;
            } else if (op == "+" && isZeroExpr(right)) {
                result = left;
            } else if (op == "-" && isZeroExpr(right)) {
                result = left;
            } else if (op == "*" && isOneExpr(left)) {
                result = right;
            } else if (op == "*" && isOneExpr(right)) {
                result = left;
            } else if (op == "/" || op == "^" && isOneExpr(right)) {
                result = left;
            } else {
                result = left;
                for (size_t j = 0; j < right.size(); ++j) {
                    result.push_back(right[j]);
                }
                result.push_back(token);
            }
            stack.push_back(result);
        }
    }

    if (stack.size() != 1) {
        return suffix;
    }

    return SuffixContainer(stack.back());
}

TreeContainer Simplify(const TreeContainer& tree) {
    Simplifier simplifier;
    return simplifier.SimplifyTree(tree);
}

SuffixContainer SimplifySuffix(const SuffixContainer& suffix) {
    Simplifier simplifier;
    return simplifier.SimplifySuffix(suffix);
}