#pragma once
#ifndef TELLER_H
#define TELLER_H

#include <cstring>
using namespace std;

struct Teller {
    char tellerID[10];
    char fullName[50];
    char password[20];
    char branchCode[10];

    void setData(char id[], char name[], char pass[], char branch[]) {
        strcpy_s(tellerID, id);
        strcpy_s(fullName, name);
        strcpy_s(password, pass);
        strcpy_s(branchCode, branch);
    }
};

#endif