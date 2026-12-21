#include "modules/differentiator.hpp"

#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

// Конструкторы узлов
static NodePtr MakeNumber(const Rational& r) {
    return std::make_shared<TreeNode>(NodeType::Number, r.ToString());
}

static NodePtr MakeOperation(const std::string& op, NodePtr left, NodePtr right) {
    return std::make_shared<TreeNode>(NodeType::Operation, op,
                                      std::vector<NodePtr>{left, right});
}

static NodePtr MakeFunction(const std::string& fn, NodePtr arg) {
    return std::make_shared<TreeNode>(NodeType::Function, fn,
                                      std::vector<NodePtr>{arg});
}

static NodePtr Copy(const NodePtr& node) {
    return TreeNode::Clone(*node);
}

// -a записываем как (-1)*a
static NodePtr Negate(NodePtr node) {
    return MakeOperation("*", MakeNumber(-1), node);
}

// Зависит ли поддерево от переменной дифференцирования
static bool DependsOn(const NodePtr& node, const std::string& var) {
    if (node->type == NodeType::Variable) return node->name == var;
    for (const NodePtr& child : node->children) {
        if (DependsOn(child, var)) return true;
    }
    return false;
}

// Рекурсивное дифференцирование
static NodePtr DiffNode(const NodePtr& node, const std::string& var);

static NodePtr DiffPower(const NodePtr& u, const NodePtr& v, const std::string& var) {
    const bool baseDepends = DependsOn(u, var);
    const bool expDepends = DependsOn(v, var);

    if (!baseDepends && !expDepends) return MakeNumber(0);

    if (!expDepends) {
        // степенная функция: (u^c)' = c * u^(c-1) * u'
        NodePtr newExp = (v->type == NodeType::Number)
            ? MakeNumber(Rational(v->value.num - v->value.den, v->value.den))
            : MakeOperation("-", Copy(v), MakeNumber(1));
        NodePtr power = MakeOperation("^", Copy(u), newExp);
        return MakeOperation("*",
            MakeOperation("*", Copy(v), power),
            DiffNode(u, var));
    }

    if (!baseDepends) {
        // показательная функция: (a^v)' = a^v * ln(a) * v'
        return MakeOperation("*",
            MakeOperation("*",
                MakeOperation("^", Copy(u), Copy(v)),
                MakeFunction("ln", Copy(u))),
            DiffNode(v, var));
    }

    // общий случай: (u^v)' = u^v * (v'*ln(u) + v*(u'/u))
    NodePtr term1 = MakeOperation("*", DiffNode(v, var), MakeFunction("ln", Copy(u)));
    NodePtr term2 = MakeOperation("*", Copy(v),
        MakeOperation("/", DiffNode(u, var), Copy(u)));
    return MakeOperation("*",
        MakeOperation("^", Copy(u), Copy(v)),
        MakeOperation("+", term1, term2));
}

static NodePtr DiffOperation(const NodePtr& node, const std::string& var) {
    if (node->children.size() != 2)
        throw std::invalid_argument("У операции должно быть два операнда");

    const std::string& op = node->name;
    const NodePtr& u = node->children[0];
    const NodePtr& v = node->children[1];

    if (op == "^") return DiffPower(u, v, var);

    NodePtr du = DiffNode(u, var);
    NodePtr dv = DiffNode(v, var);

    if (op == "+" || op == "-") return MakeOperation(op, du, dv);

    if (op == "*") {
        // (u*v)' = u'*v + u*v'
        return MakeOperation("+",
            MakeOperation("*", du, Copy(v)),
            MakeOperation("*", Copy(u), dv));
    }

    if (op == "/") {
        // (u/v)' = (u'*v - u*v') / v^2
        NodePtr num = MakeOperation("-",
            MakeOperation("*", du, Copy(v)),
            MakeOperation("*", Copy(u), dv));
        NodePtr den = MakeOperation("^", Copy(v), MakeNumber(2));
        return MakeOperation("/", num, den);
    }

    throw std::invalid_argument("Неизвестная операция: " + op);
}

static NodePtr DiffFunction(const NodePtr& node, const std::string& var) {
    if (node->children.size() != 1)
        throw std::invalid_argument("У функции должен быть один аргумент");

    const std::string& fn = node->name;
    const NodePtr& arg = node->children[0];
    NodePtr darg = DiffNode(arg, var);

    if (fn == "sin") {
        return MakeOperation("*", MakeFunction("cos", Copy(arg)), darg);
    }
    if (fn == "cos") {
        return MakeOperation("*", Negate(MakeFunction("sin", Copy(arg))), darg);
    }
    if (fn == "tg") {
        NodePtr den = MakeOperation("^", MakeFunction("cos", Copy(arg)), MakeNumber(2));
        return MakeOperation("/", darg, den);
    }
    if (fn == "ctg") {
        NodePtr den = MakeOperation("^", MakeFunction("sin", Copy(arg)), MakeNumber(2));
        return MakeOperation("/", Negate(darg), den);
    }
    if (fn == "ln") {
        return MakeOperation("/", darg, Copy(arg));
    }
    if (fn == "sqrt") {
        NodePtr den = MakeOperation("*", MakeNumber(2), MakeFunction("sqrt", Copy(arg)));
        return MakeOperation("/", darg, den);
    }

    throw std::invalid_argument("Неизвестная функция: " + fn);
}

static NodePtr DiffNode(const NodePtr& node, const std::string& var) {
    switch (node->type) {
        case NodeType::Number:
            return MakeNumber(0);
        case NodeType::Variable:
            return MakeNumber(node->name == var ? 1 : 0);
        case NodeType::Operation:
            return DiffOperation(node, var);
        case NodeType::Function:
            return DiffFunction(node, var);
    }
    throw std::invalid_argument("Неизвестный тип узла");
}


// Публичная функция
TreeContainer Differentiate(const TreeContainer& tree, const std::string& var) {
    if (!tree.GetRoot()) return TreeContainer();
    return TreeContainer(DiffNode(tree.GetRoot(), var));
}

