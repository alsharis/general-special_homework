#pragma once
#include <vector>

using namespace std;

struct Node {
    int value;
    Node (int svalue);
};
struct Heap {
    vector<Node> heap;
    int last;
    Heap(int n);
    void sift_up(int pos) ;
    void sift_down(int pos);
    void add(int x) ;
    void del();
    void print(int pos);
    int get_size();
};

