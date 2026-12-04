#include <bits/stdc++.h>
#include "Heap.h"
using namespace std;

typedef long double ld;
typedef long long ll;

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


int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    Heap s(MAX_N);
    int n;
    cin >> n;
    for (int i = 0; i <n; i++) {
        int x; cin >> x;
        s.add(x);
    }
    s.print(0);
    while (s.get_size() >= 2) {
        Node x = s.heap[0];
        s.del();
        Node y = s.heap[0];
        s.del();
        if (x.value != y.value) {
            s.add(x.value - y.value);
        }
    }
    if (s.get_size() == 0) {
        cout << 0 << endl;
    } else {
        cout << s.heap[0].value << endl;
    }















    return 0;
}