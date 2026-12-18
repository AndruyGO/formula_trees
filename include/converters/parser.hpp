#ifndef PARSER_HPP
#define PARSER_HPP

#include <string>
#include "core/tree_container.hpp"

TreeContainer ParseFormula(const std::string& str);


// является ли символ числом
bool IsDigit(char ch);

// является ли символ буквой английского алфавита
bool IsLetter(char ch);

// является ли символ знаком операции (например, + или *)
bool IsOperation(char ch);

// является ли строка обозначением функции
bool IsFunction(const std::string& name);

#endif
