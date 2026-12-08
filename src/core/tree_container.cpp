#include "core/tree_container.hpp"

TreeContainer::TreeContainer(std::shared_ptr<TreeNode> tree_root)
    : root(std::move(tree_root)) {

}
TreeContainer::TreeContainer() 
    : root(nullptr) {}

ContainerTypes TreeContainer::GetType() const {
    return ContainerTypes::Tree;
}

std::string TreeContainer::ToString() const {
    std::vector<std::pair<std::shared_ptr<TreeNode>, bool>> stack; // ptr, is_last
    /*
    for(int i = this->root->children.size()-1; i >= 0; i--) {
        stack.push_back({this->root->children[i], i==0});
    }*/
   stack.push_back({root, 1});
    
    std::string result = "";

    while(!stack.empty()) {
        std::pair<std::shared_ptr<TreeNode>, bool> top = stack.back();
        stack.pop_back();
        for(int i = top.first->children.size()-1; i >= 0; i--) {
            stack.push_back({top.first->children[i], i==(top.first->children.size()-1)});
        }
        if(top.first->children.size() > 0) {
            result += top.first->name + "(";
        } else {
            if(top.first->type == NodeType::Number) {
                result += top.first->value.ToString();
            } else {
                result += top.first->name;
            }
            if(top.second == 0) {
                result += ", ";
            }else {
                result += ")";
            }
        }
    }
    return result;
}

Rational TreeContainer::Calculate(const std::map<std::string, Rational>& vars) const {
    return Rational(0, 0);
}