/*
================================================================================
 AI CODING ROUND — Problem 1: Fix the Ranking Service  (Bug hunt, ~30 min)
================================================================================

 INTERVIEWER SAYS:
 "This is a small piece of our inference ranking service. A teammate wrote it
  quickly with Copilot and it passed code review, but production is acting up.
  You can use Copilot / any AI assistant you like. I care less about speed and
  more about HOW you find the bugs: read the code, run the tests, explain each
  root cause before you fix it. Don't rewrite everything — make minimal fixes."

 BUG REPORTS FROM PRODUCTION:
   #1  "For long outputs (hundreds of tokens), every candidate gets score 0 and
        we always return candidate 0, even when another one is clearly better."
   #2  "Service sometimes crashes / returns garbage when picking the best candidate."
   #3  "Average latency dashboard shows 0 or crashes when a region has no traffic.
        Also the average looks rounded down."
   #4  "Sliding-window totals are missing the last window."

 WHAT EACH FUNCTION SHOULD DO:
   sequenceScore(probs)
       Score of a generated sequence given per-token probabilities (each in (0,1]).
       Must be comparable between candidates: higher = more likely.
       Hint the interviewer won't say out loud: the product of 500 numbers ~0.01
       is far smaller than the smallest double. Ranking only needs ORDER.

   bestCandidate(candidates)
       Index of the candidate with the highest score. Ties -> lowest index.
       Empty input -> return -1.

   meanLatency(ms)
       Exact average (as double). Empty input -> 0.0.

   windowSums(a, k)
       Sum of every contiguous window of size k, left to right.
       a = [1,2,3,4], k = 2  ->  [3,5,7]
       k <= 0 or k > a.size()  ->  []

 RULES:
   - Run the tests first. Read failures. Explain the root cause of each bug.
   - Fix with the smallest correct change.
   - Add at least one NEW test of your own for an edge case we missed.

 FOLLOW-UPS THE INTERVIEWER MAY ASK:
   - "Why does using log fix it? Does it change which candidate wins?"
   - "What if a probability is exactly 0? What does log(0) give you?"
   - "Copilot suggested using long double instead. Is that a real fix?"
   - "meanLatency sums into an int. When does that break?"

 Build & run:  g++ -std=c++17 -Wall 01_fix_bugs_scoring.cpp -o p1 && ./p1
================================================================================
*/
#include <cmath>
#include <iostream>
#include <vector>
using namespace std;

// ----------------------------- CODE UNDER TEST ---------------------------------
// (Written by the "teammate". Contains bugs. Fix them.)

double sequenceScore(const vector<double>& probs) {
    // Sum of log-probabilities: same ordering as the product, no underflow.
    // Assumes each p in (0,1]. log(0) = -inf; p < 0 gives NaN (needs validation).
    double s = 0.0;
    for (double x : probs) s += log(x);
    return s;
}

int bestCandidate(const vector<vector<double>>& candidates) {
    if (candidates.empty()) return -1;
    int best = 0;
    double bestScore = sequenceScore(candidates[0]);
    for (size_t i = 1; i < candidates.size(); i++) {
        double s = sequenceScore(candidates[i]);
        if (s > bestScore) {
            best = (int)i;
            bestScore = s;
        }
    }
    return best;
}

double meanLatency(const vector<int>& ms) {
    if (ms.empty()) return 0.0;
    double sum = 0.0;
    for (int x : ms) sum += x;
    return sum / ms.size();
}

vector<int> windowSums(const vector<int>& a, int k) {
    vector<int> out;
    if (k <= 0) return out;
    for (int i = 0; i + k <= (int)a.size(); i++) {
        int s = 0;
        for (int j = i; j < i + k; j++) s += a[j];
        out.push_back(s);
    }
    return out;
}

