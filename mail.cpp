#pragma once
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


Message::Message(string sen, string rec, string t) {
    sender = sen; recipient = rec; text = t;
}
string Message::get_sender() {
    return sender;
}
string Message::get_recipient() {
    return recipient;
}
string Message::get_text() {
    return text;
}

User::User (string nm, string ib) {
    name = nm; inbox = ib;
}
vector<Message *> User::get_cur_messages() {
    return cur_messages;
}
void User::set_service(MessageService * mes) {
    service = mes;
}
string User::get_name() {
    return name;
}
string User::get_inbox() {
    return inbox;
}
void User::receive_message(Message * m) {
    cur_messages.push_back(m);
}
void User::send_message(Message * mes) {
    (*service).enqueue(mes);
}

MessageService *User::get_service() {
    return service;
}

Email::Email(int cosst, string sub, string sen, string rec, string t) : Message(sen, rec, t){
    subject = sub;
    price = cosst;
}
string Email::get_type() {
    return "email";
}
int Email::cost() {
    return price;
}
pair <string, string> Email::preview () {
    pair <string, string> ans = {subject, ""};
    auto mes = get_text();
    for (int i = 0; i < min(20, int(mes.size())); i++) {
        ans.second += mes[i];
    }
    ans.second += "...";
    cout << sz(ans.second) << endl;
    return ans;
}


Letter::Letter(int cost, string add, string sen, string rec, string t) : Message(sen, rec, t){
    address = add;
    price = cost;
}
int Letter::cost() {
    return price;
}
string Letter::get_type() {
    return "letter";
}


MessageService::MessageService (vector <User *> us, vector<Message *> mes) {
    for (auto p : us) {
        users[(*p).get_name()] = p;
        (*p).set_service(this);
    }
    message_queue = mes;
}
void MessageService::enqueue (Message * mes) {
    message_queue.push_back(mes);
    tt += (*mes).cost();
}
int MessageService::pending_count  () {
    return int(message_queue.size());
}
int MessageService::total_cost () {
    return tt;
}
void MessageService::deliver_next () {
    if (pending_count() == 0) throw "invalid";
    auto mes = message_queue.back();
    tt -= (*mes).cost();
    message_queue.pop_back();
    (*users[(*mes).get_recipient()]).receive_message(mes);
}
MessageService::~MessageService () {
    for (auto it : users) {
        auto mes_from_user = (*it.second).get_cur_messages();
        for (auto mes : mes_from_user) {
            delete mes;
        }
        delete it.second;
    }
    while (int(message_queue.size()) > 0) {
        auto q = message_queue.back();
        message_queue.pop_back();
        delete q;
    }
}


//
// int main() {
//     // freopen("contest.in","r",stdin);
//     // freopen("contest.out","w",stdout);
//     ios::sync_with_stdio(0);
//     cin.tie(0);
//     cout.tie(0);
//     // User * Arseniy = new User("arseniy", "ckarseniy@gmail.com");
//     // User * Denis = new User("Denis", "Gotchyou@yandex.ru");
//     // User * Pasha = new User("Pasha", "seribiagaity@prob.se");
//     // MessageService * QWWEN3_10 = new MessageService({Arseniy, Denis, Pasha}, {});
//
//
//
//
//
//
//
//
//
//
//
//
//
//     return 0;
// }

// 4 3 1
// 1 1 2 1