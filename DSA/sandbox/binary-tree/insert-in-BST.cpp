#include<iostream>
#include<queue>
#include<stack>

// Insert -- Binary Search Tree

struct node{
        int data;
        node* left;
        node* right;
};


class bst{
    private:
        node* root;
    public:
        bst();
        ~bst();
        void insert(int key);
        void inOrder(node* root);
        void helper_inOrder(){
            std::cout << "In Order: ";
            inOrder(root);
            std::cout << std::endl;
        }
};

bst::bst(){
    root = nullptr;
}

bst::~bst(){
    std::queue<node*> q1;
    node * current;
    if(root == nullptr){
        return;
    }
    q1.push(root);
    while(!q1.empty()){
        current = q1.front(); q1.pop();
        if(current->left) q1.push(current->left);
        if(current->right) q1.push(current->right);
        delete current;
    }
}

void bst::insert(int key){
    std::queue<node*> q1;
    node* temp, *current;
    if(root == nullptr){
        root = new node;
        root->data = key; 
        root->left = root->right = nullptr;
        return;
    }
    if(root->data == key){
        std::cout << "Key '" << key << "' already exist in tree\n";
        return;
    }
    else{
        q1.push(root);
        temp = new node;
        temp->data = key;
        temp->left = temp->right = nullptr;
        while(!q1.empty()){
            current = q1.front(); q1.pop();
            if(current->data < key){
                if(current->right) q1.push(current->right);
                else{
                    current->right = temp;
                    return;
                }
            }else if(current->data > key){
                if(current->left) q1.push(current->left);
                else{
                    current->left = temp;
                    return;
                }
            }else{
                std::cout << "Key '" << key << "' already exist in tree\n";
                delete temp;
                temp = nullptr;
                return;
            }
        }
    }

}

void bst::inOrder(node* root){
    if(root == nullptr){
        return;
    }
    inOrder(root->left);
    std::cout << root->data << " ";
    inOrder(root->right);
}


int main(){

    bst b1;
    b1.insert(15);
    b1.insert(10);
    b1.insert(20);
    b1.insert(8);
    b1.insert(12);
    b1.insert(22);
    b1.insert(5);
    b1.insert(18);
    b1.insert(9);
    b1.insert(18);
    b1.helper_inOrder();


    return 0;
}


/*
*Output:
    Key '18' already exist in tree
    In Order: 5 8 9 10 12 15 18 20 22

* This was a big problem for me to solve directly, becuase I needed to handle different cases with different objectives and constraints. I handled it using a trace by hand pictoriacally
* which I uploaded the work here. 
* The important thing is that, I could return the address of nodes that inserted, with making the type of function as node*.  
*
*
* I wrote this code in one of hardest day of my life. 12.Dec.2026
*/