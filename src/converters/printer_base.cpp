#include "converters/printer_base.hpp"

#include <stdexcept>

namespace {
// Рекурсивно дописываем поддерево в общую строку в инфиксном порядке.
void AppendNode(const NodePtr& node, std::string& result, bool useAssociativity,
                bool parentIsMultiplication) {
    if (!node)
        throw std::invalid_argument("Пустой узел дерева");

    switch (node->type) {
        case NodeType::Number: {
            // Скобки обязательны для отрицательных чисел и дробей.
            const bool needsBrackets = node->value.num < 0 || node->value.den != 1;
            if (needsBrackets)
                result += '(';
            result += node->value.ToString();
            if (needsBrackets)
                result += ')';
            return;
        }
        case NodeType::Variable:
            result += node->name;
            return;
        case NodeType::Function:
            if (node->children.size() != 1)
                throw std::invalid_argument("У функции должен быть один аргумент");
            result += node->name;
            result += '(';
            // Аргумент функции начинает новую цепочку операций.
            AppendNode(node->children[0], result, useAssociativity, false);
            result += ')';
            return;
        case NodeType::Operation: {
            if (node->children.size() != 2)
                throw std::invalid_argument("У операции должно быть два операнда");

            // В цепочке умножений скобки ставим только вокруг всего произведения.
            const bool isMultiplication = node->name == "*";
            const bool skipBrackets = useAssociativity && parentIsMultiplication
                                      && isMultiplication;
            if (!skipBrackets)
                result += '(';
            AppendNode(node->children[0], result, useAssociativity, isMultiplication);
            result += node->name;
            AppendNode(node->children[1], result, useAssociativity, isMultiplication);
            if (!skipBrackets)
                result += ')';
            return;
        }
    }
    throw std::invalid_argument("Неизвестный тип узла");
}
}

std::string PrintTree(const TreeContainer& tree, bool useAssociativity) {
    std::string result;
    AppendNode(tree.GetRoot(), result, useAssociativity, false);
    return result;
}
