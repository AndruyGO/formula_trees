#include "core/tree_node.hpp"
#include <stdexcept>
#include <string>

TreeNode::TreeNode(NodeType type, const std::string& str, const std::vector<std::shared_ptr<TreeNode>> &child) 
    : TokenNode(type, str), children(child) {

}


