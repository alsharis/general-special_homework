#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "stack.h"

#include <sstream>
#include <string>


TEST_CASE("List: pushback нескольких элементов сохраняет порядок") {
    List lst;
    lst.pushback(1);
    lst.pushback(2);
    lst.pushback(3);
    CHECK(lst.get_len() == 3);
    CHECK(lst.get_value(1) == 1);
    CHECK(lst.get_value(2) == 2);
    CHECK(lst.get_value(3) == 3);
}

TEST_CASE("List: IsEmpty на пустом и непустом") {
    List lst;
    CHECK(lst.IsEmpty());
    lst.pushback(1);
    CHECK_FALSE(lst.IsEmpty());
}


TEST_CASE("List: get_back возвращает последний элемент") {
    List lst;
    lst.pushback(1);
    lst.pushback(2);
    lst.pushback(3);
    Node* back = lst.get_back();
    CHECK(back->value == 3);
    CHECK(back->nxt == nullptr);
}


TEST_CASE("List: change_element меняет значение по индексу") {
    List lst;
    lst.pushback(10);
    lst.pushback(20);
    lst.pushback(30);
    CHECK(lst.change_element(2, 99) == true);
    CHECK(lst.get_value(2) == 99);
}


TEST_CASE("List: get_value ") {
    List lst;
    lst.pushback(11);
    lst.pushback(22);
    lst.pushback(33);
    CHECK(lst.get_value(1) == 11);
    CHECK(lst.get_value(2) == 22);
    CHECK(lst.get_value(3) == 33);
}



TEST_CASE("List: delete_element удаляет последний элемент (len 3)") {
    List lst;
    lst.pushback(1);
    lst.pushback(2);
    lst.pushback(3);
    CHECK(lst.delete_element() == true);
    CHECK(lst.get_len() == 2);
    CHECK(lst.get_value(1) == 1);
    CHECK(lst.get_value(2) == 2);
    CHECK(lst.get_back()->value == 2);
}

TEST_CASE("List: delete_element дважды на списке из 1 элемента") {
    List lst;
    lst.pushback(5);
    lst.delete_element();
    CHECK(lst.get_len() == 0);
    CHECK_THROWS_AS(lst.delete_element(), const char*);
}

TEST_CASE("List: delete_element после удаления get_value на старый индекс бросает") {
    List lst;
    lst.pushback(1);
    lst.pushback(2);
    lst.pushback(3);
    lst.delete_element();
    CHECK_THROWS_AS(lst.get_value(3), const char*);
}

TEST_CASE("List: get_first_include дубликатов возвращает первый") {
    List lst;
    lst.pushback(7);
    lst.pushback(7);
    lst.pushback(7);
    CHECK(lst.get_first_include(7) == 1);

    List lst2;
    lst2.pushback(1);
    lst2.pushback(5);
    lst2.pushback(5);
    lst2.pushback(9);
    CHECK(lst2.get_first_include(5) == 2);
}

TEST_CASE("List: get_first_include отсутствующего элемента бросает") {
    List lst;
    lst.pushback(1);
    lst.pushback(2);
    CHECK_THROWS_AS(lst.get_first_include(99), const char*);
}


TEST_CASE("List: многократное добавление и удаление") {
    List lst;
    for (int i = 0; i < 10; i++) lst.pushback(i);
    CHECK(lst.get_len() == 10);
    for (int i = 0; i < 10; i++) lst.delete_element();
    CHECK(lst.IsEmpty());
    CHECK(lst.get_len() == 0);

    // снова наполняем
    lst.pushback(100);
    CHECK(lst.get_len() == 1);
    CHECK(lst.get_value(1) == 100);
}