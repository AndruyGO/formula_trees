#ifndef SIMPLIFIER_H
#define SIMPLIFIER_H
#include <vector>
#include "core/formula_tree.hpp"
#include "core/suffix_container.hpp"

class Simplifier {
public:
    TreeContainer SimplifyTree(const TreeContainer& tree);
    SuffixContainer SimplifySuffix(const SuffixContainer& suffix);
private:
    bool isZero(const TokenNide& node);
    bool isOne(const TokenNode& node);

    bool isZeroExpr(const std::vector<TokenNode>& expr);
    bool isOneExpr(const std::vector<TokenNode>& expr);

    NodePtr SimplifyNode(NodePtr node);
};

TreeContainer Simplify(const TreeContainer& tree);
SuffixContainer SimplifySuffix(const SuffixContainer* suffix);

#endif