#ifndef TREE_TRANSLATOR_H
#define TREE_TRANSLATOR_H


#include "core/suffix_container.hpp"
#include "core/prefix_container.hpp"
#include "core/tree_container.hpp"


SuffixContainer TreeToSuffix(TreeContainer& tree);
TreeContainer SuffixToTree(SuffixContainer& suff);
PrefixContainer TreeToPrefix(TreeContainer& tree);
TreeContainer PrefixToTree(PrefixContainer& pref);


#endif
