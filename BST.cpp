#include <iostream>
#include <random>
#include "BST.h"
 
typedef long long ll; 
typedef unsigned long long ull; 
typedef long double ld; 
     
using  namespace std;


 
// Тут написано декартово дерево по явному ключу

mt19937 r(239239239);

node::node(int val) {
    this -> x = val;
    this -> y = r();
    this -> sz = 1;
}
int BST::get_size(node * root) {
    if (root == nullptr) return 0;
    return root -> sz;
}
void BST::update(node * root) {
    if (root == nullptr) return;
    root -> sz = get_size(root -> lef) + get_size(root -> rig) + 1;
}
void BST::destruct (node * pos) {
    if (pos == nullptr) return;
    if (pos -> lef != nullptr) destruct(pos -> lef);
    if (pos -> rig != nullptr) destruct(pos -> rig);
    delete pos;
}
node * BST::merge(node * root1, node * root2) {
    if (root1 == nullptr) return root2;
    if (root2 == nullptr) return root1;
    if (root1 -> y < root2 -> y) {
        auto root3 = merge(root1, root2 -> lef);
        root2 -> lef = root3;
        update(root2);
        return root2;
    } else {
        auto root3 = merge(root1 -> rig, root2);
        root1 -> rig = root3;
        update(root1);
        return root1;
    }
}
pair <node *, node *> BST::split(node * root1, int val) {
    if (root1 == nullptr) return {nullptr, nullptr};
    if (root1 -> x >= val) {
        auto [root2, root3] = split(root1 -> lef, val);
        root1 -> lef = root3;
        update(root1);
        return {root2, root1};
    } else {
        auto [root2, root3] = split(root1 -> rig, val);
        root1 -> rig = root2;
        update(root1);
        return {root1, root3};
    }
}
void BST::insert(int val) {
    node * el = new node (val);
    auto [root1, root2] = split(root_main, val);
    root_main = merge(merge(root1, el), root2);
}
void BST::print(node * root) {
    if (root == nullptr) return;
    print(root -> lef);
    cout << root -> x << " ! \n";
    print(root -> rig);
}
void BST::erase( int val) {
    auto [root1, root23] = split(root_main, val);
    auto [root2, root3] = split(root23, val + 1);
    if (root2 != nullptr) {
        destruct(root2);
    }
    root_main = merge(root1, root3);
}
bool BST::contains(int val) {
    auto [root1, root23] = split(root_main, val);
    auto [root2, root3] = split(root23, val + 1);
    root_main = merge(merge(root1, root2), root3);
    if (root2 != nullptr) return true;
    return false;
}
bool BST::empty() {
    return this -> root_main == nullptr;
}
void BST::stack_in(node* root, vector<int>& out) {
    if (!root) return;
    stack_in(root->lef, out);
    out.push_back(root->x);
    stack_in(root->rig, out);
}

vector<int> BST::get_full_stack(node* root) {
    std::vector<int> v;
    stack_in(root, v);
    return v;
}




