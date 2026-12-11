#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "Heap.h"
#include "Priority_q.h"

#include <string>
#include <vector>

TEST_CASE("Heap: add нескольких элементов, максимум наверху") {
    Heap<int> h;
    h.build(20);
    h.add(5);
    h.add(10);
    h.add(3);
    h.add(20);
    h.add(1);
    CHECK(h.get_size() == 5);
    CHECK(h.heap[0] == 20);
}

TEST_CASE("Heap: add с дубликатами") {
    Heap<int> h;
    h.build(10);
    h.add(7);
    h.add(7);
    h.add(7);
    CHECK(h.get_size() == 3);
    CHECK(h.heap[0] == 7);
}

TEST_CASE("Heap: del удаляет максимум") {
    Heap<int> h;
    h.build(20);
    for (int x : {5, 10, 3, 20, 1}) h.add(x);
    h.del();
    CHECK(h.get_size() == 4);
    CHECK(h.heap[0] == 10);
}

TEST_CASE("Heap: последовательное извлечение даёт убывающий порядок") {
    Heap<int> h;
    h.build(20);
    vector<int> vals = {3, 1, 4, 1, 5, 9, 2, 6};
    for (int x : vals) h.add(x);

    vector<int> out;
    while (h.get_size() > 0) {
        out.push_back(h.heap[0]);
        h.del();
    }
    vector<int> expected = {9, 6, 5, 4, 3, 2, 1, 1};
    CHECK(out == expected);
}


TEST_CASE("Heap: destruct очищает кучу") {
    Heap<int> h;
    h.build(10);
    h.add(1); h.add(2);
    h.destruct();
    CHECK(h.get_size() == 0);
    CHECK(h.heap.empty());
}


TEST_CASE("Priority_q: конструктор и destruct") {
    Priority_q<int> pq(10);
    CHECK(pq.s.get_size() == 0);
    pq.insert(1, 100);
    CHECK(pq.s.get_size() == 1);
    pq.destruct();
    CHECK(pq.s.get_size() == 0);
}

TEST_CASE("Priority_q: insert и find_max") {
    Priority_q<int> pq(10);
    pq.insert(5, 50);
    pq.insert(10, 100);
    pq.insert(1, 10);
    CHECK(pq.find_max() == 100);
}

TEST_CASE("Priority_q: extract_max возвращает и удаляет") {
    Priority_q<int> pq(10);
    pq.insert(5, 50);
    pq.insert(10, 100);
    pq.insert(1, 10);
    CHECK(pq.extract_max() == 100);
    CHECK(pq.s.get_size() == 2);
    CHECK(pq.extract_max() == 50);
    CHECK(pq.extract_max() == 10);
    CHECK(pq.s.get_size() == 0);
}

TEST_CASE("Priority_q: erase_max") {
    Priority_q<int> pq(10);
    pq.insert(5, 50);
    pq.insert(10, 100);
    pq.erase_max();
    CHECK(pq.s.get_size() == 1);
    CHECK(pq.find_max() == 50);
}

TEST_CASE("Priority_q: blend_in копирует все элементы из другой очереди") {
    Priority_q<int> a(10), b(10);
    a.insert(1, 10);
    a.insert(2, 20);

    b.insert(5, 50);
    b.insert(3, 30);

    a.blend_in(0, b);

    CHECK(a.s.get_size() == 4);
    CHECK(a.find_max() == 50);
    a.erase_max();
    CHECK(a.find_max() == 30);
    a.erase_max();
    CHECK(a.find_max() == 20);
    a.erase_max();
    CHECK(a.find_max() == 10);
}

TEST_CASE("Priority_q: blend_in в пустую очередь") {
    Priority_q<int> a(10), b(10);
    b.insert(7, 70);
    a.blend_in(0, b);
    CHECK(a.s.get_size() == 1);
    CHECK(a.find_max() == 70);
}

TEST_CASE("Priority_q: blend_in из пустой очереди") {
    Priority_q<int> a(10), b(10);
    a.insert(1, 10);
    a.blend_in(0, b);
    CHECK(a.s.get_size() == 1);
}
