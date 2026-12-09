/*
================================================================================
 AI CODING ROUND — Problem 15: Log Analyzer — Top K Error Types
                                                      (~45 min, repo-style, 4 parts)
================================================================================

 INTERVIEWER SAYS:
 "Here's a tiny log-analysis tool. On-call engineers want to know: which error
  types are happening most? You have Copilot. Treat this like a real ticket:
  clarify the format, handle messy input, and write tests. I'll keep adding
  requirements as we go."

 LOG LINE FORMAT (one event per line):
     <ISO timestamp> <LEVEL> <ErrorType>: <free text message>
   examples:
     2026-12-09T14:03:22Z ERROR DiskFull: /dev/sda1 at 98%
     2026-12-09T14:05:10Z WARN  SlowQuery: 2300ms on orders
     2026-12-09T15:00:01Z ERROR Timeout: upstream auth-svc
   - LEVEL is one of INFO, WARN, ERROR (may be followed by extra spaces).
   - Only ERROR lines count.
   - ErrorType is the token right after LEVEL, up to (not including) the ':'.

 ---------------------------------------------------------------------------
 PART 1 — Top K error types
   vector<string> topKErrors(const vector<string>& lines, int k)
   - Count ERROR lines by ErrorType (hash map), return the K most frequent.
   - Order: count descending; ties -> ErrorType alphabetical ascending.
   - Fewer than K types -> return all of them. k <= 0 -> empty.
   - Use a heap of size K: O(n + m log k), m = distinct types.

 PART 2 — "Production logs are messy. Handle badly formatted lines."
   AnalyzeResult analyze(const vector<string>& lines, int k)
   - Same as Part 1, but also report how many lines were MALFORMED.
   - A line is malformed if: empty/whitespace only, fewer than 3 tokens,
     unknown LEVEL, or an ERROR line whose 3rd token doesn't end in ':'
     or has an empty ErrorType (just ":").
   - Malformed lines must never crash the tool and are not counted as errors.

 PART 3 — "Group by hour."
   map<string, vector<string>> topKByHour(const vector<string>& lines, int k)
   - Key = hour bucket "YYYY-MM-DDTHH" (first 13 chars of the timestamp).
   - Value = top K error types within that hour (same ordering rules).
   - Assume the timestamp is well-formed if the line passed Part 2 checks
     and is at least 13 chars.

 PART 4 — "Make it work on a stream." (discussion + code)
   class ErrorStream { void add(const string& line); vector<string> topK(int k); }
   - Lines arrive forever; you can't keep them all. Keep only counts.
   - Discuss: topK called rarely vs. often? Memory if there are millions of
     distinct types? (Count-Min Sketch / Space-Saving / heavy hitters.)
   - Sliding "last 5 minutes" top K: what would you store?

 Build & run:  g++ -std=c++17 -Wall 15_log_analyzer_topk.cpp -o p15 && ./p15
================================================================================
*/
#include <algorithm>
#include <iostream>
#include <map>
#include <queue>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;

struct AnalyzeResult {
    vector<string> top;
    int malformed = 0;
};

// TODO: Part 1
vector<string> topKErrors(const vector<string>& lines, int k) {
    (void)lines; (void)k;
    return {"?"};
}

// TODO: Part 2
AnalyzeResult analyze(const vector<string>& lines, int k) {
    (void)lines; (void)k;
    return {{"?"}, -1};
}

// TODO: Part 3
map<string, vector<string>> topKByHour(const vector<string>& lines, int k) {
    (void)lines; (void)k;
    return {{"?", {"?"}}};
}

// TODO: Part 4
class ErrorStream {
public:
    void add(const string& line) { (void)line; }
    vector<string> topK(int k) const { (void)k; return {"?"}; }
};

// --------------------------------- TESTS ---------------------------------------
static int g_fail = 0, g_pass = 0;
#define CHECK(cond)                                                          \
    do {                                                                     \
        if (cond) g_pass++;                                                  \
        else { g_fail++; cout << "FAIL line " << __LINE__ << ": " #cond "\n"; } \
    } while (0)

const vector<string> LOGS = {
    "2026-12-09T14:03:22Z ERROR DiskFull: /dev/sda1 at 98%",
    "2026-12-09T14:05:10Z WARN  SlowQuery: 2300ms on orders",
    "2026-12-09T14:06:00Z ERROR Timeout: upstream auth-svc",
    "2026-12-09T14:07:00Z ERROR Timeout: upstream billing",
    "2026-12-09T14:08:00Z INFO  Startup: ok",
    "2026-12-09T15:00:01Z ERROR Timeout: upstream auth-svc",
    "2026-12-09T15:01:00Z ERROR OOMKilled: pod web-7",
    "2026-12-09T15:02:00Z ERROR DiskFull: /dev/sdb1",
    "2026-12-09T15:03:00Z ERROR AuthFailed: bad token",
};

const vector<string> MESSY = {
    "",
    "     ",
    "garbage",
    "2026-12-09T14:00:00Z ERROR",                    // too few tokens
    "2026-12-09T14:00:00Z FATAL Boom: x",            // unknown level
    "2026-12-09T14:00:00Z ERROR NoColonHere message",
    "2026-12-09T14:00:00Z ERROR : empty type",
    "2026-12-09T14:00:00Z ERROR Timeout: ok line",
};

int main() {
    // Part 1
    CHECK((topKErrors(LOGS, 1) == vector<string>{"Timeout"}));
    // counts: Timeout 3, DiskFull 2, AuthFailed 1, OOMKilled 1
    CHECK((topKErrors(LOGS, 3) == vector<string>{"Timeout", "DiskFull", "AuthFailed"}));
    CHECK(topKErrors(LOGS, 10).size() == 4);
    CHECK(topKErrors(LOGS, 0).empty());
    CHECK(topKErrors({}, 3).empty());

    // Part 2
    AnalyzeResult r = analyze(MESSY, 5);
    CHECK((r.top == vector<string>{"Timeout"}));
    CHECK(r.malformed == 7);
    r = analyze(LOGS, 2);
    CHECK(r.malformed == 0);
    CHECK((r.top == vector<string>{"Timeout", "DiskFull"}));

    // Part 3
    auto byHour = topKByHour(LOGS, 2);
    CHECK(byHour.size() == 2);
    CHECK((byHour["2026-12-09T14"] == vector<string>{"Timeout", "DiskFull"}));
    CHECK((byHour["2026-12-09T15"] == vector<string>{"AuthFailed", "DiskFull"}));

    // Part 4
    ErrorStream es;
    for (const auto& l : LOGS) es.add(l);
    for (const auto& l : MESSY) es.add(l);
    CHECK((es.topK(2) == vector<string>{"Timeout", "DiskFull"}));  // Timeout 4 now

    cout << g_pass << " passed, " << g_fail << " failed\n";
    return g_fail ? 1 : 0;
}
