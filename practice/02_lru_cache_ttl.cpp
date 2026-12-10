/*
================================================================================
 AI CODING ROUND — Problem 2: Session Cache with Expiry  (~45 min, 3 parts)
================================================================================

 INTERVIEWER SAYS:
 "Our auth gateway keeps recently used session tokens in memory so it doesn't
  hit the database every request. Memory is limited, so we evict the least
  recently used entry. You can use Copilot. Please talk me through the data
  structure before you let the AI generate code, and check what it gives you."

 ---------------------------------------------------------------------------
 PART 1 — LRU cache
 ---------------------------------------------------------------------------
   SessionCache(int capacity)
   int  get(int key)              -> value, or -1 if missing.
                                     A successful get makes the key most recent.
   void put(int key, int value)   -> insert or update. Update also makes it most
                                     recent. If over capacity, evict the LEAST
                                     recently used key.
   Both get and put must be O(1) average.
   capacity <= 0  -> cache stores nothing (every get returns -1).

 ---------------------------------------------------------------------------
 PART 2 — "Now make keys expire."   (expected follow-up)
 ---------------------------------------------------------------------------
   Sessions are only valid for a limited time.
   void put(int key, int value, long long ttlMs, long long nowMs)
   int  get(int key, long long nowMs)
   - An entry put at time t with ttl d is valid while  now < t + d.
     At now == t + d it is EXPIRED.
   - get on an expired key returns -1 and removes it.
   - ttlMs <= 0 means "never expires".
   - Re-putting a key resets its expiry.
   - We pass `nowMs` in instead of reading the clock, so tests are deterministic.
   Question to discuss: when over capacity, should you evict an expired entry
   before the LRU one? (Our answer: yes, if you can do it cheaply. Explain cost.)

 ---------------------------------------------------------------------------
 PART 3 — "Multiple request threads share this cache."
 ---------------------------------------------------------------------------
   Make it thread-safe. Explain why even get() needs the lock here.

 FOLLOW-UPS:
   - Lazy expiry vs. a background sweeper: trade-offs?
   - Copilot used std::list::remove(key) to move a node to the front. What's wrong?
   - How would you test this with a real clock?

 Build & run:  g++ -std=c++17 -Wall -pthread 02_lru_cache_ttl.cpp -o p2 && ./p2
================================================================================
*/
#include <climits>
#include <iostream>
#include <list>
#include <mutex>
#include <thread>
#include <unordered_map>
#include <vector>
using namespace std;

/*
 Design:
   - list<Node> order_: front = most recently used, back = least recently used.
   - unordered_map<int, list<Node>::iterator> index_: key -> node in O(1) avg.
   - Recency update uses list::splice(begin, list, it): relinks the node in
     O(1) without copying or invalidating iterators stored in index_.
     (list::remove(key) would be O(n) because it scans the whole list.)
   - Expiry is lazy: an entry is checked only when get() touches it.
     Expired entries still count toward capacity until they are read or reach
     the LRU tail and get evicted.
   - One mutex guards every public operation. get() needs it too: get() writes
     (splice to front, erase expired), so two unlocked gets can corrupt list links.
*/
class SessionCache {
public:
    explicit SessionCache(int capacity) : capacity_(capacity) {}

    // ttlMs <= 0 means never expires. Re-putting a key resets its expiry.
    void put(int key, int value, long long ttlMs = 0, long long nowMs = 0) {
        lock_guard<mutex> lock(mu_);
        if (capacity_ <= 0) return;

        const bool never = ttlMs <= 0;
        const long long expiresAt = never ? LLONG_MAX : safeAdd(nowMs, ttlMs);

        auto found = index_.find(key);
        if (found != index_.end()) {
            auto it = found->second;
            it->value = value;
            it->neverExpires = never;
            it->expiresAt = expiresAt;
            order_.splice(order_.begin(), order_, it);
            return;
        }

        if (static_cast<int>(index_.size()) >= capacity_) {
            // Evict LRU tail in O(1). See the eviction note at the bottom of the class.
            index_.erase(order_.back().key);
            order_.pop_back();
        }

        order_.push_front(Node{key, value, expiresAt, never});
        index_[key] = order_.begin();
    }

    // Returns -1 if missing or expired. Expired entries are removed (lazy expiry).
    int get(int key, long long nowMs = 0) {
        lock_guard<mutex> lock(mu_);
        auto found = index_.find(key);
        if (found == index_.end()) return -1;

        auto it = found->second;
        if (isExpired(*it, nowMs)) {
            order_.erase(it);
            index_.erase(found);
            return -1;
        }
        order_.splice(order_.begin(), order_, it);
        return it->value;
    }

private:
    struct Node {
        int key;
        int value;
        long long expiresAt;  // valid while now < expiresAt
        bool neverExpires;
    };

    // Expired at exactly t + ttl: now >= expiresAt.
    static bool isExpired(const Node& n, long long nowMs) {
        return !n.neverExpires && nowMs >= n.expiresAt;
    }

