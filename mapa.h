#pragma once
#include <vector>
#include <list>
#include "BST.h"


using namespace std;

template <typename K, typename V>

struct node {
    K true_key;
    V val;
    bool operator != (node<K,V>& c);
    node () {}
    node (K c);
    node (K c, V v);
    bool operator < (node<K,V> &c);
};
template <typename K, typename V>
struct el_of_bucket {
    bool is_list = true;
    list <node <K, V>> l;
    BST <node <K, V>> b;
    void destruct ();
};

template <typename K, typename V>

class mapa {
private:
    double max_load_factor = 1.0;
    void rehash();
    int sz = 0;
    int bucket_cnt = 0;
    vector <el_of_bucket<K, V>> buckets;

public:
    vector<node <K, V>> get_all_map();
    V get(K key);
    void insert(K key, V val);
    void build ();
    void destruct ();
    bool contains(K key);
    void erase(K key);
    void change(K key, V new_val);
    int get_size();

};
#include "mapa.tpp"