#include <iostream>
#include "core/rational.hpp"
#include "core/tree_container.hpp"
#include "other/test_trees.hpp"

int main() {
    TreeContainer a(NodePtr (new TreeNode(NodeType::Operation, "+", 
            {NodePtr(new TreeNode(NodeType::Number, "1")),NodePtr(new TreeNode(NodeType::Number, "2")) })));
    TreeContainer b = TestTrees::MakeTree1();
    std::cout << b.ToString() << "\n";
    return 0;
}