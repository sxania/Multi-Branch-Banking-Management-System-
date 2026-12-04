//#include <iostream>
//#include <fstream>
//#include <cstring>
//#include "Teller.h"
//#include "authen.h"
//#include "Customer.h"
//#include <cctype>
//#include <cstdio>
//#include "Account.h"
//
//using namespace std;
//
//void viewDetails(Customer c) {
//    cout << "\n Customer Details \n";
//    cout << "Name: " << c.name << endl;
//    cout << "Account Number: " << c.accNumber << endl;
//    cout << "Phone: " << c.phone << endl;
//    cout << "Email: " << c.email << endl;
//    cout << "Account Type: " << c.accType << endl;
//    cout << "Balance: " << c.balance << endl;
//}
//
//void applyInterest(double& balance, char accType[]) {
//    if (strcmp(accType, "Savings") == 0 || strcmp(accType, "savings") == 0) {
//        double interest = balance * 0.05;
//        balance += interest;
//        cout << "Interest added: " << interest << endl;
//        cout << "New balance: " << balance << endl;
//    }
//    else {
//        cout << "No interest for this account type\n";
//    }
//}
//
//int accCounter = 1;
//
//void updateCustomerBalance(char accNum[], double newBalance) {
//    ifstream inFile("customers.dat", ios::binary);
//    ofstream tempFile("temp.dat", ios::binary);
//
//    Customer temp;
//
//    while (inFile.read((char*)&temp, sizeof(temp))) {
//        if (strcmp(accNum, temp.accNumber) == 0) {
//            temp.balance = newBalance;
//        }
//        tempFile.write((char*)&temp, sizeof(temp));
//    }
//
//    inFile.close();
//    tempFile.close();
//
//    remove("customers.dat");
//    rename("temp.dat", "customers.dat");
//}
//
//void deposit(double& balance, char accNum[]) {
//    double amount;
//    cout << "Enter an amount to deposit: ";
//    cin >> amount;
//
//    balance += amount;
//    updateCustomerBalance(accNum, balance);
//
//    cout << "Deposit successfull your new balance is : " << balance << endl;
//}
//
//void withdraw(double& balance, char accNum[]) {
//    double amount;
//    cout << "Enter amount to withdraw: ";
//    cin >> amount;
//
//    if (amount > balance) {
//        cout << "Insufficient funds\n";
//    }
//    else {
//        balance -= amount;
//        updateCustomerBalance(accNum, balance);
//        cout << "Withdraw successful.The New balance: " << balance << endl;
//    }
//}
//
//void deleteAccount(char accNum[]) {
//    ifstream inFile("customers.dat", ios::binary);
//    ofstream tempFile("temp.dat", ios::binary);
//
//    Customer temp;
//    bool found = false;
//
//    while (inFile.read((char*)&temp, sizeof(temp))) {
//        if (strcmp(accNum, temp.accNumber) == 0) {
//            found = true;
//            continue;
//        }
//        tempFile.write((char*)&temp, sizeof(temp));
//    }
//
//    inFile.close();
//    tempFile.close();
//
//    remove("customers.dat");
//    rename("temp.dat", "customers.dat");
//
//    if (found)
//        cout << "Account deleted successfully\n";
//    else
//        cout << "Account not found\n";
//}
//
//void transferMoney(char senderAcc[], double& senderBalance) {
//    char receiverAcc[20];
//    double amount;
//
//    cout << "Enter receiver account number: ";
//    cin >> receiverAcc;
//
//    cout << "Enter amount to transfer: ";
//    cin >> amount;
//
//    if (amount > senderBalance) {
//        cout << "Insufficient funds\n";
//        return;
//    }
//
//    ifstream inFile("customers.dat", ios::binary);
//    ofstream tempFile("temp.dat", ios::binary);
//
//    Customer temp;
//    bool receiverFound = false;
//
//    while (inFile.read((char*)&temp, sizeof(temp))) {
//        if (strcmp(senderAcc, temp.accNumber) == 0) {
//            temp.balance -= amount;
//        }
//        else if (strcmp(receiverAcc, temp.accNumber) == 0) {
//            temp.balance += amount;
//            receiverFound = true;
//        }
//        tempFile.write((char*)&temp, sizeof(temp));
//    }
//
//    inFile.close();
//    tempFile.close();
//
//    if (!receiverFound) {
//        cout << "Receiver account is not found\n";
//        remove("temp.dat");
//        return;
//    }
//
//    remove("customers.dat");
//    rename("temp.dat", "customers.dat");
//
//    senderBalance -= amount;
//
//    cout << "Transfer successful!\n";
//    cout << "New balance: " << senderBalance << endl;
//}
//
//bool isValidID(char id[]) {
//    if (strlen(id) != 13) return false;
//    for (int i = 0; i < 13; i++) {
//        if (!isdigit(id[i])) return false;
//    }
//    return true;
//}
//
//bool isValidPhone(char phone[]) {
//    if (strlen(phone) != 10) return false;
//    for (int i = 0; i < 10; i++) {
//        if (!isdigit(phone[i])) return false;
//    }
//    return true;
//}
//
//bool isValidEmail(char email[]) {
//    for (int i = 0; email[i] != '\0'; i++) {
//        if (email[i] == '@') return true;
//    }
//    return false;
//}
//
//int main() {
//    cout << "\nWelcome to Banking System\n";
//
//    Teller t;
//
//    char pass[20] = "1234";
//    encrypt(pass);
//
//    t.setData("T001", "John Smith", pass, "B01");
//
//    ofstream outFile1("tellers.dat", ios::binary);
//    outFile1.write((char*)&t, sizeof(t));
//    outFile1.close();
//
//    int attempts = 0;
//    bool found = false;
//
//    while (attempts < 3 && !found) {
//        cout << "\nTeller Login\n";
//
//        char inputID[10], inputPass[20];
//
//        cout << "Enter your ID: ";
//        cin >> inputID;
//
//        cout << "Enter your Password: ";
//        cin >> inputPass;
//
//        encrypt(inputPass);
//
//        ifstream inFile("tellers.dat", ios::binary);
//
//        while (inFile.read((char*)&t, sizeof(t))) {
//            if (strcmp(inputID, t.tellerID) == 0 &&
//                strcmp(inputPass, t.password) == 0) {
//                found = true;
//                break;
//            }
//        }
//
//        inFile.close();
//
//        if (!found) {
//            cout << "Login Failed\n";
//            attempts++;
//        }
//    }
//
//    if (!found) {
//        cout << "Too many attempts so we have locked your account.\n";
//        system("pause");
//        return 0;
//    }
//
//    cout << "Login Successful\n";
//
//    Customer c;
//
//    char name[50], id[20], phone[15], email[50], address[100];
//    char dob[15], accType[20], branch[10];
//    double balance;
//
//    cout << "\nNew Customer Registration\n";
//
//    cout << "Enter your Full Name: ";
//    cin.ignore();
//    cin.getline(name, 50);
//
//    do {
//        cout << "Enter ID Number (13 digits): ";
//        cin >> id;
//        if (!isValidID(id)) cout << "Invalid ID. Try again.\n";
//    } while (!isValidID(id));
//
//    do {
//        cout << "Enter Phone Number (10 digits): ";
//        cin >> phone;
//        if (!isValidPhone(phone)) cout << "Invalid phone number.\n";
//    } while (!isValidPhone(phone));
//
//    do {
//        cout << "Enter Email: ";
//        cin >> email;
//        if (!isValidEmail(email)) cout << "Invalid email.\n";
//    } while (!isValidEmail(email));
//
//    cout << "Enter your Address: ";
//    cin.ignore();
//    cin.getline(address, 100);
//
//    cout << "Enter Date of birth: ";
//    cin >> dob;
//
//    cout << "Enter Account Type (Savings or Cheque): ";
//    cin >> accType;
//
//    cout << "Enter Initial deposit: ";
//    cin >> balance;
//
//    Account* acc = nullptr;
//
//    if (strcmp(accType, "Savings") == 0 || strcmp(accType, "savings") == 0)
//        acc = new Savings(balance);
//    else if (strcmp(accType, "Cheque") == 0 || strcmp(accType, "cheque") == 0)
//        acc = new Cheque(balance);
//    else {
//        cout << "Invalid type. Default Savings.\n";
//        acc = new Savings(balance);
//        strcpy_s(accType, "Savings");
//    }
//
//    cout << "Enter branch code: ";
//    cin >> branch;
//
//    char accNum[20];
//    sprintf_s(accNum, "ACC-%s-%05d", branch, accCounter++);
//
//    char pin[10];
//    generatePin(pin);
//
//    char realPin[10];
//    strcpy_s(realPin, pin);
//
//    encrypt(pin);
//
//    c.setData(accNum, name, id, phone, email, address, dob, accType, balance, branch, pin);
//
//    ofstream outFile2("customers.dat", ios::binary);
//    outFile2.write((char*)&c, sizeof(c));
//    outFile2.close();
//
//    cout << "\nCustomer registered successfully\n";
//    cout << "Account Number: " << accNum << endl;
//    cout << "PIN: " << realPin << endl;
//
//    acc->displayType();
//    cout << "Balance: " << balance << endl;
//
//    cout << "\nCustomer Login\n";
//
//    int attempts2 = 0;
//    bool found2 = false;
//
//    char accInput[20];
//    char pinInput[10];
//
//    while (attempts2 < 3 && !found2) {
//        cout << "Enter Account number: ";
//        cin >> accInput;
//
//        cout << "Enter PIN: ";
//        cin >> pinInput;
//
//        encrypt(pinInput);
//
//        ifstream inFile2("customers.dat", ios::binary);
//        Customer temp;
//
//        while (inFile2.read((char*)&temp, sizeof(temp))) {
//            if (strcmp(accInput, temp.accNumber) == 0 &&
//                strcmp(pinInput, temp.pin) == 0) {
//                found2 = true;
//                break;
//            }
//        }
//
//        inFile2.close();
//
//        if (!found2) {
//            cout << "Login Failed.Attempts left: " << (2 - attempts2) << endl;
//            attempts2++;
//        }
//    }
//
//    if (!found2) {
//        cout << "Too many attempts we have locked your account.\n";
//        system("pause");
//        return 0;
//    }
//
//    cout << "Customer Login Successful\n";
//
//    char loadedType[20];
//
//    ifstream inFile3("customers.dat", ios::binary);
//    Customer temp2;
//
//    while (inFile3.read((char*)&temp2, sizeof(temp2))) {
//        if (strcmp(accInput, temp2.accNumber) == 0) {
//            balance = temp2.balance;
//            strcpy_s(loadedType, temp2.accType);
//            break;
//        }
//    }
//    inFile3.close();
//
//    int choice;
//
//    do {
//        cout << "\nTransaction Menu\n";
//        cout << "1. Deposit\n";
//        cout << "2. Withdraw\n";
//        cout << "3. Apply Interest\n";
//        cout << "4. View Balance\n";
//        cout << "5. Exit\n";
//        cout << "6. View Account Details\n";
//        cout << "7. Transfer Money\n";
//        cout << "8. Delete Account\n";
//
//        cout << "Please Enter a choice: ";
//        cin >> choice;
//
//        if (choice == 1) {
//            deposit(balance, accInput);
//        }
//        else if (choice == 2) {
//            withdraw(balance, accInput);
//        }
//        else if (choice == 3) {
//            applyInterest(balance, loadedType);
//            updateCustomerBalance(accInput, balance);
//        }
//        else if (choice == 4) {
//            cout << "Current Balance: " << balance << endl;
//        }
//        else if (choice == 6) {
//            ifstream inFile4("customers.dat", ios::binary);
//            Customer temp3;
//
//            while (inFile4.read((char*)&temp3, sizeof(temp3))) {
//                if (strcmp(accInput, temp3.accNumber) == 0) {
//                    viewDetails(temp3);
//                    break;
//                }
//            }
//
//            inFile4.close();
//        }
//        else if (choice == 7) {
//            transferMoney(accInput, balance);
//        }
//        else if (choice == 8) {
//            deleteAccount(accInput);
//            break;
//        }
//        else if (choice != 5) {
//            cout << "Invalid option please try again.\n";
//        }
//
//    } while (choice != 5);
//
//    cout << "Thank you for using the Banking System\n";
//
//
//    system("pause");
//    return 0;
//}




