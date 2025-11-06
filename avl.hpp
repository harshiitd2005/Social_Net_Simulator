#pragma once
#include<iostream>
#include<vector>
using namespace std;

//Class for AVL Tree nodes

class AVL{
    public:
        int key;
        string content;
        AVL* left;
        AVL* right;
        int h;
        AVL(int a, string c){
            key = a;
            content = c;
            left = nullptr;
            right = nullptr;
            h = 1;
        }
};

//Function to get the height of the AVL Tree wrt the given root node.

int height(AVL* node){
    if(node==nullptr) return 0;
    return node->h;
}

//Function to update the height of the AVL tree wrt to the given root node.

void updateh(AVL* node){
    if(node!=nullptr){
        node->h = 1+ max(height(node->left),height(node->right));
    }
}

// Code for left rotation.

AVL* leftrotate(AVL* node){
    AVL *y = node->right;
    AVL *z = y->left;
    y->left = node;
    node->right = z;

    return y;
}

// Code for right rotation.

AVL* rightrotate(AVL* node){
    AVL *y = node->left;
    AVL *z = y->right;
    y->right = node;
    node->left = z;

    return y;
}

/*Code for insertion in AVL Tree. First do simple insertion like BST 
and then balance the tree if there is any imbalance found.*/

AVL* insert(AVL* node , int key , string content){
    if(node==nullptr){
        AVL * n = new AVL(key,content);
        return n;
    }
    
    if(key<node->key){
        node->left = insert(node->left,key,content);
    }
    else{
        node->right = insert(node->right,key,content);
    }

    updateh(node);

    int balance = height(node->left) - height(node->right);

    //Left - Left Case
    if(balance > 1 && key < node->left->key){
        return rightrotate(node);
    }
    //Right - Right Case
    else if(balance < -1 && key > node->right->key){
        return leftrotate(node);
    }
    //Left - Right Case
    else if(balance > 1 && key > node->left->key){
        node->left = leftrotate(node->left);
        return rightrotate(node);
    }
    //Right - Left Case
    else if(balance < -1 && key < node->right->key){
        node->right = rightrotate(node->right);
        return leftrotate(node);
    }

    return node;
}


void recentposts(AVL* node,vector<string>&output,int &lim){
    if(node==nullptr){
        return;
    }
    if(lim==0) return;
    recentposts(node->right,output,lim);
    if(lim==0) return;
    output.push_back(node->content);
    if(lim>0) lim--;
    if(lim==0) return;
    recentposts(node->left,output,lim);
}
