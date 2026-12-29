#include <stdio.h>
#include <string.h>

struct Expense {
    char date[11];
    char category[20];
    float amount;
    char description[50];
};

struct Expense list[100];
int count = 0;
char categories[5][20] = {"Food", "Travel", "Stationery", "Shopping", "Other"};

void saveData() {
    int i;
    FILE *fp = fopen("expenses.txt", "w");
    for (i = 0; i < count; i++) {
        fprintf(fp, "%s %s %.2f %s\n", list[i].date, list[i].category,
                list[i].amount, list[i].description);
    }
    fclose(fp);
}

void loadData() {
    FILE *fp = fopen("expenses.txt", "r");
    if (fp == NULL) {
        return;
    }
    while (fscanf(fp, "%s %s %f %[^\n]", list[count].date, list[count].category,
                  &list[count].amount, list[count].description) == 4) {
        count++;
    }
    fclose(fp);
}

void showHeader() {
    printf("\nNO   DATE         CATEGORY       AMOUNT  DESCRIPTION\n");
    printf("----------------------------------------------------------\n");
}

void showExpense(int no, struct Expense *e) {
    printf("%-4d %-12s %-12s %8.2f  %s\n", no, e->date, e->category,
           e->amount, e->description);
}

void addExpense() {
    int c;
    if (count == 100) {
        printf("\nList is full!\n");
        return;
    }
    printf("\n---------- ADD EXPENSE ----------\n");
    printf("Date (DD/MM/YYYY): ");
    scanf("%s", list[count].date);
    printf("1.Food 2.Travel 3.Stationery 4.Shopping 5.Other\n");
    printf("Choose category: ");
    scanf("%d", &c);
    if (c < 1 || c > 5) {
        printf("\nWrong category!\n");
        return;
    }
    strcpy(list[count].category, categories[c - 1]);
    printf("Amount (Rs.): ");
    scanf("%f", &list[count].amount);
    printf("Description: ");
    scanf(" %[^\n]", list[count].description);
    count++;
    saveData();
    printf("\nExpense added successfully!\n");
}

void viewExpenses() {
    int i;
    printf("\n---------- EXPENSE LIST ----------\n");
    if (count == 0) {
        printf("No expenses recorded yet.\n");
        return;
    }
    showHeader();
    for (i = 0; i < count; i++) {
        showExpense(i + 1, &list[i]);
    }
    printf("\nTotal records: %d\n", count);
}

void searchExpense() {
    char word[20];
    int i, found = 0;
    printf("\n---------- SEARCH EXPENSE ----------\n");
    printf("Enter category or date: ");
    scanf("%s", word);
    for (i = 0; i < count; i++) {
        if (strcmp(list[i].category, word) == 0 || strcmp(list[i].date, word) == 0) {
            if (found == 0) {
                showHeader();
            }
            showExpense(i + 1, &list[i]);
            found = 1;
        }
    }
    if (found == 0) {
        printf("\nNo expense found.\n");
    }
}

float totalSpending() {
    float total = 0;
    int i;
    for (i = 0; i < count; i++) {
        total = total + list[i].amount;
    }
    return total;
}

void categorySummary() {
    int i, j;
    float sum;
    printf("\n---------- CATEGORY SUMMARY ----------\n");
    for (i = 0; i < 5; i++) {
        sum = 0;
        for (j = 0; j < count; j++) {
            if (strcmp(list[j].category, categories[i]) == 0) {
                sum = sum + list[j].amount;
            }
        }
        printf("%-12s Rs. %.2f\n", categories[i], sum);
    }
    printf("--------------------------------------\n");
    printf("%-12s Rs. %.2f\n", "TOTAL", totalSpending());
}

void editDelete() {
    int no, choice, i;
    if (count == 0) {
        printf("\nNo expenses recorded yet.\n");
        return;
    }
    viewExpenses();
    printf("\nEnter expense number: ");
    scanf("%d", &no);
    if (no < 1 || no > count) {
        printf("\nNo such expense.\n");
        return;
    }
    printf("1. Edit amount\n2. Delete\nEnter your choice: ");
    scanf("%d", &choice);
    if (choice == 1) {
        printf("New amount: ");
        scanf("%f", &list[no - 1].amount);
        saveData();
        printf("\nExpense updated!\n");
    } else if (choice == 2) {
        for (i = no - 1; i < count - 1; i++) {
            list[i] = list[i + 1];
        }
        count--;
        saveData();
        printf("\nExpense deleted!\n");
    } else {
        printf("\nInvalid choice.\n");
    }
}

int main() {
    int choice;
    loadData();
    do {
        printf("\n========== PERSONAL EXPENSE TRACKER ==========\n\n");
        printf("  1. Add Expense\n");
        printf("  2. View Expenses\n");
        printf("  3. Search Expense\n");
        printf("  4. Total Spending\n");
        printf("  5. Category Summary\n");
        printf("  6. Edit / Delete Expense\n");
        printf("  7. Exit\n\n");
        printf("==============================================\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: addExpense(); break;
            case 2: viewExpenses(); break;
            case 3: searchExpense(); break;
            case 4: printf("\nTotal spending: Rs. %.2f\n", totalSpending()); break;
            case 5: categorySummary(); break;
            case 6: editDelete(); break;
            case 7: printf("\nThank you. Goodbye!\n"); break;
            default: printf("\nInvalid choice, try 1-7.\n");
        }
    } while (choice != 7);
    return 0;
}