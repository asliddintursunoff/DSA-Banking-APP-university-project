BANK SYSTEM APPLICATION
=======================

Project Overview:
-----------------
This is a simple terminal-based Bank System application developed in C++. 
It allows users to create accounts, deposit and withdraw money, 
view transaction history, and manage a daily transactions queue. 
The system uses a Binary Search Tree (BST) to store accounts and linked lists for transactions. 
It works entirely in the terminal, without any additional dependencies.

Running the Application:
------------------------

1. Linux / macOS:
   - Open a terminal.
   - Navigate to the folder containing the compiled binary `bank_app`.
   - Make it executable (if not already):
        chmod +x bank_app
   - Run the program:
        ./bank_app

2. Windows:
   - Open Command Prompt (cmd) or PowerShell.
   - Navigate to the folder containing `bank_app.exe`.
   - Run the program:
        bank_app.exe

3. Notes:
   - The program is fully terminal-based.
   - On Linux/macOS the binary is `bank_app`.
   - On Windows the binary is `bank_app.exe`.
   - Follow the on-screen menu to create accounts, manage deposits/withdrawals, 
     view transaction history, and process queued transactions.
   - No additional installation or libraries are required.

Optional: Compiling from Source
-------------------------------
If you need to recompile the program:

- Linux / macOS:
    g++ main.cpp -o bank_app -std=c++11
- Windows (MinGW):
    g++ main.cpp -o bank_app.exe -std=c++11

After compilation, run the binary as described above.

Enjoy using the Bank System application!
