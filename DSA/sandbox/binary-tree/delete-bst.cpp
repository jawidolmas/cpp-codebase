#include<iostream>
#include<queue>
#include<stack>

struct node
{
    int data;
    node* left;
    node* right;
};

class tree{
    private:
        node* root;
    public:
        tree();
        ~tree();
        void create();
        node* breadth_first_search(int target) const;
        node* depth_first_search(int target) const;
        void traverse() const;
        node* delete_bin_tree(node* root, int target);
        node* helper_for_delete(int target){
            return delete_bin_tree(root, target);
        }
        node* predecessor() const;
};

tree::tree(){
    root = nullptr;
}

tree::~tree(){

}

void tree::create(){
    node *temp, *p;
    int value;
    std::queue<node*> q1;
    std::cout << "Enter the root(-1 is null/leaf): ";
    std::cin >> value;
    if(value == -1){
        std::cout << "Null typed. returning...\n";
        return;
    }
    temp = new node;
    temp->data = value;
    temp->left = temp->right = nullptr;
    root = temp;
    q1.push(temp);
    while(!q1.empty()){
        p = q1.front(); q1.pop();
        std::cout << "Enter the left child of "<< p->data << ": ";
        std::cin >> value;
        if(value != -1){
            temp = new node;
            temp->data = value;
            temp->left = temp->right = nullptr;
            p->left = temp;
            q1.push(temp);
        }
        std::cout << "Enter the right child of "<< p->data << ": ";
        std::cin >> value;
        if(value != -1){
            temp = new node;
            temp->data = value;
            temp->left = temp->right = nullptr;
            p->right = temp;
            q1.push(temp);
        }
    }
}


// traverse, hey kid, what kind of traverse it should be? dft? ok
void tree::traverse() const{
    // remmmmmmemmmmber, dft is depth first, not level. do not blame me then,. 
    std::stack<node*> s1;
    if(root == nullptr){
        std::cout << "Empty tree\n";
        return;
    }
    s1.push(root);
    while(!s1.empty()){
        node* current = s1.top(); s1.pop();
        std::cout << current->data << " ";
        if(current->right) s1.push(current->right);
        if(current->left) s1.push(current->left);
    }
}


// bfs
node* tree::breadth_first_search(int target) const{
    std::queue<node*> q1;
    if(root == nullptr){
        return nullptr;
    }
    if(root->data == target){
        return root;
    }
    q1.push(root);
    while(!q1.empty()){
        node* current = q1.front(); q1.pop();
        if(current->data == target){
            return current;
        }
        if(current->left) q1.push(current->left);
        if(current->right) q1.push(current->right);
    }
    return nullptr;
}

// Predecessor
node* tree::predecessor() const{
    node* temp = root;
    while(temp->left != nullptr){
        temp = temp->left;
    }
    return root;
}

// Delete
node* tree::delete_bin_tree(node* root, int target){
    if(root == nullptr){
        return nullptr;
    }
    
    if(target < root->data) root->left = delete_bin_tree(root->left, target);
    else if(target > root->data) root->right = delete_bin_tree(root->right, target);
    else{
        // leaf node
        if(root->left == nullptr && root->right == nullptr){
            delete root;
            root = nullptr;
        }
        // Only one child at right
        else if(root->left == nullptr){
            node* temp = root;
            root = root->right;
            delete temp;
            temp = nullptr;
        }
        // Only one child at left
        else if(root->right == nullptr){
            node* temp = root;
            root = root->left;
            delete temp;
            temp = nullptr;
        }
        // Two children exist
        else{
            node* temp = predecessor();
            root->data = temp->data;
            root->right = delete_bin_tree(root->right, target);
        }
    }
    return root;
}


int main(){
    tree t1;
    t1.create();
    t1.traverse();
    std::cout <<  t1.breadth_first_search(4) << std::endl;
    std::cout << "Deleted: " << t1.helper_for_delete(5) << std::endl;
    t1.traverse();
}


// Enter the root(-1 is null/leaf): 10
// Enter the left child of 10: 5
// Enter the right child of 10: 15
// Enter the left child of 5: 2
// Enter the right child of 5: 8
// Enter the left child of 15: 11
// Enter the right child of 15: 16
// Enter the left child of 2: -1
// Enter the right child of 2: -1
// Enter the left child of 8: -1
// Enter the right child of 8: -1
// Enter the left child of 11: -1
// Enter the right child of 11: -1
// Enter the left child of 16: -1
// Enter the right child of 16: -1
// 10 5 2 8 15 11 16
// 0 
// Deleted: 0x58cfef661aa010 
// 10 2 8 15 11 16