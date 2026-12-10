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
#include <unordered_set>
#include "BST.h"
#include "mapa.h"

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


const int MAX_N = 5e2 + 7;
const int MAX_M = MAX_N * 30;
const int INF = 1e9 + 9;
const int WE = 1e3 + 7;
const int LOG = 20;
const int MOD =  998244353;
const int P = 73;
const ull M = ((ull)1 << 31);
const int P1 = 101;
const ll INF_LL = 1e18 + 10;
// const int M = 1e9 + 9
const int MOVE = 1e4;
const ld EPS = 1e-8;
const int limit = (MAX_N + 63) / 64;

template <typename T> using ordered_multiset = tree<T, null_type,
less_equal<T>, rb_tree_tag, tree_order_statistics_node_update>;



int main() {
    // freopen("contest.in","r",stdin);
    // freopen("contest.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    mapa <string, int> s;
    s.build();

    int n;
    cin >> n;
    string t;
    for (int i = 0; i < n; i++) {
        cin >> t;

        if (!s.contains(t)) {
            s.insert(t, 1);
        } else {
            s.change(t, s.get(t) + 1);
        }
        // cout << "@#@" << endl;
    }
    auto ans = s.get_all_map();
    for (auto el : ans) {
        cout << el.true_key << " " << el.val << endl;
    }


    return 0;
}

// 4 3 1
// 1 1 2 1