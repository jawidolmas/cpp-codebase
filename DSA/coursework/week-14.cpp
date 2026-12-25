#include <iostream>
#include <set>
#include <map>
#include <string>
#include <vector>
#include <unordered_map>
#include <utility>
#include <algorithm>
#include <limits>


// Question 1: STUDENT RECORDS USING SET AND MAP

std::set<int> Ids;
std::map<int, int> grades;

void addRecord(int id, int grade) {
    if (Ids.insert(id).second)          // true only if the ID was new
        grades.insert({id, grade});
}

void updateRecord(int id, int newGrade) {
    auto it = grades.find(id);
    if (it != grades.end()) it->second = newGrade;
}

void removeId(int id) {
    if (Ids.erase(id))                  // returns the number of elements removed
        grades.erase(id);
}

void findId(int id) {
    auto it = grades.find(id);
    if (it == grades.end()) std::cout << "NOT FOUND\n";
    else std::cout << it->second << "\n";
}

void passAbove(int t) {
    bool first = true;
    for (const auto& [id, g] : grades) {      // map is already sorted by ID
        if (g >= t) {
            if (!first) std::cout << " ";
            std::cout << id;
            first = false;
        }
    }
    if (first) std::cout << "EMPTY";
    std::cout << "\n";
}

void rangeQuery(int a, int b) {
    bool first = true;
    for (auto it = grades.lower_bound(a); it != grades.end() && it->first <= b; ++it) {
        if (!first) std::cout << " ";
        std::cout << it->first << ":" << it->second;
        first = false;
    }
    if (first) std::cout << "EMPTY";
    std::cout << "\n";
}

void show() {
    if (grades.empty()) { std::cout << "EMPTY\n"; return; }
    bool first = true;
    for (const auto& [id, g] : grades) {
        if (!first) std::cout << " ";
        std::cout << id << ":" << g;
        first = false;
    }
    std::cout << "\n";
}

int runQ1() {
    Ids.clear();                        // fresh data on every run
    grades.clear();

    int q;
    std::cout << "Enter the number of commands (Q): ";
    if (!(std::cin >> q) || q < 0) {
        std::cout << "Error: the first input must be a number (the command count).\n";
        return 1;
    }

    std::cout << "Commands: ADD id grade | UPDATE id grade | REMOVE id | FIND id\n"
                 "          PASS t | RANGE a b | SHOW\n";

    for (int i = 1; i <= q; ++i) {
        std::cout << "[" << i << "/" << q << "] Enter command: ";
        std::string cmd;
        if (!(std::cin >> cmd)) break;      // input ended early

        if (cmd == "ADD")         { int id, g; std::cin >> id >> g; addRecord(id, g); }
        else if (cmd == "UPDATE") { int id, g; std::cin >> id >> g; updateRecord(id, g); }
        else if (cmd == "REMOVE") { int id; std::cin >> id; removeId(id); }
        else if (cmd == "FIND")   { int id; std::cin >> id; findId(id); }
        else if (cmd == "PASS")   { int t; std::cin >> t; passAbove(t); }
        else if (cmd == "RANGE")  { int a, b; std::cin >> a >> b; rangeQuery(a, b); }
        else if (cmd == "SHOW")   { show(); }
        else std::cout << "Unknown command: " << cmd << "\n";
    }
    return 0;
}


// Question 2: HASH TABLE AND UNORDERED_MAP

const int BUCKETS = 7;
std::vector<std::pair<int, int>> table[BUCKETS];   // (ID, count)
std::unordered_map<int, int> check;
int collisions = 0;

void insertId(int id) {
    check[id]++;
    auto& bucket = table[id % BUCKETS];
    for (auto& [key, count] : bucket) {
        if (key == id) { ++count; return; }
    }
    if (!bucket.empty()) ++collisions;      // new key, occupied bucket
    bucket.push_back({id, 1});
}

int findCount(int id) {
    for (const auto& [key, count] : table[id % BUCKETS])
        if (key == id) return count;
    return 0;
}

