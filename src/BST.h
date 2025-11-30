#pragma once
#include <iostream>
#include "Transaction.h"
using namespace std;

class BSTNode{
    public:
        int number;
        string holderName;
        double balance;
        Transaction* transaction; 
        BSTNode* left;
        BSTNode* right;

        BSTNode(int num, string name){
            this->number = num;
            this->holderName = name;
            this->balance = 0;
            this->transaction = new Transaction();
            left = NULL;
            right = NULL;
        }
};


//for iterative approach
BSTNode* insertion(BSTNode*& root, int key, string holder_name) {

    // Empty tree - new node becomes root
    if (root == NULL) {
        root = new BSTNode(key, holder_name);
        return root;
    }

    BSTNode* parent = NULL;
    BSTNode* curr = root;

    // Search position or detect duplicate
    while (curr != NULL) {
        parent = curr;

        if (key < curr->number) {
            curr = curr->left;
        }
        else if (key > curr->number) {
            curr = curr->right;
        }
        else {
            // Duplicate found  do NOT insert
            cout << "Error: Account already exists!" << endl;
            return curr;
        }
    }

 
    BSTNode* newNode = new BSTNode(key, holder_name);


    if (key < parent->number)
        parent->left = newNode;
    else
        parent->right = newNode;

    return newNode;
}


//search and return node which key founcd
BSTNode* search(BSTNode* head,int key){
    while(head!=NULL){
        if(head->number == key){
            return head;
        }
        else if(head->number>key){
            head = head->left;
        }
        else{
            head = head->right;
        }
    }
    return NULL;
}




// Recursive function that prints sorted accounts table
void printAccountRows(BSTNode* root) {
    if (!root) return;
//calling left node
    printAccountRows(root->left);

//UI parts _+_+_+_+_+_+_+_++_+_+_+_+__
    cout <<"     "<< root->number << "                "
         << root->holderName <<  "                "
         << root->balance << endl;
//_+_+_+_+_+_+_+_++_+_+_+_+__

//calling right node
    printAccountRows(root->right);
}

// Wrapper function that prints the full table with header + footer
void InOderTraversal(BSTNode* root) {
    if (!root) {
        cout << "No accounts found.\n";
        return;
    }

    // Print header
    cout << "╔════════════════╦═══════════════════╦══════════════╗\n";
    cout << "║ Account Number ║ Holder Name       ║ Balance      ║\n";
    cout << "╠════════════════╬═══════════════════╬══════════════╣\n";

    // Print all rows
    printAccountRows(root);

    // Print footer
    cout << "╚════════════════╩═══════════════════╩══════════════╝\n\n";
}

