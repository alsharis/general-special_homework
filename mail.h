#pragma once

#include <bits/stdc++.h>

class MessageService;
using namespace std;

class Message {
private:
    string sender, recipient, text ;
public:
    Message(string sen, string rec, string t);
    string get_sender() ;
    string get_recipient();
    string get_text() ;
    virtual string get_type() = 0;
    virtual int cost() = 0;
    virtual ~Message() {}
};

class User {
private:
    string name, inbox;
    vector<Message *> cur_messages;
    MessageService * service;
public:
    User (string nm, string ib) ;
    vector<Message *> get_cur_messages() ;
    void set_service(MessageService * mes) ;
    MessageService * get_service();
    string get_name() ;
    string get_inbox() ;
    void receive_message(Message * m);
    void send_message(Message * mes);
};

class Email : public Message {
private:
    string subject;
    int price;
public:
    Email(int cosst, string sub, string sen, string rec, string t) ;
    string get_type() override ;
    int cost() override ;
    pair <string, string> preview ();
};

class Letter : public Message {
private:
    string address;
    int price;
public:
    Letter(int cost, string add, string sen, string rec, string t) ;
    int cost() override ;
    string get_type() override ;
};
class MessageService {
private:
    map<string, User *> users;
    vector<Message *> message_queue;
    int tt = 0;
public:
    MessageService (vector <User *> us, vector<Message *> mes) ;
    void enqueue (Message * mes);
    int pending_count  () ;
    int total_cost () ;
    void deliver_next () ;
    ~MessageService ();
};


