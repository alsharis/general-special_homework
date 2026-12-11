#pragma once 
#include <iostream>
#include <vector>

using namespace std;
struct node {
    int val = 0;
    node * next = nullptr;
    node (int cc);
};
struct Circul {
    node * head = nullptr;
    int sz = 0;
    bool contains(int val)  ;
    void print() ;
    bool is_empty() ;
    int size() ;
    node * push_back(int val) ;
    void push_front(int val) ;
    void pop_back() ;
    void pop_front() ;
    vector<int> to_vector() ;


};