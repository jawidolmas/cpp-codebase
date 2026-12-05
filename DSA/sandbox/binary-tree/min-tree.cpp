
// Minimum of Tree in binary tree

#include<iostream>
#include<queue>


struct  node
{
    int data;
    node* left;
    node* right;
};

class bintree{
    private:
        node* root;
    public:
        bintree();
        ~bintree();
        void create();
        int helper_function(){      // we are using a dummy function that helps to call recursive functions, coz root is private member. 
            return min_tree(root);
        }
        int min_tree(node* root);
        int min_tree_iterative();
};


bintree::bintree(){
    root = nullptr;
}

bintree::~bintree(){
    if(root == nullptr) return;
    node* temp = root;
    std::queue<node*> q1;
    q1.push(temp);
    while(!q1.empty()){
        node* current = q1.front(); q1.pop();
        if(current->left) q1.push(current->left);
        if(current->right) q1.push(current->right);
        delete current;
    }
    root = nullptr;
}


void bintree::create(){
    node* temp, *current;
    std::queue<node*> q1;
    int value;
    std::cout << "Enter the root of tree(-1 for null): ";
    std::cin >> value;
    if (value == -1){
        std::cout << "Typed null, returning...\n";
        return;
    } 
    temp = new node;
    temp->data = value;
    temp->left = temp->right = nullptr;
    root = temp;
    q1.push(temp);
    while(!q1.empty()){
        current = q1.front(); q1.pop();
        std::cout << "Enter the left child of " << current->data << ": ";
        std::cin >> value;
        if(value != -1){
            temp = new node;
            temp->data = value;
            temp->left = temp->right = nullptr;
            current->left = temp;
            q1.push(temp);
        }
        std::cout << "Enter the right child of " << current->data << ": ";
        std::cin >> value;
        if(value != -1){
            temp = new node;
            temp->data = value;
            temp->left = temp->right = nullptr;
            current->right = temp;
            q1.push(temp);
        }
    }
}

int min(int &a, int &b, int &c){
    if(a < b && a <  c) return a;
    else if(b < a && b < c) return b;
    else return c;
}

// Minimum value in a tree using recursion
int bintree::min_tree(node* root){
    if(root == nullptr) return __INT_MAX__;     
    int leftMin =  min_tree(root->left);
    int rightMin =  min_tree(root->right);
    return min(root->data, leftMin, rightMin);
}

// Minimum value in a tree using loop
int bintree::min_tree_iterative(){
    int smallest = __INT_MAX__;
    std::queue<node*> q1;
    if(root == nullptr){
        return -1;
    }
    q1.push(root);
    while(!q1.empty()){
        node* current = q1.front(); q1.pop();
        if(current->data < smallest){
            smallest = current->data;
        }
        if(current->left) q1.push(current->left);
        if(current->right) q1.push(current->right);
    }
    return smallest;
}

int main()
{
    bintree b1;
    b1.create();
    std::cout << "Min of Tree | Recursion: " << b1.helper_function() << std::endl;
    std::cout << "Min of Tree | Iteration: " << b1.min_tree_iterative() << std::endl;
    



    return 0;
}

/*  Tree:
            3
          /   \ 
         11    4
        /  \     \
       4   -2     1

        Min of Tree | Recursion: -2
        Min of Tree | Iteration: -2

 */