#include <iostream>
#include <fstream>
#include <cstring>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <string>

#include "Authen.h"
#include "Teller.h"
#include "Customer.h"
#include "Branch.h"
#include "Transaction.h"

using namespace std;

// ========== GLOBAL VARIABLES ==========
int accCounter = 1;

// ========== FUNCTION PROTOTYPES ==========
void viewDetails(Customer c);
void applyInterest(double& balance, char accType[]);
void updateCustomerBalance(char accNum[], double newBalance);
void deposit(double& balance, char accNum[]);
void withdraw(double& balance, char accNum[]);
void deleteAccount(char accNum[]);
void transferMoney(char senderAcc[], double& senderBalance);
void changePIN(char accNum[], char currentPin[]);
void searchCustomer();
void saveTransaction(char accNum[], char type[], double amount, double newBalance);
void viewStatement(char accNum[]);
void initBranches();
void viewAllBranches();
void updateBranchStats(char branchCode[], double newBalance, bool isNewCustomer);
void dailyTransactionReport();
void customerSummaryReport();
void branchPerformanceReport();
void exportToCSV();
void backupData();

// ========== BRANCH FUNCTIONS ==========
void initBranches() {
    Branch branches[3];

    strcpy_s(branches[0].branchCode, "B01");
    strcpy_s(branches[0].branchName, "Sandton Main");
    strcpy_s(branches[0].city, "Johannesburg");
    branches[0].totalCustomers = 0;
    branches[0].totalBalance = 0;

    strcpy_s(branches[1].branchCode, "B02");
    strcpy_s(branches[1].branchName, "Cape Town");
    strcpy_s(branches[1].city, "Cape Town");
    branches[1].totalCustomers = 0;
    branches[1].totalBalance = 0;

    strcpy_s(branches[2].branchCode, "B03");
    strcpy_s(branches[2].branchName, "Durban Central");
    strcpy_s(branches[2].city, "Durban");
    branches[2].totalCustomers = 0;
    branches[2].totalBalance = 0;

    ofstream outFile("branches.dat", ios::binary);
    for (int i = 0; i < 3; i++) {
        outFile.write((char*)&branches[i], sizeof(Branch));
    }
    outFile.close();
}

