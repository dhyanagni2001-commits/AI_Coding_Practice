/*
================================================================================
 AI CODING ROUND — Problem 13: Longest Unique Session Run  (~25 min)
================================================================================

 INTERVIEWER SAYS:
 "We encode a user's clickstream as a string, one char per page type. Product
  wants the longest stretch where the user never revisited a page type —
  i.e. the longest substring with no repeating characters. A candidate earlier
  today asked Copilot for this and pasted the result below. It passes the
  obvious examples. Is it correct? If not, find the bug, explain it, fix it."

 PROBLEM:
   int longestUniqueRun(string s)
   - Length of the longest substring with all distinct characters.
   - s can contain any byte (letters, digits, symbols, spaces).
   - O(n) time.

   "abcabcbb" -> 3   ("abc")
   "bbbbb"    -> 1
   "pwwkew"   -> 3   ("wke")
   ""         -> 0
   "abba"     -> 2   <-- the AI version gets this wrong. Why?

 YOUR TASKS:
   1. Run the tests. Explain in one sentence why "abba" fails.
      (Trace left/right by hand: what happens to `left` at the final 'a'?)
   2. Fix it with a ONE-LINE change.
   3. Add 2 tests of your own that would have caught the bug.

 FOLLOW-UPS:
   - Return the substring itself, not just its length.
   - Longest substring with AT MOST K distinct characters.
   - Why is the map approach O(n) and not O(n^2)?
   - unordered_map<char,int> vs int last[256]: which would you ship and why?

 Build & run:  g++ -std=c++17 -Wall 13_longest_unique_substring.cpp -o p13 && ./p13
================================================================================
*/
#include <iostream>
#include <string>
#include <unordered_map>
using namespace std;

// ----------------------------- CODE UNDER TEST ---------------------------------
// (Copilot-generated. Contains a bug. Fix it.)
int longestUniqueRun(const string& s) {
    unordered_map<char, int> lastSeen;  // char -> last index seen
    int best = 0, left = 0;
    for (int right = 0; right < (int)s.size(); right++) {
        char c = s[right];
        if (lastSeen.count(c)) {
            left = lastSeen[c] + 1;
        }
        lastSeen[c] = right;
        best = max(best, right - left + 1);
    }
    return best;
}

// FOLLOW-UP (optional)
int longestAtMostKDistinct(const string& s, int k) {
    (void)s; (void)k;
    return -1;
}

// --------------------------------- TESTS ---------------------------------------
static int g_fail = 0, g_pass = 0;
#define CHECK(cond)                                                          \
    do {                                                                     \
        if (cond) g_pass++;                                                  \
        else { g_fail++; cout << "FAIL line " << __LINE__ << ": " #cond "\n"; } \
    } while (0)

int main() {
    CHECK(longestUniqueRun("abcabcbb") == 3);
    CHECK(longestUniqueRun("bbbbb") == 1);
    CHECK(longestUniqueRun("pwwkew") == 3);
    CHECK(longestUniqueRun("") == 0);
    CHECK(longestUniqueRun("abba") == 2);
    CHECK(longestUniqueRun("tmmzuxt") == 5);
    CHECK(longestUniqueRun("a b!a") == 4);

    // TODO(you): 2 tests that would have caught the bug.

    // Follow-up
    CHECK(longestAtMostKDistinct("eceba", 2) == 3);
    CHECK(longestAtMostKDistinct("aa", 1) == 2);
    CHECK(longestAtMostKDistinct("abc", 0) == 0);

    cout << g_pass << " passed, " << g_fail << " failed\n";
    return g_fail ? 1 : 0;
}
