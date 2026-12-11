#pragma once
#include "Priority_q.h"

using namespace std;

typedef long double ld;
typedef long long ll;

template<typename V>
Priority_q<V>::Priority_q(int n) {
    s.build(n);
}
template<typename V>
void Priority_q<V>::destruct() {
    s.destruct();
}
template<typename V>
void Priority_q<V>::insert(int prior, V val) {
    s.add({prior, val});
}
template<typename V>
V Priority_q<V>::find_max() {
    if (s.last == 0) throw "invalid";
    return s.heap[0].second;
}
template<typename V>
void Priority_q<V>::erase_max() {
    if (s.last == 0) throw "invalid";
    s.del();
}
template<typename V>
V Priority_q<V>::extract_max() {
    if (s.last == 0) throw "invalid";
    auto v = find_max();
    erase_max();
    return v;
}
template<typename V>
void Priority_q<V>::blend_in(int pos, Priority_q<V> r) {
    if (pos * 2 + 1 < r.s.last) {
        blend_in(pos * 2 + 1, r);
    }
    if (pos * 2 + 2 < r.s.last) {
        blend_in(pos * 2 + 2, r);
    }
    if (pos < r.s.last)
    insert(r.s.heap[pos].first, r.s.heap[pos].second);
}