void viewAllBranches() {
    ifstream inFile("branches.dat", ios::binary);
    if (!inFile) {
        initBranches();
        inFile.open("branches.dat", ios::binary);
    }

    Branch b;
    cout << "\n========== ALL BRANCHES ==========\n";
    cout << "Code\tName\t\t\tCity\n";
    cout << "----------------------------------------\n";
    while (inFile.read((char*)&b, sizeof(b))) {
        cout << b.branchCode << "\t" << b.branchName << "\t\t" << b.city << endl;
    }
    inFile.close();
}

void updateBranchStats(char branchCode[], double newBalance, bool isNewCustomer) {
    ifstream inFile("branches.dat", ios::binary);
    ofstream tempFile("temp_branch.dat", ios::binary);

    Branch b;
    while (inFile.read((char*)&b, sizeof(b))) {
        if (strcmp(branchCode, b.branchCode) == 0) {
            if (isNewCustomer) {
                b.totalCustomers++;
            }
            b.totalBalance += newBalance;
        }
        tempFile.write((char*)&b, sizeof(b));
    }

    inFile.close();
    tempFile.close();

    remove("branches.dat");
    rename("temp_branch.dat", "branches.dat");
}

// ========== REPORT FUNCTIONS ==========
void dailyTransactionReport() {
    ifstream inFile("transactions.dat", ios::binary);

    if (!inFile) {
        cout << "No transactions found.\n";
        return;
    }

    Transaction t;
    double totalDeposit = 0, totalWithdraw = 0, totalTransfer = 0;
    int count = 0;

    cout << "\n========== DAILY TRANSACTION REPORT ==========\n";
    cout << "Date\t\t\tType\t\tAmount\t\tAccount\n";
    cout << "--------------------------------------------------------\n";

    while (inFile.read((char*)&t, sizeof(t))) {
        cout << t.date << "\t" << t.type << "\t\tR" << t.amount << "\t\t" << t.accNumber << endl;

        if (strcmp(t.type, "Deposit") == 0) totalDeposit += t.amount;
        else if (strcmp(t.type, "Withdraw") == 0) totalWithdraw += t.amount;
        else if (strcmp(t.type, "Transfer Out") == 0) totalTransfer += t.amount;

        count++;
    }

    inFile.close();

    cout << "\n========== SUMMARY ==========\n";
    cout << "Total Transactions: " << count << endl;
    cout << "Total Deposits: R" << totalDeposit << endl;
    cout << "Total Withdrawals: R" << totalWithdraw << endl;
    cout << "Total Transfers: R" << totalTransfer << endl;
    cout << "=============================\n";
}

