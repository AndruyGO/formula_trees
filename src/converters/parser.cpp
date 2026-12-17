#include "converters/parser.hpp"

#include <cctype>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

enum class ItemType { Open, Node, Operation, Function };

struct Item {
    ItemType type;
    std::string text;
    NodePtr node;
};

bool IsDigit(char ch) { 
    return ch >= '0' && ch <= '9';
}

bool IsLetter(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
}

bool IsOperation(char ch) {
    return ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '^';
}

bool IsFunction(const std::string& name) {
    return name == "sin" || name == "cos" || name == "tg" ||
           name == "ctg" || name == "ln" || name == "sqrt";
}

bool ReadNumber(const std::string& input, std::size_t pos, std::size_t& end, std::string& number) {
    std::size_t i = pos + 1;
    const bool negative = i < input.size() && input[i] == '-';
    if (negative) ++i;
    const std::size_t digits = i;
    while (i < input.size() && IsDigit(input[i])) ++i;
    if (i == digits) return false;
    const bool fraction = i < input.size() && input[i] == '/';
    if (fraction) {
        ++i;
        const std::size_t denominator = i;
        while (i < input.size() && IsDigit(input[i])) ++i;
        if (i == denominator) return false;
    }
    if ((!negative && !fraction) || i >= input.size() || input[i] != ')') return false;
    number = input.substr(pos + 1, i - pos - 1);
    end = i + 1;
    return true;
}

void CloseBracket(std::vector<Item>& stack, const std::string& formula) {
    std::size_t open = stack.size();
    while (open > 0 && stack[open - 1].type != ItemType::Open) --open;
    if (open == 0) throw std::invalid_argument("Некорректная формула: '" + formula + "'");
    --open;
    const std::size_t count = stack.size() - open - 1;
    const bool function = open > 0 && stack[open - 1].type == ItemType::Function;
    NodePtr result;
    std::size_t eraseFrom = open;
    if (function) {
        if (count != 1 || stack[open + 1].type != ItemType::Node) throw std::invalid_argument("Некорректная формула: '" + formula + "'");
        result = std::make_shared<TreeNode>(NodeType::Function, stack[open - 1].text, std::vector<NodePtr>{stack[open + 1].node});
        eraseFrom = open - 1;
    } else {
        if (count != 3 || stack[open + 1].type != ItemType::Node || stack[open + 2].type != ItemType::Operation || stack[open + 3].type != ItemType::Node) 
            throw std::invalid_argument("Некорректная формула: '" + formula + "'");
        result = std::make_shared<TreeNode>(NodeType::Operation, stack[open + 2].text, std::vector<NodePtr>{stack[open + 1].node, stack[open + 3].node});
    }
    stack.resize(eraseFrom);
    stack.push_back({ItemType::Node, {}, result});
}

}

TreeContainer ParseFormula(const std::string& str) {
    std::string input;
    input.reserve(str.size());
    for (unsigned char ch : str) {
        if (!std::isspace(ch)) input.push_back(static_cast<char>(ch));
    }
    std::vector<Item> stack;
    for (std::size_t i = 0; i < input.size();) {
        const char ch = input[i];
        if (ch == '(') {
            const bool afterFunction = !stack.empty() && stack.back().type == ItemType::Function;
            std::size_t end = i;
            std::string number;
            if (!afterFunction && ReadNumber(input, i, end, number)) {
                const auto slash = number.find('/');
                const auto numerator = std::stoll(number.substr(0, slash));
                if (numerator == std::numeric_limits<long long>::min()) {
                    throw std::out_of_range("Числитель вне поддерживаемого диапазона");
                }
                stack.push_back({ItemType::Node, {}, std::make_shared<TreeNode>(NodeType::Number, number)});
                i = end;
            } else {
                stack.push_back({ItemType::Open, {}, nullptr});
                ++i;
            }
        } else if (ch == ')') {
            CloseBracket(stack, str);
            ++i;
        } else if (IsDigit(ch)) {
            const std::size_t start = i;
            while (i < input.size() && IsDigit(input[i])) ++i;
            stack.push_back({ItemType::Node, {}, std::make_shared<TreeNode>(NodeType::Number, input.substr(start, i - start))});
        } else if (IsLetter(ch)) {
            const std::size_t start = i;
            while (i < input.size() && IsLetter(input[i])) ++i;
            const std::string word = input.substr(start, i - start);
            if (IsFunction(word)) {
                if (i == input.size() || input[i] != '(') throw std::invalid_argument("Некорректная формула: '" + str + "'");
                stack.push_back({ItemType::Function, word, nullptr});
            } else if (word.size() == 1) {
                stack.push_back({ItemType::Node, {}, std::make_shared<TreeNode>(NodeType::Variable, word)});
            } else {
                throw std::invalid_argument("Некорректная формула: '" + str + "'");
            }
        } else if (IsOperation(ch)) {
            stack.push_back({ItemType::Operation, std::string(1, ch), nullptr});
            ++i;
        } else {
            throw std::invalid_argument("Некорректная формула: '" + str + "'");
        }
    }
    if (stack.size() != 1 || stack[0].type != ItemType::Node) throw std::invalid_argument("Некорректная формула: '" + str + "'");
    return TreeContainer(stack[0].node);
}