// --------------------------------- TESTS ---------------------------------------
static int g_fail = 0, g_pass = 0;
#define CHECK(cond)                                                          \
    do {                                                                     \
        if (cond) g_pass++;                                                  \
        else { g_fail++; cout << "FAIL line " << __LINE__ << ": " #cond "\n"; } \
    } while (0)

int main() {
    // Short sequences: should work even with the buggy version.
    CHECK(bestCandidate({{0.5, 0.5}, {0.9, 0.9}}) == 1);
    CHECK(bestCandidate({{0.9}, {0.9}}) == 0);  // tie -> lowest index

    // Bug #1: long sequences underflow.
    vector<double> worse(500, 0.01), better(500, 0.02);
    CHECK(bestCandidate({worse, better}) == 1);
    CHECK(sequenceScore(better) > sequenceScore(worse));

    // Bug #2: empty input.
    CHECK(bestCandidate({}) == -1);

    // Bug #3: average.
    CHECK(meanLatency({}) == 0.0);
    CHECK(fabs(meanLatency({1, 2}) - 1.5) < 1e-9);

    // Bug #4: sliding windows.
    CHECK((windowSums({1, 2, 3, 4}, 2) == vector<int>{3, 5, 7}));
    CHECK((windowSums({5}, 1) == vector<int>{5}));
    CHECK(windowSums({1, 2}, 3).empty());
    CHECK(windowSums({1, 2}, 0).empty());

    // Regression: 500-token candidates must give finite, ordered scores (no underflow).
    {
        vector<double> lo(500, 0.01), hi(500, 0.02);
        CHECK(isfinite(sequenceScore(lo)) && isfinite(sequenceScore(hi)));
        CHECK(sequenceScore(hi) > sequenceScore(lo));
    }

    // bestCandidate: single candidate -> index 0 (loop body never runs).
    CHECK(bestCandidate({{0.3, 0.7}}) == 0);

    // windowSums: k == n -> exactly one window (boundary of the <= fix).
    CHECK((windowSums({1, 2, 3, 4}, 4) == vector<int>{10}));

    // TODO(you): add your own edge-case test here.

    cout << g_pass << " passed, " << g_fail << " failed\n";
    return g_fail ? 1 : 0;
}

/*
================================================================================
 PROMPT RATING — AI coding round, Problem 1                     Overall: 7/10
================================================================================
 Result: all 4 bugs fixed with minimal changes. 15 passed, 0 failed.
         Clean under AddressSanitizer + UndefinedBehaviorSanitizer.

 #  Prompt                                    Score  Note
 1  "What is sequenceScore doing?"            6/10   Good to read before fixing, but
                                                     "all the numbers" implied a sum;
                                                     it is a product.
 2  Log-sum reasoning                         8/10   Named underflow, order preserved,
                                                     log(0) = -inf. Explained first.
 3  Log fix + 500-element regression test     8/10   Minimal and stated assumptions.
                                                     Did not ask to run tests; the
                                                     test already existed.
 4  "Can you also run test cases"             6/10   Right instinct, vague request.
 5  bestCandidate diagnosis                   5/10   Said "two" out-of-bounds reads,
                                                     explained one. No instruction.
 6  Verify -1 contract, rerun, add tests      8/10   Checked the fix against the spec,
                                                     filled the gap. Ambiguous wording.
 7  meanLatency fix                           9/10   Three root causes and three fixes
                                                     in one line. Best prompt.
 8  windowSums diagnosis                      6/10   Right causes, but no instruction
                                                     and no test.
 9  Boundary tests + "do sums fit?"           7/10   Senior-level contract question.
                                                     Wrong expected value: [3,5,6]
                                                     should be [3,5,7].

 Strengths:
   - Explained the root cause before each fix.
   - Kept fixes minimal; no rewrites.
   - Checked fixes against the spec, not only the tests.
   - Raised validation and overflow questions beyond the tests.

 Improve:
   1. End every prompt with an action and a check:
      "Root cause: X. Fix: Y, minimal. Then run tests and show output."
   2. Read the existing tests before asking for new ones
      (3 requested tests already existed).
   3. Check expected values by hand before writing them into a test.

 Missed:
   - The "long double" follow-up was never answered (it only delays underflow).
   - No overflow regression test (e.g. meanLatency({INT_MAX, INT_MAX})).
   - windowSums int overflow ({INT_MAX, 1}, k=2) is still undefined behavior.
     Ask the interviewer whether input is bounded, or use long long.
   - The TODO test placeholder is still in main.
================================================================================
*/
