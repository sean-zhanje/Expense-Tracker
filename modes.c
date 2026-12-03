#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "expense.h"
#include "input.h"
#include "storage.h"
#include "budget.h"
#include "modes.h"

/* ---------- display helpers (only used by the modes) ---------- */

static void list_expenses(void) {
    if (count == 0) { printf("nothing here yet\n"); return; }
    printf("\n%-3s %-11s %-12s %-20s %10s\n", "#", "date", "category", "description", "amount");
    for (int i = 0; i < count; i++)
        printf("%-3d %-11s %-12s %-20s %10.2f\n", i + 1, expenses[i].date,
               expenses[i].category, expenses[i].desc, expenses[i].amount);
}

static void show_summary(void) {
    double total = 0;
    for (int i = 0; i < count; i++) total += expenses[i].amount;
    printf("\ntotal: %.2f\n", total);

    /* handle each category only the first time we see it */
    for (int i = 0; i < count; i++) {
        int seen = 0;
        for (int j = 0; j < i; j++)
            if (strcmp(expenses[i].category, expenses[j].category) == 0) { seen = 1; break; }
        if (seen) continue;
        double sub = 0;
        for (int j = i; j < count; j++)
            if (strcmp(expenses[i].category, expenses[j].category) == 0) sub += expenses[j].amount;
        printf("  %-12s %10.2f\n", expenses[i].category, sub);
    }
}

/* ---------- the modes ---------- */

void add_mode(void) {
    printf("\n-- ADD MODE -- (q at the date prompt to leave)\n");
    for (;;) {
        if (count >= MAX_EXP) { printf("tracker is full\n"); return; }
        Expense e;
        char buf[64];

        if (!read_line("date (enter = today, q = leave): ", buf, sizeof buf)) return;
        if (strcmp(buf, "q") == 0) return;
        if (buf[0] == '\0') today(e.date);
        else if (valid_date(buf)) strcpy(e.date, buf);
        else { printf("use YYYY-MM-DD\n"); continue; }

        if (!read_line("category: ", e.category, sizeof e.category)) return;
        if (!read_line("description: ", e.desc, sizeof e.desc)) return;
        e.amount = read_amount("amount: ");
        if (e.amount <= 0) return;

        expenses[count++] = e;
        save_expenses();                 /* csv updates right away */
        printf("added + saved\n");
        budget_status(e.date);
    }
}

void view_mode(void) {
    printf("\n-- VIEW MODE --");
    list_expenses();
    if (count > 0) show_summary();
}

void budget_mode(void) {
    char buf[64], *end, date[11];
    printf("\n-- BUDGET MODE --\n");
    today(date);
    budget_status(date);

    if (!read_line("new monthly budget (enter = keep): ", buf, sizeof buf)) return;
    if (buf[0] == '\0') return;
    double v = strtod(buf, &end);
    if (end == buf || v <= 0) { printf("invalid, budget unchanged\n"); return; }
    budget = v;
    save_budget();
    printf("budget set to %.2f\n", budget);
    budget_status(date);
}

void delete_mode(void) {
    printf("\n-- DELETE MODE -- (q to leave)\n");
    for (;;) {
        if (count == 0) { printf("nothing to delete\n"); return; }
        list_expenses();
        char buf[16];
        if (!read_line("number to delete (q = leave): ", buf, sizeof buf)) return;
        if (strcmp(buf, "q") == 0) return;
        int n = atoi(buf);
        if (n < 1 || n > count) { printf("invalid number\n"); continue; }
        for (int i = n - 1; i < count - 1; i++) expenses[i] = expenses[i + 1];
        count--;
        save_expenses();
        printf("deleted + saved\n");
    }
}
