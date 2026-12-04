#pragma once


struct Node {
    int value;
    Node * nxt;
    Node (int vsalue);
};
struct List {
    Node * top = nullptr;
    void pushback(int value);
    
    bool IsEmpty() ;

    Node * get_back() ;

    int get_len() ;

    bool change_element(int ind, int value) ;

    bool delete_element( ) ;

    int get_value(int ind) ;

    int get_first_include (int value) ;

    void print() ;

};