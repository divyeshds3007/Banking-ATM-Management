
#include <stdio.h>
#include "bank.h"

int main()
{
    int choice;

    do
    {
        printf("\n====================================\n");
        printf(" BANKING AND ATM TRANSACTION SYSTEM\n");
        printf("====================================\n");

        printf("1. Create Account\n");
        printf("2. Deposit Money\n");
        printf("3. Withdraw Money\n");
        printf("4. Transfer Money\n");
        printf("5. Check Balance\n");
        printf("6. View Transaction History\n");
        printf("7. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                createAccount();
                break;

            case 2:
                deposit();
                break;

            case 3:
                withdraw();
                break;

            case 4:
                transferMoney();
                break;

            case 5:
                checkBalance();
                break;

            case 6:
                viewTransactions();
                break;

            case 7:
                printf("\nThank you for using our banking system!\n");
                break;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }

    } while(choice != 7);

    return 0;
}
