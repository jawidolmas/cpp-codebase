#include<iostream>


struct node{
    node* left;
    int data;
    int height;
    node* right;
};


class AVL{
    public:
        node* root;                            // root is public by design, coz we have a lot of recursive functions that wants root outside of class. so we avoid writing dummy helper functions
        AVL();
        ~AVL();
        int height(node* root);
        int balanceFactor(node* root);
        int max(int a, int b){
            if(a > b){
                return a;
            }else{
                return b;
            }
        }
        void update(node* root);
        void refresh(node* root);
        bool balanced(node *root);
        void destroy(node* root);
        // Rotations and Insert
        node* LL_Rotation(node* root);
        node* RR_Rotation(node* root);
        node* LR_Rotation(node* root);
        node* RL_Rotation(node* root);
        node* insert(node* root, int data);
        void  Insert( int key){                 // helper function just to avoid calling insert with tree.root = insert(tree.root, key) each time
            root = insert(root, key);
        }
        void  inorder(node* root);

        // Deletion 
        node* minNode(node* root);
        node* rebalance(node* root);
        node* erase(node* root, int key);
        void  Erase(int key){                  // Helper function just to avoid calling erase with tree.root = erase(tree.root, key) each time in main. 
            root = erase(root, key);
        }
};

AVL::AVL(){
    root = nullptr;
}

AVL::~AVL(){
    destroy(root);
}

// Question 1 : Height and Balance Factor

// Height
int AVL::height(node* root){
    if(root == nullptr){
        return 0;
    }
    int hl, hr;
    hl = root && root->left ? root->left->height : 0;
    hr = root && root->right ? root->right->height : 0;

    return hl > hr ? hl+1 : hr+1;
}

// Balance Factor
int AVL::balanceFactor(node* root){
    int hl, hr;
    hl = root && root->left ? root->left->height : 0;
    hr = root && root->right ? root->right->height : 0;

    return hl - hr;
}

// Update
void AVL::update(node* root){
    root->height =  1 + max(height(root->left), height(root->right));
}

// Refresh Recursively starting from leaves in level 
void AVL::refresh(node* root){
    if(root == nullptr){
        return;
    }
    refresh(root->left);
    refresh(root->right);
    update(root);
}

// Check if every node satisfies the AVL condition
bool AVL::balanced(node* root){
    if(root == nullptr){
        return true;
    }
    int bf = balanceFactor(root);
    if(bf > 1 || bf < -1){
        return false;
    }
    return balanced(root->left) && balanced(root->right);
}

// Destroy: children first, then the node
void AVL::destroy(node* root){
    if(root == nullptr){
        return;
    }
    destroy(root->left);
    destroy(root->right);
    delete root;
}

// Question 2 : Rotations, Insertions
node* AVL::LL_Rotation(node* root){
    node* p = root;
    node* pl = p->left;
    node* plr = pl->right;
    
    pl->right = p;
    p->left = plr;
    p->height = height(p);
    pl->height = height(pl);

    return pl;
}

node* AVL::LR_Rotation(node* root){
    node* p = root;
    node* pl = p->left;
    node* plr = pl->right;

    pl->right = plr->left;
    p->left = plr->right;
    plr->left = pl;
    plr->right = p;

    pl->height = height(pl);
    p->height = height(p);
    plr->height = height(plr);

    return plr;
}


node* AVL::RR_Rotation(node* root){
    node* p = root;
    node* pr = p->right;
    node* plr = pr->left;
    pr->left = p;
    p->right = plr;

    p->height = height(p);
    pr->height = height(pr);

    return pr;
}

node* AVL::RL_Rotation(node* root){
    node* p = root;
    node *pr = root->right;
    node *prl = pr->left;

    pr->left = prl->right;
    p->right = prl->left;
    prl->right = pr;
    prl->left = p;

    pr->height = height(pr);
    p->height = height(p);
    prl->height = height(prl);
 
    return prl;
}

// Insert
node* AVL::insert(node *root, int key){
    if(root == nullptr){
        node *temp = new node;
        temp->data = key;
        temp->height = 1;
        temp->left = temp->right = nullptr;
        return temp;
    }

    if(key < root->data){
        root->left = insert(root->left, key);
    } else if(key > root->data){
        root->right = insert(root->right, key);
    } else {
        return root; // no duplicates
    }

    root->height = height(root);
    int bf = balanceFactor(root);

    if(bf == 2 && balanceFactor(root->left) >= 0)
        return LL_Rotation(root);
    if(bf == 2 && balanceFactor(root->left) == -1)
        return LR_Rotation(root);
    if(bf == -2 && balanceFactor(root->right) <= 0)
        return RR_Rotation(root);
    if(bf == -2 && balanceFactor(root->right) == 1)
        return RL_Rotation(root);

    return root;
}

// Inorder traversal
void AVL::inorder(node* root){
    if(root == nullptr){
        return;
    }
    inorder(root->left);
    std::cout << root->data << " ";
    inorder(root->right);
}


// Question 3 : Deletion

node* AVL::minNode(node* root){
    while(root->left != nullptr){
        root = root->left;
    }
    return root;
}

