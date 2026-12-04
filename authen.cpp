#include "Authen.h"
#include <cstdlib>
#include <ctime>
#include <cstdio>
#include <cstring>
#include <cctype>

static bool seeded = false;

void encrypt(char* str) {
    char key = 0x5A;
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = str[i] ^ key;
    }
}

void generatePin(char* pin) {
    if (!seeded) {
        srand((unsigned int)time(0));
        seeded = true;
    }

    int num = rand() % 90000 + 10000;
    sprintf_s(pin, 10, "%d", num);
}

bool isValidSAID(char id[]) {
    if (strlen(id) != 13) return false;
    for (int i = 0; i < 13; i++) {
        if (!isdigit((unsigned char)id[i])) return false;
    }
    return true;
}

bool isValidPhone(char phone[]) {
    if (strlen(phone) != 10) return false;
    for (int i = 0; i < 10; i++) {
        if (!isdigit((unsigned char)phone[i])) return false;
    }
    return true;
}

bool isValidEmail(char email[]) {
    bool hasAt = false;
    bool hasDot = false;
    for (int i = 0; email[i] != '\0'; i++) {
        if (email[i] == '@') hasAt = true;
        if (hasAt && email[i] == '.') hasDot = true;
    }
    return hasAt && hasDot;
}

bool validateMinDeposit(double amount, char accType[]) {
    if (strcmp(accType, "Savings") == 0 || strcmp(accType, "savings") == 0) {
        return amount >= 1000;
    }
    else if (strcmp(accType, "Cheque") == 0 || strcmp(accType, "cheque") == 0) {
        return amount >= 500;
    }
    else if (strcmp(accType, "Fixed") == 0 || strcmp(accType, "fixed") == 0) {
        return amount >= 5000;
    }
    else if (strcmp(accType, "Student") == 0 || strcmp(accType, "student") == 0) {
        return amount >= 0;
    }
    return false;
}
