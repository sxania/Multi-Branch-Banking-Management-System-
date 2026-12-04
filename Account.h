//#pragma once
//#include <iostream>
//using namespace std;
//
//class Account {
//protected:
//    double balance;
//
//public:
//    Account(double b = 0) {
//        balance = b;
//    }
//
//    virtual void displayType() {
//        cout << "General Account\n";
//    }
//
//    double getBalance() {
//        return balance;
//    }
//};
//
//
//
//class Savings : public Account {
//public:
//    Savings(double b) : Account(b) {}
//
//    void displayType() {
//        cout << "Savings Account\n";
//    }
//};
//
//class Cheque : public Account {
//public:
//    Cheque(double b) : Account(b) {}
//
//    void displayType() {
//        cout << "Cheque Account\n";
//    }
//};
//
//class FixedDeposit : public Account {
//public:
//    FixedDeposit(double b) : Account(b) {}
//
//    void displayType() {
//        cout << "Fixed Deposit Account\n";
//    }
//};
//
//class Student : public Account {
//public:
//    Student(double b) : Account(b) {}
//
//    void displayType() {
//        cout << "Student Account\n";
//    }
//};

#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <iostream>
#include <cstring>
using namespace std;

class Account {
protected:
    double balance;
    double minBalance;
    double interestRate;
public:
    Account(double bal = 0) {
        balance = bal;
        minBalance = 0;
        interestRate = 0;
    }

    virtual void displayType() = 0;

    double getBalance() { return balance; }
    void setBalance(double bal) { balance = bal; }
    double getMinBalance() { return minBalance; }
    double getInterestRate() { return interestRate; }

    virtual ~Account() {}
};

class Savings : public Account {
public:
    Savings(double bal) : Account(bal) {
        minBalance = 1000;
        interestRate = 0.05;
    }
    void displayType() { cout << "Savings Account (5% interest, Min R1000)\n"; }
};

class Cheque : public Account {
public:
    Cheque(double bal) : Account(bal) {
        minBalance = 500;
        interestRate = 0.02;
    }
    void displayType() { cout << "Cheque Account (2% interest, Min R500)\n"; }
};

class FixedDeposit : public Account {
public:
    FixedDeposit(double bal) : Account(bal) {
        minBalance = 5000;
        interestRate = 0.08;
    }
    void displayType() { cout << "Fixed Deposit Account (8% interest, Min R5000)\n"; }
};

class StudentAccount : public Account {
public:
    StudentAccount(double bal) : Account(bal) {
        minBalance = 0;
        interestRate = 0.02;
    }
    void displayType() { cout << "Student Account (2% interest, No minimum)\n"; }
};

#endif