void customerSummaryReport() {
    ifstream inFile("customers.dat", ios::binary);

    if (!inFile) {
        cout << "No customers found.\n";
        return;
    }

    Customer c;
    double totalBalance = 0;
    int count = 0;

    cout << "\n========== CUSTOMER ACCOUNT SUMMARY ==========\n";
    cout << "Account Number\t\tName\t\tType\t\tBalance\n";
    cout << "--------------------------------------------------------\n";

    while (inFile.read((char*)&c, sizeof(c))) {
        cout << c.accNumber << "\t" << c.name << "\t\t" << c.accType << "\t\tR" << c.balance << endl;
        totalBalance += c.balance;
        count++;
    }

    inFile.close();

    cout << "\nTotal Customers: " << count << endl;
    cout << "Total Balance: R" << totalBalance << endl;
    cout << "Average Balance: R" << (count > 0 ? totalBalance / count : 0) << endl;
    cout << "================================================\n";
}

void branchPerformanceReport() {
    ifstream branchFile("branches.dat", ios::binary);

    if (!branchFile) {
        initBranches();
        branchFile.open("branches.dat", ios::binary);
    }

    Branch b;
    cout << "\n========== BRANCH PERFORMANCE REPORT ==========\n";
    cout << "Branch Code\tName\t\tCustomers\tTotal Balance\n";
    cout << "--------------------------------------------------------\n";

    while (branchFile.read((char*)&b, sizeof(b))) {
        cout << b.branchCode << "\t\t" << b.branchName << "\t" << b.totalCustomers << "\t\tR" << b.totalBalance << endl;
    }

    branchFile.close();
    cout << "================================================\n";
}

