#pragma once
#include <Heap.h>
// #include <bits/stdc++.h>

template <typename V>

class Priority_q {
public:
    Heap <pair <int, V>> s;
    Priority_q(int n);
    void destruct();
    V find_max();
    void insert(int prior, V val);
    V extract_max();
    void erase_max();
    void blend_in(int pos, Priority_q r);

};
#include "Priority_q.tpp"