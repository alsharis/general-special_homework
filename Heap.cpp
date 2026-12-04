
#include "Heap.h"
#include <bits/stdc++.h>

using namespace std;

typedef long double ld;
typedef long long ll;

Node::Node(int svalue) {
    this -> value = svalue;
}

Heap::Heap(int n) {
    this -> heap.resize(4 * n + 1, {0});
    last = 0;
}

void Heap::sift_up(int pos) {
    if (pos != 0) {
        if (heap[pos].value > heap[(pos - 1) / 2].value ) {
            swap(heap[pos], heap[(pos - 1) / 2]);
            sift_up((pos - 1) / 2);
        }
    }
}
void Heap::sift_down(int pos) {
    if (pos * 2 + 1 < last && pos * 2 + 2 < last) {
        if (heap[pos].value < max (heap[pos * 2 + 1].value, heap[pos * 2 + 2].value)) {
            if (heap[pos * 2 + 1].value < heap[pos * 2 + 2].value) {
                swap(heap[pos], heap[pos * 2 + 2]);
                sift_down(pos * 2 + 2);
            } else {
                swap(heap[pos], heap[pos * 2 + 1]);
                sift_down(pos * 2 + 1);
            }
        }
    } else if (pos * 2 + 1 < last) {
        if (heap[pos].value < heap[pos * 2 + 1].value) {
            swap(heap[pos], heap[pos * 2 + 1]);
            sift_down(pos * 2 + 1);
        }
    }
}
void Heap::add(int x) {
    heap[last++] = x;
    sift_up(last - 1);
}
void Heap::del() {
    swap(heap[0], heap[--last]);
    sift_down(0);
}

void Heap::print(int pos) {
    if (pos * 2 + 1 < last) {
        print(pos * 2 + 1);
    }
    if (pos * 2 + 2 < last) {
        print(pos * 2 + 2);
    }
}

int Heap::get_size() {
    return last;
}

