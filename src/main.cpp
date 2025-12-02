#include <iostream>
#include "Account.h"
#include "Queue.h"
using namespace std;

class BankControllerApp{
    BSTNode* root = nullptr;
    TransactionQueue* queue = new TransactionQueue();
    public:
        void creating_account(){
            string name;
            int num;
            cout<<endl;
            cout<<"Enter new account number: ";
            cin>>num;
            cout<<"Enter account holder name: ";
            cin>>name;
            cout<<endl;
            Account(num,name,root);
        }

        void list_all_users(){
            InOderTraversal(root);
        }

        BSTNode* search_account(bool  only_search = false){
            int acc;
            cout<<endl;
            cout<<"For controlling Account ENTER account NUMBER: ";
            cin>>acc;
            cout<<endl;
            //calling search
            BSTNode*temp = search(root,acc);
            if(temp!=NULL ){
              
                cout << "Account Number: " << temp->number << endl;
                cout << "Holder Name: " << temp->holderName << endl;
                cout << "Balance: " << temp->balance << endl;
                cout<<"Total Transactions: "<<temp->transaction->total_number_of_transactions<<endl;
                cout<<endl;
            }
            else{
                cout<<"Account Not Found"<<endl;
            }
            cout<<endl;
            return temp;
        }

        //for using after search account not in main menu transaction section
        void directdeposit(BSTNode* found_node){
            int amount;
            cout<<"Enter deposit amount: ";
            cin>>amount;
            Account acc(found_node);
            acc.directDeposit(amount);
            
        }

        //for using after search account not in main menu transaction section
        void directwithdraw(BSTNode* found_node){
            int amount;
            cout<<"Enter withdraw amount: ";
            cin>>amount;
            cout<<endl;
            Account acc(found_node);
            acc.directWithdraw(amount);
            
        }


        // Add transaction to queue 
        void adding_queue_transaction() {
            cout << "\nExisting Accounts:\n";
            InOderTraversal(root);  // show accounts before adding transaction

            int account_number;
            double amount;
            int typeChoice;

            cout << "Enter account number: ";
            cin >> account_number;

            // Check if account exists first
            BSTNode* accNode = search(root, account_number);
            if (accNode == nullptr) {
                cout << "\nError: Account not found. Transaction not added.\n\n";
                return; // do NOT add to queue
            }

            cout << "Select Transaction Type:\n";
            cout << "1. Deposit\n";
            cout << "2. Withdraw\n";
            cout << "Enter choice: ";
            cin >> typeChoice;

            cout << "Enter amount: ";
            cin >> amount;
            cout << endl;

            string tType = (typeChoice == 1) ? "Deposit" : "Withdraw";

            queue->enqueue(account_number, tType, amount);

            // Show detailed info
            cout << "Transaction added to queue:\n";
            cout << "Account Number : " << accNode->number << "\n";
            cout << "Holder Name    : " << accNode->holderName << "\n";
            cout << "Transaction    : " << tType << "\n";
            cout << "Amount         : " << amount << "\n";
            cout << "Current Balance: " << accNode->balance << "\n\n";
        }


        void show_all_exist_waiting_transactions(){
            queue->traversing_queue();
        }

        void show_peek_queue_info(){
            QueueNode* q = queue->peek();
            cout<<endl;
            cout<<q->type<<"| Account ID: "<<q->accountNumber<<" | Amount: "<<q->amount<<endl;
        }

        void delete_peek_element_without_applying_transaction(){
            QueueNode* t = queue->dequeue();
            if (t == nullptr) {
                cout << "Queue is empty. No transactions to apply.\n\n";
                cout<<endl;
                return;
            }
            cout<<"Deleted successfully!"<<endl;

        }
        // Apply the first transaction in queue with detailed log
        void pop_and_apply_queue_transaction() {
            QueueNode* t = queue->dequeue();
            if (t == nullptr) {
                cout << "Queue is empty. No transactions to apply.\n\n";
                cout<<endl;
                return;
            }

            int account_number = t->accountNumber;
            BSTNode* q = search(root, account_number);
            if (q == nullptr) {
                cout << "Account Number " << account_number << " not found. Transaction skipped.\n\n";
                cout<<endl;
                return;
            }

            Account acc(q);
            //saving old value
            double prevBalance = q->balance;

            //applying transacc=tion
            if (t->type == "Deposit") {
                acc.directDeposit(t->amount);
            } else {
                acc.directWithdraw(t->amount);
            }

            // Print detailed log
            cout << "Applied Transaction:\n";
            cout << "Account Number : " << q->number << "\n";
            cout << "Holder Name    : " << q->holderName << "\n";
            cout << "Transaction    : " << t->type << "\n";
            cout << "Amount         : " << t->amount << "\n";
            cout << "Previous Balance: " << prevBalance << "\n";
            cout << "New Balance     : " << q->balance << "\n";
            cout << "Date/Time       : " << DateTime::now() << "\n";  // optional: or t->timestamp if stored
            cout << "+_+_+_+_+_+_+_+_+_+_+_+_+_\n\n";
            cout<<endl;
        }


//transaction history of one user;
    void transaction_history_of_user(BSTNode* searched_node){
        Transaction* transaction = searched_node->transaction;
        transaction->traverse();

        
    }