    // now + ttl without signed overflow (UB). ttl > 0 here, so
    // LLONG_MAX - ttl cannot overflow. On overflow, clamp to LLONG_MAX.
    static long long safeAdd(long long nowMs, long long ttlMs) {
        if (nowMs > LLONG_MAX - ttlMs) return LLONG_MAX;
        return nowMs + ttlMs;
    }

    /*
     Eviction note: the spec asks if an expired entry should be evicted before
     the LRU one. We evict only the LRU tail, which keeps put() O(1). If the
     tail is expired, it is the one evicted anyway. Finding an expired entry
     anywhere else needs one of these:
       - an O(n) scan of the list, or
       - a second index ordered by expiry (min-heap or multimap), which makes
         put/get/erase O(log n) and doubles the bookkeeping.
     Neither is "cheap" against the O(1) requirement. A background sweeper
     could free expired entries off the hot path, but it holds the same lock
     and adds a thread to manage.
    */

    int capacity_;
    list<Node> order_;
    unordered_map<int, list<Node>::iterator> index_;
    mutex mu_;
};

// --------------------------------- TESTS ---------------------------------------
static int g_fail = 0, g_pass = 0;
#define CHECK(cond)                                                          \
    do {                                                                     \
        if (cond) g_pass++;                                                  \
        else { g_fail++; cout << "FAIL line " << __LINE__ << ": " #cond "\n"; } \
    } while (0)

void testPart1() {
    SessionCache c(2);
    c.put(1, 10);
    c.put(2, 20);
    CHECK(c.get(1) == 10);  // 1 is now most recent
    c.put(3, 30);           // evicts 2
    CHECK(c.get(2) == -1);
    CHECK(c.get(3) == 30);
    c.put(1, 11);           // update, 1 most recent
    c.put(4, 40);           // evicts 3
    CHECK(c.get(3) == -1);
    CHECK(c.get(1) == 11);
    CHECK(c.get(4) == 40);

    SessionCache zero(0);
    zero.put(1, 1);
    CHECK(zero.get(1) == -1);
}

void testPart2() {
    SessionCache c(3);
    c.put(1, 100, /*ttl*/ 50, /*now*/ 0);
    CHECK(c.get(1, 49) == 100);
    CHECK(c.get(1, 50) == -1);  // expires exactly at t + ttl
    CHECK(c.get(1, 10) == -1);  // and stays removed

    c.put(2, 200, 0, 0);        // never expires
    CHECK(c.get(2, 1000000) == 200);

    c.put(3, 300, 10, 0);
    c.put(3, 301, 10, 8);       // re-put resets expiry to 18
    CHECK(c.get(3, 15) == 301);
    CHECK(c.get(3, 18) == -1);
}

// Concurrency only: capacity holds every key, so no eviction can happen and
// the result does not depend on thread scheduling.
void testPart3() {
    const int kThreads = 8, kPerThread = 2000;
    SessionCache c(kThreads * kPerThread);  // 16000
    vector<thread> ts;
    for (int t = 0; t < kThreads; t++) {
        ts.emplace_back([&c, t] {
            for (int i = 0; i < kPerThread; i++) {
                c.put(t * 10000 + i, i);
                c.get(t * 10000 + i / 2);
            }
        });
    }
    for (auto& th : ts) th.join();

    int missing = 0;
    for (int t = 0; t < kThreads; t++)
        for (int i = 0; i < kPerThread; i++)
            if (c.get(t * 10000 + i) != i) missing++;
    CHECK(missing == 0);  // all 16000 distinct keys present with correct values
}

// Eviction only: single-threaded, so the LRU order is deterministic.
void testEviction() {
    SessionCache c(3);
    c.put(1, 1);
    c.put(2, 2);
    c.put(3, 3);            // order (MRU..LRU): 3 2 1
    CHECK(c.get(1) == 1);   // order: 1 3 2
    c.put(4, 4);            // evicts 2
    CHECK(c.get(2) == -1);
    c.put(3, 33);           // update moves 3 to front: 3 4 1
    c.put(5, 5);            // evicts 1
    CHECK(c.get(1) == -1);
    CHECK(c.get(3) == 33);
    CHECK(c.get(4) == 4);
    CHECK(c.get(5) == 5);

    // Lazy expiry: an expired entry still holds a slot until read or evicted.
    SessionCache e(2);
    e.put(1, 1, /*ttl*/ 10, /*now*/ 0);
    e.put(2, 2, 0, 0);
    CHECK(e.get(2, 20) == 2);  // 1 is now LRU (and expired)
    e.put(3, 3, 0, 20);        // evicts LRU tail = 1
    CHECK(e.get(1, 20) == -1);
    CHECK(e.get(2, 20) == 2);
    CHECK(e.get(3, 20) == 3);
}

int main() {
    testPart1();
    testPart2();
    testPart3();
    testEviction();
    cout << g_pass << " passed, " << g_fail << " failed\n";
    return g_fail ? 1 : 0;
}
