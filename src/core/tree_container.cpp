#include "core/tree_container.hpp"

TreeContainer::TreeContainer(NodePtr tree_root)
    : root(std::move(tree_root)) {

}
TreeContainer::TreeContainer() 
    : root(nullptr) {}

ContainerTypes TreeContainer::GetType() const {
    return ContainerTypes::Tree;
}

std::string TreeContainer::ToString() const {
    std::vector<std::pair<NodePtr, bool>> stack;
    stack.push_back({root, 1});
    
    std::string result = "";

    while(!stack.empty()) {
        std::pair<NodePtr, bool> top = stack.back();
        stack.pop_back();

        if (top.first == nullptr) {
            result += ")";
            if (top.second == 0) {
                result += ", ";
            }
            continue;
        }

        if(top.first->children.size() > 0) {
            result += top.first->name + "(";
            
            stack.push_back({nullptr, top.second});
            
            for(int i = top.first->children.size()-1; i >= 0; i--) {
                stack.push_back({top.first->children[i], i==(top.first->children.size()-1)});
            }
        } else {
            if(top.first->type == NodeType::Number) {
                result += top.first->value.ToString();
            } else {
                result += top.first->name;
            }
            if(top.second == 0) {
                result += ", ";
            }
        }
    }
    return result;
}

Rational TreeContainer::Calculate(const std::map<std::string, Rational>& vars) const {
    return Rational(0, 0);
}
