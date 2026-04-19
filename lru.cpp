#include "lru.h"
#include <chrono>
#include <fstream>
long long getTime() {
    return chrono::duration_cast<chrono::seconds>(
        chrono::system_clock::now().time_since_epoch()
    ).count();
}


void saveToFile(unordered_map<int, Node*>& map) {
    ofstream fout("data.txt");

    for (auto& p : map) {
        Node* node = p.second;
        fout << node->key << " " << node->val << " " << node->expiry << "\n";
    }

    fout.close();
}


void loadFromFile(LRUCache& cache) {
    ifstream fin("data.txt");

    int key, value;
    long long expiry;

    while (fin >> key >> value >> expiry) {
        long long now = getTime();
        if (expiry > now) {
            int ttl = expiry - now;
            cache.put(key, value, ttl);
        }
    }

    fin.close();
}


Node::Node(int k, int v) {
    key = k;
    val = v;
    expiry = 0;
    prev = next = nullptr;
}

LRUCache::LRUCache(int cap) {
    capacity = cap;
    head = new Node(0, 0);
    tail = new Node(0, 0);
    head->next = tail;
    tail->prev = head;
}

void LRUCache::removeNode(Node* node) {
    node->prev->next = node->next;
    node->next->prev = node->prev;
}

void LRUCache::insertNode(Node* node) {
    node->next = head->next;
    node->prev = head;
    head->next->prev = node;
    head->next = node;
}

int LRUCache::get(int key) {
    if (map.find(key) == map.end()) return -1;

    Node* node = map[key];

    // TTL check
    if (node->expiry < getTime()) {
        removeNode(node);
        map.erase(key);
        delete node;
        return -1;
    }

    removeNode(node);
    insertNode(node);
    return node->val;
}

void LRUCache::put(int key, int value, int ttl) {
    if (capacity == 0) return;

    if (map.find(key) != map.end()) {
        Node* old = map[key];
        removeNode(old);
        map.erase(key);
        delete old;
    }

    if ((int)map.size() == capacity) {
        Node* node = tail->prev;
        removeNode(node);
        map.erase(node->key);
        delete node;
    }

    Node* node = new Node(key, value);
    node->expiry = getTime() + ttl;

    insertNode(node);
    map[key] = node;

    saveToFile(map);
}