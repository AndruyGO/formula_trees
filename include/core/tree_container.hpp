#ifndef TREE_CONTAINER_HPP
#define TREE_CONTAINER_HPP

#include "formula_container.hpp"
#include "tree_node.hpp"


class TreeContainer : public FormulaContainer {
private:
    std::shared_ptr<TreeNode> root;

public:
    explicit TreeContainer(std::shared_ptr<TreeNode> tree_root);
    TreeContainer();
    
    ~TreeContainer() override = default;

    /*
    TreeContainer(const TreeContainer&) = delete;
    TreeContainer& operator=(const TreeContainer&) = delete;

    TreeContainer(TreeContainer&&) noexcept = default;
    TreeContainer& operator=(TreeContainer&&) noexcept = default;
    */

    ContainerTypes GetType() const override;
    std::string ToString() const override;
    Rational Calculate(const std::map<std::string, Rational>& vars) const override;
    
    const TreeNode* GetRoot() const { return root.get(); }
};

#endif