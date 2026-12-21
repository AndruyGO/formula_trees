#include "modules/reorder.hpp"
#include "core/tree_container.hpp"
#include "core/tree_node.hpp"
#include "converters/printer_priority.hpp"

#include <algorithm>
#include <vector>
#include <string>
#include <memory>

namespace {

// Категории множителей для сортировки
enum class FactorCategory : int {
    Number = 0,          // числовой коэффициент
    Variable = 1,        // переменная
    SqrtVariable = 2,    // sqrt(переменная)
    PowerFunc = 3,       // степенная функция
    ExpFunc = 4,         // показательная функция
    LogFunc = 5,         // логарифмическая функция
    TrigFunc = 6,        // тригонометрическая функция
    Other = 7            // всё остальное
};

// Порядок тригонометрических функций: sin, cos, tg, ctg
int TrigOrder(const std::string& name) {
    if (name == "sin") return 0;
    if (name == "cos") return 1;
    if (name == "tg")  return 2;
    if (name == "ctg") return 3;
    return 4;
}

// Определяем категорию множителя
FactorCategory GetCategory(const NodePtr& node) {
    if (!node) return FactorCategory::Other;

    if (node->type == NodeType::Number) {
        return FactorCategory::Number;
    }

    if (node->type == NodeType::Variable) {
        return FactorCategory::Variable;
    }

    if (node->type == NodeType::Function) {
        if (node->name == "sqrt" && node->children.size() == 1 &&
            node->children[0] && node->children[0]->type == NodeType::Variable) {
            return FactorCategory::SqrtVariable;
        }
        if (node->name == "ln") {
            return FactorCategory::LogFunc;
        }
        if (node->name == "sin" || node->name == "cos" ||
            node->name == "tg"  || node->name == "ctg") {
            return FactorCategory::TrigFunc;
        }
        // прочие функции — в конец
        return FactorCategory::Other;
    }

    if (node->type == NodeType::Operation && node->name == "^") {
        // Степенная: x^n, где основание — переменная/число, показатель — число
        // Показательная: a^x, где основание — число, показатель — переменная
        if (node->children.size() == 2) {
            const NodePtr& base = node->children[0];
            const NodePtr& exp  = node->children[1];
            bool baseIsVar = base && base->type == NodeType::Variable;
            bool expIsVar  = exp  && exp->type  == NodeType::Variable;
            if (expIsVar && !baseIsVar) {
                return FactorCategory::ExpFunc;   // a^x
            }
            return FactorCategory::PowerFunc;     // x^n и прочее
        }
        return FactorCategory::PowerFunc;
    }

    return FactorCategory::Other;
}

// Ключ для сортировки внутри категории
struct SortKey {
    FactorCategory cat;
    std::string varName;   // для Variable / SqrtVariable
    int trigOrder;         // для TrigFunc
    std::string funcName;  // для функций
    std::string raw;       // запасной ключ

    bool operator<(const SortKey& o) const {
        if (cat != o.cat) return (int)cat < (int)o.cat;
        if (cat == FactorCategory::Variable || cat == FactorCategory::SqrtVariable) {
            return varName < o.varName;
        }
        if (cat == FactorCategory::TrigFunc) {
            if (trigOrder != o.trigOrder) return trigOrder < o.trigOrder;
            return raw < o.raw;
        }
        return raw < o.raw;
    }
};

SortKey MakeKey(const NodePtr& node) {
    SortKey k;
    k.cat = GetCategory(node);
    k.varName.clear();
    k.trigOrder = 0;
    k.funcName.clear();
    k.raw.clear();

    if (k.cat == FactorCategory::Variable) {
        k.varName = node->name;
    } else if (k.cat == FactorCategory::SqrtVariable) {
        k.varName = node->children[0]->name;
    } else if (k.cat == FactorCategory::TrigFunc) {
        k.funcName = node->name;
        k.trigOrder = TrigOrder(node->name);
    } else if (node->type == NodeType::Function) {
        k.funcName = node->name;
    }
    return k;
}

// Собираем "плоский" список множителей из дерева, раскрывая вложенные умножения
// (так как умножение ассоциативно и коммутативно)
void CollectFactors(const NodePtr& node, std::vector<NodePtr>& out) {
    if (!node) return;
    if (node->type == NodeType::Operation && node->name == "*") {
        for (const auto& ch : node->children) {
            CollectFactors(ch, out);
        }
    } else {
        out.push_back(node);
    }
}

// Строим лево-ассоциативное дерево умножения из списка множителей
NodePtr BuildProduct(const std::vector<NodePtr>& factors) {
    if (factors.empty()) return nullptr;
    if (factors.size() == 1) return NodePtr(TreeNode::Clone(*factors[0]));

    NodePtr result = NodePtr(TreeNode::Clone(*factors[0]));
    for (size_t i = 1; i < factors.size(); ++i) {
        NodePtr right = NodePtr(TreeNode::Clone(*factors[i]));
        auto op = std::make_shared<TreeNode>(
            NodeType::Operation, "*", std::vector<NodePtr>{result, right});
        result = op;
    }
    return result;
}

// Рекурсивная перестановка
NodePtr ReorderNode(const NodePtr& node) {
    if (!node) return nullptr;

    // Сначала рекурсивно обрабатываем детей
    std::vector<NodePtr> newChildren;
    newChildren.reserve(node->children.size());
    for (const auto& ch : node->children) {
        newChildren.push_back(ReorderNode(ch));
    }

    // Если это умножение — собираем множители и сортируем
    if (node->type == NodeType::Operation && node->name == "*") {
        std::vector<NodePtr> factors;
        for (const auto& ch : newChildren) {
            CollectFactors(ch, factors);
        }

        // Стабильная сортировка по ключу
        std::stable_sort(factors.begin(), factors.end(),
            [](const NodePtr& a, const NodePtr& b) {
                return MakeKey(a) < MakeKey(b);
            });

        return BuildProduct(factors);
    }

    // Иначе — просто клонируем узел с новыми детьми
    auto res = std::make_shared<TreeNode>(node->type, node->name, newChildren);
    if (node->type == NodeType::Number) {
        res->value = node->value;
    }
    return res;
}

} // namespace

TreeContainer ReorderMultipliers(const TreeContainer& tree) {
    NodePtr newRoot = ReorderNode(tree.GetRoot());
    return TreeContainer(newRoot);
}