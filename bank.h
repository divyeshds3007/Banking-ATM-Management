
#ifndef BANK_H
#define BANK_H

#include <stdio.h>
#include <string.h>

#define MAX_ACCOUNTS 100
#define MAX_TRANSACTIONS 500

// Customer identification details
union CustomerID {
    char panReference[20];
    char otherID[20];
};

// Customer structure
struct Customer {
    char name[50];
    int age;
    union CustomerID id;
    int idType;
};

// Bank account structure
struct BankAccount {
    int accountNumber;
    struct Customer customer;
    double balance;
};

// Transaction structure
struct Transaction {
    int transactionID;
    int accountNumber;
    char type[20];
    double amount;
};

// Shared account data
extern struct BankAccount accounts[MAX_ACCOUNTS];
extern int accountCount;

// Shared bank setting
extern double minimumBalance;
// Account management functions
void createAccount(void);
void searchAccount(void);
void displayAccount(void);
void updateAccount(void);
void loadAccounts(void);
void saveAccounts(void);

// Deposit and withdrawal functions
void deposit(void);
void withdraw(void);
void validateBalance(void);
void updateBalance(int number, double amount);
int searchAccountByNumber(int number);

// Transfer and balance functions
void transferMoney(void);
void checkBalance(void);
void validateAccount(void);
void calculateTransfer(void);

// Transaction history functions
void recordTransaction(int accountNumber, const char type[], double amount);
void viewTransactions(void);
void searchTransaction(void);
void displayTransactionReport(void);

#endif
