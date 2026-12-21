#ifndef DIFFERENTIATOR_HPP
#define DIFFERENTIATOR_HPP

#include "core/tree_container.hpp"
#include <string>

TreeContainer Differentiate(const TreeContainer& tree, const std::string& var);

#endif
