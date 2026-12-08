#include <iostream>
#include "core/rational.hpp"
#include "core/tree_container.hpp"

int main() {
    TreeContainer a(std::shared_ptr<TreeNode> (new TreeNode(NodeType::Operation, "+", 
            {std::shared_ptr<TreeNode>(new TreeNode(NodeType::Number, "1")),std::shared_ptr<TreeNode>(new TreeNode(NodeType::Number, "2")) })));
    std::cout << a.ToString() << "\n";
    return 0;
}