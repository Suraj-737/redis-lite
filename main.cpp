#include <iostream>
#include "lru.h"
using namespace std;

int main() {

    

    LRUCache cache(3);
    loadFromFile(cache);
    string cmd;

    while (cin >> cmd) {
        if (cmd == "SET") {
            int key, value, ttl;
            cin >> key >> value >> ttl;
            cache.put(key, value, ttl);
        }
        else if (cmd == "GET") {
            int key;
            cin >> key;
            cout << cache.get(key) << endl;
        }
        else if (cmd == "EXIT") {
            break;
        }
    }

    return 0;
}