#ifndef PRINTER_PRIORITY_HPP
#define PRINTER_PRIORITY_HPP

#include <string>
#include "core/tree_container.hpp"

int GetPriority(const NodePtr& node);
bool NeedsBrackets(const NodePtr& parent, const NodePtr& child, bool isRightChild);
std::string PrintNode(const NodePtr& node);
std::string PrintTreePriority(const TreeContainer& tree);

#endif