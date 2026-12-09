#ifndef TREE_NODE_HPP
#define TREE_NODE_HPP

#include <vector>
#include <memory>
#include "token_node.hpp"

struct TreeNode;
using NodePtr = std::shared_ptr<TreeNode>;

struct TreeNode : public TokenNode {

    TreeNode(NodeType type, const std::string& str, const std::vector<NodePtr> &child = {});
    std::vector<NodePtr> children;
    static NodePtr Clone(const TreeNode& node);
};

#endif