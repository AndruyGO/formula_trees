#include "converters/parser.hpp"

#include <cctype>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

// тип значений в стеке
enum class ItemType { 
    Open,       // открывающая скобка
    Node,       // готовый узел или поддерево
    Operation,  // операция
    Function    // имя функции
};

struct Item {
    ItemType type;      // что хранится в элементе
    std::string text;   // название операции или функции
    NodePtr node;       // указатель на узел дерева
};

// является ли символ числом
bool IsDigit(char ch) {
    return ch >= '0' && ch <= '9';
}

// является ли символ буквой английского алфавита
bool IsLetter(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
}

// является ли символ знаком операции (например, + или *)
bool IsOperation(char ch) {
    return ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '^';
}

// является ли строка обозначением функции
bool IsFunction(const std::string& name) {
    return name == "sin" || name == "cos" || name == "tg" ||
           name == "ctg" || name == "ln" || name == "sqrt";
}

/* Проверяем, начинается ли с позиции pos число вида (-1), (1/2), (-1/2).
   Если да, возвращаем его запись без скобок в number и позицию после него в end.
   Положительное целое в лишних скобках, например (1), считается ошибкой.
   
   Параметры:
   input - строка формулы без пробелов,
   pos - позиция открывающей скобки,
   end - сюда функция записывает позицию после закрывающей скобки числа,
   number - сюда записывается число без внешних скобок, например "-1/2" вместо "(-1/2)" */
bool ReadNumber(const std::string& input, std::size_t pos, std::size_t& end, std::string& number) {
    std::size_t i = pos + 1;
    const bool negative = i < input.size() && input[i] == '-'; // проверяем наличие знака
    if (negative) ++i;
    const std::size_t digits = i;
    while (i < input.size() && IsDigit(input[i])) ++i;
    if (i == digits) return false;
    // Находим '/', если это дробь, и преобразуем числитель в число. Для целого числа преобразуется вся строка number.
    const bool fraction = i < input.size() && input[i] == '/';
    if (fraction) {
        ++i;
        const std::size_t denominator = i;
        while (i < input.size() && IsDigit(input[i])) ++i;
        if (i == denominator) return false;
    }
    if ((!negative && !fraction) || i >= input.size() || input[i] != ')') return false;
    number = input.substr(pos + 1, i - pos - 1); // сохраняем строку, заключенную в скобки
    end = i + 1; // сохраняем позицию после )
    return true;
}

/* CloseBracket вызывается, когда парсер встречает закрывающую скобку.
   Он находит соответствующую открывающую скобку в стеке, проверяет содержимое между скобками
   и заменяет его одним готовым поддеревом.

   Параметры:
   stack - стек разобранных элементов,
   formula - исходная формула (она нужна здесь для сообщения об ошибке). */
void CloseBracket(std::vector<Item>& stack, const std::string& formula) {
    std::size_t open = stack.size(); // начинаем поиск с позиции после последнего элемента стека
    while (open > 0 && stack[open - 1].type != ItemType::Open) --open; // ищем последнюю открывающую скобку
    if (open == 0) throw std::invalid_argument("Некорректная формула: '" + formula + "'");
    --open;
    const std::size_t count = stack.size() - open - 1; // считаем ЭЛЕМЕНТЫ стека (не символы) после скобки
    const bool function = open > 0 && stack[open - 1].type == ItemType::Function;
    // если перед открывающей скобкой находится имя функции, значит, мы закрываем скобки её аргумента,
    // если нет, то рассматриваем содержимое как бинарную операцию
    NodePtr result; // будет указывать на новый узел дерева
    std::size_t eraseFrom = open; // индекс, начиная с которого позже нужно удалить обработанные элементы стека
    if (function) { // если функция, после ( должен находится ОДИН готовый узел
        if (count != 1 || stack[open + 1].type != ItemType::Node) throw std::invalid_argument("Некорректная формула: '" + formula + "'");
        result = std::make_shared<TreeNode>(NodeType::Function, stack[open - 1].text, std::vector<NodePtr>{stack[open + 1].node}); // создаем узел
        eraseFrom = open - 1; // нужно удалить не только скобку и аргумент, но и имя функции перед скобкой
    } else { // если это бинарная операция, ожидаем [левый узел] [операция] [правый узел]
        if (count != 3 || stack[open + 1].type != ItemType::Node ||
            stack[open + 2].type != ItemType::Operation || stack[open + 3].type != ItemType::Node) 
                throw std::invalid_argument("Некорректная формула: '" + formula + "'");
        /* создаем узел, где
            stack[open + 2].text - знак операции,
            первый ребёнок - левый операнд,
            второй ребёнок - правый операнд. */
        result = std::make_shared<TreeNode>(NodeType::Operation, stack[open + 2].text, std::vector<NodePtr>{stack[open + 1].node, stack[open + 3].node});
    }
    // Убираем обработанную конструкцию и кладём вместо неё готовый узел.
    stack.resize(eraseFrom); // уменьшает стек, удаляя элемент с индексом eraseFrom и все элементы после него
    stack.push_back({ItemType::Node, {}, result});
}

}

