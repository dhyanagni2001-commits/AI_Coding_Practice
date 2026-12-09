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
#include <iostream>
#include <list>
#include <mutex>
#include <thread>
#include <unordered_map>
#include <vector>
using namespace std;

class SessionCache {
public:
    explicit SessionCache(int capacity) : capacity_(capacity) {}

    // TODO: implement. ttlMs <= 0 means never expires.
    void put(int key, int value, long long ttlMs = 0, long long nowMs = 0) {
        (void)key; (void)value; (void)ttlMs; (void)nowMs;
    }

    // TODO: implement.
    int get(int key, long long nowMs = 0) {
        (void)key; (void)nowMs;
        return -1;
    }

private:
    int capacity_;
    // TODO: your data structures + mutex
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

void testPart3() {
    SessionCache c(1000);
    vector<thread> ts;
    for (int t = 0; t < 8; t++) {
        ts.emplace_back([&c, t] {
            for (int i = 0; i < 2000; i++) {
                c.put(t * 10000 + i, i);
                c.get(t * 10000 + i / 2);
            }
        });
    }
    for (auto& th : ts) th.join();
    CHECK(c.get(7 * 10000 + 1999) == 1999);  // most recent write survives
}

int main() {
    testPart1();
    testPart2();
    testPart3();
    cout << g_pass << " passed, " << g_fail << " failed\n";
    return g_fail ? 1 : 0;
}
