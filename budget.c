#include <stdio.h>
#include <string.h>
#include "expense.h"
#include "budget.h"

double month_spent(const char *ym) {
    double sum = 0;
    for (int i = 0; i < count; i++)
        if (strncmp(expenses[i].date, ym, 7) == 0) sum += expenses[i].amount;
    return sum;
}

void budget_status(const char *date) {
    char ym[8];
    strncpy(ym, date, 7);
    ym[7] = '\0';
    if (budget <= 0) { printf("(no budget set)\n"); return; }

    double spent = month_spent(ym);
    printf("%s: spent %.2f of %.2f", ym, spent, budget);
    if (spent > budget)
        printf("  !! over budget by %.2f\n", spent - budget);
    else if (spent >= 0.8 * budget)
        printf("  ! careful, only %.2f left\n", budget - spent);
    else
        printf("  (%.2f left)\n", budget - spent);
}
