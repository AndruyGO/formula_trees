#ifndef DIRECT_TRANSLATOR_HPP
#define DIRECT_TRANSLATOR_HPP

#include <string>
#include "core/prefix_container.hpp"
#include "core/suffix_container.hpp"
#include "core/tree_container.hpp"


PrefixContainer FormulaToPrefix(const std::string& formula);


TreeContainer PostfixToFormula(const SuffixContainer& postfix);

std::string PostfixToFormulaString(const SuffixContainer& postfix);

#endif