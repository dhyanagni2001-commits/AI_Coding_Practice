/*
================================================================================
 AI CODING ROUND — Problem 12: Consolidate Maintenance Windows  (~25 min)
================================================================================

 INTERVIEWER SAYS:
 "Different teams file maintenance windows for the same cluster. Many overlap.
  The on-call dashboard wants one clean list of when the cluster is under
  maintenance. Merge them. This pairs with the build-agents question — same
  sort-by-start idea. Use Copilot if you want; I'll poke at edge cases."

 PART 1:
   vector<pair<int,int>> mergeWindows(vector<pair<int,int>> windows)
   - Each window is [start, end] (CLOSED), start <= end. Input NOT sorted.
   - Overlapping windows merge into one.
   - Windows that TOUCH (one ends exactly where the next starts) also merge:
     [1,4] and [4,5] -> [1,5].
   - Return merged windows sorted by start. Empty input -> empty output.
   - O(n log n).

   [[1,3],[2,6],[8,10],[15,18]]  -> [[1,6],[8,10],[15,18]]
   [[1,4],[4,5]]                 -> [[1,5]]
   [[1,4],[2,3]]                 -> [[1,4]]   (fully contained — classic bug:
                                               end = next.end instead of max)

 PART 2 (follow-ups):
   a) totalMaintenance(windows): total length covered, counting overlap once.
      Use length = end - start.  [[1,3],[2,6]] -> 5
   b) insertWindow(sortedMergedWindows, newWindow): insert one new window into
      an already merged + sorted list and return the merged result in O(n).

 FOLLOW-UPS:
   - If windows were half-open [start, end), would [1,4] and [4,5] merge?
     (Product decision — ask! Here: closed, so yes.)
   - Windows arrive as a stream: what data structure? (ordered map by start.)
   - How does this relate to Meeting Rooms II? (Merge = "is anything busy?",
     Rooms = "how many busy at once?")

 Build & run:  g++ -std=c++17 -Wall 12_merge_intervals.cpp -o p12 && ./p12
================================================================================
*/
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

using Window = pair<int, int>;

// TODO: Part 1
vector<Window> mergeWindows(vector<Window> windows) {
    (void)windows;
    return {{-1, -1}};
}

// TODO: Part 2a
long long totalMaintenance(vector<Window> windows) {
    (void)windows;
    return -1;
}

// TODO: Part 2b
vector<Window> insertWindow(const vector<Window>& merged, Window w) {
    (void)merged; (void)w;
    return {{-1, -1}};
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
    CHECK((mergeWindows({{1, 3}, {2, 6}, {8, 10}, {15, 18}}) ==
           vector<Window>{{1, 6}, {8, 10}, {15, 18}}));
    CHECK((mergeWindows({{1, 4}, {4, 5}}) == vector<Window>{{1, 5}}));
    CHECK((mergeWindows({{1, 4}, {2, 3}}) == vector<Window>{{1, 4}}));
    CHECK((mergeWindows({{8, 10}, {1, 3}, {2, 6}}) == vector<Window>{{1, 6}, {8, 10}}));
    CHECK(mergeWindows({}).empty());
    CHECK((mergeWindows({{5, 5}}) == vector<Window>{{5, 5}}));
    CHECK((mergeWindows({{1, 10}, {2, 3}, {4, 5}, {11, 12}}) ==
           vector<Window>{{1, 10}, {11, 12}}));

    // Part 2a
    CHECK(totalMaintenance({{1, 3}, {2, 6}}) == 5);
    CHECK(totalMaintenance({{1, 2}, {5, 7}}) == 3);
    CHECK(totalMaintenance({}) == 0);

    // Part 2b
    CHECK((insertWindow({{1, 3}, {6, 9}}, {2, 5}) == vector<Window>{{1, 5}, {6, 9}}));
    CHECK((insertWindow({{1, 2}, {3, 5}, {6, 7}, {8, 10}, {12, 16}}, {4, 8}) ==
           vector<Window>{{1, 2}, {3, 10}, {12, 16}}));
    CHECK((insertWindow({}, {5, 7}) == vector<Window>{{5, 7}}));
    CHECK((insertWindow({{1, 5}}, {6, 8}) == vector<Window>{{1, 5}, {6, 8}}));

    cout << g_pass << " passed, " << g_fail << " failed\n";
    return g_fail ? 1 : 0;
}