void printTable() {
    for (int i = 0; i < BUCKETS; ++i) {
        std::cout << i << ":";
        if (table[i].empty()) std::cout << " EMPTY";
        for (const auto& [key, count] : table[i])
            std::cout << " " << key << "(" << count << ")";
        std::cout << "\n";
    }
    std::cout << "Collisions: " << collisions << "\n";
}

int runQ2() {
    for (auto& bucket : table) bucket.clear();    // fresh data on every run
    check.clear();
    collisions = 0;

    int n, m, id;
    std::cout << "Enter the number of book IDs (N): ";
    if (!(std::cin >> n) || n < 0) {
        std::cout << "Error: N must be a non-negative number.\n";
        return 1;
    }
    std::cout << "Enter " << n << " book IDs (non-negative, space separated): ";
    for (int i = 0; i < n && std::cin >> id; ++i) insertId(id);
    printTable();

    bool match = true;
    std::cout << "Enter the number of queries (M): ";
    if (!(std::cin >> m) || m < 0) {
        std::cout << "Error: M must be a non-negative number.\n";
        return 1;
    }
    std::cout << "Enter " << m << " query IDs (space separated): ";
    for (int i = 0; i < m && std::cin >> id; ++i) {
        int mine = findCount(id);
        auto it = check.find(id);           // find() avoids inserting missing IDs
        int theirs = (it == check.end()) ? 0 : it->second;
        if (mine != theirs) match = false;
        std::cout << id << ": " << mine << "\n";
    }
    std::cout << (match ? "MATCH" : "MISMATCH") << "\n";
    return 0;
}


namespace q3 {

// Question 3: AVL TREE INSERTION

struct Node {
    int key;
    int height = 1;
    Node* left = nullptr;
    Node* right = nullptr;
};

int height(Node* n) { return n ? n->height : 0; }

int balance(Node* n) { return height(n->left) - height(n->right); }

void updateHeight(Node* n) {
    n->height = 1 + std::max(height(n->left), height(n->right));
}

Node* rotateRight(Node* y) {
    Node* x = y->left;
    y->left = x->right;
    x->right = y;
    updateHeight(y);
    updateHeight(x);
    return x;
}

Node* rotateLeft(Node* x) {
    Node* y = x->right;
    x->right = y->left;
    y->left = x;
    updateHeight(x);
    updateHeight(y);
    return y;
}

Node* insert(Node* root, int key) {
    if (!root) return new Node{key};
    if (key < root->key)      root->left = insert(root->left, key);
    else if (key > root->key) root->right = insert(root->right, key);
    else return root;                       // duplicate: ignore

    updateHeight(root);
    int bf = balance(root);

    if (bf > 1) {
        if (key > root->left->key) root->left = rotateLeft(root->left);      // LR
        return rotateRight(root);                                           // LL
    }
    if (bf < -1) {
        if (key < root->right->key) root->right = rotateRight(root->right);  // RL
        return rotateLeft(root);                                            // RR
    }
    return root;
}

void preorder(Node* n) {
    if (!n) return;
    std::cout << " " << n->key;
    preorder(n->left);
    preorder(n->right);
}

void destroy(Node* n) {
    if (!n) return;
    destroy(n->left);
    destroy(n->right);
    delete n;
}

int run() {
    int n;
    std::cout << "Enter the number of keys (N): ";
    if (!(std::cin >> n) || n < 1) {
        std::cout << "Error: N must be at least 1.\n";
        return 1;
    }

    Node* root = nullptr;
    for (int i = 1; i <= n; ++i) {
        int key;
        std::cout << "[" << i << "/" << n << "] Enter key: ";
        if (!(std::cin >> key)) break;
        root = insert(root, key);
        std::cout << "Root: " << root->key << ", Height: " << root->height << "\n";
    }

    std::cout << "Preorder:";
    preorder(root);
    std::cout << "\n";
    destroy(root);
    return 0;
}

} 