void exportToCSV() {
    ifstream inFile("customers.dat", ios::binary);
    ofstream outFile("customers_export.csv");

    if (!inFile) {
        cout << "No customer data to export.\n";
        return;
    }

    outFile << "Account Number,Name,ID Number,Phone,Email,Address,DOB,Account Type,Balance,Branch Code\n";

    Customer c;
    while (inFile.read((char*)&c, sizeof(c))) {
        outFile << c.accNumber << "," << c.name << "," << c.idNumber << ","
            << c.phone << "," << c.email << "," << c.address << ","
            << c.dob << "," << c.accType << "," << c.balance << "," << c.branchCode << "\n";
    }

    inFile.close();
    outFile.close();

    cout << "Data exported to customers_export.csv successfully!\n";
}

// ========== CORE FUNCTIONS ==========
void viewDetails(Customer c) {
    cout << "\n========== CUSTOMER DETAILS ==========\n";
    cout << "Name: " << c.name << endl;
    cout << "Account Number: " << c.accNumber << endl;
    cout << "ID Number: " << c.idNumber << endl;
    cout << "Phone: " << c.phone << endl;
    cout << "Email: " << c.email << endl;
    cout << "Address: " << c.address << endl;
    cout << "Date of Birth: " << c.dob << endl;
    cout << "Account Type: " << c.accType << endl;
    cout << "Balance: R" << c.balance << endl;
    cout << "Branch Code: " << c.branchCode << endl;
    cout << "======================================\n";
}

void applyInterest(double& balance, char accType[]) {
    double rate = 0;

    if (strcmp(accType, "Savings") == 0 || strcmp(accType, "savings") == 0) {
        rate = 0.05;
    }
    else if (strcmp(accType, "Cheque") == 0 || strcmp(accType, "cheque") == 0) {
        rate = 0.02;
    }
    else if (strcmp(accType, "Fixed") == 0 || strcmp(accType, "fixed") == 0) {
        rate = 0.08;
    }
    else if (strcmp(accType, "Student") == 0 || strcmp(accType, "student") == 0) {
        rate = 0.02;
    }
    else {
        cout << "No interest for this account type\n";
        return;
    }

    double interest = balance * rate;
    balance += interest;
    cout << "Interest added: R" << interest << " at " << (rate * 100) << "%\n";
    cout << "New balance: R" << balance << endl;
}

void updateCustomerBalance(char accNum[], double newBalance) {
    ifstream inFile("customers.dat", ios::binary);
    ofstream tempFile("temp.dat", ios::binary);

    Customer temp;

    while (inFile.read((char*)&temp, sizeof(temp))) {
        if (strcmp(accNum, temp.accNumber) == 0) {
            temp.balance = newBalance;
        }
        tempFile.write((char*)&temp, sizeof(temp));
    }

    inFile.close();
    tempFile.close();

    remove("customers.dat");
    rename("temp.dat", "customers.dat");
}

void deposit(double& balance, char accNum[]) {
    double amount;
    cout << "Enter amount to deposit: R";
    cin >> amount;

    if (amount <= 0) {
        cout << "Invalid amount!\n";
        return;
    }

    balance += amount;
    updateCustomerBalance(accNum, balance);

    // Create a local char array for the transaction type
    char transType[20] = "Deposit";
    saveTransaction(accNum, transType, amount, balance);

    cout << "Deposit successful! New balance: R" << balance << endl;
}

void withdraw(double& balance, char accNum[]) {
    double amount;
    cout << "Enter amount to withdraw: R";
    cin >> amount;

    if (amount <= 0) {
        cout << "Invalid amount!\n";
        return;
    }

    if (amount > balance) {
        cout << "Insufficient funds! Balance: R" << balance << endl;
    }
    else {
        balance -= amount;
        updateCustomerBalance(accNum, balance);

        // Create a local char array for the transaction type
        char transType[20] = "Withdraw";
        saveTransaction(accNum, transType, amount, balance);

        cout << "Withdraw successful! New balance: R" << balance << endl;
    }
}

