#include "modules/like_terms.hpp"


static void CollectTerms(const NodePtr &node,int sign,std::vector<Term> &terms){
        if (node->name == "+" and node->children.size() == 2){
            CollectTerms(node->children[0],sign,terms);
            CollectTerms(node->children[1],sign,terms);
        }
        else if(node->name == "-" and node->children.size() == 2){
            CollectTerms(node->children[0],sign,terms);
            CollectTerms(node->children[1],-sign,terms);
        }
        else{
            terms.push_back({node,sign});
        }
}
static bool SameNodes(const NodePtr &main,const NodePtr &other){
    if (!main || !other) return !main && !other;
    if (!(main->type == other->type and main->name == other->name and main->children.size() == other->children.size())) return false;
    if (main->type == NodeType::Number && main->value != other->value) return false;
    for (int i = 0;i<main->children.size();i++){
        if (!SameNodes(main->children[i],other->children[i])) return false;
    }
    return true;
}
static NodePtr MakeTerm(const Group& g) {
    if (g.coef == Rational(0)) return nullptr;
    if (!g.body) return std::make_shared<TreeNode>(NodeType::Number, g.coef.ToString());
    if (g.coef.IsOne()) return g.body;
    NodePtr coefNode = std::make_shared<TreeNode>(NodeType::Number, g.coef.ToString());
    return std::make_shared<TreeNode>(NodeType::Operation, "*",
                                      std::vector<NodePtr>{coefNode, g.body});
}

static NodePtr Build(const std::vector<Group>& groups, size_t i) {
    if (i == groups.size()) return nullptr;       

    NodePtr term = MakeTerm(groups[i]);
    NodePtr rest = Build(groups, i + 1);          

    if (!term) return rest;                        
    if (!rest) return term;                       
    return std::make_shared<TreeNode>(NodeType::Operation, "+",
                                      std::vector<NodePtr>{term, rest});
}

static TreeContainer CreateNewTree(const std::vector<Group>& groups) {
    NodePtr result = Build(groups, 0);
    if (!result) result = std::make_shared<TreeNode>(NodeType::Number, "0");
    return TreeContainer(result);
}
TreeContainer GroupLikeTerms(const TreeContainer& tree){
    if (!tree.GetRoot()) return TreeContainer();
    NodePtr root = TreeNode::Clone(*tree.GetRoot());
    std::vector<Term> terms;
    std::vector<Group> groups;
    CollectTerms(root,1,terms);
    for (const Term& t : terms) {
        NodePtr body = t.node;
        Rational coef(t.sign);
        if (t.node->type == NodeType::Number) {
            coef = Rational(t.sign) * t.node->value;   
            body = nullptr;                            
        }
        else if (t.node->type == NodeType::Operation && t.node->children.size() == 2) {
            const NodePtr& l = t.node->children[0];
            const NodePtr& r = t.node->children[1];

            if (t.node->name == "*") {
                if (l->type == NodeType::Number) {
                    coef = Rational(t.sign) * l->value;
                    body = r;
                } else if (r->type == NodeType::Number) {
                    coef = Rational(t.sign) * r->value;
                    body = l;
                }
            } else if (t.node->name == "/") {
                if (r->type == NodeType::Number && r->value.num != 0) {
                    long long n = r->value.num;
                    long long s = (n < 0) ? -t.sign : t.sign;
                    long long new_den = (n < 0) ? -n : n;
                    coef = Rational(s * r->value.den, new_den);
                    body = l;
                }
            }
        }

        bool found = false;
        for (Group& g : groups) {
            if (SameNodes(g.body, body)) {
                g.coef = Rational(g.coef.num * coef.den + coef.num * g.coef.den,
                                g.coef.den * coef.den); 
                found = true;
                break;
            }
        }
        if (!found) groups.push_back({body, coef});
}
    return CreateNewTree(groups);
    
};
//tests
//-(*(2, x), 4)   ->   +(*(2, x), -4)
//*(+(1, x), -(7, y))   ->   *(+(1, x), -(7, y))
//-(+(1, *(2, sin(x))), /(+(4, 5), -(6, 1)))   ->   +(1, +(*(2, sin(x)), *(-1, /(+(4, 5), -(6, 1)))))
//+(+(+(1/2, 2), x), 4)   ->   +(13/2, x)
//*(+(1, 2, 3), max(10, x, 1))   ->   *(+(1, 2, 3), max(10, x, 1))