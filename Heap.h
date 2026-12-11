#pragma once
#include <vector>

using namespace std;

template <typename V>
struct Heap {
    Heap() {}
    vector<V> heap;
    int last;
    void build(int n);
    void sift_up(int pos) ;
    void sift_down(int pos);
    void add(V x) ;
    void del();
    void print(int pos);
    int get_size();
    void destruct();
};
#include "Heap.tpp"
