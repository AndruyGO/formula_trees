#include "core/prefix_container.hpp"

PrefixContainer::PrefixContainer(const std::vector<TokenNode> &vec) : expression(vec) {

}

ContainerTypes PrefixContainer::GetType() const {
    return ContainerTypes::Prefix;
}

std::string PrefixContainer::ToString() const {
    std::string result = "";
    for(TokenNode node : expression) {
        result += node.ToString() + " ";
    }
    result.resize(result.size()-1);
    return result;
}

Rational PrefixContainer::Calculate(const std::map<std::string, Rational>& vars) const {
    return Rational(0, 1);
}