node* AVL::rebalance(node* root){
    root->height = height(root);
    int bf = balanceFactor(root);

    if(bf == 2 && balanceFactor(root->left) >= 0)
        return LL_Rotation(root);
    if(bf == 2 && balanceFactor(root->left) == -1)
        return LR_Rotation(root);
    if(bf == -2 && balanceFactor(root->right) <= 0)
        return RR_Rotation(root);
    if(bf == -2 && balanceFactor(root->right) == 1)
        return RL_Rotation(root);

    return root;
}

node* AVL::erase(node* root, int key){
    if(root == nullptr){
        return nullptr; // empty tree or missing key
    }

    if(key < root->data){
        root->left = erase(root->left, key);
    } else if(key > root->data){
        root->right = erase(root->right, key);
    } else {
        // leaf or one child
        if(root->left == nullptr || root->right == nullptr){
            node* child = root->left ? root->left : root->right;
            delete root;
            return child;
        }
        // two children: copy inorder successor, then erase it from right subtree
        node* s = minNode(root->right);
        root->data = s->data;
        root->right = erase(root->right, s->data);
    }

    return rebalance(root);
}



// Main starts from here. we have some helper functions to print the things as we want in an organized way.

node* mk(int key, node* l = nullptr, node* r = nullptr){
    node* n = new node;
    n->data = key;
    n->height = 0;
    n->left = l;
    n->right = r;
    return n;
}

void printNodes(AVL& t, node* n){
    if(n == nullptr){
        return;
    }
    printNodes(t, n->left);
    std::cout << "  node " << n->data << ": h=" << n->height
              << " BF=" << t.balanceFactor(n) << std::endl;
    printNodes(t, n->right);
}

void report(AVL& t, const char* op){
    std::cout << op << " | inorder: ";
    if(t.root == nullptr){
        std::cout << "empty";
    } else {
        t.inorder(t.root);
    }
    std::cout << "| root: ";
    if(t.root == nullptr){
        std::cout << "nullptr";
    } else {
        std::cout << t.root->data;
    }
    std::cout << " | balanced: " << t.balanced(t.root) << std::endl;
}

int main()
{
    std::cout << std::boolalpha;

    // Question 1 
    std::cout << "=== Question 1 ===" << std::endl;
    AVL A;
    A.root = mk(30, mk(20, mk(10)), mk(40));
    A.refresh(A.root);

    AVL B;
    B.root = mk(30, mk(20, mk(10, mk(5))), mk(40));
    B.refresh(B.root);

    std::cout << A.balanced(A.root) << std::endl;   // true
    std::cout << B.balanced(B.root) << std::endl;   // false
    std::cout << "Tree A:" << std::endl;
    printNodes(A, A.root);
    std::cout << "Tree B:" << std::endl;
    printNodes(B, B.root);

    AVL empty;
    std::cout << "empty: height=" << empty.height(empty.root)
              << " balanced=" << empty.balanced(empty.root) << std::endl;

    A.destroy(A.root); A.root = nullptr;
    B.destroy(B.root); B.root = nullptr;

    // Question 2
    std::cout << "=== Question 2 ===" << std::endl;
    int orders[4][3] = { {60, 40, 20}, {20, 40, 60}, {60, 20, 40}, {20, 60, 40} };
    for(int i = 0; i < 4; i++){
        AVL t;
        std::cout << "Order " << orders[i][0] << ", " << orders[i][1] << ", " << orders[i][2] << std::endl;
        for(int j = 0; j < 3; j++){
            t.Insert(orders[i][j]);
            std::cout << "  after " << orders[i][j] << " balanced: " << t.balanced(t.root) << std::endl;
        }
        std::cout << "  root: " << t.root->data << " inorder: ";
        t.inorder(t.root);
        std::cout << std::endl;
        t.destroy(t.root);
        t.root = nullptr;
    }

    // Question 3
    std::cout << "=== Question 3 ===" << std::endl;
    AVL t;
    int init[] = {30, 20, 40, 10, 25, 50, 5};
    for(int k : init){
        t.Insert(k);
    }
    t.Insert(25);               report(t, "Insert 25 (duplicate)");
    t.Erase(50);                report(t, "Delete 50");
    t.Erase(30);                report(t, "Delete 30");
    t.Erase(10);                report(t, "Delete 10");
    t.Erase(99);                report(t, "Delete 99 (missing)");
    t.Erase(20);                report(t, "Delete 20");
    t.Erase(5);                 report(t, "Delete 5");
    t.Erase(40);                report(t, "Delete 40");
    t.Erase(25);                report(t, "Delete 25");
    t.Erase(99);                report(t, "Delete 99 (empty tree)");
    t.destroy(t.root);
    t.root = nullptr;


    std::cout << "=== Additional test ===" << std::endl;
    AVL t2;
    int o2[] = {40, 20, 60, 50, 70};
    for(int k : o2){
        t2.Insert(k);
    }
    t2.Erase(20);               report(t2, "Delete 20");   // root 60, inorder 40 50 60 70
    t2.destroy(t2.root);
    t2.root = nullptr;

    return 0;
}