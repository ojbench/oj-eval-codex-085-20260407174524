#include <bits/stdc++.h>
using namespace std;

// Node structure for the binary tree
struct Node {
    int val;
    Node *left;
    Node *right;
    Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

// Iterative parser from extended preorder (with -1 as null)
static Node* parseExtendedPreorder(const vector<int>& arr) {
    int n = (int)arr.size();
    if (n == 0) return nullptr;
    int idx = 0;
    if (arr[idx] == -1) return nullptr;
    Node* root = new Node(arr[idx++]);
    // stack of (node, state): state 0 -> fill left, 1 -> fill right, 2 -> done
    vector<pair<Node*, int>> st;
    st.emplace_back(root, 0);
    while (!st.empty() && idx < n) {
        Node* cur = st.back().first;
        int &state = st.back().second;
        if (state == 0) {
            int v = arr[idx++];
            if (v == -1) {
                cur->left = nullptr;
                state = 1;
            } else {
                Node* ch = new Node(v);
                cur->left = ch;
                state = 1;
                st.emplace_back(ch, 0);
            }
        } else if (state == 1) {
            int v = arr[idx++];
            if (v == -1) {
                cur->right = nullptr;
                st.pop_back();
            } else {
                Node* ch = new Node(v);
                cur->right = ch;
                state = 2; // after finishing child, pop parent
                st.emplace_back(ch, 0);
            }
        } else { // state == 2
            st.pop_back();
        }
    }
    return root;
}

// Prune subtrees where all nodes are 0. According to the problem, remove subtrees whose root value is 0? 
// Clarification from examples: After pruning, any subtree that contains only 0s should be removed.
// However the examples match the classic LeetCode 814: Binary Tree Pruning: remove nodes with value 0 if all descendants are 0.
// But Chinese text: "剪除该二叉树中所有节点的值为 0 的子树" usually means remove subtrees that do not contain a 1.
// We'll implement: prune(node) returns nullptr if the entire subtree has no 1; otherwise keep node.

// Iterative free to avoid deep recursion
static void freeTreeIter(Node* r) {
    if (!r) return;
    vector<Node*> st;
    st.push_back(r);
    while (!st.empty()) {
        Node* node = st.back();
        st.pop_back();
        if (!node) continue;
        if (node->left) st.push_back(node->left);
        if (node->right) st.push_back(node->right);
        delete node;
    }
}

// Iterative pruning: remove subtrees that do not contain a 1
static Node* prune(Node* root) {
    if (!root) return nullptr;
    vector<pair<Node*, bool>> st;
    st.emplace_back(root, false);
    unordered_map<Node*, bool> hasOne;
    hasOne.reserve(65536);
    while (!st.empty()) {
        auto [node, visited] = st.back();
        st.pop_back();
        if (!node) continue;
        if (!visited) {
            st.emplace_back(node, true);
            st.emplace_back(node->right, false);
            st.emplace_back(node->left, false);
        } else {
            bool lHas = node->left ? hasOne[node->left] : false;
            bool rHas = node->right ? hasOne[node->right] : false;
            if (!lHas && node->left) {
                freeTreeIter(node->left);
                node->left = nullptr;
            }
            if (!rHas && node->right) {
                freeTreeIter(node->right);
                node->right = nullptr;
            }
            bool curHas = (node->val == 1) || lHas || rHas;
            hasOne[node] = curHas;
        }
    }
    bool rootHas = hasOne[root];
    if (!rootHas) {
        freeTreeIter(root);
        return nullptr;
    }
    return root;
}

// Preorder output including -1 for nulls
void preorderPrint(Node* root, vector<int>& out) {
    if (!root) { out.push_back(-1); return; }
    vector<Node*> st;
    st.push_back(root);
    while (!st.empty()) {
        Node* node = st.back();
        st.pop_back();
        if (!node) {
            out.push_back(-1);
            continue;
        }
        out.push_back(node->val);
        // push right then left to process left first
        st.push_back(node->right);
        st.push_back(node->left);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<int> seq;
    seq.reserve(100000);
    long long x;
    while (cin >> x) {
        if (x == -2) break;
        seq.push_back((int)x);
    }

    // Build tree from extended preorder
    Node* root = parseExtendedPreorder(seq);

    root = prune(root);

    vector<int> out;
    out.reserve(seq.size());
    preorderPrint(root, out);

    // Remove trailing -1s? According to output examples, they keep -1s for nulls in preorder after pruning,
    // but do not include an extra terminator. We should print as-is including null markers.
    // However if entire tree prunes to null, output should be just -1.

    for (size_t i = 0; i < out.size(); ++i) {
        if (i) cout << ' ';
        cout << out[i];
    }
    cout << '\n';

    freeTreeIter(root);
    return 0;
}
