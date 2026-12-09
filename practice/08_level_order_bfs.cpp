/*
================================================================================
 AI CODING ROUND — Problem 8: Rollout Waves (Binary Tree Level Order)  (~25 min)
================================================================================

 INTERVIEWER SAYS:
 "Our deployment system pushes updates down a binary tree of regions: the root
  region first, then its children, then their children, and so on. Each 'wave'
  is one level of the tree. Given the tree, return the waves. Use Copilot if you
  want, but I'd like you to explain how you know where one level ends."

 PART 1:
   vector<vector<int>> rolloutWaves(TreeNode* root)
   - Return node values level by level, left to right.
   - Empty tree -> {}.

          3
         / \
        9   20
           /  \
          15   7
   -> [[3], [9, 20], [15, 7]]

 PART 2 (follow-ups, pick as time allows):
   a) zigzagWaves: alternate direction each level.
      -> [[3], [20, 9], [15, 7]]
   b) rightSideView: last node of each level (what you'd see from the right).
      -> [3, 20, 7]
   c) Skewed tree with 100,000 nodes: does your solution stack-overflow?
      (BFS with a queue should not. A recursive DFS version might.)

 FOLLOW-UPS:
   - BFS vs DFS-with-depth for this problem: trade-offs.
   - Memory of the queue in the worst case? (widest level ~ n/2.)
   - What if it's an N-ary tree (a region has many child regions)?

 Build & run:  g++ -std=c++17 -Wall 08_level_order_bfs.cpp -o p8 && ./p8
================================================================================
*/
#include <iostream>
#include <queue>
#include <vector>
using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    explicit TreeNode(int v) : val(v), left(nullptr), right(nullptr) {}
};

// TODO: Part 1
vector<vector<int>> rolloutWaves(TreeNode* root) {
    (void)root;
    return {{-1}};
}

// TODO: Part 2a
vector<vector<int>> zigzagWaves(TreeNode* root) {
    (void)root;
    return {{-1}};
}

// TODO: Part 2b
vector<int> rightSideView(TreeNode* root) {
    (void)root;
    return {-1};
}

// ------------------------------- HELPERS ---------------------------------------
// Build from LeetCode-style level array; INT_MIN-like sentinel NUL means null.
const int NUL = -1000000;
TreeNode* build(const vector<int>& v) {
    if (v.empty() || v[0] == NUL) return nullptr;
    TreeNode* root = new TreeNode(v[0]);
    queue<TreeNode*> q;
    q.push(root);
    size_t i = 1;
    while (!q.empty() && i < v.size()) {
        TreeNode* n = q.front(); q.pop();
        if (i < v.size() && v[i] != NUL) { n->left = new TreeNode(v[i]); q.push(n->left); }
        i++;
        if (i < v.size() && v[i] != NUL) { n->right = new TreeNode(v[i]); q.push(n->right); }
        i++;
    }
    return root;
}

// --------------------------------- TESTS ---------------------------------------
static int g_fail = 0, g_pass = 0;
#define CHECK(cond)                                                          \
    do {                                                                     \
        if (cond) g_pass++;                                                  \
        else { g_fail++; cout << "FAIL line " << __LINE__ << ": " #cond "\n"; } \
    } while (0)

int main() {
    TreeNode* t = build({3, 9, 20, NUL, NUL, 15, 7});
    CHECK((rolloutWaves(t) == vector<vector<int>>{{3}, {9, 20}, {15, 7}}));
    CHECK(rolloutWaves(nullptr).empty());
    CHECK((rolloutWaves(build({1})) == vector<vector<int>>{{1}}));

    CHECK((zigzagWaves(t) == vector<vector<int>>{{3}, {20, 9}, {15, 7}}));
    CHECK((rightSideView(t) == vector<int>{3, 20, 7}));
    CHECK((rightSideView(build({1, 2, 3, 4})) == vector<int>{1, 3, 4}));  // left node visible

    // Skewed tree, 100k deep
    TreeNode* deep = new TreeNode(0);
    TreeNode* cur = deep;
    for (int i = 1; i < 100000; i++) { cur->left = new TreeNode(i); cur = cur->left; }
    auto w = rolloutWaves(deep);
    CHECK(w.size() == 100000 && w.back() == vector<int>{99999});

    cout << g_pass << " passed, " << g_fail << " failed\n";
    return g_fail ? 1 : 0;
}
