/*
================================================================================
 AI CODING ROUND — Problem 9: Datacenter Grid  (~45 min, 2 parts)
================================================================================

 INTERVIEWER SAYS:
 "Picture a datacenter floor as a grid. Part 1 is a warm-up; Part 2 is the real
  question. You can use Copilot, but grid BFS is where AI code often has subtle
  bugs — bounds checks, marking visited too late, wrong state. Test carefully."

 ---------------------------------------------------------------------------
 PART 1 — Count outage zones (Number of Islands)
 ---------------------------------------------------------------------------
   int countOutageZones(vector<string> grid)
   - '1' = rack is down, '0' = rack is up.
   - Down racks connected 4-directionally (up/down/left/right) form one zone.
   - Return the number of zones. Empty grid -> 0.
   - Use BFS (not recursion) so a 1000x1000 all-'1' grid can't overflow the stack.

   ["11000",
    "11000",
    "00100",
    "00011"]   -> 3

 ---------------------------------------------------------------------------
 PART 2 — Technician collects all access keys (LeetCode 864 style)
 ---------------------------------------------------------------------------
   int shortestPathAllKeys(vector<string> grid)
   - '@' start, '.' open floor, '#' wall.
   - Lowercase 'a'..'f' = key card. Uppercase 'A'..'F' = locked door that needs
     the matching key. At most 6 keys; each key's door may or may not exist.
   - One move = one step up/down/left/right. Can't leave the grid or walk walls.
   - Return the MIN number of moves to pick up ALL keys, or -1 if impossible.
   - Key insight to explain: state = (row, col, keysHeldBitmask).
     visited must be 3-D, not 2-D. Why?

   ["@.a..",
    "###.#",
    "b.A.B"]  -> 8

   ["@..aA",
    "..B#.",
    "....b"]  -> 6

   ["@Aa"]    -> -1

 FOLLOW-UPS:
   - Size of the state space? (R * C * 2^K)
   - Part 1: count zones as racks fail one-by-one (online)? -> Union-Find.
   - Part 2: if moves have different costs (doors cost 5), what changes? (Dijkstra.)

 Build & run:  g++ -std=c++17 -Wall 09_grid_bfs_islands_keys.cpp -o p9 && ./p9
================================================================================
*/
#include <iostream>
#include <queue>
#include <string>
#include <tuple>
#include <vector>
using namespace std;

// TODO: Part 1
int countOutageZones(vector<string> grid) {
    (void)grid;
    return -1;
}

// TODO: Part 2
int shortestPathAllKeys(const vector<string>& grid) {
    (void)grid;
    return -2;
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
    CHECK(countOutageZones({"11000", "11000", "00100", "00011"}) == 3);
    CHECK(countOutageZones({"11110", "11010", "11000", "00000"}) == 1);
    CHECK(countOutageZones({}) == 0);
    CHECK(countOutageZones({"0"}) == 0);
    CHECK(countOutageZones({"101", "010", "101"}) == 5);  // diagonals don't connect
    CHECK(countOutageZones(vector<string>(1000, string(1000, '1'))) == 1);

    // Part 2
    CHECK(shortestPathAllKeys({"@.a..", "###.#", "b.A.B"}) == 8);
    CHECK(shortestPathAllKeys({"@..aA", "..B#.", "....b"}) == 6);
    CHECK(shortestPathAllKeys({"@Aa"}) == -1);
    CHECK(shortestPathAllKeys({"@"}) == 0);  // no keys -> 0 moves

    cout << g_pass << " passed, " << g_fail << " failed\n";
    return g_fail ? 1 : 0;
}
