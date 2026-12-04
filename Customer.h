//#pragma once
//#include <iostream>
//using namespace std;
//
//class Customer {
//public:
//    char accNumber[20];
//    char name[50];
//    char id[20];
//    char phone[15];
//    char email[50];
//    char address[100];
//    char dob[15];
//    char accType[20];
//    double balance;
//    char branch[10];
//    char pin[10];
//
//    void setData(
//        const char acc[],
//        const char nm[],
//        const char id[],
//        const char ph[],
//        const char em[],
//        const char addr[],
//        const char db[],
//        const char type[],
//        double bal,
//        const char br[],
//        const char p[]
//    );
//};

#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <cstring>
using namespace std;

struct Customer {
    char accNumber[20];
    char name[50];
    char idNumber[20];
    char phone[15];
    char email[50];
    char address[100];
    char dob[15];
    char accType[20];
    double balance;
    char branchCode[10];
    char pin[10];

    void setData(char accNum[], char n[], char id[], char ph[], char em[],
        char addr[], char db[], char type[], double bal, char branch[], char p[]) {
        strcpy_s(accNumber, accNum);
        strcpy_s(name, n);
        strcpy_s(idNumber, id);
        strcpy_s(phone, ph);
        strcpy_s(email, em);
        strcpy_s(address, addr);
        strcpy_s(dob, db);
        strcpy_s(accType, type);
        balance = bal;
        strcpy_s(branchCode, branch);
        strcpy_s(pin, p);
    }
};

#endif