#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h> // Standard library for time

// --- UI MACROS (Standard ANSI colors work on most online IDEs) ---
#define GREEN   "\033[1;32m"
#define YELLOW  "\033[1;33m"
#define CYAN    "\033[1;36m"
#define RESET   "\033[0m"
#define BOLD    "\033[1m"

// --- DATA STRUCTURES ---
typedef struct {
    int acc_no;
    char name[50];
    int pin;
    float balance;
    char history[5][100];
    int history_count;
} Account;

Account user;

// --- HELPER FUNCTIONS ---

// Simplified clear screen (works better online)
void clearScreen() {
    printf("\033[H\033[J");
}

// Simplified loader without sleep()
void loader(char *message) {
    printf("%s%s... Done!%s\n", CYAN, message, RESET);
}

// --- TRANSACTION LOGGING ---
void addTransaction(char *desc) {
    if (user.history_count < 5) {
        strcpy(user.history[user.history_count], desc);
        user.history_count++;
    } else {
        for (int i = 0; i < 4; i++) {
            strcpy(user.history[i], user.history[i+1]);
        }
        strcpy(user.history[4], desc);
    }
}

// --- CORE FUNCTIONS ---

void createAccount() {
    clearScreen();
    printf(BOLD GREEN "=== WELCOME TO FUTUREBANK ===\n" RESET);
    printf("Let's set up your digital wallet.\n\n");
    
    printf("Enter your Name: ");
    scanf(" %[^\n]s", user.name);
    
    printf("Set a 4-digit PIN: ");
    scanf("%d", &user.pin);
    
    srand(time(0)); 
    user.acc_no = 10000 + rand() % 90000;
    
    user.balance = 0.0;
    user.history_count = 0;
    
    loader("Creating Blockchain Identity");
    printf(GREEN "\nAccount Created Successfully!\n" RESET);
    printf("Your Unique Account ID: " YELLOW "%d\n" RESET, user.acc_no);
    
    printf("\n(Note: Remember this ID to login!)\n");
    printf("Press Enter to login...");
    getchar(); getchar();
}

int login() {
    int input_acc, input_pin, attempts = 3;
    
    while (attempts > 0) {
        clearScreen();
        printf(BOLD CYAN "=== LOGIN SECURE GATEWAY ===\n" RESET);
        printf("Enter Account ID: ");
        scanf("%d", &input_acc);
        printf("Enter 4-digit PIN: ");
        scanf("%d", &input_pin);
        
        if (input_acc == user.acc_no && input_pin == user.pin) {
            loader("Verifying Biometrics");
            return 1; // Success
        } else {
            printf("\nInvalid Credentials! Attempts left: %d\n", --attempts);
            // Removed sleep() here for compatibility
            printf("Press Enter to try again...");
            getchar(); getchar();
        }
    }
    return 0; // Failed
}

void deposit() {
    float amount;
    char log[100];
    printf(BOLD "\nEnter Amount to Deposit: $ " RESET);
    scanf("%f", &amount);
    
    if (amount > 0) {
        user.balance += amount;
        sprintf(log, "Deposited: $%.2f", amount);
        addTransaction(log);
        printf(GREEN "Success! New Balance: $%.2f\n" RESET, user.balance);
    } else {
        printf("Invalid Amount!\n");
    }
}

void withdraw() {
    float amount;
    char log[100];
    printf(BOLD "\nEnter Amount to Withdraw: $ " RESET);
    scanf("%f", &amount);
    
    if (amount > 0 && amount <= user.balance) {
        user.balance -= amount;
        sprintf(log, "Withdrawn: $%.2f", amount);
        addTransaction(log);
        printf(YELLOW "Cash Dispensed. New Balance: $%.2f\n" RESET, user.balance);
    } else {
        printf("Transaction Failed! Insufficient Funds.\n");
    }
}

// --- FINANCIAL PROJECTION (Without Animation) ---
void timeTravelSimulator() {
    clearScreen();
    printf(BOLD "=== WEALTH SIMULATOR (5%% APY) ===\n" RESET);
    printf("Current Balance: $%.2f\n", user.balance);
    printf("Simulating growth over 10 years...\n\n");
    
    float projected = user.balance;
    printf("Year 0: $%.2f\n", projected);
    
    for(int i=1; i<=10; i++) {
        projected = projected * 1.05; // 5% Interest
        // Removed usleep() animation for compatibility
        printf(CYAN "Year %d: $%.2f\n" RESET, i, projected);
    }
    printf(GREEN "\nResult: If you save this today, you'll have $%.2f in 10 years!\n" RESET, projected);
    printf("\nPress Enter to return...");
    getchar(); getchar();
}

void miniStatement() {
    clearScreen();
    printf(BOLD YELLOW "=== RECENT TRANSACTIONS ===\n" RESET);
    if (user.history_count == 0) {
        printf("No transactions yet.\n");
    } else {
        for (int i = user.history_count - 1; i >= 0; i--) {
            printf("[%d] %s\n", i+1, user.history[i]);
        }
    }
    printf("\nPress Enter to return...");
    getchar(); getchar();
}

// --- MAIN MENU ---
void dashboard() {
    int choice;
    while(1) {
        clearScreen();
        printf(BOLD CYAN "=== FUTUREBANK DASHBOARD ===\n" RESET);
        printf("User: %s | ID: %d\n", user.name, user.acc_no);
        printf(GREEN "Balance: $%.2f\n" RESET, user.balance);
        printf("----------------------------\n");
        printf("1. Deposit Funds\n");
        printf("2. Withdraw Funds\n");
        printf("3. Mini Statement (History)\n");
        printf("4. Wealth Simulator (Interest)\n");
        printf("5. Logout\n");
        printf("----------------------------\n");
        printf("Select Option: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1: deposit(); break;
            case 2: withdraw(); break;
            case 3: miniStatement(); break;
            case 4: timeTravelSimulator(); break;
            case 5: return;
            default: printf("Invalid Option!\n");
        }
        if (choice != 3 && choice != 4) {
            printf("\nPress Enter to continue...");
            getchar(); getchar();
        }
    }
}

int main() {
    // Optional: Turn off buffering to make sure prompts appear immediately online
    setvbuf(stdout, NULL, _IONBF, 0); 
    
    createAccount();
    if(login()) {
        dashboard();
    } else {
        printf("\nAccess Denied. System Terminating.\n");
    }
    printf(BOLD "\nThank you for using FutureBank.\n" RESET);
    return 0;
}