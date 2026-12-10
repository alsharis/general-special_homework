#pragma once
#include <iostream>
#include <random>
#include "BST.h"

#define pb push_back
typedef long long ll; 
typedef unsigned long long ull; 
typedef long double ld; 
     
using  namespace std;


 
// Тут написано декартово дерево по явному ключу

mt19937 r(239239239);

template<typename V>
bool Node<V>::operator<(Node c)  {
    if (x != c.x) return x < c.x;
    return prior < c.prior;
}

template <typename V>
Node<V>::Node(V val, int prio) {
    this -> x = val;
    this -> y = r();
    this -> sz = 1;
    this -> prior = prio;
}
template <typename V>
int BST<V>::get_size(Node<V> * root) {
    if (root == nullptr) return 0;
    return root -> sz;
}
template <typename V>
void BST<V>::update(Node<V> * root) {
    if (root == nullptr) return;
    root -> sz = get_size(root -> lef) + get_size(root -> rig) + 1;
}
template <typename V>
Node<V> * BST<V>::merge(Node<V> * root1, Node<V> * root2) {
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
template <typename V>
pair <Node<V> *, Node<V> *> BST<V>::split(Node<V> * root1, Node<V> val) {
    if (root1 == nullptr) return {nullptr, nullptr};
    if (!((*root1) < val)) {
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
template <typename V>
void BST<V>::insert(V val) {
    Node<V> * el = new Node<V> (val, 0);
    auto [root1, root2] = split(root_main, *el);
    root_main = merge(merge(root1, el), root2);
}
template <typename V>
void BST<V>::print(Node<V> * root) {
    if (root == nullptr) return;
    print(root -> lef);
    // cout << "AH " << endl;
    // cout << (root -> x).val << " ! endl" << endl;
    print(root -> rig);
}
template <typename V>
void BST<V>::destruct(Node<V> * root) {
    if (root == nullptr) return;
    destruct(root -> lef);
    destruct(root -> rig);
    delete root;
}
template <typename V>
void BST<V>::erase( V val) {
    // cout << "@#@ " << endl;
    // cout << val.val << " " << endl;
    auto [root1, root23] = split(root_main, {val, 0});
    // print(root23);
    // cout << root1 -> x << endl;
    auto [root2, root3] = split(root23, {val, 1});
    root_main = merge(root1, root3);
    if (root2 != nullptr) {
        // cout << "@#" << endl;
        // print(root2);
        delete root2;
    }
}
template <typename V>
void BST<V>:: stack_in(Node <V> * root, vector<V> & ans) {
    if (root == nullptr) return;
    stack_in(root -> lef, ans);
    ans.pb(root -> x);
    stack_in(root -> rig, ans);
}
template <typename V>
vector<V> BST<V>::get_full_stack () {
    vector<V> ans;
    stack_in(root_main, ans);
    return ans;
}
template <typename V>
Node <V> * BST<V>::contains(V val) {
    // cout << "CINTA " << endl;
    auto [root1, root23] = split(root_main, {val, 0});
    // cout << "GTERA " << endl;
    auto [root2, root3] = split(root23, {val, 1});
    // print(root1);
    // print(root2);
    // print(root3);
    root_main = merge(merge(root1, root2), root3);
    if (root2 != nullptr) return root2;
    return nullptr;
}
template <typename V>
bool BST<V>::empty() {
    return this -> root_main == nullptr;
}



