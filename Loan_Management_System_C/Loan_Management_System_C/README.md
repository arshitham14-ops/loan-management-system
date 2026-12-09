# Loan Management System — C Language
**PPS HACKATHON · A.Y. 2026-27**

Menu-driven C project using structures, arrays, functions and file handling.

## Features
- Add members and list members
- Sanction loans with amount, annual interest rate and duration in months
- EMI calculation and month-wise reducing-balance repayment schedule
- Record payments and update outstanding principal
- Defaulter report with overdue months and estimated penalty
- Formatted member statement
- Foreclosure estimate
- Automatic saving/loading using `members.txt` and `loans.txt`

## Run in Code::Blocks (Windows)
1. Extract this ZIP.
2. Open Code::Blocks → File → New → Project → Console Application.
3. Select **C** and create a project, e.g. `LoanManagementSystem`.
4. Open the generated `main.c`, select all, and replace it with the contents of this ZIP's `main.c`.
5. Ensure GNU GCC Compiler / MinGW is selected under Settings → Compiler.
6. Build and run with **F9**.
7. If you see `undefined reference to pow` or `fabs`, open Project → Build options → Linker settings → Other linker options and add `-lm`, then Build → Rebuild and Run.

## Run with GCC terminal
```bash
gcc main.c -o loan.exe -lm
.\loan.exe
```

## Suggested demonstration
1. Add a member (menu 1).
2. Sanction a loan for that member (menu 3).
3. View the repayment schedule (menu 4).
4. Record a payment (menu 5).
5. View defaulters (menu 6), statement (menu 7), and foreclosure estimate (menu 8).
6. Exit with 0 to save.

## Calculation assumptions for this educational demo
- EMI uses the standard monthly reducing-balance formula; monthly rate = annual rate / 12.
- First installment is due one month after the loan's sanction month.
- Payment amounts accumulate toward complete EMIs. When a complete EMI is received, monthly interest is calculated and the remainder reduces principal. A partial EMI is carried forward.
- Defaulter penalty is an illustrative 2% of EMI per overdue month, shown separately and not added to principal.
- Foreclosure estimate is outstanding principal plus an illustrative 1% processing charge.
- Actual financial institutions may use different payment allocation, dates, fees and rounding. This is a student demonstration, not a production banking system.

Keep `members.txt` and `loans.txt` in the program's working folder; the program creates them automatically when it saves data.
