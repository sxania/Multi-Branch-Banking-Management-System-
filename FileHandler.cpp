#include "FileHandler.h"
#include <fstream>

void saveTeller(Teller t) {
    ofstream outFile("tellers.dat", ios::binary | ios::app);
    outFile.write((char*)&t, sizeof(t));
    outFile.close();
}

void saveCustomer(Customer c) {
    ofstream outFile("customers.dat", ios::binary | ios::app);
    outFile.write((char*)&c, sizeof(c));
    outFile.close();
}