#ifndef BRANCH_H
#define BRANCH_H

#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdio>
using namespace std;

struct Branch {
    char branchCode[10];
    char branchName[50];
    char city[30];
    int totalCustomers;
    double totalBalance;

    void setData(char code[], char name[], char c[]) {
        strcpy_s(branchCode, code);
        strcpy_s(branchName, name);
        strcpy_s(city, c);
        totalCustomers = 0;
        totalBalance = 0;
    }
};

// Forward declaration of function that needs Customer
// We'll handle this in main.cpp instead

#endif