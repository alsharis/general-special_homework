#include <bits/stdc++.h>
#include "Бор.h"
using namespace std;
 
typedef long double ld;
typedef long long ll;
// TIP To <b>Run</b> code, press <shortcut actionId="Run"/> or click the <icon src="AllIcons.Actions.Execute"/> icon in the gutter.
 
#define pb push_back
#define sz(s) int(s.size())
#define all(s) s.begin(), s.end()
#define _GLIBCXX_DEBUG
const ld EPS = 1e-7;
const ll INF_LL = 1e18 + 9;
const int MAX_N = 1e5 + 7;
const int LOG = 22;
const int MOD = 1e9 + 7;
const int INF = 1e9 + 9;
 
// mt19937 r(2329239);
 

node::node () {
    for (int i = 0; i < 26; i++) {
        this->alp[i] = nullptr;
    }
    is_terminal = false;
}

Trie::Trie() {
    root = new node ();
    // root ->is_terminal = false;
}

void Trie::add_str(string s) {
    node * pos = root;
    for (char c : s) {
        if (pos->alp[c - 'a'] == nullptr) {
            pos -> alp[c - 'a'] = new node ();
        }
        pos = pos -> alp[c - 'a']; 
    }
    pos -> is_terminal = true;
}

bool Trie::find(string s) {
    if (root == nullptr) return false;
    node * pos = root;
    for (char c : s) {
        if (pos->alp[c - 'a'] == nullptr) {
            return false;
        }
        pos = pos -> alp[c - 'a'];
    }
    return pos ->is_terminal == true;
}
void Trie::destruct(node * pos) {
    if (pos == nullptr) return;
    for (int i = 0; i < 26; i++) {
        if (pos -> alp[i] != nullptr) {
            destruct(pos -> alp[i]);
        }
    }
    delete pos;
}

