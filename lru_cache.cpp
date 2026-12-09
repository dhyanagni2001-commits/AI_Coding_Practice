#include <iostream>
#include <unordered_map>
#include <chrono>

using namespace std;
using namespace chrono;

class Node {
public:
    int key;
    int value;
    steady_clock::time_point expiresAt;
    Node* prev;
    Node* next;

    Node(int key, int value, steady_clock::time_point expiresAt) {
        this->key = key;
        this->value = value;
        this->expiresAt = expiresAt;
        prev = nullptr;
        next = nullptr;
    }
};

class LRUCache {
private:
    int capacity;
    unordered_map<int, Node*> cache;
    std::mutex mutex;

    Node* head;
    Node* tail;

    void removeNode(Node* node) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }

    void addToFront(Node* node) {
        node->next = head->next;
        node->prev = head;

        head->next->prev = node;
        head->next = node;
    }

    void moveToFront(Node* node) {
        removeNode(node);
        addToFront(node);
    }

    void deleteEntry(Node* node) {
        removeNode(node);
        cache.erase(node->key);
        delete node;
    }

public:
    LRUCache(int capacity) {
        std::lock_guard<std::mutex> lock(mutex);
        this->capacity = capacity;

        head = new Node(0, 0, steady_clock::time_point());
        tail = new Node(0, 0, steady_clock::time_point());

        head->next = tail;
        tail->prev = head;
    }

    int get(int key) {
        auto it = cache.find(key);

        if (it == cache.end()) {
            return -1;
        }

        Node* node = it->second;

        if (steady_clock::now() >= node->expiresAt) {
            deleteEntry(node);
            return -1;
        }

        moveToFront(node);
        return node->value;
    }

    void put(int key, int value, int ttlSeconds) {
        if (capacity <= 0) {
            return;
        }

        auto it = cache.find(key);

        if (ttlSeconds <= 0) {
            if (it != cache.end()) {
                deleteEntry(it->second);
            }
            return;
        }

        steady_clock::time_point expiresAt =
            steady_clock::now() + seconds(ttlSeconds);

        if (it != cache.end()) {
            Node* node = it->second;
            node->value = value;
            node->expiresAt = expiresAt;
            moveToFront(node);
            return;
        }

        if (cache.size() == capacity) {
            Node* leastRecentlyUsed = tail->prev;
            deleteEntry(leastRecentlyUsed);
        }

        Node* newNode = new Node(key, value, expiresAt);
        addToFront(newNode);
        cache[key] = newNode;
    }

    ~LRUCache() {
        Node* current = head;

        while (current != nullptr) {
            Node* nextNode = current->next;
            delete current;
            current = nextNode;
        }
    }
};

int main() {
    LRUCache cache(2);

    cache.put(1, 100, 5); // Key 1 expires in 5 seconds
    cache.put(2, 200, 10);

    cout << cache.get(1) << "\n"; // 100, if not expired

    cache.put(3, 300, 10);        // Evicts the least recently used entry
    cout << cache.get(2) << "\n"; // -1 if evicted or expired

    return 0;
}