#include <iostream>
#include <queue>
#include <stack>
using namespace std;

struct node {
    int data;
    node *left;
    node *right;
};

node* newNode(int v) {
    node* n = new node;
    n->data = v;
    n->left = n->right = NULL;
    return n;
}

// ---------- Option 1: complete BT (pos = 1-based level-order position) ----------
node* getNode(node* root, int pos) {
    if (pos == 1) return root;
    node* p = getNode(root, pos / 2);
    return (pos % 2 == 0) ? p->left : p->right;
}

void insert1(node*& root, int val, int pos) {
    if (pos == 1) { root = newNode(val); return; }
    node* p = getNode(root, pos / 2);
    if (pos % 2 == 0) p->left = newNode(val);
    else p->right = newNode(val);
}

// ---------- Option 2: insert by path ("" = root, L = left, R = right) ----------
void insert2(node*& cur, int val, const char* path) {
    if (*path == '\0') { cur = newNode(val); return; }
    if (*path == 'L') insert2(cur->left, val, path + 1);
    else insert2(cur->right, val, path + 1);
}

// ---------- Traversals ----------
void preorder(node* n) {
    if (!n) return;
    cout << n->data << " ";
    preorder(n->left);
    preorder(n->right);
}

void inorder(node* n) {
    if (!n) return;
    inorder(n->left);
    cout << n->data << " ";
    inorder(n->right);
}

void postorder(node* n) {
    if (!n) return;
    postorder(n->left);
    postorder(n->right);
    cout << n->data << " ";
}

// ---------- Question 3 ----------
// Level order: Queue (FIFO)
void levelOrder(node* root) {
    if (!root) return;
    queue<node*> q;
    q.push(root);
    while (!q.empty()) {
        node* cur = q.front();
        q.pop();
        cout << cur->data << " ";
        if (cur->left) q.push(cur->left);
        if (cur->right) q.push(cur->right);
    }
}

// Reverse level order: Queue + Stack (LIFO)
void reverseLevelOrder(node* root) {
    if (!root) return;
    queue<node*> q;
    stack<node*> s;
    q.push(root);
    while (!q.empty()) {
        node* cur = q.front();
        q.pop();
        s.push(cur);
        if (cur->right) q.push(cur->right);  // right first so left prints first per level
        if (cur->left) q.push(cur->left);
    }
    while (!s.empty()) {
        cout << s.top()->data << " ";
        s.pop();
    }
}

void showAll(node* root, int opt) {
    cout << "preorder traversal option " << opt << ":  ";  preorder(root);  cout << endl;
    cout << "Inorder traversal option " << opt << ":  ";   inorder(root);   cout << endl;
    cout << "Postorder traversal option " << opt << ":  "; postorder(root); cout << endl;
    cout << "Level-order option " << opt << ":  ";         levelOrder(root); cout << endl;
    cout << "Reverse level-order option " << opt << ":  "; reverseLevelOrder(root); cout << endl << endl;
}

int main() {
    int vals[6] = {4, 6, 12, 45, 7, 1};

    // Option 1
    node* root1 = NULL;
    for (int i = 0; i < 6; i++) insert1(root1, vals[i], i + 1);
    showAll(root1, 1);

    // Option 2
    const char* paths[6] = {"", "R", "L", "RR", "RL", "LR"};
    node* root2 = NULL;
    for (int i = 0; i < 6; i++) insert2(root2, vals[i], paths[i]);
    showAll(root2, 2);

    return 0;
}