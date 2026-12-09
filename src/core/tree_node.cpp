#include "core/tree_node.hpp"
#include <stdexcept>
#include <string>

TreeNode::TreeNode(NodeType type, const std::string& str, const std::vector<NodePtr> &child) 
    : TokenNode(type, str), children(child) {

}

NodePtr TreeNode::Clone(const TreeNode& node) {
    auto newNode = std::make_shared<TreeNode>(node.type, node.name);
    newNode->value = node.value; 
    
    for (const auto& child : node.children) {
        if (child) {
            newNode->children.push_back(Clone(*child));
        }
    }
    
    return newNode;
}