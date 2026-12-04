#ifndef AUTHEN_H
#define AUTHEN_H

void encrypt(char* str);
void generatePin(char* pin);

bool isValidSAID(char id[]);
bool isValidPhone(char phone[]);
bool isValidEmail(char email[]);
bool validateMinDeposit(double amount, char accType[]);

#endif
