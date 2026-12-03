#ifndef EXPENSE_H
#define EXPENSE_H

#define MAX_EXP     1000
#define DESC_LEN    64
#define CAT_LEN     32
#define DATA_FILE   "expenses.csv"
#define BUDGET_FILE "budget.txt"

typedef struct {
    char   date[11];          /* YYYY-MM-DD */
    char   category[CAT_LEN];
    char   desc[DESC_LEN];
    double amount;
} Expense;

/* shared state (defined in storage.c) */
extern Expense expenses[MAX_EXP];
extern int     count;
extern double  budget;        /* monthly budget, 0 = not set */

#endif
