#include "core/tree_container.hpp"
#include "core/suffix_container.hpp"
#include "core/prefix_container.hpp"
#include <iostream>


void tts_recursion(SuffixContainer& res, NodePtr& node) {
    if (node->type == NodeType::Operation) {
        tts_recursion(res, node->children.front());
        tts_recursion(res, node->children.back());
    }
    if (node->type == NodeType::Function)
        tts_recursion(res, node->children.back());
  
    res.expression.push_back(*node);

}

SuffixContainer tree_to_suffix(TreeContainer& tree) {
    auto tmp = tree.GetRoot();
    SuffixContainer res = SuffixContainer({});
    tts_recursion(res, tmp);
    return res;
}

void ttp_recursion(PrefixContainer& res, NodePtr& node) {
    res.expression.push_back(*node);
    
    if (node->type == NodeType::Operation) {
        ttp_recursion(res, node->children.front());
        ttp_recursion(res, node->children.back());
    }
    if (node->type == NodeType::Function)
        ttp_recursion(res, node->children.back());
  

}

PrefixContainer tree_to_prefix(TreeContainer& tree) {
    auto tmp = tree.GetRoot();
    PrefixContainer res = PrefixContainer({});
    ttp_recursion(res, tmp);
    return res;
}

NodePtr stf_recursion(SuffixContainer& suff, int& idx) {
    auto suff_node = suff.expression[idx--];


    NodePtr tree_node = std::make_shared<TreeNode>(suff_node.type, suff_node.ToString());


    if (tree_node->type == NodeType::Operation) {
        tree_node->children.resize(2);
        tree_node->children[1] = stf_recursion(suff, idx);
        tree_node->children[0] = stf_recursion(suff, idx);
    }
    else if (tree_node->type == NodeType::Function) {
        tree_node->children.push_back(stf_recursion(suff, idx));
    }
    return tree_node;

}

TreeContainer suffix_to_tree(SuffixContainer& suff) {
    int idx = suff.expression.size()-1;
    return TreeContainer(stf_recursion(suff, idx));

}

NodePtr ptf_recursion(PrefixContainer& pref, int& idx) {
    auto pref_node = pref.expression[idx++];


    NodePtr tree_node = std::make_shared<TreeNode>(pref_node.type, pref_node.ToString());




    if (tree_node->type == NodeType::Operation) {
        tree_node->children.resize(2);
        tree_node->children[0] = ptf_recursion(pref, idx);
        tree_node->children[1] = ptf_recursion(pref, idx);
    }
    else if (tree_node->type == NodeType::Function) {
        tree_node->children.push_back(ptf_recursion(pref, idx));
    }
    return tree_node;

}

TreeContainer prefix_to_tree(PrefixContainer& pref) {
    int idx = 0;
    return TreeContainer(ptf_recursion(pref, idx));

}
