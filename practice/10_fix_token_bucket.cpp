/*
================================================================================
 AI CODING ROUND — Problem 10: Fix the AI-Written Rate Limiter  (~30 min)
================================================================================

 INTERVIEWER SAYS:
 "We asked an AI assistant to write a token-bucket rate limiter for our public
  API. It compiles, and the person who prompted it said 'looks good'. It's
  wrong in several ways. Find the bugs, explain each one, and fix them. You can
  use Copilot again — but if you do, tell me whether its fix is actually right."

 SPEC (what it SHOULD do):
   TokenBucket(double capacity, double refillPerSecond, long long nowMs)
     - Bucket starts FULL (tokens = capacity).
   bool allow(long long nowMs, double cost = 1.0)
     - First refill: add  (elapsed milliseconds / 1000) * refillPerSecond  tokens.
     - Tokens never exceed capacity.
     - If tokens >= cost: subtract cost, return true. Otherwise return false
       (and do NOT subtract anything).
     - Time never goes backwards for correct callers, but if nowMs is older
       than the last refill, treat elapsed as 0.
     - Called concurrently from many request threads: must be thread-safe.
   Time is passed in (nowMs) so tests are deterministic.

 BUG REPORTS:
   - "Fresh service rejects the very first request."
   - "After an idle hour, a client can burst millions of requests."
   - "Refill is 1000x too fast."
   - "A client with exactly 1 token left gets rejected."
   - "Under load test with 8 threads, we let through more requests than capacity."

 RULES:
   - Run the tests. For each failure, say the root cause in one sentence.
   - Fix each bug with a minimal change. Don't rewrite the class from scratch.
   - Add one test of your own.

 FOLLOW-UPS:
   - Why use double for tokens? What could go wrong with int?
   - Lock granularity: one mutex per bucket vs. a global mutex for all users?
   - How would you make this work across 10 API servers? (Redis + Lua, etc.)
   - Token bucket vs. sliding window log vs. fixed window: trade-offs.

 Build & run:  g++ -std=c++17 -Wall -pthread 10_fix_token_bucket.cpp -o p10 && ./p10
================================================================================
*/
#include <atomic>
#include <cmath>
#include <iostream>
#include <mutex>
#include <thread>
#include <vector>
using namespace std;

// ----------------------------- CODE UNDER TEST ---------------------------------
// (AI-generated. Contains bugs. Fix them.)
class TokenBucket {
public:
    TokenBucket(double capacity, double refillPerSecond, long long nowMs)
        : capacity_(capacity), refillPerSecond_(refillPerSecond),
          tokens_(0), lastRefillMs_(nowMs) {}

    bool allow(long long nowMs, double cost = 1.0) {
        long long elapsed = nowMs - lastRefillMs_;
        tokens_ += elapsed * refillPerSecond_;
        if (tokens_ > cost) {
            tokens_ -= cost;
            return true;
        }
        return false;
    }

    double tokens() const { return tokens_; }

private:
    double capacity_;
    double refillPerSecond_;
    double tokens_;
    long long lastRefillMs_;
    mutex mu_;
};

// --------------------------------- TESTS ---------------------------------------
static int g_fail = 0, g_pass = 0;
#define CHECK(cond)                                                          \
    do {                                                                     \
        if (cond) g_pass++;                                                  \
        else { g_fail++; cout << "FAIL line " << __LINE__ << ": " #cond "\n"; } \
    } while (0)

void testStartsFull() {
    TokenBucket b(5, 1, 0);
    int ok = 0;
    for (int i = 0; i < 10; i++) ok += b.allow(0);
    CHECK(ok == 5);
}

void testRefillUnits() {
    TokenBucket b(10, 2, 0);  // 2 tokens / second
    for (int i = 0; i < 10; i++) b.allow(0);  // drain
    CHECK(!b.allow(0));
    CHECK(!b.allow(400));   // 0.4 s -> 0.8 tokens, not enough
    CHECK(b.allow(1000));   // 1.0 s total since 0 -> 2 tokens
    CHECK(b.allow(1000));
    CHECK(!b.allow(1000));
}

void testCapacityCap() {
    TokenBucket b(3, 1, 0);
    int ok = 0;
    for (int i = 0; i < 100; i++) ok += b.allow(3600 * 1000);  // idle for an hour
    CHECK(ok == 3);
}

void testExactCost() {
    TokenBucket b(1, 1, 0);
    CHECK(b.allow(0, 1.0));  // exactly 1 token, cost 1 -> allowed
}

void testNoDoubleCountRefill() {
    TokenBucket b(10, 1, 0);
    for (int i = 0; i < 10; i++) b.allow(0);  // drain
    CHECK(b.allow(1000));    // +1 token
    CHECK(!b.allow(1000));   // same time: no new tokens
}

void testConcurrency() {
    TokenBucket b(1000, 0, 0);  // no refill, exactly 1000 tokens
    atomic<int> ok{0};
    vector<thread> ts;
    for (int t = 0; t < 8; t++)
        ts.emplace_back([&] {
            for (int i = 0; i < 500; i++)
                if (b.allow(0)) ok++;
        });
    for (auto& th : ts) th.join();
    CHECK(ok == 1000);
}

int main() {
    testStartsFull();
    testRefillUnits();
    testCapacityCap();
    testExactCost();
    testNoDoubleCountRefill();
    testConcurrency();
    // TODO(you): add your own test.
    cout << g_pass << " passed, " << g_fail << " failed\n";
    return g_fail ? 1 : 0;
}
