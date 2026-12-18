#include "core/suffix_container.hpp"

SuffixContainer::SuffixContainer(const std::vector<TokenNode> &vec)
    : expression(vec) {
    
}


ContainerTypes SuffixContainer::GetType() const {
    return ContainerTypes::Suffix;
}

std::string SuffixContainer::ToString() const {
    std::string result = "";
    for(TokenNode node : expression) {
        result += node.ToString() + " ";
    }
    result.resize(result.size()-1);
    return result;
}

Rational SuffixContainer::Calculate(const std::map<std::string, Rational>& vars) const {
    return Rational(0, 0);
}