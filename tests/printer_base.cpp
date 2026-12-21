#include "converters/parser.hpp"
#include "converters/printer_base.hpp"

#include <cassert>
#include <memory>
#include <stdexcept>
#include <vector>

namespace {
void CheckPrint(const char* formula, const char* expected) {
    const auto tree = ParseFormula(formula);
    assert(PrintTree(tree, true) == expected);
    assert(PrintTree(tree, false) == formula);
}

void CheckInvalidTree(const NodePtr& root) {
    const TreeContainer tree(root);
    for (bool useAssociativity : {false, true}) {
        try {
            PrintTree(tree, useAssociativity);
            assert(false && "Expected std::invalid_argument");
        } catch (const std::invalid_argument&) {
        }
    }
}
}

int main() {
    for (const char* formula : {"0", "X", "(-1)", "(1/2)", "(-1/2)", "((-1)/2)",
                                "sin(x)", "tg((1/3))", "ctg((-1))", "sin((x+1))",
                                "(sin(x)*sin(y))", "((1*x)+4)", "(a*(b/c))",
                                "((a*b)^c)", "(a+(b+c))", "(a*(b-c))"}) {
        CheckPrint(formula, formula);
    }

    auto tree = ParseFormula(" ((a * b) * (c * d)) ");
    assert(PrintTree(tree, true) == "(a*b*c*d)");
    assert(PrintTree(tree, false) == "((a*b)*(c*d))");
    CheckPrint("(x*sin((a*(b*c))))", "(x*sin((a*b*c)))");
    CheckPrint("((a*(b*c))/(x*y))", "((a*b*c)/(x*y))");
    CheckPrint("(((a*b)*c)*d)", "(a*b*c*d)");
    CheckPrint("(a*(b*(c*d)))", "(a*b*c*d)");
    CheckPrint("((a*b)*(c+d))", "(a*b*(c+d))");
    CheckPrint("((a*b)/(c*d))", "((a*b)/(c*d))");
    CheckPrint("((a/b)*(c*d))", "((a/b)*c*d)");
    CheckPrint("((a*b)^(c*d))", "((a*b)^(c*d))");
    CheckPrint("(((-2)*x)*y)", "((-2)*x*y)");
    CheckPrint("(((1/2)*x)*y)", "((1/2)*x*y)");
    CheckPrint("sqrt(((x*y)*z))", "sqrt((x*y*z))");
    CheckPrint("sin(cos(ln(x)))", "sin(cos(ln(x)))");
}
