/*
================================================================================
 AI CODING ROUND — Problem 3: Merge Log Streams, then Sort  (~35 min, 2 parts)
================================================================================

 INTERVIEWER SAYS:
 "Two services each produce a linked list of log events, already sorted by
  timestamp. We want one combined, sorted stream. Then, a follow-up: one service
  is buggy and sends its list unsorted, so we need to sort a linked list too.
  Feel free to use Copilot, but you own the pointer logic — I'll ask you to walk
  through it on a small example."

 ---------------------------------------------------------------------------
 PART 1 — Merge two sorted lists
 ---------------------------------------------------------------------------
   ListNode* mergeTwoLists(ListNode* a, ListNode* b)
   - Both inputs sorted ascending. Return one sorted list.
   - Reuse the existing nodes (splice them). Do NOT allocate new nodes.
   - Stable: on equal values, nodes from `a` come first.
   - Either input may be nullptr.

   a = 1 -> 3 -> 5,  b = 2 -> 3 -> 6   =>   1 -> 2 -> 3 -> 3 -> 5 -> 6

 ---------------------------------------------------------------------------
 PART 2 — Sort a linked list   (use your merge from Part 1)
 ---------------------------------------------------------------------------
   ListNode* sortList(ListNode* head)
   - O(n log n) time.
   - Explain your split step (slow/fast pointers). Watch the off-by-one:
     a 2-node list must split into 1 + 1, not 2 + 0 (infinite recursion).
   - Stretch: O(1) extra space (bottom-up merge sort).

 FOLLOW-UPS:
   - Recursive merge vs iterative merge: which can blow the stack on 1M nodes?
   - Merge K sorted streams instead of 2? (Heap, or pairwise merging.) Complexity?
   - Why is merge sort preferred over quicksort for linked lists?

 Build & run:  g++ -std=c++17 -Wall 03_merge_and_sort_list.cpp -o p3 && ./p3
================================================================================
*/
#include <iostream>
#include <vector>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    explicit ListNode(int v) : val(v), next(nullptr) {}
};

// Part 1: iterative splice merge. O(n + m) time, O(1) extra space.
ListNode* mergeTwoLists(ListNode* a, ListNode* b) {
    ListNode dummy(0);          // stack anchor: no heap allocation
    ListNode* tail = &dummy;    // last node of the result so far

    while (a && b) {
        if (a->val <= b->val) { // ties take a first, so the merge is stable
            tail->next = a;
            a = a->next;
        } else {
            tail->next = b;
            b = b->next;
        }
        tail = tail->next;
    }
    tail->next = a ? a : b;     // attach the rest; it is already sorted
    return dummy.next;          // first real node
}

// Part 2: top-down merge sort. O(n log n) time, O(log n) recursion depth.
ListNode* sortList(ListNode* head) {
    if (!head || !head->next) return head;  // 0 or 1 node: already sorted

    // slow stops at the end of the first half. fast starts one ahead so a
    // 2-node list splits 1 + 1, not 2 + 0 (which would recurse forever).
    ListNode* slow = head;
    ListNode* fast = head->next;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }

    ListNode* second = slow->next;  // start of the second half
    slow->next = nullptr;           // separate the two halves

    ListNode* left = sortList(head);
    ListNode* right = sortList(second);
    return mergeTwoLists(left, right);
}

// ------------------------------- HELPERS ---------------------------------------
ListNode* build(const vector<int>& v) {
    ListNode dummy(0);
    ListNode* t = &dummy;
    for (int x : v) { t->next = new ListNode(x); t = t->next; }
    return dummy.next;
}
vector<int> toVec(ListNode* h) {
    vector<int> out;
    for (int guard = 0; h && guard < 1000000; h = h->next, guard++) out.push_back(h->val);
    return out;
}
void freeList(ListNode* h) {
    while (h) { ListNode* n = h->next; delete h; h = n; }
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
    ListNode* m = mergeTwoLists(build({1, 3, 5}), build({2, 3, 6}));
    CHECK((toVec(m) == vector<int>{1, 2, 3, 3, 5, 6}));
    freeList(m);

    m = mergeTwoLists(nullptr, build({1}));
    CHECK((toVec(m) == vector<int>{1}));
    freeList(m);

    CHECK(mergeTwoLists(nullptr, nullptr) == nullptr);

    // stability + no new nodes: first node of result must be a's node
    ListNode* a = build({1});
    ListNode* b = build({1});
    m = mergeTwoLists(a, b);
    CHECK(m == a && m->next == b);
    freeList(m);

    // Part 2
    ListNode* s = sortList(build({4, 2, 1, 3}));
    CHECK((toVec(s) == vector<int>{1, 2, 3, 4}));
    freeList(s);

    s = sortList(build({-1, 5, 3, 4, 0}));
    CHECK((toVec(s) == vector<int>{-1, 0, 3, 4, 5}));
    freeList(s);

    s = sortList(build({2, 1}));  // classic split bug
    CHECK((toVec(s) == vector<int>{1, 2}));
    freeList(s);

    CHECK(sortList(nullptr) == nullptr);

    vector<int> big;
    for (int i = 100000; i > 0; i--) big.push_back(i);
    s = sortList(build(big));
    vector<int> got = toVec(s);
    CHECK(got.size() == 100000 && got.front() == 1 && got.back() == 100000);
    freeList(s);

    cout << g_pass << " passed, " << g_fail << " failed\n";
    return g_fail ? 1 : 0;
}
