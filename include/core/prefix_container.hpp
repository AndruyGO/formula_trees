#ifndef PREFIX_CONTAINER_HPP
#define PREFIX_CONTAINER_HPP

#include <vector>
#include "formula_container.hpp"
#include "token_node.hpp"

class PrefixContainer : public FormulaContainer {
public:

    std::vector<TokenNode> expression;
    PrefixContainer(const std::vector<TokenNode> &vec);
    
    //PrefixContainer(const std::vector<TokenNode> &vec);
    
    ~PrefixContainer() override = default;

    ContainerTypes GetType() const override;
    std::string ToString() const override;
    Rational Calculate(const std::map<std::string, Rational>& vars) const override;
};

#endif