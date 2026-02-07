#include <stdio.h>


struct Account {
    int accountNumber;
    char name[50];
    float balance;
};


void createAccount();
void deposit();
void withdraw();
void balanceEnquiry();

int main() {
    int choice;

    while (1) {
        printf("\n===== BANK ACCOUNT MANAGEMENT SYSTEM =====\n");
        printf("1. Create Account\n");
        printf("2. Deposit Money\n");
        printf("3. Withdraw Money\n");
        printf("4. Balance Enquiry\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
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
                balanceEnquiry();
                break;
            case 5:
                printf("Thank you for using the bank system.\n");
                return 0;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
}


void createAccount() {
    struct Account acc;
    FILE *fp;

    fp = fopen("bank.dat", "ab");   

    printf("Enter Account Number: ");
    scanf("%d", &acc.accountNumber);

    printf("Enter Name: ");
    scanf("%s", acc.name);

    printf("Enter Initial Balance: ");
    scanf("%f", &acc.balance);

    fwrite(&acc, sizeof(acc), 1, fp);
    fclose(fp);

    printf("Account created successfully.\n");
}


void deposit() {
    struct Account acc;
    FILE *fp;
    int accNo;
    float amount;
    int found = 0;

    fp = fopen("bank.dat", "rb+");

    printf("Enter Account Number: ");
    scanf("%d", &accNo);

    printf("Enter Amount to Deposit: ");
    scanf("%f", &amount);

    while (fread(&acc, sizeof(acc), 1, fp)) {
        if (acc.accountNumber == accNo) {
            acc.balance += amount;
            fseek(fp, -sizeof(acc), SEEK_CUR);
            fwrite(&acc, sizeof(acc), 1, fp);
            found = 1;
            break;
        }
    }

    fclose(fp);

    if (found)
        printf("Amount deposited successfully.\n");
    else
        printf("Account not found.\n");
}


void withdraw() {
    struct Account acc;
    FILE *fp;
    int accNo;
    float amount;
    int found = 0;

    fp = fopen("bank.dat", "rb+");

    printf("Enter Account Number: ");
    scanf("%d", &accNo);

    printf("Enter Amount to Withdraw: ");
    scanf("%f", &amount);

    while (fread(&acc, sizeof(acc), 1, fp)) {
        if (acc.accountNumber == accNo) {
            if (acc.balance >= amount) {
                acc.balance -= amount;
                fseek(fp, -sizeof(acc), SEEK_CUR);
                fwrite(&acc, sizeof(acc), 1, fp);
                printf("Withdrawal successful.\n");
            } else {
                printf("Insufficient balance.\n");
            }
            found = 1;
            break;
        }
    }

    fclose(fp);

    if (!found)
        printf("Account not found.\n");
}


void balanceEnquiry() {
    struct Account acc;
    FILE *fp;
    int accNo;
    int found = 0;

    fp = fopen("bank.dat", "rb");

    printf("Enter Account Number: ");
    scanf("%d", &accNo);

    while (fread(&acc, sizeof(acc), 1, fp)) {
        if (acc.accountNumber == accNo) {
            printf("Account Holder: %s\n", acc.name);
            printf("Current Balance: %.2f\n", acc.balance);
            found = 1;
            break;
        }
    }

    fclose(fp);

    if (!found)
        printf("Account not found.\n");
}
