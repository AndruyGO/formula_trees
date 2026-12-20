#include "converters/printer_priority.hpp"

#include <stdexcept>
#include <string>

// Чем больше значение, тем выше приоритет
int GetPriority(const NodePtr& node) {
    if (!node)
        throw std::invalid_argument("Пустой узел дерева");
    // Число, переменная или вызов функции (приоритет - 4)
    if (node->type != NodeType::Operation)
        return 4;
    // Приоритеты операций
    if (node->name == "+" || node->name == "-") 
        return 1;
    if (node->name == "*" || node->name == "/") 
        return 2;
    if (node->name == "^")
        return 3;
    throw std::invalid_argument("Неизвестная операция: " + node->name);
}


bool NeedsBrackets(const NodePtr& parent, const NodePtr& child, bool isRightChild) {
    // Для числа учитываем отрицательный знак и дробную запись
    if (child->type == NodeType::Number) {
        bool negative = child->value.num < 0;
        bool fraction = child->value.den != 1;

        if (negative && (isRightChild || parent->name == "^"))
            return true;
        // Дроби: 
        // При сложении и вычитании дробь может быть без скобок
        if (fraction && parent->name != "+" && parent->name != "-")
            return true;
        return false;
    }

    int parentPriority = GetPriority(parent);
    int childPriority = GetPriority(child);
    // Если приоритет родителя больше, приоритета ребёнка нужны скобки
    if (childPriority < parentPriority)
        return true;
   // Приоритет ребёнка выше, значит скобки не нужны
    if (childPriority > parentPriority)
        return false;

    // Если приоритеты равны:
    if (parent->name == "^")    //Степень читается справа налево
        return !isRightChild;
    // При равных приоритетах для +, -, *, /
    // Левому ребёнку скобки не нужны
    if (!isRightChild)
        return false;

    // Сложение ассоциативно, поэтому у него убираем скобки 
    if (parent->name == "+" && child->name == "+")
        return false; 
    // Умножение ассоциативно, можно убрать скобки
    if (parent->name == "*" && child->name == "*")
        return false;
    // Для остальных правых поддеревьев скобки оставляем
    return true;
}


// Превращает узел и его поддерево в строку
std::string PrintNode(const NodePtr& node) {
    if (!node)
        throw std::invalid_argument("Пустой узел дерева");

    if (node->type == NodeType::Number)
        return node->value.ToString();
    if (node->type == NodeType::Variable)
        return node->name;
    if (node->type == NodeType::Function) {
        if (node->children.size() != 1)
            throw std::invalid_argument("У функции должен быть один аргумент");
        return node->name + "(" + PrintNode(node->children[0]) + ")";
    }

    if (node->type == NodeType::Operation) {
        if (node->children.size() != 2)
            throw std::invalid_argument("У операции должно быть два операнда");
        const NodePtr& left = node->children[0];
        const NodePtr& right = node->children[1];

        std::string leftText = PrintNode(left);
        std::string rightText = PrintNode(right);
        if (NeedsBrackets(node, left, false))
            leftText = "(" + leftText + ")";
        if (NeedsBrackets(node, right, true))
            rightText = "(" + rightText + ")";
        return leftText + node->name + rightText;
    }
    throw std::invalid_argument("Неизвестный тип узла");
}

std::string PrintTreePriority(const TreeContainer& tree) {
    return PrintNode(tree.GetRoot());
}