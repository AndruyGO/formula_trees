// test_trees.h
#ifndef TEST_TREES_HPP
#define TEST_TREES_HPP

#include <memory>
#include <string>
#include <vector>

#include "core/tree_container.hpp"

namespace TestTrees {


// Вспомогательные функции для сборки узлов
NodePtr Num(const std::string& value);
NodePtr Var(const std::string& name);
NodePtr Op(const std::string& name, const std::vector<NodePtr>& children);
NodePtr Func(const std::string& name, const std::vector<NodePtr>& children);

// Готовые деревья для тестов
TreeContainer MakeTree1();       // -(*(2, x), 4)
TreeContainer MakeTree2();       // *(+(1, x), -(7, y))
TreeContainer MakeTree3();       // -(+(1, *(2, sin(x))), /(+(4, 5), -(6, 1)))
TreeContainer MakeTree4();       // +(+(+(1/2, 2), x), 4)
TreeContainer MakeTree5();       // *(+(1, 2, 3), max(10, x, 1))
TreeContainer MakeLogoTree();    // +(*(3, x), sqrt(y))
TreeContainer MakeSingleTree();  // 5

// Печатает ToString() всех деревьев выше
void RunTests();

}  // namespace test_trees

#endif


/*
Деревья:
-(*(2, x), 4)
*(+(1, x), -(7, y))
-(+(1, *(2, sin(x))), /(+(4, 5), -(6, 1)))
+(+(+(1/2, 2), x), 4)
*(+(1, 2, 3), max(10, x, 1))
+(*(3, x), sqrt(y))
5

*/