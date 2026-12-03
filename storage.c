#include <stdio.h>
#include "expense.h"
#include "storage.h"

/* the shared state lives here */
Expense expenses[MAX_EXP];
int     count  = 0;
double  budget = 0;

void load_expenses(void) {
    FILE *f = fopen(DATA_FILE, "r");
    if (!f) return;                       /* no file yet = fresh start */
    while (count < MAX_EXP) {
        Expense e;
        if (fscanf(f, " %10[^,],%31[^,],%63[^,],%lf", e.date, e.category,
                   e.desc, &e.amount) != 4) break;
        expenses[count++] = e;
    }
    fclose(f);
}

void save_expenses(void) {
    FILE *f = fopen(DATA_FILE, "w");
    if (!f) { perror("couldn't save expenses"); return; }
    for (int i = 0; i < count; i++)
        fprintf(f, "%s,%s,%s,%.2f\n", expenses[i].date, expenses[i].category,
                expenses[i].desc, expenses[i].amount);
    fclose(f);
}

void load_budget(void) {
    FILE *f = fopen(BUDGET_FILE, "r");
    if (!f) return;
    if (fscanf(f, "%lf", &budget) != 1) budget = 0;
    fclose(f);
}

void save_budget(void) {
    FILE *f = fopen(BUDGET_FILE, "w");
    if (!f) { perror("couldn't save budget"); return; }
    fprintf(f, "%.2f\n", budget);
    fclose(f);
}