    void menu() {
        int choice;

        while (true) {
            cout << "\n╔══════════════════════════════════╗\n";
            cout << "║           BANK SYSTEM            ║\n";
            cout << "╠══════════════════════════════════╣\n";
            cout << "║ 1. Create New Account            ║\n";
            cout << "║ 2. List All Accounts             ║\n";
            cout << "║ 3. Daily Transactions Queue      ║\n";
            cout << "║ 4. Exit                          ║\n";
            cout << "╚══════════════════════════════════╝\n";
            cout << "Enter choice: ";
            cin >> choice;

            switch (choice) {
                case 1:
                    creating_account();
                    break;

                case 2: {
                    list_all_users();
                    BSTNode* user = search_account(true);

                    if (user != NULL) {
                        int sub;
                        while (true) {
                            cout << "\n╔════════════════════════════╗\n";
                            cout << "║       ACCOUNT MENU         ║\n";
                            cout << "╠════════════════════════════╣\n";
                            cout << "║ 1. Deposit                 ║\n";
                            cout << "║ 2. Withdraw                ║\n";
                            cout << "║ 3. Transaction History     ║\n";
                            cout << "║ 4. Back to Main Menu       ║\n";
                            cout << "╚════════════════════════════╝\n";
                            cout << "Enter choice: ";
                            cin >> sub;

                            if (sub == 1) {
                                int amount;
                                cout << "Enter deposit amount: ";
                                cin >> amount;
                                Account acc(user);
                                acc.directDeposit(amount);
                                cout << "Updated Balance: " << user->balance << endl;
                            }
                            else if (sub == 2) {
                                int amount;
                                cout << "Enter withdraw amount: ";
                                cin >> amount;
                                Account acc(user);
                                acc.directWithdraw(amount);
                                cout << "Updated Balance: " << user->balance << endl;
                            }
                            else if (sub == 3) {
                                transaction_history_of_user(user);
                            }
                            else if (sub == 4) {
                                break;
                            }
                            else {
                                cout << "Invalid input!\n";
                            }
                        }
                    }
                    break;
                }

                case 3: {
                    int tq;

                    while (true) {
                        cout << "\n\n════════════════════════════════════\n";
                        cout << "      DAILY TRANSACTIONS QUEUE      \n";
                        cout << "════════════════════════════════════\n";

                        // Show all waiting transactions every time you enter menu
                        show_all_exist_waiting_transactions();

                        cout << "1. Add Pending Transaction\n";
                        cout << "2. Apply/Delete Next Transaction\n";
                        cout << "3. Back to Main Menu\n";
                        cout << "Enter choice: ";
                        cin >> tq;

                        if (tq == 1) {
                            adding_queue_transaction();
                        }
                        else if (tq == 2) {

                            // Sub-menu for APPLY / DELETE loop
                            while (true) {
                                QueueNode* peekNode = queue->peek();

                                if (peekNode == nullptr) {
                                    cout << "\nQueue is empty. Nothing to apply or delete.\n";
                                    break; // Return to "Daily Transactions Queue"
                                }

                                cout << "\n════════════════════════════════════\n";
                                cout << "           NEXT TRANSACTION         \n";
                                cout << "════════════════════════════════════\n";

                                cout << "Type        : " << peekNode->type << endl;
                                cout << "Account ID  : " << peekNode->accountNumber << endl;
                                cout << "Amount      : " << peekNode->amount << endl;

                                cout << "\nWhat do you want to do?\n";
                                cout << "1. Apply Transaction\n";
                                cout << "2. Delete Transaction\n";
                                cout << "3. Back\n";
                                cout << "Enter choice: ";
                                int op;
                                cin >> op;

                                if (op == 1) {
                                    pop_and_apply_queue_transaction();
                                }
                                else if (op == 2) {
                                    delete_peek_element_without_applying_transaction();
                                }
                                else if (op == 3) {
                                    break;
                                }
                                else {
                                    cout << "Invalid input!\n";
                                }

                                // After apply/delete, it automatically loops again
                                // showing the NEW peek transaction
                            }
                        }
                        else if (tq == 3) {
                            break; // back to main menu
                        }
                        else {
                            cout << "Invalid choice!\n";
                        }
                    }

                    break;
                }


                case 4:
                    cout << "Exiting program... Goodbye!\n";
                    return;

                default:
                    cout << "Invalid choice. Try again.\n";
            }
        }
}




    
};
int main() {
    BankControllerApp app;
    app.menu();
    return 0;
}
