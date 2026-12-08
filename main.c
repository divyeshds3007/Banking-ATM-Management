
#include <stdio.h>
#include "bank.h"

int main()
{
    int choice;
    loadAccounts();
    do
    {
        printf("\n========================================\n");
        printf("   BANKING AND ATM TRANSACTION SYSTEM\n");
        printf("========================================\n");

        printf("\n--- ACCOUNT MANAGEMENT ---\n");
        printf("1. Create Account\n");
        printf("2. Search Account\n");
        printf("3. Display Account Details\n");
        printf("4. Update Account Details\n");

        printf("\n--- DEPOSIT AND WITHDRAWAL ---\n");
        printf("5. Deposit Money\n");
        printf("6. Withdraw Money\n");

        printf("\n--- MONEY TRANSFER AND BALANCE ---\n");
        printf("7. Transfer Money\n");
        printf("8. Check Account Balance\n");

        printf("\n--- TRANSACTION HISTORY ---\n");
        printf("9. View Transaction History\n");
        printf("10. Search Transaction\n");
        printf("11. Display Transaction Report\n");

        printf("\n12. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                createAccount();
                break;

            case 2:
                searchAccount();
                break;

            case 3:
                displayAccount();
                break;

            case 4:
                updateAccount();
                break;

            case 5:
                deposit();
                break;

            case 6:
                withdraw();
                break;

            case 7:
                transferMoney();
                break;

            case 8:
                checkBalance();
                break;

            case 9:
                viewTransactions();
                break;

            case 10:
                searchTransaction();
                break;

            case 11:
                displayTransactionReport();
                break;

            case 12:
                printf("\nThank you for using our banking system!\n");
                break;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }

    } while(choice != 12);

    return 0;
}
