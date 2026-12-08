#ifndef FORMULA_CONTAINER_H
#define FORMULA_CONTAINER_H

#include <vector>
#include <map>
#include "rational.hpp"
#include "token_node.hpp"

enum class ContainerTypes : int {
    Tree,
    Suffix,
    Prefix
};

class FormulaContainer {
public:

    
    virtual ~FormulaContainer() = default;
    virtual ContainerTypes GetType() const = 0;
    virtual Rational Calculate(const std::map<std::string, Rational>& variables) const = 0;
    virtual std::string ToString() const = 0;
};

#endif