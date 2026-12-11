#pragma once
#include <iostream>

using namespace std;
struct node {
    node * lef = nullptr, * rig = nullptr;
    int sz = 0;
    int x, y;
    node (int val);
};
struct BST {
    node * root_main = nullptr;
    int get_size(node * root);
    void update(node * root) ;
    node * merge(node * root1, node * root2);
    pair <node *, node *> split(node * root1, int val);
    void insert(int val);
    void print(node * root);
    void erase(int val);
    bool contains(int val);
    bool empty();
    void destruct(node * pos);
    void stack_in(node* root, vector<int>& out) ;
    vector<int> get_full_stack(node* root) ;


};
