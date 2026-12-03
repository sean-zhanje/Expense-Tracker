#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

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

static Expense expenses[MAX_EXP];
static int    count  = 0;
static double budget = 0;     /* monthly budget, 0 = not set */

/* ---------- input helpers ---------- */

/* returns 0 on EOF, 1 otherwise. commas become spaces so the csv can't break */
static int read_line(const char *prompt, char *buf, size_t size) {
    char tmp[256];
    printf("%s", prompt);
    if (!fgets(tmp, sizeof tmp, stdin)) { buf[0] = '\0'; return 0; }
    tmp[strcspn(tmp, "\n")] = '\0';
    for (char *p = tmp; *p; p++)
        if (*p == ',') *p = ' ';
    strncpy(buf, tmp, size - 1);
    buf[size - 1] = '\0';
    return 1;
}

/* returns the amount, or 0 if input ended */
static double read_amount(const char *prompt) {
    char buf[64], *end;
    for (;;) {
        if (!read_line(prompt, buf, sizeof buf)) return 0;
        double v = strtod(buf, &end);
        if (end != buf && v > 0) return v;
        printf("not a valid amount, try again\n");
    }
}

static int valid_date(const char *d) {
    if (strlen(d) != 10) return 0;
    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) { if (d[i] != '-') return 0; }
        else if (!isdigit((unsigned char)d[i])) return 0;
    }
    int m = atoi(d + 5), day = atoi(d + 8);
    return m >= 1 && m <= 12 && day >= 1 && day <= 31;
}

static void today(char *out) {
    time_t t = time(NULL);
    strftime(out, 11, "%Y-%m-%d", localtime(&t));
}

/* ---------- files ---------- */

static void load_expenses(void) {
    FILE *f = fopen(DATA_FILE, "r");
    if (!f) return;
    while (count < MAX_EXP) {
        Expense e;
        if (fscanf(f, " %10[^,],%31[^,],%63[^,],%lf", e.date, e.category,
                   e.desc, &e.amount) != 4) break;
        expenses[count++] = e;
    }
    fclose(f);
}

static void save_expenses(void) {
    FILE *f = fopen(DATA_FILE, "w");
    if (!f) { perror("couldn't save expenses"); return; }
    for (int i = 0; i < count; i++)
        fprintf(f, "%s,%s,%s,%.2f\n", expenses[i].date, expenses[i].category,
                expenses[i].desc, expenses[i].amount);
    fclose(f);
}

static void load_budget(void) {
    FILE *f = fopen(BUDGET_FILE, "r");
    if (!f) return;
    if (fscanf(f, "%lf", &budget) != 1) budget = 0;
    fclose(f);
}

static void save_budget(void) {
    FILE *f = fopen(BUDGET_FILE, "w");
    if (!f) { perror("couldn't save budget"); return; }
    fprintf(f, "%.2f\n", budget);
    fclose(f);
}

/* ---------- budget logic ---------- */

/* total spent in a month; ym = "YYYY-MM" */
static double month_spent(const char *ym) {
    double sum = 0;
    for (int i = 0; i < count; i++)
        if (strncmp(expenses[i].date, ym, 7) == 0) sum += expenses[i].amount;
    return sum;
}

static void budget_status(const char *date) {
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

/* ---------- display ---------- */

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

/* ---------- modes ---------- */

static void add_mode(void) {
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

static void view_mode(void) {
    printf("\n-- VIEW MODE --");
    list_expenses();
    if (count > 0) show_summary();
}

static void budget_mode(void) {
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

static void delete_mode(void) {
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

int main(void) {
    load_expenses();
    load_budget();
    char choice[16];
    for (;;) {
        printf("\n1) add mode  2) view mode  3) budget mode  4) delete mode  5) quit\n");
        if (!read_line("> ", choice, sizeof choice)) return 0;
        switch (atoi(choice)) {
            case 1: add_mode();    break;
            case 2: view_mode();   break;
            case 3: budget_mode(); break;
            case 4: delete_mode(); break;
            case 5: return 0;
            default: printf("pick 1-5\n");
        }
    }
}
