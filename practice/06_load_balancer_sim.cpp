/*
================================================================================
 AI CODING ROUND — Problem 6: Load Balancer Simulation  (~40 min, 2 parts)
================================================================================

 INTERVIEWER SAYS:
 "We're simulating a simple load balancer in front of n identical servers,
  numbered 0 to n-1. Requests arrive over time; each one keeps a server busy
  for some duration. I'd like you to write the simulation, then we'll change
  the routing rule. Use Copilot, but write a brute-force version first so you
  have something to check the fast version against."

 ---------------------------------------------------------------------------
 PART 1 — Lowest free server
 ---------------------------------------------------------------------------
   vector<int> route(int n, vector<int> arrival, vector<int> duration)
   - Request i arrives at arrival[i] and needs the server for duration[i].
     A server handling it is busy during [arrival, arrival + duration).
     So a server that becomes free at time 5 CAN take a request arriving at 5.
   - arrival is sorted ascending (non-decreasing; ties allowed — handle in
     input order).
   - Route each request to the FREE server with the LOWEST number.
   - If no server is free, the request is DROPPED: its answer is -1.
   - Return the server id (or -1) for each request.
   - n up to 1e5, requests up to 1e5 -> need better than O(n) per request.

   n = 2, arrival = [1,2,3,4], duration = [3,1,5,1]
     t=1 req0 -> server 0 (busy until 4)
     t=2 req1 -> server 1 (busy until 3)
     t=3 req2 -> server 1 is free again -> 1 (busy until 8)
     t=4 req3 -> server 0 free at 4 -> 0
   answer = [0, 1, 1, 0]

 ---------------------------------------------------------------------------
 PART 2 — Round-robin start (LeetCode 1606 style)
 ---------------------------------------------------------------------------
   vector<int> busiestServers(int k, vector<int> arrival, vector<int> load)
   - Request i first tries server (i % k). If busy, try the next one
     (i%k + 1, ...) wrapping around. If all busy, drop it.
   - Return ALL server ids that handled the most requests (any order is OK,
     tests sort it).

   k = 3, arrival = [1,2,3,4,5], load = [5,2,3,3,3]  ->  [1]

 FOLLOW-UPS:
   - Which data structures did you use for "free servers" and "busy servers"?
     (Typical: ordered set of free ids + min-heap of (freeTime, id).)
   - What if arrival isn't sorted?
   - What if requests should QUEUE instead of being dropped?
   - Complexity of your solution vs. the brute force.

 Build & run:  g++ -std=c++17 -Wall 06_load_balancer_sim.cpp -o p6 && ./p6
================================================================================
*/
#include <algorithm>
#include <iostream>
#include <queue>
#include <set>
#include <vector>
using namespace std;

// TODO: Part 1
vector<int> route(int n, const vector<int>& arrival, const vector<int>& duration) {
    (void)n; (void)duration;
    return vector<int>(arrival.size(), -2);
}

// TODO: Part 2
vector<int> busiestServers(int k, const vector<int>& arrival, const vector<int>& load) {
    (void)k; (void)arrival; (void)load;
    return {};
}

// --------------------------------- TESTS ---------------------------------------
static int g_fail = 0, g_pass = 0;
#define CHECK(cond)                                                          \
    do {                                                                     \
        if (cond) g_pass++;                                                  \
        else { g_fail++; cout << "FAIL line " << __LINE__ << ": " #cond "\n"; } \
    } while (0)

vector<int> sorted(vector<int> v) { sort(v.begin(), v.end()); return v; }

int main() {
    // Part 1
    CHECK((route(2, {1, 2, 3, 4}, {3, 1, 5, 1}) == vector<int>{0, 1, 1, 0}));
    CHECK((route(1, {1, 2, 3}, {5, 1, 1}) == vector<int>{0, -1, -1}));  // drops
    CHECK((route(1, {1, 6}, {5, 1}) == vector<int>{0, 0}));             // free exactly at 6
    CHECK((route(3, {0, 0, 0, 0}, {1, 1, 1, 1}) == vector<int>{0, 1, 2, -1}));
    CHECK(route(3, {}, {}).empty());

    // Part 2
    CHECK((sorted(busiestServers(3, {1, 2, 3, 4, 5}, {5, 2, 3, 3, 3})) == vector<int>{1}));
    CHECK((sorted(busiestServers(3, {1, 2, 3, 4}, {1, 2, 1, 2})) == vector<int>{0}));
    CHECK((sorted(busiestServers(3, {1, 2, 3}, {10, 12, 11})) == vector<int>{0, 1, 2}));

    cout << g_pass << " passed, " << g_fail << " failed\n";
    return g_fail ? 1 : 0;
}
