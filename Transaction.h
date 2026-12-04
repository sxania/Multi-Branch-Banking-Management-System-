#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <iostream>
#include <fstream>
#include <ctime>
#include <cstring>
#include <cstdio>
using namespace std;

// Forward declare Customer struct since we need it for reports
// But we can't include Customer.h here to avoid circular dependency
// We'll use a void pointer approach or declare as extern

struct Transaction {
    char date[30];
    char accNumber[20];
    char type[20];
    double amount;
    double balanceAfter;
};

// Save transaction to file
inline void saveTransaction(char accNum[], char type[], double amount, double newBalance) {
    Transaction t;

    time_t now = time(0);
    struct tm* timeinfo = localtime(&now);
    strftime(t.date, 30, "%d/%m/%Y %H:%M:%S", timeinfo);

    strcpy_s(t.accNumber, accNum);
    strcpy_s(t.type, type);
    t.amount = amount;
    t.balanceAfter = newBalance;

    ofstream outFile("transactions.dat", ios::binary | ios::app);
    outFile.write((char*)&t, sizeof(t));
    outFile.close();
}

// View account statement
inline void viewStatement(char accNum[]) {
    ifstream inFile("transactions.dat", ios::binary);

    if (!inFile) {
        cout << "No transaction history found.\n";
        return;
    }

    Transaction t;
    bool found = false;

    cout << "\n========== ACCOUNT STATEMENT ==========\n";
    cout << "Account: " << accNum << endl;
    cout << "Date\t\t\t\tType\t\tAmount\t\tBalance\n";
    cout << "--------------------------------------------------------\n";

    while (inFile.read((char*)&t, sizeof(t))) {
        if (strcmp(accNum, t.accNumber) == 0) {
            cout << t.date << "\t"
                << t.type << "\t\t"
                << "R" << t.amount << "\t\t"
                << "R" << t.balanceAfter << endl;
            found = true;
        }
    }

    inFile.close();

    if (!found) {
        cout << "No transactions found for this account.\n";
    }
    cout << "========================================\n";
}

// Backup data - simplified version without Customer dependency
inline void backupData() {
    // Backup customers.dat
    ifstream src("customers.dat", ios::binary);
    if (src) {
        ofstream dst("backup_customers.dat", ios::binary);
        dst << src.rdbuf();
        src.close();
        dst.close();
        cout << "Customers backup completed!\n";
    }

    // Backup transactions.dat
    ifstream src2("transactions.dat", ios::binary);
    if (src2) {
        ofstream dst2("backup_transactions.dat", ios::binary);
        dst2 << src2.rdbuf();
        src2.close();
        dst2.close();
        cout << "Transactions backup completed!\n";
    }

    cout << "Backup completed successfully!\n";
}

#endif