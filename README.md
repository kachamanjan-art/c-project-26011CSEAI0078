# Monthly Bill & Due-Date Reminder Tracker

**Student Roll No:** 26011CSEAI0078  
**Section:** A5  
**Course:** SUH-Y30 C Language  

## What the Project Does
A menu-driven C program that tracks recurring monthly bills, due dates, payment status, and automatic overdue late fees.

- Add recurring bills with bill name, base amount, and due day (validated 1–31)
- Compute late fees (Rs. 50/day overdue) for unpaid bills past their due day
- Mark bills as paid (clears late fees; paid bills are never charged late fees)
- List all unpaid bills sorted by earliest due day

## How to Compile and Run
```bash
gcc -Wall -Wextra bill_tracker.c -o bill_tracker
./bill_tracker
```
## Sample Input and Output
```text
=== Monthly Bill & Due-Date Reminder Tracker ===
1. Add Recurring Bill
2. Compute Late Fees (by Current Day)
3. Mark Bill as Paid
4. List Unpaid Bills (Sorted by Earliest Due Day)
5. View All Bills
6. Exit
Enter your choice: 1
Enter bill name (max 34 chars): Internet
Enter base amount: 799
Enter due day of the month (1-31): 10
Bill 'Internet' added successfully!

Enter your choice: 2
Enter current day of the month (1-31): 15
Late fees updated for Day 15 (Rate: Rs. 50.00/day overdue).
Overdue unpaid bills found: 1

Enter your choice: 4
--- Unpaid Bills (Sorted by Earliest Due Day) ---
Bill Name              | Due Day  | Amount     | Late Fee   | Total Due 
-------------------------------------------------------------------------
Internet               | 10       | 799.00     | 250.00     | 1049.00
```
