#include <stdio.h>
#include <string.h>
#include "bank.h"

// Shared account data
struct BankAccount accounts[MAX_ACCOUNTS];
int accountCount = 0;
double minimumBalance = 500.0;

// Create a new bank account
void createAccount(void)
{
    int number;

    if (accountCount >= MAX_ACCOUNTS)
    {
        printf("Account limit reached.\n");
        return;
    }

    printf("\nEnter account number: ");
    scanf("%d", &number);

    if (searchAccountByNumber(number) != -1)
    {
        printf("Account number already exists.\n");
        return;
    }

    accounts[accountCount].accountNumber = number;

    printf("Enter customer name: ");
    scanf(" %49[^\n]", accounts[accountCount].customer.name);

    printf("Enter customer age: ");
    scanf("%d", &accounts[accountCount].customer.age);

    printf("Enter opening balance: Rs. ");
    scanf("%lf", &accounts[accountCount].balance);

    if (accounts[accountCount].balance < minimumBalance)
    {
        printf("Opening balance must be at least Rs. %.2f\n",
               minimumBalance);
        return;
    }

    printf("Choose ID type (1. PAN Reference  2. Other ID): ");
    scanf("%d", &accounts[accountCount].customer.idType);

    if (accounts[accountCount].customer.idType == 1)
    {
        printf("Enter PAN reference (fictional): ");
        scanf("%19s", accounts[accountCount].customer.id.panReference);
    }
    else
    {
        printf("Enter other ID reference (fictional): ");
        scanf("%19s", accounts[accountCount].customer.id.otherID);
    }

    accountCount++;
    saveAccounts();
    printf("\nAccount created successfully!\n");
}

// Find account index
int searchAccountByNumber(int number)
{
    int i;

    for (i = 0; i < accountCount; i++)
    {
        if (accounts[i].accountNumber == number)
            return i;
    }

    return -1;
}

// Search account
void searchAccount(void)
{
    int number, index;

    printf("Enter account number: ");
    scanf("%d", &number);

    index = searchAccountByNumber(number);

    if (index == -1)
        printf("Account not found.\n");
    else
        printf("Account found: %s\n",
               accounts[index].customer.name);
}

// Display account details
void displayAccount(void)
{
    int number, index;

    printf("Enter account number: ");
    scanf("%d", &number);

    index = searchAccountByNumber(number);

    if (index == -1)
    {
        printf("Account not found.\n");
        return;
    }

    printf("\nAccount Number: %d\n",
           accounts[index].accountNumber);

    printf("Customer Name: %s\n",
           accounts[index].customer.name);

    printf("Age: %d\n",
           accounts[index].customer.age);

    printf("Balance: Rs. %.2f\n",
           accounts[index].balance);
}

// Update account details
void updateAccount(void)
{
    int number, index;

    printf("Enter account number: ");
    scanf("%d", &number);

    index = searchAccountByNumber(number);

    if (index == -1)
    {
        printf("Account not found.\n");
        return;
    }

    printf("Enter updated customer name: ");
    scanf(" %49[^\n]", accounts[index].customer.name);

    printf("Enter updated age: ");
    scanf("%d", &accounts[index].customer.age);
    saveAccounts();
    printf("\nAccount details updated successfully!\n");
}

// Save account details to file
void saveAccounts(void)
{
    FILE *fp;
    int i;

    fp = fopen("accounts.txt", "w");

    if (fp == NULL)
    {
        printf("Unable to save account details.\n");
        return;
    }

    for (i = 0; i < accountCount; i++)
    {
        fprintf(fp, "%d|%s|%d|%.2f|%d|%s\n",
                accounts[i].accountNumber,
                accounts[i].customer.name,
                accounts[i].customer.age,
                accounts[i].balance,
                accounts[i].customer.idType,
                accounts[i].customer.id.panReference);
    }

    fclose(fp);
}

// Load account details from file
void loadAccounts(void)
{
    FILE *fp;

    fp = fopen("accounts.txt", "r");

    if (fp == NULL)
        return;

    accountCount = 0;

    while (accountCount < MAX_ACCOUNTS &&
           fscanf(fp, "%d|%49[^|]|%d|%lf|%d|%19s\n",
                  &accounts[accountCount].accountNumber,
                  accounts[accountCount].customer.name,
                  &accounts[accountCount].customer.age,
                  &accounts[accountCount].balance,
                  &accounts[accountCount].customer.idType,
                  accounts[accountCount].customer.id.panReference) == 6)
    {
        accountCount++;
    }

    fclose(fp);
}

