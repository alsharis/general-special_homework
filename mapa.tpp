#pragma once
#include <bits/stdc++.h>
#include "mapa.h"
using namespace std;

#define siz(s) int(s.size()))

template <class T>
std::size_t hash_of(const T& v) {
    return std::hash<T>{}(v);
}
template<typename K, typename V>

node <K, V>::node (K c, V v) {
    this -> true_key = c;
    this -> val = v;
}
template<typename K, typename V>
node <K, V>::node (K c) {
    this -> true_key = c;
}

template<typename K, typename V>

bool node<K, V>:: operator != (node c) {
    return  true_key != c.true_key;
}

template<typename K, typename V>

bool node<K, V>:: operator < (node c) {
    return  true_key < c.true_key;
}

template<typename K, typename V>

void el_of_bucket<K, V>::destruct () {
    b.destruct(b.root_main);
    l.clear();
}
template<typename K, typename V>
void mapa <K, V>::rehash () {
    int m = 2 * bucket_cnt;
    bucket_cnt = m;
    sz = 0;
    vector <node <K, V>> old_buckets;
    for (auto p : buckets) {
        if (p.is_list) {
            for (auto el : p.l) {
                old_buckets.push_back(el);
            }
        } else {
            auto vv = p.b.get_full_stack();
            for (auto el : vv) {
                old_buckets.push_back(el);
            }
        }
    }
    for (auto it : buckets) {
        it.destruct();
    }
    buckets.clear();
    buckets.resize(m);

    for (auto p : old_buckets) {
        insert(p.true_key, p.val);
    }
    cout << sz << endl;
}

template<typename K, typename V>
void mapa <K, V>::build () {
    buckets.resize(8);
    bucket_cnt = 8;
}



template<typename K, typename V>
V mapa<K, V>::get(K key) {
    if (!contains(key) ) throw "invalid";
    auto h = hash_of(key);
    // auto h = key;
    int ind = h % this-> bucket_cnt;
    if (buckets[ind].is_list) {
        for (auto it : buckets[ind].l ) {
            if (it.true_key == key) {
                return it.val;
            }
        }
    } else {
        auto ans = buckets[ind].b.contains(key);
        if (ans != nullptr) return (*ans).x.val;
    }
    throw "nothing";
}
template<typename K, typename V>
void mapa<K, V>::insert(K key, V val) {
    if (contains(key)) return;
    auto h = hash_of(key);
    // auto h = key;
    int ind = h % (this -> bucket_cnt);
    // cout << ind << " " << endl;
    if (buckets[ind].is_list) {
    //     cout << key << " " << val << endl;
        auto el =  node<K, V> (key, val);
        buckets[ind].l.insert(buckets[ind].l.end(), el);
        if (int(buckets[ind].l.size()) >= 8) {
            buckets[ind].b.destruct(buckets[ind].b.root_main);
            for (auto p : buckets[ind].l) {
                buckets[ind].b.insert(p);
            }
            buckets[ind].is_list = false;
        }
    } else {
        buckets[ind].b.insert({key, val});
    }
    // cout << "VVV" << endl;
    sz++;
    // cout << sz << endl;
    // if (sz * max_load_factor >= bucket_cnt) rehash();
}
template<typename K, typename V>
void mapa<K, V>::destruct() {
    for (auto p : buckets) {
        destruct(p);
    }
    buckets.clear();
}

template<typename K, typename V>
bool mapa<K, V>::contains(K key) {
    auto h = hash_of(key);
    // auto h = key;
    int ind = h % this -> bucket_cnt;
    if (buckets[ind].is_list) {
        for (auto it : buckets[ind].l ) {
            if (it.true_key == key) {
                return true;
            }
        }
        return false;
    } else {
        auto ans = buckets[ind].b.contains(node <K, V> (key, 0));
        if (ans != nullptr) return true;
        return false;
    }
}

template<typename K, typename V>
void mapa<K, V>::erase(K key) {
    if (!contains(key)) throw "invalid";
    auto h = hash_of(key);
    // auto h = key;
    int ind = h % this-> bucket_cnt;
    if (buckets[ind].is_list) {
        auto it = buckets[ind].l.begin();
        while (it != buckets[ind].l.end()) {
            if ((*it).true_key == key) {
        //         (*it).destruct();
                buckets[ind].l.erase(it);
                break;
            }
            ++it;
        }
    } else {
        buckets[ind].b.erase({key});
        if (sz <= 6) {
            auto vv = buckets[ind].b.get_full_stack();
            buckets[ind].b.destruct(buckets[ind].b.root_main);
            buckets[ind].l.clear();
            for (auto v : vv) {
                buckets[ind].l.insert(buckets[ind].l.end(), v);
            }
            buckets[ind].is_list = true;
        }
    }
    sz--;
}

template<typename K, typename V>
void mapa<K, V>::change(K key, V val) {
    if (!contains(key)) throw "invalid";
    erase(key);
    insert(key, val);
}
template<typename K, typename V>
vector<node <K, V>> mapa <K, V>::get_all_map() {
    vector<node <K, V>> ans;
    for (auto p : buckets) {
        if (p.is_list) {
            for (auto el : p.l) {
                ans.push_back(el);
            }
        } else {
            auto vv = p.b.get_full_stack();
            for (auto el : vv) {
                ans.push_back(el);
            }
        }
    }
    return ans;
}
template<typename K, typename V>
int mapa <K, V>::get_size() {
    return sz;
}