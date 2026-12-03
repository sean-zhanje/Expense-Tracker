#ifndef EXPENSE_H
#define EXPENSE_H

#define MAX_EXP     1000
#define DESC_LEN    64
#define CAT_LEN     32
#define DATA_FILE   "expenses.csv"
#define BUDGET_FILE "budget.txt"
#define CAT_FILE    "categories.csv"
#define MAX_CATS    50

typedef struct {
    char   date[11];          /* YYYY-MM-DD */
    char   category[CAT_LEN];
    char   desc[DESC_LEN];
    double amount;
} Expense;

typedef struct {
    char   name[CAT_LEN];
    double budget;            /* monthly budget for this category, 0 = none */
} Category;

/* shared state (defined in storage.c) */
extern Expense expenses[MAX_EXP];
extern int     count;
extern double  budget;        /* monthly budget, 0 = not set */
extern Category cats[MAX_CATS];
extern int      cat_count;

#endif