namespace q4 {

// Question 4: SPLAY TREE SEARCH

struct Node {
    int key;
    Node* left = nullptr;
    Node* right = nullptr;
    Node* parent = nullptr;
};

Node* root = nullptr;

// Plain BST insert: no splaying
void insert(int key) {
    Node* parent = nullptr;
    Node** link = &root;
    while (*link) {
        parent = *link;
        if (key == parent->key) return;          // duplicate: ignore
        link = key < parent->key ? &parent->left : &parent->right;
    }
    *link = new Node{key};
    (*link)->parent = parent;
}

// Move x one level up (right or left rotation)
void rotate(Node* x) {
    Node* p = x->parent;
    Node* g = p->parent;
    if (x == p->left) {
        p->left = x->right;
        if (x->right) x->right->parent = p;
        x->right = p;
    } else {
        p->right = x->left;
        if (x->left) x->left->parent = p;
        x->left = p;
    }
    p->parent = x;
    x->parent = g;
    if (!g) root = x;
    else if (g->left == p) g->left = x;
    else g->right = x;
}

void splay(Node* x) {
    while (x->parent) {
        Node* p = x->parent;
        Node* g = p->parent;
        if (!g) {
            rotate(x);                                   // Zig
        } else if ((g->left == p) == (p->left == x)) {
            rotate(p);                                   // Zig-Zig
            rotate(x);
        } else {
            rotate(x);                                   // Zig-Zag
            rotate(x);
        }
    }
}

bool search(int key) {
    Node* cur = root;
    while (cur && cur->key != key)
        cur = key < cur->key ? cur->left : cur->right;
    if (!cur) return false;                      // tree unchanged
    splay(cur);
    return true;
}

void preorder(Node* n) {
    if (!n) return;
    std::cout << " " << n->key;
    preorder(n->left);
    preorder(n->right);
}

void destroy(Node* n) {
    if (!n) return;
    destroy(n->left);
    destroy(n->right);
    delete n;
}

int run() {
    root = nullptr;                     // fresh tree on every run
    int n, q, key;
    std::cout << "Enter the number of keys (N): ";
    if (!(std::cin >> n) || n < 1) {
        std::cout << "Error: N must be at least 1.\n";
        return 1;
    }
    std::cout << "Enter " << n << " keys (space separated): ";
    for (int i = 0; i < n && std::cin >> key; ++i) insert(key);

    std::cout << "Enter the number of searches (Q): ";
    if (!(std::cin >> q) || q < 0) {
        std::cout << "Error: Q must be a non-negative number.\n";
        destroy(root);
        return 1;
    }
    for (int i = 1; i <= q; ++i) {
        std::cout << "[" << i << "/" << q << "] Enter search key: ";
        if (!(std::cin >> key)) break;
        bool found = search(key);
        std::cout << key << (found ? ": FOUND" : ": NOT FOUND")
                  << ", Root: " << root->key << "\n";
    }

    std::cout << "Preorder:";
    preorder(root);
    std::cout << "\n";
    destroy(root);
    return 0;
}

}  // namespace q4


// MAIN MENU

int main() {
    std::string cmd;
    while (true) {
        std::cout << "\n===== MENU =====\n"
                     "Q1   - Student records (set and map)\n"
                     "Q2   - Hash table\n"
                     "Q3   - AVL tree\n"
                     "Q4   - Splay tree\n"
                     "EXIT - Quit\n"
                     "cmd> ";
        if (!(std::cin >> cmd)) break;

        if (cmd == "Q1" || cmd == "q1")      runQ1();
        else if (cmd == "Q2" || cmd == "q2") runQ2();
        else if (cmd == "Q3" || cmd == "q3") q3::run();
        else if (cmd == "Q4" || cmd == "q4") q4::run();
        else if (cmd == "EXIT" || cmd == "exit") break;
        else std::cout << "Unknown command: " << cmd << "\n";

        if (std::cin.eof()) break;
        std::cin.clear();                   // recover from bad input
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}