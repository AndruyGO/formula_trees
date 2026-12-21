#ifndef SIMPLIFIER_H
#define SIMPLIFIER_H
#include <vector>
#include <memory>
#include <string>
#include "core/tree_node.hpp"
#include "core/token_node.hpp"
#include "core/suffix_container.hpp"
#include "core/tree_container.hpp"

class Simplifier {
public:
    TreeContainer SimplifyTree(const TreeContainer& tree);
    SuffixContainer SimplifySuffix(const SuffixContainer& suffix);
private:
    bool isZero(const TokenNode& node);
    bool isOne(const TokenNode& node);

    bool isZeroExpr(const std::vector<TokenNode>& expr);
    bool isOneExpr(const std::vector<TokenNode>& expr);

    NodePtr SimplifyNode(NodePtr node);
};

TreeContainer Simplify(const TreeContainer& tree);
SuffixContainer SimplifySuffix(const SuffixContainer& suffix);

#endif