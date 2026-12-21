
#include "converters/direct_translator.hpp"

#include <cstddef>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

const int kMaxDepth = 10000;

bool IsDigitChar(char c) {
    return c >= '0' && c <= '9';
}

bool IsLatinLetter(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

bool IsOperationChar(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}

bool IsKnownFunction(const std::string& name) {
    return name == "sin" || name == "cos" || name == "tg" ||
           name == "ctg" || name == "ln" || name == "sqrt";
}

[[noreturn]] void Fail() {
    throw std::invalid_argument("");
}

TokenNode MakeNumber(const std::string& str) {
    try {
        return TokenNode(NodeType::Number, str);
    } catch (const std::out_of_range&) {
        Fail();
    } catch (const std::invalid_argument&) {
        Fail();
    }
}

void ParseExpr(const std::string& text, std::size_t& pos, std::vector<TokenNode>& out, int depth);

void ParseBracketed(const std::string& text, std::size_t& pos, std::vector<TokenNode>& out, int depth);

void ParseUnsignedInteger(const std::string& text, std::size_t& pos, std::vector<TokenNode>& out);

void ParseNameOrVariable(const std::string& text, std::size_t& pos, std::vector<TokenNode>& out, int depth);

bool TryParseBracketedNumber(const std::string& text, std::size_t& pos, std::vector<TokenNode>& out) {
    std::size_t i = pos + 1;
    bool negative = false;

    if (i < text.size() && text[i] == '-') {
        negative = true;
        ++i;
    }

    std::size_t numStart = i;

    while (i < text.size() && IsDigitChar(text[i])) {
        ++i;
    }

    if (i == numStart) {
        return false;
    }

    std::string numerator = text.substr(numStart, i - numStart);

    if (i < text.size() && text[i] == ')') {
        if (!negative) {
            Fail();
        }

        out.push_back(MakeNumber("-" + numerator));
        pos = i + 1;
        return true;
    }

    if (i < text.size() && text[i] == '/') {
        std::size_t d = i + 1;
        std::size_t denStart = d;

        while (d < text.size() && IsDigitChar(text[d])) {
            ++d;
        }

        if (d == denStart || d >= text.size() || text[d] != ')') {
            return false;
        }

        std::string denominator = text.substr(denStart, d - denStart);

        if (denominator.find_first_not_of('0') == std::string::npos) {
            Fail();
        }

        out.push_back(MakeNumber(
            (negative ? "-" : "") + numerator + "/" + denominator
        ));

        pos = d + 1;
        return true;
    }

    return false;
}

void ParseExpr(const std::string& text, std::size_t& pos,
               std::vector<TokenNode>& out, int depth) {
    if (depth > kMaxDepth || pos >= text.size()) {
        Fail();
    }

    char c = text[pos];

    if (c == '(') {
        ParseBracketed(text, pos, out, depth);
    } else if (IsDigitChar(c)) {
        ParseUnsignedInteger(text, pos, out);
    } else if (IsLatinLetter(c)) {
        ParseNameOrVariable(text, pos, out, depth);
    } else {
        Fail();
    }
}

void ParseUnsignedInteger(const std::string& text, std::size_t& pos,
                          std::vector<TokenNode>& out) {
    std::size_t start = pos;

    while (pos < text.size() && IsDigitChar(text[pos])) {
        ++pos;
    }

    out.push_back(MakeNumber(text.substr(start, pos - start)));
}

void ParseNameOrVariable(const std::string& text, std::size_t& pos,
                         std::vector<TokenNode>& out, int depth) {
    std::size_t start = pos;

    while (pos < text.size() && IsLatinLetter(text[pos])) {
        ++pos;
    }

    std::string name = text.substr(start, pos - start);
    bool hasBracket = pos < text.size() && text[pos] == '(';

    if (name.size() == 1 && !hasBracket) {
        out.emplace_back(NodeType::Variable, name);
        return;
    }

    if (!IsKnownFunction(name) || !hasBracket) {
        Fail();
    }

    out.emplace_back(NodeType::Function, name);

    ++pos;
    ParseExpr(text, pos, out, depth + 1);

    if (pos >= text.size() || text[pos] != ')') {
        Fail();
    }

    ++pos;
}

void ParseBracketed(const std::string& text, std::size_t& pos,
                    std::vector<TokenNode>& out, int depth) {
    if (TryParseBracketedNumber(text, pos, out)) {
        return;
    }

    ++pos;

    std::size_t opPlace = out.size();

    ParseExpr(text, pos, out, depth + 1);

    if (pos >= text.size() || !IsOperationChar(text[pos])) {
        Fail();
    }

    std::string op(1, text[pos]);
    ++pos;

    out.insert(
        out.begin() + static_cast<std::ptrdiff_t>(opPlace),
        TokenNode(NodeType::Operation, op)
    );

    ParseExpr(text, pos, out, depth + 1);

    if (pos >= text.size() || text[pos] != ')') {
        Fail();
    }

    ++pos;
}

std::vector<TokenNode> ParseFormula(const std::string& formula) {
    std::string text;

    for (char c : formula) {
        if (c != ' ' && c != '\t' && c != '\n' && c != '\r') {
            text.push_back(c);
        }
    }

    if (text.empty()) {
        Fail();
    }

    std::vector<TokenNode> result;
    std::size_t pos = 0;

    ParseExpr(text, pos, result, 0);

    if (pos != text.size()) {
        Fail();
    }

    return result;
}

[[noreturn]] void FailPostfix() {
    throw std::invalid_argument("");
}

void CheckNumberValue(const Rational& value) {
    if (value.den == 0) {
        FailPostfix();
    }
}

void CheckVariableName(const std::string& name) {
    if (name.size() != 1 || !IsLatinLetter(name[0])) {
        FailPostfix();
    }
}

void CheckFunctionName(const std::string& name) {
    if (!IsKnownFunction(name)) {
        FailPostfix();
    }
}

void CheckOperationName(const std::string& name) {
    if (name.size() != 1 || !IsOperationChar(name[0])) {
        FailPostfix();
    }
}

} // namespace

