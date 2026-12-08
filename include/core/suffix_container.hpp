#ifndef SUFFIX_CONTAINER_HPP
#define SUFFIX_CONTAINER_HPP

#include <vector>
#include "formula_container.hpp"

class SuffixContainer : public FormulaContainer {
public:

    std::vector<TokenNode> expression;
    SuffixContainer(const std::vector<TokenNode> &vec);
    
    ~SuffixContainer() override = default;

    ContainerTypes GetType() const override;
    std::string ToString() const override;
    Rational Calculate(const std::map<std::string, Rational>& vars) const override;
    
};

#endif