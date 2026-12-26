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
#include "mail.h"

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
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"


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


TEST_CASE("йоу LETTER") {
    Letter * ls = new Letter(20, "1903332", "Denis", "Pasha", "АХАХ, ты в сербиии, гыгыгыгыгы");
    CHECK((*ls).cost() == 20);
    CHECK((*ls).get_type() == "letter");
    CHECK((*ls).get_text() == "АХАХ, ты в сербиии, гыгыгыгыгы");
    CHECK((*ls).get_recipient() == "Pasha");
    CHECK((*ls).get_sender() == "Denis");
    delete ls;
}
TEST_CASE("йоу EMAIL") {
    Email * ls = new Email(20, "ОЧ ВАЖНО, Бро", "Denis", "Pasha", "AXAX, YO A SERBIAA, гыгыгыгыгы");
    CHECK((*ls).cost() == 20);
    CHECK((*ls).get_type() == "email");
    CHECK((*ls).get_text() == "AXAX, YO A SERBIAA, гыгыгыгыгы");
    CHECK((*ls).get_recipient() == "Pasha");
    CHECK((*ls).get_sender() == "Denis");
    CHECK((*ls).preview().first == "ОЧ ВАЖНО, Бро");
    string s = "AXAX, YO A SERBIAA, ...";
    CHECK((*ls).preview().second == s);
    delete ls;
}
TEST_CASE("йоу MESSAGESERVICE + USER") {
    User * Arseniy = new User("Arseniy", "ckarseniy@gmail.com");
    User * Denis = new User("Denis", "Gotchyou@yandex.ru");
    User * Pasha = new User("Pasha", "seribiagaity@prob.se");
    MessageService * QWWEN3_10 = new MessageService({Arseniy, Denis, Pasha}, {});
    CHECK((*Arseniy).get_inbox() == "ckarseniy@gmail.com" );
    CHECK((*Arseniy).get_name() == "Arseniy");
    CHECK(sz((*Arseniy).get_cur_messages()) == 0);
    (*Arseniy).set_service(QWWEN3_10);
    CHECK((*Arseniy).get_service() == QWWEN3_10);
    Message * m1 =  new Email(20, "ОЧ ВАЖНО, Бро", "Denis", "Pasha", "AXAX, YO A SERBIAA, гыгыгыгыгы");
    Letter * ls = new Letter(14, "1903332", "Arseniy", "Pasha", "АХАХ, ты в сербиии, гыгыгыгыгы");
    Message * m2 =  new Email(32, "Response", "Pasha", "Arseniy", "0/10 ragebait");
    QWWEN3_10->enqueue(m1);
    CHECK(QWWEN3_10->pending_count() == 1);
    CHECK(sz(Pasha ->get_cur_messages()) == 0);
    QWWEN3_10->deliver_next();
    CHECK(sz(Pasha ->get_cur_messages()) == 1);
    CHECK_THROWS_WITH(QWWEN3_10->deliver_next(), "invalid");
    QWWEN3_10->enqueue(ls);
    QWWEN3_10->enqueue(m2);
    CHECK(QWWEN3_10->total_cost() == 46);
    Pasha->receive_message(ls);
    CHECK(sz(Pasha ->get_cur_messages()) == 2);
    delete QWWEN3_10;

}
