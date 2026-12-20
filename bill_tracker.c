#include <stdio.h>
#include <string.h>

#define MAX_BILLS 50
#define LATE_FEE_PER_DAY 50.0f

struct Bill {
    char billName[35];
    float amount;
    int dueDay;     // 1 to 31
    int isPaid;     // 0 = Unpaid, 1 = Paid
    float lateFee;
};

void addBill(struct Bill bills[], int *count);
void calculateLateFees(struct Bill bills[], int count);
void markBillAsPaid(struct Bill bills[], int count);
void listUnpaidBillsSorted(struct Bill bills[], int count);
void listAllBills(struct Bill bills[], int count);
void clearInputBuffer(void);

int main() {
    struct Bill bills[MAX_BILLS];
    int count = 0;
    int choice = 0;

    while (choice != 6) {
        printf("\n=== Monthly Bill & Due-Date Reminder Tracker ===\n");
        printf("1. Add Recurring Bill\n");
        printf("2. Compute Late Fees (by Current Day)\n");
        printf("3. Mark Bill as Paid\n");
        printf("4. List Unpaid Bills (Sorted by Earliest Due Day)\n");
        printf("5. View All Bills\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number between 1 and 6.\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        if (choice == 1) {
            addBill(bills, &count);
        } else if (choice == 2) {
            calculateLateFees(bills, count);
        } else if (choice == 3) {
            markBillAsPaid(bills, count);
        } else if (choice == 4) {
            listUnpaidBillsSorted(bills, count);
        } else if (choice == 5) {
            listAllBills(bills, count);
        } else if (choice == 6) {
            printf("Exiting program. Goodbye!\n");
        } else {
            printf("Invalid choice. Please select 1 to 6.\n");
        }
    }

    return 0;
}

void clearInputBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        // discard leftover characters
    }
}

void addBill(struct Bill bills[], int *count) {
    if (*count >= MAX_BILLS) {
        printf("Maximum bill limit (%d) reached.\n", MAX_BILLS);
        return;
    }

    struct Bill b;
    printf("Enter bill name (max 34 chars): ");
    fgets(b.billName, sizeof(b.billName), stdin);

    int len = (int)strlen(b.billName);
    if (len > 0 && b.billName[len - 1] == '\n') {
        b.billName[len - 1] = '\0';
    }

    printf("Enter base amount: ");
    while (scanf("%f", &b.amount) != 1 || b.amount < 0) {
        printf("Invalid amount. Enter a non-negative number: ");
        clearInputBuffer();
    }
    clearInputBuffer();

    printf("Enter due day of the month (1-31): ");
    while (scanf("%d", &b.dueDay) != 1 || b.dueDay < 1 || b.dueDay > 31) {
        printf("Invalid day. Please enter a value between 1 and 31: ");
        clearInputBuffer();
    }
    clearInputBuffer();

    b.isPaid = 0;
    b.lateFee = 0.0f;

    bills[*count] = b;
    *count = *count + 1;

    printf("Bill '%s' added successfully!\n", b.billName);
}

void calculateLateFees(struct Bill bills[], int count) {
    if (count == 0) {
        printf("No bills added yet.\n");
        return;
    }

    int currentDay;
    printf("Enter current day of the month (1-31): ");
    while (scanf("%d", &currentDay) != 1 || currentDay < 1 || currentDay > 31) {
        printf("Invalid day. Please enter a value between 1 and 31: ");
        clearInputBuffer();
    }
    clearInputBuffer();

    int overdueCount = 0;
    for (int i = 0; i < count; i++) {
        if (bills[i].isPaid == 1) {
            bills[i].lateFee = 0.0f;
        } else if (currentDay > bills[i].dueDay) {
            int daysLate = currentDay - bills[i].dueDay;
            bills[i].lateFee = daysLate * LATE_FEE_PER_DAY;
            overdueCount++;
        } else {
            bills[i].lateFee = 0.0f;
        }
    }

    printf("Late fees updated for Day %d (Rate: Rs. %.2f/day overdue).\n", currentDay, LATE_FEE_PER_DAY);
    printf("Overdue unpaid bills found: %d\n", overdueCount);
}

void markBillAsPaid(struct Bill bills[], int count) {
    if (count == 0) {
        printf("No bills available to update.\n");
        return;
    }

    char target[35];
    printf("Enter exact bill name to mark as paid: ");
    fgets(target, sizeof(target), stdin);

    int len = (int)strlen(target);
    if (len > 0 && target[len - 1] == '\n') {
        target[len - 1] = '\0';
    }

    int found = 0;
    for (int i = 0; i < count; i++) {
        if (strcmp(bills[i].billName, target) == 0) {
            if (bills[i].isPaid == 1) {
                printf("Bill '%s' is already marked as PAID.\n", bills[i].billName);
            } else {
                bills[i].isPaid = 1;
                bills[i].lateFee = 0.0f;
                printf("Bill '%s' marked as PAID. Late fee cleared.\n", bills[i].billName);
            }
            found = 1;
            break;
        }
    }

    if (found == 0) {
        printf("Bill '%s' not found.\n", target);
    }
}

void listUnpaidBillsSorted(struct Bill bills[], int count) {
    struct Bill unpaid[MAX_BILLS];
    int unpaidCount = 0;

    for (int i = 0; i < count; i++) {
        if (bills[i].isPaid == 0) {
            unpaid[unpaidCount] = bills[i];
            unpaidCount++;
        }
    }

    if (unpaidCount == 0) {
        printf("No unpaid bills! All caught up.\n");
        return;
    }

    for (int i = 0; i < unpaidCount - 1; i++) {
        for (int j = 0; j < unpaidCount - i - 1; j++) {
            if (unpaid[j].dueDay > unpaid[j + 1].dueDay) {
                struct Bill temp = unpaid[j];
                unpaid[j] = unpaid[j + 1];
                unpaid[j + 1] = temp;
            }
        }
    }

    printf("\n--- Unpaid Bills (Sorted by Earliest Due Day) ---\n");
    printf("%-22s | %-8s | %-10s | %-10s | %-10s\n", "Bill Name", "Due Day", "Amount", "Late Fee", "Total Due");
    printf("-------------------------------------------------------------------------\n");

    for (int i = 0; i < unpaidCount; i++) {
        float total = unpaid[i].amount + unpaid[i].lateFee;
        printf("%-22s | %-8d | %-10.2f | %-10.2f | %-10.2f\n",
               unpaid[i].billName,
               unpaid[i].dueDay,
               unpaid[i].amount,
               unpaid[i].lateFee,
               total);
    }
}

void listAllBills(struct Bill bills[], int count) {
    if (count == 0) {
        printf("No bills added yet.\n");
        return;
    }

    printf("\n--- All Bills ---\n");
    printf("%-22s | %-8s | %-10s | %-8s | %-10s\n", "Bill Name", "Due Day", "Amount", "Status", "Late Fee");
    printf("----------------------------------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        char statusText[10];
        if (bills[i].isPaid == 1) {
            strcpy(statusText, "PAID");
        } else {
            strcpy(statusText, "UNPAID");
        }

        printf("%-22s | %-8d | %-10.2f | %-8s | %-10.2f\n",
               bills[i].billName,
               bills[i].dueDay,
               bills[i].amount,
               statusText,
               bills[i].lateFee);
    }
}
