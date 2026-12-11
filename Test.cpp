#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "SEG.h"

#include <vector>
#include <climits>
#include <algorithm>
const int INF = 1e9 +9;
using namespace std;

 int easy(vector<int>& a, int l, int r) {
    int best = -INF;
    for (int i = l; i < r; i++) best = max(best, a[i]);
    return best;
}



TEST_CASE("SegTree: get на произвольных отрезках") {
    std::vector<int> a = {3, 1, 4, 1, 5, 9, 2, 6};
    SegTree t(a);
    int n = 8;
    t.build(0, 0, n);

    CHECK(t.get(0, 4, 0, 0, n).mx == 4);
    CHECK(t.get(4, 8, 0, 0, n).mx == 9);
    CHECK(t.get(2, 6, 0, 0, n).mx == 9);
    CHECK(t.get(1, 3, 0, 0, n).mx == 4);
    CHECK(t.get(5, 7, 0, 0, n).mx == 9);
}

TEST_CASE("SegTree: get на пустом отрезке") {
    std::vector<int> a = {1, 2, 3};
    SegTree t(a);
    int n = 3;
    t.build(0, 0, n);
    auto res = t.get(1, 1, 0, 0, n);
    CHECK(res.mx == -INF);
    CHECK(res.ind == -1);
}


TEST_CASE("SegTree: set_up") {
    std::vector<int> a = {1, 1, 1, 1};
    SegTree t(a);
    int n = 4;
    t.build(0, 0, n);
    t.set_up(0, 0, 0, n, 10);
    t.set_up(3, 0, 0, n, 20);
    CHECK(t.get(0, n, 0, 0, n).mx == 20);
    CHECK(t.get(0, 2, 0, 0, n).mx == 10);
    CHECK(t.get(2, 4, 0, 0, n).mx == 20);
}



TEST_CASE("SegTree: get совпадает с наивным") {
    std::vector<int> a = {3, 1, 4, 1, 5, 9, 2, 6, 5, 3};
    int n = a.size();
    SegTree t(a);
    t.build(0, 0, n);

    for (int l = 0; l < n; l++) {
        for (int r = l + 1; r <= n; r++) {
            CHECK(t.get(l, r, 0, 0, n).mx == easy(a, l, r));
        }
    }
}

TEST_CASE("SegTree: get + set_up совпадает с наивным") {
    std::vector<int> a = {1, 2, 3, 4, 5, 6, 7, 8};
    int n = a.size();
    SegTree t(a);
    t.build(0, 0, n);

    a[2] = 100; t.set_up(2, 0, 0, n, 100);
    a[5] = 0;   t.set_up(5, 0, 0, n, 0);

    for (int l = 0; l < n; l++) {
        for (int r = l + 1; r <= n; r++) {
            CHECK(t.get(l, r, 0, 0, n).mx == easy(a, l, r));
        }
    }
}



TEST_CASE("SegTree: n=17") {
    std::vector<int> a;
    for (int i = 0; i < 17; i++) a.push_back(i);
    SegTree t(a);
    int n = 17;
    t.build(0, 0, n);
    CHECK(t.get(0, n, 0, 0, n).mx == 16);
}

TEST_CASE("SegTree: invalid йоу get(l, r) где l >= r возвращает -INF") {
    std::vector<int> a = {1, 2, 3};
    SegTree t(a);
    int n = 3;
    t.build(0, 0, n);
    CHECK(t.get(2, 1, 0, 0, n).mx == -INF);
}
