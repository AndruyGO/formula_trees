#ifndef PRINTER_BASE_HPP
#define PRINTER_BASE_HPP

#include <string>
#include "core/tree_container.hpp"

// false — полная скобочная запись, true — объединение цепочек умножений.
std::string PrintTree(const TreeContainer& tree, bool useAssociativity);

#endif
