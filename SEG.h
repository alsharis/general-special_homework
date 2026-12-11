#pragma once

#include <iostream>
#include <vector>

#include <utility>
using namespace  std;
struct node {
    int mx;
    int ind;
    node (int x, int y);
    node ();
};
struct SegTree {
    vector <node> t;
    vector <int> a;
    SegTree (vector <int> b);
    
    void build(int pos, int lx, int rx) ;

    void set_up(int i, int pos, int lx, int rx, int val) ;

    node get(int l, int r, int pos, int lx, int rx) ;


};