#include <iostream>
#include <string>
#include <algorithm>
#include <vector>
#include <string>
#include <stack>
#include <queue>
#include <deque>
#include <cmath>
#include <set>
#include <map>
#include <unordered_map>
#include <iomanip>
#include <bitset>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
#include <random>
#include "stack.h"

typedef long long ll; 
typedef unsigned long long ull; 
typedef long double ld; 
    
using  namespace std;
using namespace __gnu_pbds;


    
#define sz(x) int(x.size())
#define all(v) v.begin(), v.end()
#define mp make_pair
#define pb push_back
#define eb emplace_back
    
    
const int MAX_N = 20;
const int MAX_M = MAX_N * 30;       
const int INF = 2e9 + 9; 
const int WE = 1e3 + 7;
const int LOG = 20;
const int MOD2 = 998244353;
const int P2 = 239;
const ull M = ((ull)1 << 31);
const int P1 = 101;
const ll INF_LL = 1e18;
// const int M = 1e9 + 9;
const ld EPS = 1e-8;

template <typename T> using ordered_set = tree<T, null_type,
less<T>, rb_tree_tag, tree_order_statistics_node_update>;



int nan_value = INF;

Node::Node(int value) {
    this -> value = value;
    this -> nxt = nullptr;
}
void List::pushback( int value) {
    Node * curr = this -> top;
    if (curr == nullptr) {
        this -> top = new Node(value);
        return;
    }
    while (curr -> nxt != nullptr) {
        curr = curr -> nxt;
    }
    curr -> nxt = new Node(value);
}
bool List::IsEmpty() {
    return this -> top == nullptr;
}
Node * List::get_back() {
    if (IsEmpty()) {
        throw "Нема";
    }
    Node * curr = this -> top;
    while (curr -> nxt != nullptr) {
        curr = curr -> nxt;
    }
    return curr;
}
int List::get_len() {
    Node * curr = this -> top;
    int len = 0;
    while (curr != nullptr) {
        curr = curr -> nxt;
        len++;
    }
    return len;
}
bool List::change_element(int ind, int value) {
    if (ind < 1 || ind > get_len()) 
        throw "Нема";
    Node * curr = this -> top;
    int len = 1;
    while (len != ind) {
        curr = curr -> nxt;
        len++;
    }
    curr -> value = value;
    return true;
}
bool List::delete_element(int ind) {
    if (ind < 1 || ind > get_len()) 
        throw "Нема";
    Node * curr = this -> top;
    int len = 1;
    while (len < ind - 1) {
        curr = curr -> nxt;
        len++;
    }
    if (get_len() == ind) {
        delete curr -> nxt;
        curr -> nxt = nullptr;
    } else {
        auto nxtnxt = curr -> nxt -> nxt;
        delete curr -> nxt;
        curr -> nxt = nxtnxt;
    }
    return true;
}
int List::get_value(int ind) {
    if (ind < 1 || ind > get_len()) 
        throw "Нема";
    Node * curr = this -> top;
    int len = 1;
    while (len < ind) {
        curr = curr -> nxt;
        len++;
    }
    return curr -> value;
}
int List::get_first_include (int value) {
    if (IsEmpty()) throw "Нема";
    Node * curr = this -> top;
    int len = 1;
    while (curr != nullptr && curr -> value != value ) {
        curr = curr -> nxt;
    }
    if (curr == nullptr) throw "Нема";
    return len;
}
void List::print() {
    Node * curr = this -> top;
    while (curr != nullptr) {
        cout << (curr ->value) << " ";
        curr = curr->nxt;
    }
    cout << endl;
} 