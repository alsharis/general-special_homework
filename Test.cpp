#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "BST.h"

#include <sstream>
#include <string>
#include <vector>

using namespace std;




TEST_CASE("BST: get_size после вставок") {
    BST t;
    t.insert(10);
    t.insert(5);
    t.insert(15);
    CHECK(t.get_size(t.root_main) == 3);
}



TEST_CASE("BST: insert нескольких элементов ") {
    BST t;
    for (int x : {5, 3, 8, 1, 4, 7, 9}) t.insert(x);
    CHECK(t.get_size(t.root_main) == 7);
    std::vector<int> expected = {1, 3, 4, 5, 7, 8, 9};
    CHECK(t.get_full_stack(t.root_main) == expected);
}

TEST_CASE("BST: insert дубликатов") {
    BST t;
    t.insert(5);
    t.insert(5);
    t.insert(5);
    CHECK(t.get_size(t.root_main) == 3);
    std::vector<int> expected = {5, 5, 5};
    CHECK(t.get_full_stack(t.root_main)== expected);
    CHECK(t.contains(5));
}



TEST_CASE("BST: contains ") {
    BST t;
    for (int x : {10, 5, 15, 3, 7, 12, 20}) t.insert(x);
    // t.print(t.root_main);
    CHECK(t.contains(10) == true);
    CHECK(t.contains(1) == false);
    CHECK(t.contains(100) == false);
    CHECK(t.contains(5) == true);
    CHECK(t.contains(20) == true);
    CHECK(t.contains(3) == true);
}


TEST_CASE("BST: erase ") {
    BST t;
    for (int x : {5, 3, 8}) t.insert(x);
    t.erase(3);
    CHECK_FALSE(t.contains(3));
    CHECK(t.get_size(t.root_main) == 2);
    CHECK(t.get_full_stack(t.root_main) == std::vector<int>{5, 8});
}


TEST_CASE("BST: erase отсутствующего элемента ничего не делает") {
    BST t;
    for (int x : {5, 3, 8}) t.insert(x);
    t.erase(100);
    CHECK(t.get_size(t.root_main) == 3);
    CHECK(t.contains(5));
    CHECK(t.contains(3));
    CHECK(t.contains(8));
}


TEST_CASE("BST: erase дубликатов ") {
    BST t;
    t.insert(5);
    t.insert(5);
    t.insert(5);
    CHECK(t.get_size(t.root_main) == 3);
    t.erase(5);
    CHECK_FALSE(t.contains(5));
    CHECK(t.get_size(t.root_main) == 0);
}


TEST_CASE("BST: empty на пустом и непустом") {
    BST t;
    CHECK(t.empty());
    t.insert(1);
    CHECK_FALSE(t.empty());
    t.erase(1);
    CHECK(t.empty());
}


TEST_CASE("BST: вставка") {
    BST t;
    for (int x : {5, 3, 8, 1, 4, 7, 9, 2, 6}) t.insert(x);
    CHECK(t.get_size(t.root_main) == 9);

    t.erase(5);
    t.erase(1);
    CHECK(t.get_size(t.root_main) == 7);
    CHECK_FALSE(t.contains(5));
    CHECK_FALSE(t.contains(1));

    t.insert(5);
    t.insert(1);
    CHECK(t.get_size(t.root_main) == 9);
    CHECK(t.contains(5));
    CHECK(t.contains(1));

    std::vector<int> expected = {1,2,3,4,5,6,7,8,9};
    CHECK(t.get_full_stack(t.root_main) == expected);
}
