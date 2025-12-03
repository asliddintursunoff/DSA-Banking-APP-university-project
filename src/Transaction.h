#pragma once
#include <iostream>
#include "Utils.h"
using namespace std;


class LinkedNode{
    public:
        string type;
        double amount;
        string date_time;
        LinkedNode* next;
        
        LinkedNode(string type,double amount){
            this->type = type;
            this->amount = amount;
            //automatically creates date and time
            this->date_time = DateTime::now();
            next = NULL;
        }
};


//insertion at the last with taking last node of transaction
LinkedNode* insertion(LinkedNode* &head, int amount, string type){
    LinkedNode *newL = new LinkedNode(type, amount);
    

    if(head == NULL){
        head = newL;
        return newL;
    }

    LinkedNode* temp = head;
    while(temp->next != NULL){
        temp = temp->next;
    }
    
    temp->next = newL;
    
    return head;
}


void traversing(LinkedNode* head){
    LinkedNode* temp = head;
    cout<<endl;
    cout << "Transactions:\n";
    cout<<endl;
    while (temp != NULL) {
        cout << temp->type << " | Amount: " << temp->amount << " | Date: " << temp->date_time << endl;
        temp = temp->next;
    }
    cout << "+_+_+_+_+_+_+_+_+_+_+_+_+_+_+_\n\n";
    
}

class Transaction{
    public:
        LinkedNode* head =NULL;
        int  total_number_of_transactions=0;


        void insert(int amount,string type){
            
            LinkedNode* newValue =   insertion(head,amount,type);
            total_number_of_transactions++;
            cout<<type<<"ed "<<amount<<" on "<<newValue->date_time<<endl;
        }

        void traverse(){
            traversing(head);
        }

};

