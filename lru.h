#ifndef LRU_H
#define LRU_H

#include <unordered_map>
using namespace std;



struct Node {
    int key, val;
    long long expiry;
    Node* prev;
    Node* next;
    Node(int k, int v);
};

class LRUCache {
    int capacity;
    unordered_map<int, Node*> map;
    Node* head;
    Node* tail;

public:
    LRUCache(int cap);

    int get(int key);
    void put(int key, int value, int ttl);

    void removeNode(Node* node);
    void insertNode(Node* node);
};
void saveToFile(unordered_map<int, Node*>& map);
void loadFromFile(LRUCache& cache);
#endif