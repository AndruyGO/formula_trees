#include "converters/direct_translator.hpp"
#include <cstddef>
#include <cstdlib>
#include <memory>
#include <numeric>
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

class FormulaToPrefixParser {
public:
    explicit FormulaToPrefixParser(const std::string& formula) {
        for (std::size_t i = 0; i < formula.size(); ++i) {
            char c = formula[i];
            if (c == ' ' || c == '\t' || c == '\n' || c == '\r') {
                continue;
            }
            text_.push_back(c);
        }
    }

    std::vector<TokenNode> Parse() {
        if (text_.empty()) {
            Fail();
        }

        std::vector<TokenNode> result;
        ParseExpr(result, 0);

        if (pos_ != text_.size()) {
            Fail();
        }

        return result;
    }

private:
    std::string text_;
    std::size_t pos_ = 0;

    [[noreturn]] void Fail() const {
        throw std::invalid_argument("");
    }

    TokenNode MakeNumber(const std::string& str) const {
        try {
            return TokenNode(NodeType::Number, str);
        } catch (const std::out_of_range&) {
            Fail();
        } catch (const std::invalid_argument&) {
            Fail();
        }
    }

    void ParseExpr(std::vector<TokenNode>& out, int depth) {
        if (depth > kMaxDepth) {
            Fail();
        }
        if (pos_ >= text_.size()) {
            Fail();
        }

        char c = text_[pos_];

        if (c == '(') {
            ParseBracketed(out, depth);
        } else if (IsDigitChar(c)) {
            ParseUnsignedInteger(out);
        } else if (IsLatinLetter(c)) {
            ParseNameOrVariable(out, depth);
        } else {
            Fail();
        }
    }

    void ParseUnsignedInteger(std::vector<TokenNode>& out) {
        std::size_t start = pos_;
        while (pos_ < text_.size() && IsDigitChar(text_[pos_])) {
            ++pos_;
        }
        out.push_back(MakeNumber(text_.substr(start, pos_ - start)));
    }

    void ParseNameOrVariable(std::vector<TokenNode>& out, int depth) {
        std::size_t start = pos_;
        while (pos_ < text_.size() && IsLatinLetter(text_[pos_])) {
            ++pos_;
        }

        std::string name = text_.substr(start, pos_ - start);
        bool hasBracket = pos_ < text_.size() && text_[pos_] == '(';

        if (name.size() == 1 && !hasBracket) {
            out.emplace_back(NodeType::Variable, name);
            return;
        }
        if (!IsKnownFunction(name)) {
            Fail();
        }
        if (!hasBracket) {
            Fail();
        }

        out.emplace_back(NodeType::Function, name);

        ++pos_;
        ParseExpr(out, depth + 1);

        if (pos_ >= text_.size() || text_[pos_] != ')') {
            Fail();
        }
        ++pos_;
    }

    bool TryParseBracketedNumber(std::vector<TokenNode>& out) {
        std::size_t i = pos_ + 1;
        bool negative = false;

        if (i < text_.size() && text_[i] == '-') {
            negative = true;
            ++i;
        }

        std::size_t numStart = i;
        while (i < text_.size() && IsDigitChar(text_[i])) {
            ++i;
        }
        if (i == numStart) {
            return false;
        }
        std::string numerator = text_.substr(numStart, i - numStart);

        if (i < text_.size() && text_[i] == ')') {
            if (!negative) {
                Fail();
            }
            out.push_back(MakeNumber("-" + numerator));
            pos_ = i + 1;
            return true;
        }

        if (i < text_.size() && text_[i] == '/') {
            std::size_t d = i + 1;
            std::size_t denStart = d;
            while (d < text_.size() && IsDigitChar(text_[d])) {
                ++d;
            }
            if (d == denStart || d >= text_.size() || text_[d] != ')') {
                return false;
            }

            std::string denominator = text_.substr(denStart, d - denStart);
            if (denominator.find_first_not_of('0') == std::string::npos) {
                Fail();
            }

            out.push_back(MakeNumber(
                (negative ? "-" : "") + numerator + "/" + denominator
            ));

            pos_ = d + 1;
            return true;
        }

        return false;
    }

    void ParseBracketed(std::vector<TokenNode>& out, int depth) {
        if (TryParseBracketedNumber(out)) {
            return;
        }

        ++pos_;

        std::size_t opPlace = out.size();
        ParseExpr(out, depth + 1);

        if (pos_ >= text_.size() || !IsOperationChar(text_[pos_])) {
            Fail();
        }

        std::string op(1, text_[pos_]);
        ++pos_;

        out.insert(
            out.begin() + static_cast<std::ptrdiff_t>(opPlace),
            TokenNode(NodeType::Operation, op)
        );

        ParseExpr(out, depth + 1);

        if (pos_ >= text_.size() || text_[pos_] != ')') {
            Fail();
        }
        ++pos_;
    }
};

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

}

PrefixContainer FormulaToPrefix(const std::string& formula) {
    FormulaToPrefixParser parser(formula);
    return PrefixContainer(parser.Parse());
}

TreeContainer PostfixToFormula(const SuffixContainer& postfix) {
    const std::vector<TokenNode>& tokens = postfix.expression;

    if (tokens.empty()) {
        throw std::invalid_argument("");
    }

    std::vector<NodePtr> stack;

    for (std::size_t i = 0; i < tokens.size(); ++i) {
        const TokenNode& token = tokens[i];

        if (token.type == NodeType::Number) {
            CheckNumberValue(token.value);

            NodePtr node = std::make_shared<TreeNode>(NodeType::Number, "0");
            node->value = token.value;
            stack.push_back(node);
        } else if (token.type == NodeType::Variable) {
            CheckVariableName(token.name);
            stack.push_back(
                std::make_shared<TreeNode>(NodeType::Variable, token.name)
            );
        } else if (token.type == NodeType::Function) {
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
        } else {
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
        }
    }

    if (stack.size() != 1) {
        throw std::invalid_argument("");
    }

    return TreeContainer(stack.back());
}