#include <stdio.h>
#include <math.h>
#include <stdlib.h>

// Function prototypes
void clearInputBuffer();
float getPositiveFloat(const char* prompt);
void calculateSimpleInterest();
void calculateCompoundInterest();
void displayMenu();

int main() {
    int choice;
    
    printf("\n");
    printf("========================================\n");
    printf("   ADVANCED INTEREST CALCULATOR\n");
    printf("========================================\n");
    
    do {
        displayMenu();
        printf("Enter your choice (1-3): ");
        
        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            printf("\n[ERROR] Invalid input! Please enter a number.\n\n");
            continue;
        }
        clearInputBuffer();
        
        switch(choice) {
            case 1:
                calculateSimpleInterest();
                break;
            case 2:
                calculateCompoundInterest();
                break;
            case 3:
                printf("\n========================================\n");
                printf("   Thank you for using the calculator!\n");
                printf("========================================\n\n");
                break;
            default:
                printf("\n[ERROR] Invalid choice! Please select 1, 2, or 3.\n\n");
        }
        
    } while(choice != 3);
    
    return 0;
}

// Display main menu
void displayMenu() {
    printf("\n--- MENU ---\n");
    printf("1. Calculate Simple Interest\n");
    printf("2. Calculate Compound Interest\n");
    printf("3. Exit\n");
    printf("------------\n");
}

// Clear input buffer to handle invalid inputs
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Get a positive float value with validation
float getPositiveFloat(const char* prompt) {
    float value;
    
    while(1) {
        printf("%s", prompt);
        
        if (scanf("%f", &value) != 1) {
            clearInputBuffer();
            printf("[ERROR] Invalid input! Please enter a valid number.\n");
            continue;
        }
        clearInputBuffer();
        
        if (value <= 0) {
            printf("[ERROR] Value must be positive! Please try again.\n");
            continue;
        }
        
        return value;
    }
}

// Calculate and display Simple Interest
void calculateSimpleInterest() {
    float principal, rate, time, interest, totalAmount;
    
    printf("\n========================================\n");
    printf("      SIMPLE INTEREST CALCULATOR\n");
    printf("========================================\n\n");
    
    principal = getPositiveFloat("Enter Principal Amount ($): ");
    rate = getPositiveFloat("Enter Rate of Interest (% per year): ");
    time = getPositiveFloat("Enter Time Period (years): ");
    
    // Simple Interest Formula: SI = (P * R * T) / 100
    interest = (principal * rate * time) / 100.0;
    totalAmount = principal + interest;
    
    printf("\n--- CALCULATION RESULTS ---\n");
    printf("Principal Amount    : $%.2f\n", principal);
    printf("Rate of Interest    : %.2f%% per year\n", rate);
    printf("Time Period         : %.2f years\n", time);
    printf("---------------------------\n");
    printf("Simple Interest     : $%.2f\n", interest);
    printf("Total Amount        : $%.2f\n", totalAmount);
    printf("===========================\n");
}

// Calculate and display Compound Interest
void calculateCompoundInterest() {
    float principal, rate, time, amount, interest;
    int compoundFreq;
    
    printf("\n========================================\n");
    printf("     COMPOUND INTEREST CALCULATOR\n");
    printf("========================================\n\n");
    
    principal = getPositiveFloat("Enter Principal Amount ($): ");
    rate = getPositiveFloat("Enter Rate of Interest (% per year): ");
    time = getPositiveFloat("Enter Time Period (years): ");
    
    printf("\nCompounding Frequency:\n");
    printf("1. Annually (1 time per year)\n");
    printf("2. Semi-Annually (2 times per year)\n");
    printf("3. Quarterly (4 times per year)\n");
    printf("4. Monthly (12 times per year)\n");
    printf("Enter choice (1-4): ");
    
    while(1) {
        if (scanf("%d", &compoundFreq) != 1) {
            clearInputBuffer();
            printf("[ERROR] Invalid input! Enter 1, 2, 3, or 4: ");
            continue;
        }
        clearInputBuffer();
        
        if (compoundFreq >= 1 && compoundFreq <= 4) {
            break;
        }
        printf("[ERROR] Invalid choice! Enter 1, 2, 3, or 4: ");
    }
    
    // Convert choice to actual frequency
    int n;
    const char* freqName;
    switch(compoundFreq) {
        case 1: n = 1;  freqName = "Annually"; break;
        case 2: n = 2;  freqName = "Semi-Annually"; break;
        case 3: n = 4;  freqName = "Quarterly"; break;
        case 4: n = 12; freqName = "Monthly"; break;
    }
    
    // Compound Interest Formula: A = P(1 + r/n)^(nt)
    amount = principal * pow((1 + (rate / (100.0 * n))), (n * time));
    interest = amount - principal;
    
    printf("\n--- CALCULATION RESULTS ---\n");
    printf("Principal Amount    : $%.2f\n", principal);
    printf("Rate of Interest    : %.2f%% per year\n", rate);
    printf("Time Period         : %.2f years\n", time);
    printf("Compounding         : %s\n", freqName);
    printf("---------------------------\n");
    printf("Compound Interest   : $%.2f\n", interest);
    printf("Total Amount        : $%.2f\n", amount);
    printf("===========================\n");
}
