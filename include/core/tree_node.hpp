#ifndef TREE_NODE_HPP
#define TREE_NODE_HPP

#include <vector>
#include <memory>
#include "token_node.hpp"

struct TreeNode : public TokenNode {

    TreeNode(NodeType type, const std::string& str, const std::vector<std::shared_ptr<TreeNode>> &child = {});
    std::vector<std::shared_ptr<TreeNode>> children;
    static std::shared_ptr<TreeNode> Clone(const TreeNode& node);
};

#endif