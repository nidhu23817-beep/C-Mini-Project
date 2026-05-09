#include <stdio.h>
#include <stdlib.h>

#define TOTAL_RECORDS 100

// Structure definition
struct ClientData
{
    unsigned int acctNum;
    char lastName[15];
    char firstName[10];
    double balance;
};

// Function prototypes
unsigned int enterChoice(void);
void createTextFile(FILE *readPtr);
void updateAccount(FILE *fPtr);
void addAccount(FILE *fPtr);
void deleteAccount(FILE *fPtr);
void initializeFile(void);

int main()
{
    FILE *cfPtr;
    unsigned int choice;

    // Create file if it does not exist
    initializeFile();

    // Open file
    cfPtr = fopen("credit.dat", "rb+");

    if (cfPtr == NULL)
    {
        printf("File could not be opened.\n");
        return 1;
    }

    // Menu loop
    while ((choice = enterChoice()) != 5)
    {
        switch (choice)
        {
        case 1:
            createTextFile(cfPtr);
            break;

        case 2:
            updateAccount(cfPtr);
            break;

        case 3:
            addAccount(cfPtr);
            break;

        case 4:
            deleteAccount(cfPtr);
            break;

        default:
            printf("Invalid choice.\n");
        }
    }

    fclose(cfPtr);

    printf("Program ended successfully.\n");

    return 0;
}

// Initialize binary file with empty records
void initializeFile(void)
{
    FILE *filePtr;
    struct ClientData blankClient = {0, "", "", 0.0};

    filePtr = fopen("credit.dat", "rb");

    // If file already exists
    if (filePtr != NULL)
    {
        fclose(filePtr);
        return;
    }

    // Create new file
    filePtr = fopen("credit.dat", "wb");

    if (filePtr == NULL)
    {
        printf("Unable to create file.\n");
        exit(1);
    }

    // Write 100 blank records
    for (int i = 0; i < TOTAL_RECORDS; i++)
    {
        fwrite(&blankClient, sizeof(struct ClientData), 1, filePtr);
    }

    fclose(filePtr);
}

// Display menu
unsigned int enterChoice(void)
{
    unsigned int choice;

    printf("\n====== BANK ACCOUNT MENU ======\n");
    printf("1 - Create text file\n");
    printf("2 - Update account\n");
    printf("3 - Add new account\n");
    printf("4 - Delete account\n");
    printf("5 - Exit\n");
    printf("Enter your choice: ");

    scanf("%u", &choice);

    return choice;
}

// Create formatted text file
void createTextFile(FILE *readPtr)
{
    FILE *writePtr;
    struct ClientData client;

    writePtr = fopen("accounts.txt", "w");

    if (writePtr == NULL)
    {
        printf("Text file could not be created.\n");
        return;
    }

    rewind(readPtr);

    fprintf(writePtr, "%-10s%-15s%-15s%-10s\n",
            "Account", "Last Name", "First Name", "Balance");

    while (fread(&client, sizeof(struct ClientData), 1, readPtr) == 1)
    {
        if (client.acctNum != 0)
        {
            fprintf(writePtr, "%-10u%-15s%-15s%-10.2f\n",
                    client.acctNum,
                    client.lastName,
                    client.firstName,
                    client.balance);
        }
    }

    fclose(writePtr);

    printf("accounts.txt created successfully.\n");
}

// Update account balance
void updateAccount(FILE *fPtr)
{
    unsigned int account;
    double amount;

    struct ClientData client = {0, "", "", 0.0};

    printf("Enter account number to update (1-100): ");
    scanf("%u", &account);

    if (account < 1 || account > 100)
    {
        printf("Invalid account number.\n");
        return;
    }

    fseek(fPtr, (account - 1) * sizeof(struct ClientData), SEEK_SET);

    fread(&client, sizeof(struct ClientData), 1, fPtr);

    if (client.acctNum == 0)
    {
        printf("Account does not exist.\n");
        return;
    }

    printf("\nCurrent Details:\n");
    printf("%u %s %s %.2f\n",
           client.acctNum,
           client.lastName,
           client.firstName,
           client.balance);

    printf("Enter amount (+ deposit / - withdrawal): ");
    scanf("%lf", &amount);

    client.balance += amount;

    fseek(fPtr, -sizeof(struct ClientData), SEEK_CUR);

    fwrite(&client, sizeof(struct ClientData), 1, fPtr);

    printf("Account updated successfully.\n");
}

// Add new account
void addAccount(FILE *fPtr)
{
    struct ClientData client = {0, "", "", 0.0};

    unsigned int accountNum;

    printf("Enter new account number (1-100): ");
    scanf("%u", &accountNum);

    if (accountNum < 1 || accountNum > 100)
    {
        printf("Invalid account number.\n");
        return;
    }

    fseek(fPtr, (accountNum - 1) * sizeof(struct ClientData), SEEK_SET);

    fread(&client, sizeof(struct ClientData), 1, fPtr);

    if (client.acctNum != 0)
    {
        printf("Account already exists.\n");
        return;
    }

    printf("Enter Last Name: ");
    scanf("%14s", client.lastName);

    printf("Enter First Name: ");
    scanf("%9s", client.firstName);

    printf("Enter Balance: ");
    scanf("%lf", &client.balance);

    client.acctNum = accountNum;

    fseek(fPtr, (accountNum - 1) * sizeof(struct ClientData), SEEK_SET);

    fwrite(&client, sizeof(struct ClientData), 1, fPtr);

    printf("New account added successfully.\n");
}

// Delete account
void deleteAccount(FILE *fPtr)
{
    struct ClientData client;
    struct ClientData blankClient = {0, "", "", 0.0};

    unsigned int accountNum;

    printf("Enter account number to delete (1-100): ");
    scanf("%u", &accountNum);

    if (accountNum < 1 || accountNum > 100)
    {
        printf("Invalid account number.\n");
        return;
    }

    fseek(fPtr, (accountNum - 1) * sizeof(struct ClientData), SEEK_SET);

    fread(&client, sizeof(struct ClientData), 1, fPtr);

    if (client.acctNum == 0)
    {
        printf("Account does not exist.\n");
        return;
    }

    fseek(fPtr, (accountNum - 1) * sizeof(struct ClientData), SEEK_SET);

    fwrite(&blankClient, sizeof(struct ClientData), 1, fPtr);

    printf("Account deleted successfully.\n");
}
