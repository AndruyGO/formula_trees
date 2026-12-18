#ifndef TREE_TRANSLATOR_H
#define TREE_TRANSLATOR_H


#include "core/suffix_container.hpp"
#include "core/prefix_container.hpp"
#include "core/tree_container.hpp"


SuffixContainer tree_to_suffix(TreeContainer& tree);
TreeContainer suffix_to_tree(SuffixContainer& suff);
PrefixContainer tree_to_prefix(TreeContainer& tree);
TreeContainer prefix_to_tree(PrefixContainer& pref);


#endif
