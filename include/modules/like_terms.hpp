#ifndef LIKE_TERMS_HPP 
#define LIKE_TERMS_HPP

#include "core/tree_container.hpp"
#include <vector>

TreeContainer GroupLikeTerms(const TreeContainer& tree);

struct Term{
    NodePtr node;
    int sign;
};

struct Group {
    NodePtr body;    
    Rational coef; 
};



#endif