// Основная функция парсера. Она принимает строку с формулой и возвращает готовое дерево TreeContainer
TreeContainer ParseFormula(const std::string& str) {
    // Удаляем пробельные символы перед разбором, исходная строка не меняется.
    std::string input; // новая строка, в которую копируем только непробельные символы
    input.reserve(str.size());
    for (unsigned char ch : str) {
        if (!std::isspace(ch)) input.push_back(static_cast<char>(ch));
    }
    // vector используется как стек: кладём элементы в конец
    std::vector<Item> stack;
    for (std::size_t i = 0; i < input.size();) {
        const char ch = input[i];
        if (ch == '(') {
            // Если это имя функции, то текущая скобка открывает аргумент функции
            const bool afterFunction = !stack.empty() && stack.back().type == ItemType::Function;
            std::size_t end = i;
            std::string number;
            // Если скобка не относится непосредственно к функции, вызываем ReadNumber
            if (!afterFunction && ReadNumber(input, i, end, number)) {
                // Если число распознано, end указывает на позицию сразу после его закрывающей скобки
                const auto slash = number.find('/');                        // Проверяем, является ли число дробью,
                const auto numerator = std::stoll(number.substr(0, slash)); // если да, ищем знаменатель.
                if (numerator == std::numeric_limits<long long>::min()) {
                    throw std::out_of_range("Числитель вне поддерживаемого диапазона");
                }
                // Создаем числовой узел
                stack.push_back({ItemType::Node, {}, std::make_shared<TreeNode>(NodeType::Number, number)});
                i = end;
            } else {
                // Если число не распознано, кладём в стек обычную открывающую скобку.
                stack.push_back({ItemType::Open, {}, nullptr});
                ++i;
            }
        } else if (ch == ')') { // Если встретилась закрывающая скобка,
            // закрытая конструкция заменяется в стеке одним поддеревом.
            CloseBracket(stack, str);
            ++i;
        } else if (IsDigit(ch)) { // Если встретили цифру,
            // читаем все цифры неотрицательного целого числа.
            const std::size_t start = i;
            while (i < input.size() && IsDigit(input[i])) ++i;
            // Создаём узел числа и помещаем его в стек.
            stack.push_back({ItemType::Node, {}, std::make_shared<TreeNode>(NodeType::Number, input.substr(start, i - start))});
        } else if (IsLetter(ch)) { // Если встретилась английская буква:
            // Последовательность букв - либо функция, либо одна переменная.
            const std::size_t start = i;
            while (i < input.size() && IsLetter(input[i])) ++i;
            const std::string word = input.substr(start, i - start);
            if (IsFunction(word)) { // Если функция,
                // проверяем, что сразу после имени функции идёт (.
                if (i == input.size() || input[i] != '(') throw std::invalid_argument("Некорректная формула: '" + str + "'");
                // Сохраняем имя функции в стеке.
                stack.push_back({ItemType::Function, word, nullptr});
            } else if (word.size() == 1) { // Если это одна буква
                // одна английская буква считается переменной. Сразу создаём узел Variable
                stack.push_back({ItemType::Node, {}, std::make_shared<TreeNode>(NodeType::Variable, word)});
            } else {
                throw std::invalid_argument("Некорректная формула: '" + str + "'");
            }
        } else if (IsOperation(ch)) { // Если встретился знак операции, кладём его в стек.
            stack.push_back({ItemType::Operation, std::string(1, ch), nullptr});
            ++i;
        } else {
            throw std::invalid_argument("Некорректная формула: '" + str + "'");
        }
    }
    // Корректная формула должна полностью превратиться в одно дерево. Значит, в стеке должен остаться ровно один элемент типа Node.
    if (stack.size() != 1 || stack[0].type != ItemType::Node) throw std::invalid_argument("Некорректная формула: '" + str + "'");
    return TreeContainer(stack[0].node); // Возвращаем дерево, где stack[0].node - корень построенного дерева.
}
