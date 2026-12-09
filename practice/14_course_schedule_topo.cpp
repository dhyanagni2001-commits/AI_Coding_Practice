/*
================================================================================
 AI CODING ROUND — Problem 14: Build Order for Microservices (Topological Sort)
                                                              (~35 min, 2 parts)
================================================================================

 INTERVIEWER SAYS:
 "We have n packages, numbered 0..n-1. Some packages depend on others, and a
  package can only be built after all its dependencies are built. First tell
  me if a full build is even possible; then give me a valid build order. Use
  Copilot if you want, but I want to hear how you detect a cycle."

 INPUT FORMAT:
   deps is a list of pairs [a, b] meaning "a depends on b" (build b BEFORE a).
   (Same as LeetCode Course Schedule: [course, prerequisite].)

 PART 1 — Can we build everything?
   bool canBuildAll(int n, vector<pair<int,int>> deps)
   - true if there is no dependency cycle.
   - Use Kahn's algorithm: count in-degrees (number of unbuilt deps per
     package), start a BFS queue with all packages that have 0, and "build"
     them one by one. If you built fewer than n, there's a cycle.

   n=2, [[1,0]]          -> true
   n=2, [[1,0],[0,1]]    -> false
   n=3, []               -> true
   n=1, [[0,0]]          -> false  (self-dependency)

 PART 2 — "Now return the order."  (Course Schedule II)
   vector<int> buildOrder(int n, vector<pair<int,int>> deps)
   - Any valid order. Empty vector if impossible.
   - Tests check validity, not one exact order.

 PART 3 (stretch):
   int minBuildRounds(int n, vector<pair<int,int>> deps)
   - In each round you may build any number of packages in parallel whose
     deps are all already built. Minimum number of rounds? -1 if cycle.
     (Hint: BFS level count.)

 FOLLOW-UPS:
   - DFS with 3 colors (white/gray/black) instead of Kahn: how does it find cycles?
   - Report WHICH packages are stuck in a cycle.
   - Duplicate edges in deps: does your in-degree count break?
   - Complexity: O(V + E). Why?

 Build & run:  g++ -std=c++17 -Wall 14_course_schedule_topo.cpp -o p14 && ./p14
================================================================================
*/
#include <iostream>
#include <queue>
#include <vector>
using namespace std;

using Deps = vector<pair<int, int>>;

// TODO: Part 1
bool canBuildAll(int n, const Deps& deps) {
    (void)n; (void)deps;
    return false;
}

// TODO: Part 2
vector<int> buildOrder(int n, const Deps& deps) {
    (void)n; (void)deps;
    return {};
}

// TODO: Part 3
int minBuildRounds(int n, const Deps& deps) {
    (void)n; (void)deps;
    return -2;
}

// ------------------------------- HELPERS ---------------------------------------
bool isValidOrder(int n, const Deps& deps, const vector<int>& order) {
    if ((int)order.size() != n) return false;
    vector<int> pos(n, -1);
    for (int i = 0; i < n; i++) {
        if (order[i] < 0 || order[i] >= n || pos[order[i]] != -1) return false;
        pos[order[i]] = i;
    }
    for (auto [a, b] : deps)
        if (pos[b] > pos[a]) return false;
    return true;
}

// --------------------------------- TESTS ---------------------------------------
static int g_fail = 0, g_pass = 0;
#define CHECK(cond)                                                          \
    do {                                                                     \
        if (cond) g_pass++;                                                  \
        else { g_fail++; cout << "FAIL line " << __LINE__ << ": " #cond "\n"; } \
    } while (0)

int main() {
    // Part 1
    CHECK(canBuildAll(2, {{1, 0}}));
    CHECK(!canBuildAll(2, {{1, 0}, {0, 1}}));
    CHECK(canBuildAll(3, {}));
    CHECK(!canBuildAll(1, {{0, 0}}));
    CHECK(!canBuildAll(4, {{1, 0}, {2, 1}, {3, 2}, {1, 3}}));  // cycle not at node 0
    CHECK(canBuildAll(3, {{1, 0}, {1, 0}, {2, 1}}));            // duplicate edge

    // Part 2
    Deps d = {{1, 0}, {2, 0}, {3, 1}, {3, 2}};
    CHECK(isValidOrder(4, d, buildOrder(4, d)));
    CHECK(buildOrder(2, {{1, 0}, {0, 1}}).empty());
    CHECK(isValidOrder(3, {}, buildOrder(3, {})));
    Deps dup = {{1, 0}, {1, 0}, {2, 1}};
    CHECK(isValidOrder(3, dup, buildOrder(3, dup)));

    // Part 3
    CHECK(minBuildRounds(4, d) == 3);  // {0} -> {1,2} -> {3}
    CHECK(minBuildRounds(3, {}) == 1);
    CHECK(minBuildRounds(2, {{1, 0}, {0, 1}}) == -1);

    cout << g_pass << " passed, " << g_fail << " failed\n";
    return g_fail ? 1 : 0;
}
