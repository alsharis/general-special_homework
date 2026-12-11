#pragma once
#include <bits/stdc++.h>
using namespace std;

struct node {
    array <node * , 26> alp;
    bool is_terminal = false;
    node () ;

};
class Trie {
public:
    Trie ();
    node * root = nullptr;
    void add_str(string s) ;
    bool find (string s);
    void destruct(node * pos);
};
