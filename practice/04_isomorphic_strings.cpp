/*
================================================================================
 AI CODING ROUND — Problem 4: Same-Shape Identifiers  (~20 min, focus on TESTS)
================================================================================

 INTERVIEWER SAYS:
 "We're detecting obfuscated config keys. Two keys have the 'same shape' if you
  can get one from the other by consistently renaming characters. This one is
  easy, so I'm grading on clean code and on the TESTS you write. Use Copilot if
  you want — but tell me which of its test cases you'd keep and which are
  useless, and what cases it missed."

 PROBLEM:
   bool sameShape(string s, string t)
   Return true if there is a one-to-one mapping of characters such that
   replacing every char in s with its mapped char gives t.
     - Every occurrence of a char must map to the same char.
     - Two different chars can NOT map to the same char.
     - A char may map to itself.
     - Strings may contain any byte (letters, digits, symbols, spaces).

   "egg",   "add"    -> true
   "foo",   "bar"    -> false   (o would map to both a and r)
   "badc",  "baba"   -> false   (b->b and d->b: two chars map to b)
   "paper", "title"  -> true
   "",      ""       -> true
   "a",     "ab"     -> false   (different lengths)

 YOUR TASKS:
   1. Implement sameShape in O(n) time.
   2. Write YOUR OWN tests in writeYourTests(). Aim for ~8 meaningful cases:
      happy path, both directions of the mapping failing, empty, length
      mismatch, non-letter bytes, and a long input.
   3. Explain why a single map s->t is NOT enough.

 FOLLOW-UPS:
   - Given a list of words, group the ones that have the same shape.
     (Hint: compute a canonical "pattern" per word, e.g. "paper" -> 0,1,0,2,3.)
   - Word Pattern: pattern "abba", sentence "dog cat cat dog" -> true.
   - What changes for Unicode strings instead of bytes?

 Build & run:  g++ -std=c++17 -Wall 04_isomorphic_strings.cpp -o p4 && ./p4
================================================================================
*/
#include <iostream>
#include <string>
#include <vector>
using namespace std;

bool sameShape(const string& s, const string& t) {
    if (s.size() != t.size()) return false;

    // -1 means unset. Index by unsigned char so bytes >= 128 are safe.
    int fwd[256], rev[256];
    for (int i = 0; i < 256; ++i) { fwd[i] = -1; rev[i] = -1; }

    for (size_t i = 0; i < s.size(); ++i) {
        unsigned char a = static_cast<unsigned char>(s[i]);
        unsigned char b = static_cast<unsigned char>(t[i]);
        if (fwd[a] == -1 && rev[b] == -1) {
            fwd[a] = b;  // record forward mapping s -> t
            rev[b] = a;  // record reverse mapping t -> s
        } else if (fwd[a] != b || rev[b] != a) {
            return false;  // a already maps elsewhere, or b already claimed
        }
    }
    return true;
}

// FOLLOW-UP (optional): group words with the same shape.
vector<vector<string>> groupByShape(const vector<string>& words) {
    (void)words;
    return {};
}

// --------------------------------- TESTS ---------------------------------------
static int g_fail = 0, g_pass = 0;
#define CHECK(cond)                                                          \
    do {                                                                     \
        if (cond) g_pass++;                                                  \
        else { g_fail++; cout << "FAIL line " << __LINE__ << ": " #cond "\n"; } \
    } while (0)

void givenTests() {
    CHECK(sameShape("egg", "add"));
    CHECK(!sameShape("foo", "bar"));
    CHECK(!sameShape("badc", "baba"));
    CHECK(sameShape("paper", "title"));
}

void writeYourTests() {
    // TODO(you): the interviewer grades this function.
}

int main() {
    givenTests();
    writeYourTests();
    cout << g_pass << " passed, " << g_fail << " failed\n";
    return g_fail ? 1 : 0;
}
