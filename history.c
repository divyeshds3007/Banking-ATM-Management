#include <stdio.h>
#include "bank.h"

#define HISTORY_FILE "transactions.txt"

static int transactionCount = 0;

// Record a new transaction
void recordTransaction(int accountNumber, const char type[], double amount)
{
    FILE *fp;
    struct Transaction t;

    transactionCount++;

    t.transactionID = transactionCount;
    t.accountNumber = accountNumber;
    snprintf(t.type, sizeof(t.type), "%s", type);
    t.amount = amount;

    fp = fopen(HISTORY_FILE, "a");

    if (fp == NULL)
    {
        printf("Unable to open transaction file.\n");
        return;
    }

    fprintf(fp, "%d|%d|%s|%.2f\n",
            t.transactionID,
            t.accountNumber,
            t.type,
            t.amount);

    fclose(fp);

    printf("Transaction recorded successfully.\n");
}

// Display all transactions
void viewTransactions(void)
{
    FILE *fp;
    struct Transaction t;
    char type[20];

    fp = fopen(HISTORY_FILE, "r");

    if (fp == NULL)
    {
        printf("No transaction history available.\n");
        return;
    }

    printf("\n========== TRANSACTION HISTORY ==========\n");
    printf("ID\tAccount\t\tType\t\tAmount\n");
    printf("-----------------------------------------\n");

    while (fscanf(fp, "%d|%d|%19[^|]|%lf",
                  &t.transactionID,
                  &t.accountNumber,
                  type,
                  &t.amount) == 4)
    {
        printf("%d\t%d\t\t%s\t\tRs. %.2f\n",
               t.transactionID,
               t.accountNumber,
               type,
               t.amount);
    }

    fclose(fp);
}

// Search transactions using account number
void searchTransaction(void)
{
    FILE *fp;
    struct Transaction t;
    char type[20];
    int number;
    int found = 0;

    printf("Enter account number to search: ");
    scanf("%d", &number);

    fp = fopen(HISTORY_FILE, "r");

    if (fp == NULL)
    {
        printf("No transaction records found.\n");
        return;
    }

    printf("\nTransactions for Account %d:\n", number);

    while (fscanf(fp, "%d|%d|%19[^|]|%lf",
                  &t.transactionID,
                  &t.accountNumber,
                  type,
                  &t.amount) == 4)
    {
        if (t.accountNumber == number)
        {
            printf("Transaction ID: %d\n", t.transactionID);
            printf("Type: %s\n", type);
            printf("Amount: Rs. %.2f\n\n", t.amount);
            found = 1;
        }
    }

    if (!found)
        printf("No transactions found for this account.\n");

    fclose(fp);
}

// Display transaction report
void displayTransactionReport(void)
{
    FILE *fp;
    struct Transaction t;
    char type[20];
    int total = 0;
    double totalAmount = 0;

    fp = fopen(HISTORY_FILE, "r");

    if (fp == NULL)
    {
        printf("No transaction records available.\n");
        return;
    }

    while (fscanf(fp, "%d|%d|%19[^|]|%lf",
                  &t.transactionID,
                  &t.accountNumber,
                  type,
                  &t.amount) == 4)
    {
        total++;
        totalAmount += t.amount;
    }

    printf("\n========== TRANSACTION REPORT ==========\n");
    printf("Total Transactions: %d\n", total);
    printf("Total Transaction Amount: Rs. %.2f\n",
           totalAmount);

    fclose(fp);
}
