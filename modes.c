#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "expense.h"
#include "input.h"
#include "storage.h"
#include "budget.h"
#include "category.h"
#include "modes.h"

/* ---------- helpers (only used by the modes) ---------- */

static int is_number(const char *s) {
    if (!*s) return 0;
    for (; *s; s++)
        if (!isdigit((unsigned char)*s)) return 0;
    return 1;
}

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

static void list_categories(void) {
    if (cat_count == 0) { printf("no categories yet\n"); return; }
    char date[11], ym[8], b[24];
    today(date);
    strncpy(ym, date, 7);
    ym[7] = '\0';

    printf("\n%-3s %-16s %12s %18s\n", "#", "category", "budget", "spent this month");
    for (int i = 0; i < cat_count; i++) {
        if (cats[i].budget > 0) snprintf(b, sizeof b, "%.2f", cats[i].budget);
        else strcpy(b, "-");
        printf("%-3d %-16s %12s %18.2f\n", i + 1, cats[i].name, b,
               category_month_spent(i, ym));
    }
}

/* pick an existing category by number, or type a new name. returns 0 if input ended */
static int pick_category(char *out) {
    char buf[64];
    for (;;) {
        printf("\ncategories:\n");
        for (int i = 0; i < cat_count; i++) printf("  %d) %s\n", i + 1, cats[i].name);
        if (cat_count == 0) printf("  (none yet, type a name to create one)\n");

        if (!read_line("category (number or new name): ", buf, sizeof buf)) return 0;
        if (buf[0] == '\0') { printf("pick a category\n"); continue; }

        if (is_number(buf)) {
            int n = atoi(buf);
            if (n >= 1 && n <= cat_count) { strcpy(out, cats[n - 1].name); return 1; }
            printf("no category with that number\n");
            continue;
        }

        int idx = add_category(buf);      /* finds the existing one (any case) or creates it */
        if (idx < 0) { printf("category list is full\n"); continue; }
        save_categories();
        strcpy(out, cats[idx].name);
        return 1;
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

        if (!pick_category(e.category)) return;
        if (!read_line("description: ", e.desc, sizeof e.desc)) return;
        e.amount = read_amount("amount: ");
        if (e.amount <= 0) return;

        expenses[count++] = e;
        save_expenses();                 /* csv updates right away */
        printf("added + saved\n");
        budget_status(e.date);
        int ci = find_category(e.category);
        if (ci >= 0) category_status(ci, e.date);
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

void category_mode(void) {
    char buf[64];
    printf("\n-- CATEGORY MODE --\n");
    for (;;) {
        list_categories();
        printf("\n1) add category  2) set category budget  3) remove category  4) back\n");
        if (!read_line("> ", buf, sizeof buf)) return;

        switch (atoi(buf)) {
            case 1: {
                char name[CAT_LEN];
                if (!read_line("new category name: ", name, sizeof name)) return;
                if (name[0] == '\0' || is_number(name)) { printf("pick a name (not empty, not just digits)\n"); break; }
                if (find_category(name) >= 0) { printf("that one already exists\n"); break; }
                if (add_category(name) < 0) { printf("category list is full\n"); break; }
                save_categories();
                printf("added\n");
                break;
            }
            case 2: {
                if (cat_count == 0) { printf("add a category first\n"); break; }
                if (!read_line("category number: ", buf, sizeof buf)) return;
                int n = atoi(buf);
                if (n < 1 || n > cat_count) { printf("invalid number\n"); break; }
                char *end;
                if (!read_line("monthly budget (0 = no budget): ", buf, sizeof buf)) return;
                double v = strtod(buf, &end);
                if (end == buf || v < 0) { printf("invalid amount\n"); break; }
                cats[n - 1].budget = v;
                save_categories();
                printf("saved\n");
                break;
            }
            case 3: {
                if (cat_count == 0) { printf("nothing to remove\n"); break; }
                if (!read_line("category number to remove: ", buf, sizeof buf)) return;
                int n = atoi(buf);
                if (n < 1 || n > cat_count) { printf("invalid number\n"); break; }
                int uses = category_uses(n - 1);
                if (uses > 0) {
                    printf("can't remove it, %d expense(s) use it\n", uses);
                    break;
                }
                for (int i = n - 1; i < cat_count - 1; i++) cats[i] = cats[i + 1];
                cat_count--;
                save_categories();
                printf("removed\n");
                break;
            }
            case 4: return;
            default: printf("pick 1-4\n");
        }
    }
}
