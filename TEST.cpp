#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "LIST.h"

#include <sstream>
#include <string>
#include <vector>



TEST_CASE("Circul: push_back") {
    Circul c;
    c.push_back(1);
    c.push_back(2);
    CHECK(c.size() == 2);
    CHECK(c.head->val == 1);
    CHECK(c.head->next->val == 2);
    CHECK(c.head->next->next == c.head);
}


TEST_CASE("Circul: push_front") {
    Circul c;
    c.push_back(1);
    c.push_back(2);
    c.push_front(0);
    CHECK(c.size() == 3);
    CHECK(c.head->val == 0);
    CHECK(c.to_vector() == std::vector<int>{0, 1, 2});
}



TEST_CASE("Circul: contains") {
    Circul c;
    c.push_back(1);
    c.push_back(2);
    c.push_back(3);
    CHECK(c.contains(1) == true);
    CHECK(c.contains(2) == true);
    CHECK(c.contains(3) == true);
    CHECK(c.contains(0) == false);
    CHECK(c.contains(-1) == false);
}



TEST_CASE("Circul: is_empty") {
    Circul c;
    CHECK(c.is_empty());
    c.push_back(1);
    CHECK_FALSE(c.is_empty());
    c.pop_back();
    CHECK(c.is_empty());
}


TEST_CASE("Circul: size") {
    Circul c;
    CHECK(c.size() == 0);
    c.push_back(1); CHECK(c.size() == 1);
    c.push_back(2); CHECK(c.size() == 2);
    c.push_front(0); CHECK(c.size() == 3);
    c.pop_back();    CHECK(c.size() == 2);
    c.pop_front();   CHECK(c.size() == 1);
    c.pop_back();    CHECK(c.size() == 0);
}


TEST_CASE("Circul: pop_back") {
    Circul c;
    c.push_back(1);
    c.push_back(2);
    c.push_back(3);
    c.pop_back();
    CHECK(c.size() == 2);
    CHECK(c.to_vector()== std::vector<int>{1, 2});
}

TEST_CASE("Circul: pop_back_2") {
    Circul c;
    c.push_back(42);
    c.pop_back();
    CHECK(c.is_empty());
    CHECK(c.head == nullptr);
    CHECK(c.size() == 0);
}


TEST_CASE("Circul: pop_back дважды") {
    Circul c;
    c.push_back(5);
    c.pop_back();
    CHECK(c.is_empty());
    CHECK_THROWS_AS(c.pop_back(), const char*);
}

TEST_CASE("Circul: pop_front") {
    Circul c;
    c.push_back(1);
    c.push_back(2);
    c.push_back(3);
    c.pop_front();
    CHECK(c.size() == 2);
    CHECK(c.head->val == 2);
    CHECK(c.to_vector() == std::vector<int>{2, 3});
}


TEST_CASE("Circul: pop_front на пустом") {
    Circul c;
    CHECK_THROWS_AS(c.pop_front(), const char*);
}



TEST_CASE("Circul: push_front + pop_back") {
    Circul c;
    c.push_front(1);
    c.push_front(2);
    c.push_front(3);
    CHECK(c.head->val == 3);
    c.pop_back();
    CHECK(c.to_vector() == std::vector<int>{3, 2});
    c.pop_back();
    CHECK(c.to_vector() == std::vector<int>{3});
}


TEST_CASE("Circul: сгон в 0") {
    Circul c;
    c.push_back(1);
    c.push_back(2);
    c.pop_back();
    c.pop_back();
    CHECK(c.is_empty());

    c.push_back(10);
    c.push_front(5);
    CHECK(c.size() == 2);
    CHECK(c.to_vector()== std::vector<int>{5, 10});
}
