#pragma once
#include <iostream>
#include "Transaction.h"
#include "BST.h"
#include "Queue.h"
using namespace std;


class Account{
    private:
        BSTNode* head;

    public:
        Account() {
            head = nullptr;
        }

        Account(BSTNode* existingNode) {
            head = existingNode;   
        }


        Account(int num, string name,BSTNode* &root){
            head = insertion(root,num,name);
           
            cout << "\n╔══════════════════════════════╗\n";
            cout << "║        ACCOUNT CREATED       ║\n";
            cout << "╠══════════════════════════════╣\n";
            cout << "║ Account Number : " << head->number << endl;
            cout << "║ Holder Name    : " << head->holderName << endl;
            cout << "║ Balance        : " << head->balance << endl;
            cout << "╚══════════════════════════════╝\n\n";

        }

//direct deposit with transaction (LinkedList)
        void directDeposit(double amount){
            head->balance += amount;
            head->transaction->insert(amount,"Deposit");
        }

//direct withdraw with transaction (LinkedList)
        void directWithdraw(double amount){
            if(head->balance<amount){
                cout<<"Insufficient amount!"<<endl;
            }
            else{
                head->balance -= amount;
                head ->transaction->insert(amount,"Withdraw");
            }
        }


};
