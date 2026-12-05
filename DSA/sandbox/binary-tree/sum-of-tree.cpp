
// Tree sum in binary tree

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
        int treeSum(node* root);
        int helper_function(){      // we are using a dummy function that helps to call recursive functions, coz root is private member. 
            return treeSum(root);
        }
        int treeSum_iterative();
};


bintree::bintree(){
    root = nullptr;
}

bintree::~bintree(){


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


// the total sum of a tree nodes using recursion
int bintree::treeSum(node* root){
    if(root == nullptr) return 0;
    return root->data + treeSum (root->left) + treeSum(root->right);
}

// the total sum of a tree nodes using loop | we will use bfs traversal
int bintree::treeSum_iterative(){
    if(root == nullptr) return 0;
    std::queue<node*> q1; 
    int totalSum = 0;
    q1.push(root);
    while(!q1.empty()){
        node* current = q1.front(); q1.pop();
        totalSum += current->data;
        if(current->left) q1.push(current->left);
        if(current->right) q1.push(current->right);
    }
    return totalSum;
}


int main()
{
    bintree b1;
    b1.create();
    std::cout << "Sum of Tree | Recursion: " << b1.helper_function() << std::endl;
    std::cout << "Sum of Tree | Iteration: " << b1.treeSum_iterative() << std::endl;
    



    return 0;
}

/*  Tree:
            3
          /   \ 
         11    4
        /  \     \
       4   -2     1

        Sum of Tree | Recursion: 21
        Sum of Tree | Iteration: 21

 */