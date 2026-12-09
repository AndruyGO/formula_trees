#include "core/tree_container.hpp"
#include <iostream>

namespace TestTrees {


NodePtr Num(const std::string& v) {
    return std::make_shared<TreeNode>(NodeType::Number, v);
}
NodePtr Var(const std::string& v) {
    return std::make_shared<TreeNode>(NodeType::Variable, v);
}
NodePtr Op(const std::string& name, const std::vector<NodePtr>& ch) {
    return std::make_shared<TreeNode>(NodeType::Operation, name, ch);
}
NodePtr Func(const std::string& name, const std::vector<NodePtr>& ch) {
    return std::make_shared<TreeNode>(NodeType::Function, name, ch);
}

// 1. Вложенность слева, переменная
TreeContainer MakeTree1() {
    return TreeContainer(Op("-", {Op("*", {Num("2"), Var("x")}), Num("4")}));
}

// 2. Вложенность в обоих операндах
TreeContainer MakeTree2() {
    return TreeContainer(Op("*", {
        Op("+", {Num("1"), Var("x")}),
        Op("-", {Num("7"), Var("y")})
    }));
}

// 3. Глубокое дерево с функцией
TreeContainer MakeTree3() {
    return TreeContainer(Op("-", {
        Op("+", {Num("1"), Op("*", {Num("2"), Func("sin", {Var("x")})})}),
        Op("/", {
            Op("+", {Num("4"), Num("5")}),
            Op("-", {Num("6"), Num("1")})
        })
    }));
}

// 4. Левая цепочка с рациональным числом
TreeContainer MakeTree4() {
    return TreeContainer(Op("+", {
        Op("+", {
            Op("+", {Num("1/2"), Num("2")}),
            Var("x")
        }),
        Num("4")
    }));
}

// 5. Больше двух детей, функция с тремя аргументами
TreeContainer MakeTree5() {
    return TreeContainer(Op("*", {
        Op("+", {Num("1"), Num("2"), Num("3")}),
        Func("max", {Num("10"), Var("x"), Num("1")})
    }));
}

// 6. Дерево из логотипа
TreeContainer MakeLogoTree() {
    return TreeContainer(Op("+", {
        Op("*", {Num("3"), Var("x")}),
        Func("sqrt", {Var("y")})
    }));
}

// 7. Крайний случай: одно число
TreeContainer MakeSingleTree() {
    return TreeContainer(Num("5"));
}

void RunTests() {
    for (auto make : {MakeTree1, MakeTree2, MakeTree3, MakeTree4,
                      MakeTree5, MakeLogoTree, MakeSingleTree}) {
        std::cout << make().ToString() << "\n";
    }
}
}