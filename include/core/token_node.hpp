#ifndef TOKEN_NNODE_HPP
#define TOKEN_NNODE_HPP

#include <string>
#include <memory>
#include "rational.hpp"

enum class NodeType { 
    Number, 
    Variable, 
    Operation, 
    Function 
};

struct TokenNode {
    NodeType type;
    Rational value;
    std::string name;
    
    TokenNode(NodeType type, const std::string& str);
    std::string ToString();
};

#endif