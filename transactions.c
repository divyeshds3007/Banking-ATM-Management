#include <stdio.h>
#include "bank.h"

// Deposit money
void deposit(void)
{
    int number, i;
    double amount;

    printf("\nEnter account number: ");
    scanf("%d", &number);

    for (i = 0; i < accountCount; i++)
    {
        if (accounts[i].accountNumber == number)
            break;
    }

    if (i == accountCount)
    {
        printf("Account not found.\n");
        return;
    }

    printf("Enter deposit amount: Rs. ");
    scanf("%lf", &amount);

    if (amount <= 0)
    {
        printf("Enter a valid deposit amount.\n");
        return;
    }

    updateBalance(number, amount);

    recordTransaction(number, "Deposit", amount);

    printf("\nDeposit successful!\n");
    printf("Updated Balance: Rs. %.2f\n",
           accounts[i].balance);
}

// Withdraw money
void withdraw(void)
{
    int number, i;
    double amount;

    printf("\nEnter account number: ");
    scanf("%d", &number);

    for (i = 0; i < accountCount; i++)
    {
        if (accounts[i].accountNumber == number)
            break;
    }

    if (i == accountCount)
    {
        printf("Account not found.\n");
        return;
    }

    printf("Enter withdrawal amount: Rs. ");
    scanf("%lf", &amount);

    if (amount <= 0)
    {
        printf("Enter a valid withdrawal amount.\n");
        return;
    }

    if (accounts[i].balance - amount < minimumBalance)
    {
        printf("Insufficient balance or minimum balance restriction.\n");
        return;
    }

    updateBalance(number, -amount);

    recordTransaction(number, "Withdrawal", amount);

    printf("\nWithdrawal successful!\n");
    printf("Remaining Balance: Rs. %.2f\n",
           accounts[i].balance);
}

// Validate available balance
void validateBalance(void)
{
    int number, i;

    printf("Enter account number: ");
    scanf("%d", &number);

    for (i = 0; i < accountCount; i++)
    {
        if (accounts[i].accountNumber == number)
            break;
    }

    if (i == accountCount)
    {
        printf("Account not found.\n");
        return;
    }

    if (accounts[i].balance >= minimumBalance)
        printf("Account balance is valid.\n");
    else
        printf("Balance is below the minimum requirement.\n");
}

// Update account balance
void updateBalance(int number, double amount)
{
    int i;

    for (i = 0; i < accountCount; i++)
    {
        if (accounts[i].accountNumber == number)
        {
            accounts[i].balance += amount;
            saveAccounts();
            return;
        }
    }

    printf("Account not found.\n");
}
