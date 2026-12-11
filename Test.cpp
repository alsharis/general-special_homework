#include <bits/stdc++.h>
#include "Priority_q.h"

typedef long long ll;
typedef unsigned long long ull;
typedef long double ld;

using  namespace std;



#define sz(x) int(x.size())
#define all(v) v.begin(), v.end()
#define mp make_pair
#define pb push_back
#define eb emplace_back


int main() {
    // freopen("contest.in","r",stdin);
    // freopen("contest.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    // Выбрал Heap, тк приорити Q - это буквалтьно heap пар
    // Можно BST? Можно, а зачем
    Priority_q<int> pq = Priority_q<int>(10);
    pq.insert(1, 5);
    pq.insert(5, 23);
    pq.insert(90, 32);
    pq.insert(4, -12);
    Priority_q<int> sspq = Priority_q<int>(10);
    sspq.insert(-1, 323);
    sspq.insert(6, 3232);
    sspq.insert(100, 2323232);
    pq.blend_in(0, sspq);
    cout << pq.extract_max() << endl;
    cout << pq.extract_max() << endl;
    cout << pq.extract_max() << endl;
    cout << pq.extract_max() << endl;
    cout << pq.extract_max() << endl;
    cout << pq.extract_max() << endl;


    return 0;
}

// 4 3 1
// 1 1 2 1