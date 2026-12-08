
#include <stdio.h>
#include "bank.h"

// Find an account using its account number
int findAccount(int number)
{
    int i;

    for (i = 0; i < accountCount; i++)
    {
        if (accounts[i].accountNumber == number)
            return i;
    }

    return -1;
}

// Validate account number
void validateAccount(void)
{
    int number;

    printf("Enter account number: ");
    scanf("%d", &number);

    if (findAccount(number) != -1)
        printf("Account number is valid.\n");
    else
        printf("Account not found.\n");
}

// Calculate transfer amount
void calculateTransfer(void)
{
    printf("Transfer amount will be checked before processing.\n");
}

// Check account balance
void checkBalance(void)
{
    int number;
    int index;

    printf("Enter account number: ");
    scanf("%d", &number);

    index = findAccount(number);

    if (index == -1)
    {
        printf("Account not found.\n");
        return;
    }

    printf("Account Holder: %s\n",
           accounts[index].customer.name);

    printf("Available Balance: Rs. %.2f\n",
           accounts[index].balance);
}

// Transfer money between accounts
void transferMoney(void)
{
    int sender, receiver;
    int senderIndex, receiverIndex;
    double amount;

    printf("\nEnter sender account number: ");
    scanf("%d", &sender);

    senderIndex = findAccount(sender);

    if (senderIndex == -1)
    {
        printf("Sender account not found.\n");
        return;
    }

    printf("Enter receiver account number: ");
    scanf("%d", &receiver);

    receiverIndex = findAccount(receiver);

    if (receiverIndex == -1)
    {
        printf("Receiver account not found.\n");
        return;
    }

    if (sender == receiver)
    {
        printf("Cannot transfer money to the same account.\n");
        return;
    }

    printf("Enter amount to transfer: Rs. ");
    scanf("%lf", &amount);

    if (amount <= 0)
    {
        printf("Enter a valid amount.\n");
        return;
    }

    if (accounts[senderIndex].balance - amount < minimumBalance)
    {
        printf("Insufficient balance or minimum balance restriction.\n");
        return;
    }

    accounts[senderIndex].balance -= amount;
    accounts[receiverIndex].balance += amount;
    saveAccounts();
    recordTransaction(sender, "Transfer Sent", amount);
    recordTransaction(receiver, "Transfer Received", amount);

    printf("\nTransfer successful!\n");
    printf("Transferred Amount: Rs. %.2f\n", amount);
    printf("Remaining Balance: Rs. %.2f\n",
           accounts[senderIndex].balance);
}