void deleteAccount(char accNum[]) {
    ifstream inFile("customers.dat", ios::binary);
    ofstream tempFile("temp.dat", ios::binary);

    Customer temp;
    bool found = false;

    while (inFile.read((char*)&temp, sizeof(temp))) {
        if (strcmp(accNum, temp.accNumber) == 0) {
            found = true;
            continue;
        }
        tempFile.write((char*)&temp, sizeof(temp));
    }

    inFile.close();
    tempFile.close();

    if (found) {
        remove("customers.dat");
        rename("temp.dat", "customers.dat");
        cout << "Account deleted successfully!\n";
    }
    else {
        remove("temp.dat");
        cout << "Account not found!\n";
    }
}

void transferMoney(char senderAcc[], double& senderBalance) {
    char receiverAcc[20];
    double amount;

    cout << "Enter receiver account number: ";
    cin >> receiverAcc;

    cout << "Enter amount to transfer: R";
    cin >> amount;

    if (amount <= 0) {
        cout << "Invalid amount!\n";
        return;
    }

    if (amount > senderBalance) {
        cout << "Insufficient funds! Balance: R" << senderBalance << endl;
        return;
    }

    ifstream inFile("customers.dat", ios::binary);
    ofstream tempFile("temp.dat", ios::binary);

    Customer temp;
    bool receiverFound = false;
    double receiverNewBalance = 0;

    while (inFile.read((char*)&temp, sizeof(temp))) {
        if (strcmp(senderAcc, temp.accNumber) == 0) {
            temp.balance -= amount;
            senderBalance = temp.balance;
        }
        else if (strcmp(receiverAcc, temp.accNumber) == 0) {
            temp.balance += amount;
            receiverNewBalance = temp.balance;
            receiverFound = true;
        }
        tempFile.write((char*)&temp, sizeof(temp));
    }

    inFile.close();
    tempFile.close();

    if (!receiverFound) {
        cout << "Receiver account not found!\n";
        remove("temp.dat");
        return;
    }

    remove("customers.dat");
    rename("temp.dat", "customers.dat");

    // Create local char arrays for the transaction types
    char transType1[20] = "Transfer Out";
    char transType2[20] = "Transfer In";
    saveTransaction(senderAcc, transType1, amount, senderBalance);
    saveTransaction(receiverAcc, transType2, amount, receiverNewBalance);

    cout << "Transfer successful! R" << amount << " sent\n";
    cout << "Your new balance: R" << senderBalance << endl;
}

void changePIN(char accNum[], char currentPin[]) {
    char oldPin[10], newPin1[10], newPin2[10];
    char encryptedOld[10], encryptedNew[10];

    cout << "Enter current PIN: ";
    cin >> oldPin;

    strcpy_s(encryptedOld, oldPin);
    encrypt(encryptedOld);

    if (strcmp(encryptedOld, currentPin) != 0) {
        cout << "Incorrect PIN!\n";
        return;
    }

    cout << "Enter new PIN (5 digits): ";
    cin >> newPin1;

    if (strlen(newPin1) != 5) {
        cout << "PIN must be exactly 5 digits!\n";
        return;
    }

    cout << "Confirm new PIN: ";
    cin >> newPin2;

    if (strcmp(newPin1, newPin2) != 0) {
        cout << "PINs do not match!\n";
        return;
    }

    strcpy_s(encryptedNew, newPin1);
    encrypt(encryptedNew);

    ifstream inFile("customers.dat", ios::binary);
    ofstream tempFile("temp.dat", ios::binary);

    Customer temp;
    while (inFile.read((char*)&temp, sizeof(temp))) {
        if (strcmp(accNum, temp.accNumber) == 0) {
            strcpy_s(temp.pin, encryptedNew);
        }
        tempFile.write((char*)&temp, sizeof(temp));
    }

    inFile.close();
    tempFile.close();

    remove("customers.dat");
    rename("temp.dat", "customers.dat");

    cout << "PIN changed successfully!\n";
}

void searchCustomer() {
    int searchChoice;
    char searchTerm[50];
    bool found = false;

    cout << "\n========== SEARCH CUSTOMER ==========\n";
    cout << "1. Search by Account Number\n";
    cout << "2. Search by Name\n";
    cout << "Enter choice: ";
    cin >> searchChoice;

    cout << "Enter search term: ";
    cin >> searchTerm;

    ifstream inFile("customers.dat", ios::binary);
    Customer c;

    cout << "\n========== SEARCH RESULTS ==========\n";

    while (inFile.read((char*)&c, sizeof(c))) {
        if (searchChoice == 1 && strcmp(searchTerm, c.accNumber) == 0) {
            viewDetails(c);
            found = true;
            break;
        }
        else if (searchChoice == 2 && strstr(c.name, searchTerm) != nullptr) {
            cout << "Account: " << c.accNumber << " | Name: " << c.name << " | Balance: R" << c.balance << endl;
            found = true;
        }
    }

    inFile.close();

    if (!found) {
        cout << "No customer found.\n";
    }
}

