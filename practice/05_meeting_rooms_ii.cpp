/*
================================================================================
 AI CODING ROUND — Problem 5: How Many Build Agents Do We Need?  (~30 min)
================================================================================

 INTERVIEWER SAYS:
 "Our CI system has a list of scheduled build jobs, each with a start and end
  time. Each job needs its own build agent for its whole duration. Finance wants
  to know the minimum number of agents to provision so no job ever waits. This
  is the classic meeting-rooms problem in disguise — use whatever helps, but I
  want to hear why a min-heap works."

 PART 1:
   int minAgents(vector<pair<int,int>> jobs)
   - Each job is [start, end) — half-open. A job ending at 10 frees its agent
     for a job starting at 10.
   - start < end for every job. Jobs are NOT sorted.
   - Empty list -> 0.
   - Target: O(n log n).

   [[0,30],[5,10],[15,20]]  -> 2
   [[7,10],[2,4]]           -> 1
   [[1,5],[5,10]]           -> 1   (touching is fine)
   [[1,10],[2,3],[2,4],[3,5]] -> 3

 PART 2 (follow-up):
   vector<int> assignAgents(vector<pair<int,int>> jobs, int k)
   - Exactly k agents, numbered 0..k-1. Process jobs in order of start time
     (ties: original order). Give each job the LOWEST-numbered free agent.
   - If no agent is free, the job WAITS for the agent that frees up first
     (ties -> lowest number) and keeps its original duration.
   - Return the agent id for each job, in the ORIGINAL input order.
   (This is LeetCode 2402 "Meeting Rooms III" style — two heaps.)

 FOLLOW-UPS:
   - Alternative without a heap: sort starts and ends separately, two pointers.
   - What if times are huge (up to 1e18)? Any overflow risk in Part 2?
   - What if jobs arrive as a stream instead of a list?

 Build & run:  g++ -std=c++17 -Wall 05_meeting_rooms_ii.cpp -o p5 && ./p5
================================================================================
*/
#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>
using namespace std;

// TODO: Part 1
int minAgents(vector<pair<int, int>> jobs) {
    (void)jobs;
    return -1;
}

// TODO: Part 2
vector<int> assignAgents(vector<pair<int, int>> jobs, int k) {
    (void)k;
    return vector<int>(jobs.size(), -1);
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
    CHECK(minAgents({{0, 30}, {5, 10}, {15, 20}}) == 2);
    CHECK(minAgents({{7, 10}, {2, 4}}) == 1);
    CHECK(minAgents({{1, 5}, {5, 10}}) == 1);
    CHECK(minAgents({{1, 10}, {2, 3}, {2, 4}, {3, 5}}) == 3);
    CHECK(minAgents({}) == 0);
    CHECK(minAgents({{1, 2}, {1, 2}, {1, 2}}) == 3);

    // Part 2
    // 2 agents. job0 [0,10)->a0, job1 [1,5)->a1, job2 [2,7) waits until 5 on a1,
    // job3 [3,4) waits until 10 on a0.
    CHECK((assignAgents({{0, 10}, {1, 5}, {2, 7}, {3, 4}}, 2) == vector<int>{0, 1, 1, 0}));
    // unsorted input, answer in original order
    CHECK((assignAgents({{5, 6}, {0, 3}}, 2) == vector<int>{0, 0}));

    cout << g_pass << " passed, " << g_fail << " failed\n";
    return g_fail ? 1 : 0;
}
