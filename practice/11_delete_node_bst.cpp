/*
================================================================================
 AI CODING ROUND — Problem 11: Decommission a Service ID (Delete Node in BST)
                                                                       (~30 min)
================================================================================

 INTERVIEWER SAYS:
 "Our service registry keeps service IDs in a binary search tree so we can do
  ordered lookups. When a service is decommissioned, we remove its ID. Write
  the delete. Copilot can draft it, but I'll ask you to walk me through all
  three cases on the whiteboard, and I want tests that hit each case."

 PROBLEM:
   TreeNode* removeId(TreeNode* root, int key)
   - Remove the node with value `key` (if present) and return the new root.
   - The result MUST still be a valid BST (all left < node < all right).
   - Values are unique.
   - Key not present -> tree unchanged.
   - Free the removed node (no leaks).
   - O(h) time, where h = tree height.

   THE 3 CASES — explain each out loud:
     1. Node is a leaf (no children)        -> just remove it.
     2. Node has one child                  -> replace node with that child.
     3. Node has two children               -> copy in the in-order SUCCESSOR
        (smallest value in the right subtree), then delete the successor from
        the right subtree.

            5                         6
           / \     removeId(5)       / \
          3   6    ----------->     3   7
         / \   \                   / \
        2   4   7                 2   4

 FOLLOW-UPS:
   - Could you use the in-order PREDECESSOR instead? Any difference?
   - Deleting the root: does your code handle it? (It should, via return value.)
   - Iterative version without recursion?
   - What happens to height after many deletes? How do AVL / red-black fix it?
   - Copilot's version copies the successor value but forgets to delete the
     successor node, leaving a duplicate. How would your tests catch that?

 Build & run:  g++ -std=c++17 -Wall 11_delete_node_bst.cpp -o p11 && ./p11
================================================================================
*/
#include <climits>
#include <iostream>
#include <vector>
using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    explicit TreeNode(int v) : val(v), left(nullptr), right(nullptr) {}
};

// TODO: implement
TreeNode* removeId(TreeNode* root, int key) {
    (void)key;
    return root;
}

// ------------------------------- HELPERS ---------------------------------------
TreeNode* insert(TreeNode* root, int v) {
    if (!root) return new TreeNode(v);
    if (v < root->val) root->left = insert(root->left, v);
    else root->right = insert(root->right, v);
    return root;
}
TreeNode* buildBST(const vector<int>& order) {
    TreeNode* r = nullptr;
    for (int v : order) r = insert(r, v);
    return r;
}
void inorder(TreeNode* r, vector<int>& out) {
    if (!r) return;
    inorder(r->left, out);
    out.push_back(r->val);
    inorder(r->right, out);
}
vector<int> inorder(TreeNode* r) { vector<int> o; inorder(r, o); return o; }
bool isValidBST(TreeNode* r, long long lo = LLONG_MIN, long long hi = LLONG_MAX) {
    if (!r) return true;
    if (r->val <= lo || r->val >= hi) return false;
    return isValidBST(r->left, lo, r->val) && isValidBST(r->right, r->val, hi);
}

// --------------------------------- TESTS ---------------------------------------
static int g_fail = 0, g_pass = 0;
#define CHECK(cond)                                                          \
    do {                                                                     \
        if (cond) g_pass++;                                                  \
        else { g_fail++; cout << "FAIL line " << __LINE__ << ": " #cond "\n"; } \
    } while (0)

int main() {
    // Case 1: leaf
    TreeNode* t = buildBST({5, 3, 6, 2, 4, 7});
    t = removeId(t, 2);
    CHECK((inorder(t) == vector<int>{3, 4, 5, 6, 7}) && isValidBST(t));

    // Case 2: one child (6 has only right child 7)
    t = buildBST({5, 3, 6, 2, 4, 7});
    t = removeId(t, 6);
    CHECK((inorder(t) == vector<int>{2, 3, 4, 5, 7}) && isValidBST(t));

    // Case 3: two children, not root
    t = buildBST({5, 3, 6, 2, 4, 7});
    t = removeId(t, 3);
    CHECK((inorder(t) == vector<int>{2, 4, 5, 6, 7}) && isValidBST(t));

    // Case 3: two children, root
    t = buildBST({5, 3, 6, 2, 4, 7});
    t = removeId(t, 5);
    CHECK((inorder(t) == vector<int>{2, 3, 4, 6, 7}) && isValidBST(t));
    CHECK(t && t->val == 6);  // successor took the root's place

    // Successor has its own right child
    t = buildBST({10, 5, 20, 15, 25, 17});
    t = removeId(t, 10);  // successor 15 has right child 17
    CHECK((inorder(t) == vector<int>{5, 15, 17, 20, 25}) && isValidBST(t));

    // Missing key
    t = buildBST({2, 1, 3});
    t = removeId(t, 99);
    CHECK((inorder(t) == vector<int>{1, 2, 3}));

    // Single node / empty
    CHECK(removeId(buildBST({1}), 1) == nullptr);
    CHECK(removeId(nullptr, 1) == nullptr);

    // Delete everything, one by one
    t = buildBST({50, 30, 70, 20, 40, 60, 80});
    for (int k : {50, 20, 80, 30, 70, 40, 60}) {
        t = removeId(t, k);
        CHECK(isValidBST(t));
    }
    CHECK(t == nullptr);

    cout << g_pass << " passed, " << g_fail << " failed\n";
    return g_fail ? 1 : 0;
}
