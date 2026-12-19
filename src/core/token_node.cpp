#include "core/token_node.hpp"
#include <stdexcept>
#include <string>

TokenNode::TokenNode(NodeType type, const std::string& str) : type(type) {
    if (type == NodeType::Number) {
        if(str == ""){
            value = Rational(0, 1);
            return;
        }
        try {
            size_t slashPos = str.find('/');
            
            if (slashPos != std::string::npos) {
                std::string numStr = str.substr(0, slashPos);
                std::string denStr = str.substr(slashPos + 1);
                
                long long n = std::stoll(numStr);
                long long d = std::stoll(denStr);
                
                if (d == 0) {
                    throw std::invalid_argument("Знаменатель не может быть нулем: " + str);
                }
                
                value = Rational(n, d);
            } else {
                long long n = std::stoll(str);
                value = Rational(n, 1);
            }
        } catch (const std::invalid_argument& e) {
            throw std::invalid_argument("Некорректный формат числа: '" + str + "'");
        } catch (const std::out_of_range& e) {
            throw std::out_of_range("Число слишком большое: '" + str + "'");
        }
    } else {
        name = str;
    }
}

std::string TokenNode::ToString() {
    if(type == NodeType::Number) {
        return value.ToString();
    } else {
        return name;
    }
}