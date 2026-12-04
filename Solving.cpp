
#include "stack.h"
#include <iostream>

using  namespace std;

int main () {
    List base_el;
    List next_el;
    int n;
    cin >> n;
    for (int i = 0; i < n; i++) {
        int x; cin >> x;
        base_el.pushback(x);
    }
    for (int i = 0; i < n; i++) {
        // cout << i << endl;
        int curr_mx = -1000000000;
        for (int j = 0; j < (n - i); j++) {
            curr_mx = max(curr_mx, base_el.get_back() -> value);
            int y = base_el.get_back() -> value;
            next_el.pushback(y);
            base_el.delete_element();
        }
        // base_el.print();
        // next_el.print();
        base_el.pushback(curr_mx);
        bool flag = true;
        while (!next_el.IsEmpty()) {
            int y = next_el.get_back() -> value;
            next_el.delete_element();
            if (flag && y == curr_mx) {
                flag = false;
                continue;
            }
            base_el.pushback(y);
        }
    }
    base_el.print();
}