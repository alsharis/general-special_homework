#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "mapa.h"
#include "BST.h"

#include <string>
#include <vector>
#include <algorithm>
#include <sstream>



TEST_CASE("mapa: get ") {
    mapa<int, int> m;
    m.build();
    m.insert(1, 10);
    m.insert(2, 20);
    CHECK(m.get(1) == 10);
    CHECK(m.get(2) == 20);
}

TEST_CASE("mapa: get отсутствующего") {
    mapa<int, int> m;
    m.build();
    m.insert(1, 10);
    CHECK_THROWS_AS(m.get(2), const char*);
}


TEST_CASE("mapa: insert") {
    mapa<int, int> m;
    m.build();
    for (int i = 0; i < 10; i++) m.insert(i, i * 10);
    CHECK(m.get_size() == 10);
    for (int i = 0; i < 10; i++) {
        CHECK(m.contains(i));
        CHECK(m.get(i) == i * 10);
    }
}


TEST_CASE("mapa: insert строк") {
    mapa<std::string, int> m;
    m.build();
    m.insert("apple", 1);
    m.insert("banana", 2);
    m.insert("cherry", 3);
    CHECK(m.get_size() == 3);
    CHECK(m.get("banana") == 2);
    CHECK(m.contains("apple"));
    CHECK_FALSE(m.contains("durian"));
}


TEST_CASE("mapa: erase существующего") {
    mapa<int, int> m;
    m.build();
    m.insert(1, 10);
    m.insert(2, 20);
    m.erase(1);
    CHECK(m.get_size() == 1);
    CHECK_FALSE(m.contains(1));
    CHECK(m.contains(2));
}

TEST_CASE("mapa: erase отсутствующего") {
    mapa<int, int> m;
    m.build();
    m.insert(1, 10);
    CHECK_THROWS_AS(m.erase(99), const char*);
}



TEST_CASE("mapa: change") {
    mapa<int, int> m;
    m.build();
    m.insert(1, 10);
    m.change(1, 999);
    CHECK(m.get_size() == 1);
    CHECK(m.get(1) == 999);
}


TEST_CASE("mapa: get_size корректно меняется") {
    mapa<int, int> m;
    m.build();
    CHECK(m.get_size() == 0);
    m.insert(1, 10); CHECK(m.get_size() == 1);
    m.insert(2, 20); CHECK(m.get_size() == 2);
    m.erase(1);     CHECK(m.get_size() == 1);
    m.erase(2);     CHECK(m.get_size() == 0);
}


TEST_CASE("mapa: бакет конвертируется в BST ") {
    mapa<int, int> m;
    m.build();
    for (int i = 0; i < 10; i++) m.insert(i, i * 10);
    for (int i = 0; i < 10; i++) {
        CHECK(m.contains(i));
        CHECK(m.get(i) == i * 10);
    }
    CHECK(m.get_size() == 10);
}

TEST_CASE("mapa: BST Корректен  йоу ") {
    mapa<int, int> m;
    m.build();
    std::vector<int> keys;
    for (int i = 0; i < 20; i++) keys.push_back(i * 8);
    for (int i = 0; i < 20; i++) m.insert(keys[i], i);
    CHECK(m.get_size() == 20);
    for (int i = 0; i < 20; i++) {
        CHECK(m.contains(keys[i]));
        CHECK(m.get(keys[i]) == i);
    }
}



TEST_CASE("mapa: рехеш сохраняет все элементы") {
    mapa<int, int> m;
    m.build();
    for (int i = 0; i < 100; i++) m.insert(i, -i);
    CHECK(m.get_size() == 100);
    for (int i = 0; i < 100; i++) CHECK(m.get(i) == -i);
}



TEST_CASE("mapa: erase всех после рехеша") {
    mapa<int, int> m;
    m.build();
    for (int i = 0; i < 50; i++) m.insert(i, i);
    for (int i = 0; i < 50; i++) m.erase(i);
    CHECK(m.get_size() == 0);
}


