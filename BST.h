#pragma once
#include <iostream>
using namespace std;


template <typename V>

struct Node {
    Node * lef = nullptr, * rig = nullptr;
    int sz = 0;
    int y, prior = 0;
    V x;
    Node (V val, int prio);
    bool operator < (Node c);
};
template <typename V>
struct BST {
private:
    void stack_in(Node <V> * root, vector<V> & ans) ;


public:
    Node<V> * root_main = nullptr;
    int get_size(Node<V> * root);
    void update(Node<V> * root) ;
    Node<V> * merge(Node<V> * root1, Node<V> * root2);
    pair <Node<V> *, Node<V> *> split(Node<V> * root1, Node <V>  val);
    void insert(V val);
    vector<V> get_full_stack();
    void print(Node<V> * root);
    void erase(V val);
    Node <V> * contains(V val);
    void destruct (Node <V> * root);
    bool empty();

};

#include "BST.tpp"