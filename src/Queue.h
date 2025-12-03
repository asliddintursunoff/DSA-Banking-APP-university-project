#pragma once
#include <iostream>
#include <string>
#include "BST.h"
using namespace std;

//Transaction Strcure Node
class QueueNode{
public:
    int accountNumber;
    string type;
    double amount;

    QueueNode(int accNum, string t, double amt) {
        this->accountNumber = accNum;
        this->type = t;
        this->amount = amt;
    }
};

//Linked List For Queue
class LLNode{
public:
    QueueNode* q;
    LLNode* next;
  
    LLNode(QueueNode *b){
        q = b;
        next = NULL;
    }
};


//Transaction Queue class
class TransactionQueue {
private:
    LLNode* front;
    LLNode* rear;

public:
    TransactionQueue(){
        front = NULL;
        rear = NULL;
    }

    bool is_queue_empty(){
        return front == NULL;
    }

    void enqueue(int accountNumber,string type,double amount) {
        QueueNode* val = new QueueNode(accountNumber,type,amount);
        LLNode* newLink = new LLNode(val);
        
        if (is_queue_empty()) {
            front = rear = newLink;
        } else {
            rear->next = newLink;
            rear = newLink;
        }
    }


    void traversing_queue(){
        LLNode* temp = front;
        cout<<"Waiting Transactions\n"<<endl;

        while(temp!=NULL){
            cout<<temp->q->type<<"| Account ID: "<<temp->q->accountNumber<<" | Amount: "<<temp->q->amount<<endl;
            temp = temp->next;
        }
        cout<<endl;
    }
    QueueNode* dequeue() {
        if (is_queue_empty()) {
            return NULL; 
        }

        QueueNode* dataToProcess = front->q;

        LLNode* temp = front;
        front = front->next;

        if (front == NULL) {
            rear = NULL;
        }

        delete temp;
        
        return dataToProcess; 
    }
    
    QueueNode* peek(){
        if(is_queue_empty()){
            return NULL;
        }
        return front->q;
    }
};