// ========== MAIN FUNCTION ==========
int main() {
    cout << "\n========================================\n";
    cout << "   MULTI-BRANCH BANKING MANAGEMENT SYSTEM   \n";
    cout << "========================================\n";

    // Initialize branches if needed
    ifstream testBranch("branches.dat");
    if (!testBranch) {
        initBranches();
    }
    testBranch.close();

    // ========== TELLER LOGIN ==========
    Teller t;

    // Create default teller
    char defaultPass[20] = "1234";
    encrypt(defaultPass);

    strcpy_s(t.tellerID, "T001");
    strcpy_s(t.fullName, "John Smith");
    strcpy_s(t.password, defaultPass);
    strcpy_s(t.branchCode, "B01");

    ofstream outFile1("tellers.dat", ios::binary);
    outFile1.write((char*)&t, sizeof(t));
    outFile1.close();

    int attempts = 0;
    bool tellerLoggedIn = false;

    while (attempts < 3 && !tellerLoggedIn) {
        cout << "\n========== TELLER LOGIN ==========\n";

        char inputID[10], inputPass[20];

        cout << "Enter Teller ID: ";
        cin >> inputID;

        cout << "Enter Password: ";
        cin >> inputPass;

        encrypt(inputPass);

        ifstream inFile("tellers.dat", ios::binary);

        while (inFile.read((char*)&t, sizeof(t))) {
            if (strcmp(inputID, t.tellerID) == 0 && strcmp(inputPass, t.password) == 0) {
                tellerLoggedIn = true;
                break;
            }
        }

        inFile.close();

        if (!tellerLoggedIn) {
            cout << "Login Failed! Attempts left: " << (2 - attempts) << endl;
            attempts++;
        }
    }

    if (!tellerLoggedIn) {
        cout << "\nToo many failed attempts! Account locked.\n";
        system("pause");
        return 0;
    }

    cout << "\nLogin Successful! Welcome " << t.fullName << endl;
    cout << "Branch Code: " << t.branchCode << endl;

    // ========== CUSTOMER REGISTRATION ==========
    Customer c;

    char name[50], id[20], phone[15], email[50], address[100];
    char dob[15], accType[20], branch[10];
    double balance;

    cout << "\n========== NEW CUSTOMER REGISTRATION ==========\n";

    cout << "Enter Full Name: ";
    cin.ignore();
    cin.getline(name, 50);

    do {
        cout << "Enter ID Number (13 digits): ";
        cin >> id;
        if (!isValidSAID(id)) cout << "Invalid ID! Must be 13 digits.\n";
    } while (!isValidSAID(id));

    do {
        cout << "Enter Phone Number (10 digits): ";
        cin >> phone;
        if (!isValidPhone(phone)) cout << "Invalid phone number!\n";
    } while (!isValidPhone(phone));

    do {
        cout << "Enter Email: ";
        cin >> email;
        if (!isValidEmail(email)) cout << "Invalid email! Must contain @\n";
    } while (!isValidEmail(email));

    cout << "Enter Address: ";
    cin.ignore();
    cin.getline(address, 100);

    cout << "Enter Date of Birth (DD/MM/YYYY): ";
    cin >> dob;

    cout << "Enter Account Type (Savings/Cheque/Fixed/Student): ";
    cin >> accType;

    do {
        cout << "Enter Initial Deposit: R";
        cin >> balance;
        if (!validateMinDeposit(balance, accType)) {
            cout << "Minimum deposit not met!\n";
            if (strcmp(accType, "Savings") == 0) cout << "Savings needs R1000\n";
            else if (strcmp(accType, "Cheque") == 0) cout << "Cheque needs R500\n";
            else if (strcmp(accType, "Fixed") == 0) cout << "Fixed needs R5000\n";
        }
    } while (!validateMinDeposit(balance, accType));

    cout << "Enter Branch Code (B01/B02/B03): ";
    cin >> branch;

    // Generate account number
    char accNum[20];
    sprintf_s(accNum, "ACC-%s-%05d", branch, accCounter++);

    // Generate PIN
    char pin[10];
    generatePin(pin);
    char realPin[10];
    strcpy_s(realPin, pin);
    encrypt(pin);

    // Save customer data
    strcpy_s(c.accNumber, accNum);
    strcpy_s(c.name, name);
    strcpy_s(c.idNumber, id);
    strcpy_s(c.phone, phone);
    strcpy_s(c.email, email);
    strcpy_s(c.address, address);
    strcpy_s(c.dob, dob);
    strcpy_s(c.accType, accType);
    c.balance = balance;
    strcpy_s(c.branchCode, branch);
    strcpy_s(c.pin, pin);

    ofstream outFile2("customers.dat", ios::binary | ios::app);
    outFile2.write((char*)&c, sizeof(c));
    outFile2.close();

    // Update branch stats
    updateBranchStats(branch, balance, true);

    cout << "\n========== REGISTRATION SUCCESSFUL ==========\n";
    cout << "Account Number: " << accNum << endl;
    cout << "PIN: " << realPin << " (SAVE THIS!)\n";
    cout << "Account Type: " << accType << endl;
    cout << "Balance: R" << balance << endl;
    cout << "==============================================\n";

    // ========== CUSTOMER LOGIN ==========
    cout << "\n========== CUSTOMER LOGIN ==========\n";

    int attempts2 = 0;
    bool customerLoggedIn = false;
    char accInput[20];
    char pinInput[10];
    char loadedPin[10];
    char loadedType[20];
    double customerBalance;

    while (attempts2 < 3 && !customerLoggedIn) {
        cout << "Enter Account Number: ";
        cin >> accInput;

        cout << "Enter PIN: ";
        cin >> pinInput;

        encrypt(pinInput);

        ifstream inFile2("customers.dat", ios::binary);
        Customer temp;

        while (inFile2.read((char*)&temp, sizeof(temp))) {
            if (strcmp(accInput, temp.accNumber) == 0 && strcmp(pinInput, temp.pin) == 0) {
                customerLoggedIn = true;
                customerBalance = temp.balance;
                strcpy_s(loadedType, temp.accType);
                strcpy_s(loadedPin, temp.pin);
                break;
            }
        }

        inFile2.close();

        if (!customerLoggedIn) {
            cout << "Login Failed! Attempts left: " << (2 - attempts2) << endl;
            attempts2++;
        }
    }

    if (!customerLoggedIn) {
        cout << "\nToo many failed attempts! Account locked.\n";
        system("pause");
        return 0;
    }

    cout << "\nLogin Successful! Welcome back.\n";

    // ========== TRANSACTION MENU ==========
    int choice;

    do {
        cout << "\n========== TRANSACTION MENU ==========\n";
        cout << "1. Deposit\n";
        cout << "2. Withdraw\n";
        cout << "3. Apply Interest\n";
        cout << "4. View Balance\n";
        cout << "5. View Account Details\n";
        cout << "6. Transfer Money\n";
        cout << "7. View Account Statement\n";
        cout << "8. Change PIN\n";
        cout << "9. Delete Account\n";
        cout << "10. Search Customer\n";
        cout << "11. Daily Transaction Report\n";
        cout << "12. Customer Summary Report\n";
        cout << "13. Branch Performance Report\n";
        cout << "14. View All Branches\n";
        cout << "15. Export to CSV\n";
        cout << "16. Backup Data\n";
        cout << "17. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            deposit(customerBalance, accInput);
            break;
        case 2:
            withdraw(customerBalance, accInput);
            break;
        case 3: {
            applyInterest(customerBalance, loadedType);
            updateCustomerBalance(accInput, customerBalance);
            char transType[20] = "Interest Applied";
            saveTransaction(accInput, transType, 0, customerBalance);
            break;
        }
        case 4:
            cout << "\nCurrent Balance: R" << customerBalance << endl;
            break;
        case 5: {
            ifstream inFile4("customers.dat", ios::binary);
            Customer temp3;
            while (inFile4.read((char*)&temp3, sizeof(temp3))) {
                if (strcmp(accInput, temp3.accNumber) == 0) {
                    viewDetails(temp3);
                    break;
                }
            }
            inFile4.close();
            break;
        }
        case 6:
            transferMoney(accInput, customerBalance);
            break;
        case 7:
            viewStatement(accInput);
            break;
        case 8:
            changePIN(accInput, loadedPin);
            break;
        case 9:
            deleteAccount(accInput);
            cout << "\nExiting system...\n";
            system("pause");
            return 0;
        case 10:
            searchCustomer();
            break;
        case 11:
            dailyTransactionReport();
            break;
        case 12:
            customerSummaryReport();
            break;
        case 13:
            branchPerformanceReport();
            break;
        case 14:
            viewAllBranches();
            break;
        case 15:
            exportToCSV();
            break;
        case 16:
            backupData();
            break;
        case 17:
            cout << "\nThank you for using the Banking System!\n";
            break;
        default:
            cout << "Invalid option!\n";
        }

    } while (choice != 17);

    system("pause");
    return 0;
}
