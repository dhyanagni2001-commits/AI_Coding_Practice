
//
// - get(key):  O(1). Returns the value, or -1 if the key is missing or expired.
//              A successful get marks the key as most recently used.
// - put(key, value): O(1). Inserts or updates the key and resets its expiry.
//              If the cache is full, the least recently used entry is evicted.
//
// Expired entries are removed lazily: when they are looked up, or when they
// fall off the back of the list during eviction.

#include <chrono>
#include <iostream>
#include <list>
#include <thread>
#include <unordered_map>
using namespace std;

class LRUCache {
private:
    using Clock = chrono::steady_clock; // monotonic clock, not affected by system time changes
    std::mutex cacheMutex;
    // One cache entry stored in the linked list.
    struct Node {
        int key;                  // kept here so eviction can also erase from the map
        int value;
        Clock::time_point expiry; // moment after which this entry is invalid
    };

    int capacity;               // max number of entries
    chrono::milliseconds ttl;   // lifetime of each entry after its last put
    list<Node> lru;             // front = most recently used, back = least recently used
    unordered_map<int, list<Node>::iterator> mp; // key -> position in the list

    // Remove an entry from both the list and the map.
    void eraseEntry(list<Node>::iterator it) {
        mp.erase(it->key);
        lru.erase(it);
    }

    // True if the entry's expiry time has passed.
    static bool isExpired(const Node& node) {
        return Clock::now() >= node.expiry;
    }

public:
    // ttl_ms: how long (in milliseconds) an entry stays valid after it is put.
    LRUCache(int capacity, int ttl_ms = 60000)
        : capacity(capacity), ttl(chrono::milliseconds(ttl_ms)) {}

    int get(int key) {
        lock_guard<mutex> lock(cacheMutex); 
        auto item = mp.find(key);
        if (item == mp.end()) {
            return -1; // key not present
        }

        // Key present but expired: drop it and report a miss.
        if (isExpired(*item->second)) {
            eraseEntry(item->second);
            return -1;
        }

        // Move the entry to the front: it is now the most recently used.
        lru.splice(lru.begin(), lru, item->second);
        return item->second->value;
    }

    void put(int key, int value) {
        lock_guard<mutex> lock(cacheMutex); 
        if (capacity <= 0) {
            return; // cache cannot hold anything
        }

        auto item = mp.find(key);
        if (item != mp.end()) {
            // Existing key: update value, refresh expiry, mark as most recently used.
            item->second->value = value;
            item->second->expiry = Clock::now() + ttl;
            lru.splice(lru.begin(), lru, item->second);
            return;
        }

        // New key and cache is full: evict the least recently used entry.
        if ((int)lru.size() == capacity) {
            eraseEntry(prev(lru.end()));
        }

        // Insert the new entry at the front and record its position in the map.
        lru.push_front(Node{key, value, Clock::now() + ttl});
        mp[key] = lru.begin();
    }
};

// Small demo / sanity check.
int main() {
    LRUCache cache(2, 100); // capacity 2, TTL 100 ms

    cache.put(1, 10);
    cache.put(2, 20);
    cout << cache.get(1) << "\n"; // 10 (key 1 is now most recently used)

    cache.put(3, 30);             // cache full: evicts key 2 (least recently used)
    cout << cache.get(2) << "\n"; // -1 (evicted)
    cout << cache.get(3) << "\n"; // 30

    this_thread::sleep_for(chrono::milliseconds(150)); // wait past the TTL
    cout << cache.get(1) << "\n"; // -1 (expired)
    cout << cache.get(3) << "\n"; // -1 (expired)

    cache.put(4, 40);
    cout << cache.get(4) << "\n"; // 40 (fresh entry)

    LRUCache empty(0, 100);       // capacity 0: put is ignored
    empty.put(1, 1);
    cout << empty.get(1) << "\n"; // -1

    return 0;
}