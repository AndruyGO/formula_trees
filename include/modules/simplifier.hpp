#ifndef SIMPLIFIER_H
#define SIMPLIFIER_H
#include <vector>
#include <memory>
#include <string>
#include "core/tree_node.hpp"
#include "core/token_node.hpp"
#include "core/suffix_container.hpp"
#include "core/tree_container.hpp"

TreeContainer Simplify(const TreeContainer& tree);
SuffixContainer SimplifySuffix(const SuffixContainer& suffix);

#endif