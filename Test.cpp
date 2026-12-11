#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "Бор.h"

#include <string>
#include <vector>



TEST_CASE("Trie: add_str") {
    Trie t;
    t.add_str("abc");
    node* a = t.root->alp[0];
    CHECK(a != nullptr);
    node* b = a->alp[1];
    CHECK(b != nullptr);
    node* c = b->alp[2];
    CHECK(c != nullptr);
    CHECK(c->is_terminal == true);
    CHECK(a->is_terminal == false);
    CHECK(b->is_terminal == false);
    t.destruct(t.root);
}


TEST_CASE("Trie: общий префикс") {
    Trie t;
    t.add_str("car");
    t.add_str("cat");
    node* c = t.root->alp['c' - 'a'];
    node* a = c->alp['a' - 'a'];
    CHECK(a != nullptr);
    CHECK(a->alp['r' - 'a'] != nullptr);
    CHECK(a->alp['t' - 'a'] != nullptr);
    CHECK(a->alp['r' - 'a']->is_terminal == true);
    CHECK(a->alp['t' - 'a']->is_terminal == true);
    t.destruct(t.root);
}


TEST_CASE("Trie: find") {
    Trie t;
    t.add_str("do");
    t.add_str("dog");
    t.add_str("doll");
    CHECK(t.find("do") == true);
    CHECK(t.find("dog") == true);
    CHECK(t.find("doll") == true);
    CHECK(t.find("d") == false);
    CHECK(t.find("dol") == false);
    CHECK(t.find("dolly") == false);
    t.destruct(t.root);
}


TEST_CASE("Trie: find дубликата") {
    Trie t;
    t.add_str("hello");
    t.add_str("hello");
    CHECK(t.find("hello") == true);
    t.destruct(t.root);
}


TEST_CASE("Trie: find ") {
    Trie t;
    t.find("abc");
    t.add_str("abc");
    CHECK(t.find("abc") == true);
    t.destruct(t.root);
}


TEST_CASE("Trie: destruct") {
    Trie t;
    t.add_str("hello");
    t.add_str("world");
    CHECK_NOTHROW(t.destruct(t.root));
}