PrefixContainer FormulaToPrefix(const std::string& formula) {
    return PrefixContainer(ParseFormula(formula));
}

TreeContainer PostfixToFormula(const SuffixContainer& postfix) {
    const std::vector<TokenNode>& tokens = postfix.expression;

    if (tokens.empty()) {
        FailPostfix();
    }

    std::vector<NodePtr> stack;

    for (std::size_t i = 0; i < tokens.size(); ++i) {
        const TokenNode& token = tokens[i];

        switch (token.type) {
            case NodeType::Number: {
                CheckNumberValue(token.value);

                NodePtr node = std::make_shared<TreeNode>(NodeType::Number, "0");
                node->value = token.value;
                stack.push_back(node);
                break;
            }

            case NodeType::Variable: {
                CheckVariableName(token.name);

                stack.push_back(
                    std::make_shared<TreeNode>(NodeType::Variable, token.name)
                );
                break;
            }

            case NodeType::Function: {
                CheckFunctionName(token.name);

                if (stack.empty()) {
                    FailPostfix();
                }

                NodePtr arg = stack.back();
                stack.pop_back();

                stack.push_back(
                    std::make_shared<TreeNode>(
                        NodeType::Function,
                        token.name,
                        std::vector<NodePtr>{arg}
                    )
                );
                break;
            }

            case NodeType::Operation: {
                CheckOperationName(token.name);

                if (stack.size() < 2) {
                    FailPostfix();
                }

                NodePtr right = stack.back();
                stack.pop_back();

                NodePtr left = stack.back();
                stack.pop_back();

                stack.push_back(
                    std::make_shared<TreeNode>(
                        NodeType::Operation,
                        token.name,
                        std::vector<NodePtr>{left, right}
                    )
                );
                break;
            }

            default:
                FailPostfix();
        }
    }

    if (stack.size() != 1) {
        FailPostfix();
    }

    return TreeContainer(stack.back());
}
