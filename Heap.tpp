#pragma once
#include "Heap.h"
#include <bits/stdc++.h>

using namespace std;

typedef long double ld;
typedef long long ll;


template <typename V>
void Heap<V>::build(int n) {
    this -> heap.resize(4 * n + 1);
    last = 0;
}
template <typename V>
void Heap<V>::sift_up(int pos) {
    if (pos != 0) {
        if (heap[pos] > heap[(pos - 1) / 2] ) {
            swap(heap[pos], heap[(pos - 1) / 2]);
            sift_up((pos - 1) / 2);
        }
    }
}
template <typename V>
void Heap<V>::sift_down(int pos) {
    if (pos * 2 + 1 < last && pos * 2 + 2 < last) {
        if (heap[pos] < max (heap[pos * 2 + 1], heap[pos * 2 + 2])) {
            if (heap[pos * 2 + 1] < heap[pos * 2 + 2]) {
                swap(heap[pos], heap[pos * 2 + 2]);
                sift_down(pos * 2 + 2);
            } else {
                swap(heap[pos], heap[pos * 2 + 1]);
                sift_down(pos * 2 + 1);
            }
        }
    } else if (pos * 2 + 1 < last) {
        if (heap[pos] < heap[pos * 2 + 1]) {
            swap(heap[pos], heap[pos * 2 + 1]);
            sift_down(pos * 2 + 1);
        }
    }
}
template <typename V>
void Heap<V>::add(V x) {
    heap[last++] = x;
    sift_up(last - 1);
}
template <typename V>
void Heap<V>::del() {
    swap(heap[0], heap[--last]);
    sift_down(0);
}
template <typename V>
void Heap<V>::print(int pos) {
    if (pos * 2 + 1 < last) {
        print(pos * 2 + 1);
    }
    if (pos * 2 + 2 < last) {
        print(pos * 2 + 2);
    }
    cout << heap[pos] << '\n';
}
template <typename V>
int Heap<V>::get_size() {
    return last;
}
template <typename V>
void Heap<V>::destruct() {
    heap.clear();
    last = 0;
}

