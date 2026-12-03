#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "expense.h"
#include "category.h"

static int same_name(const char *a, const char *b) {
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) return 0;
        a++;
        b++;
    }
    return *a == *b;
}

int find_category(const char *name) {
    for (int i = 0; i < cat_count; i++)
        if (same_name(cats[i].name, name)) return i;
    return -1;
}

int add_category(const char *name) {
    int i = find_category(name);
    if (i >= 0) return i;
    if (cat_count >= MAX_CATS) return -1;
    strncpy(cats[cat_count].name, name, CAT_LEN - 1);
    cats[cat_count].name[CAT_LEN - 1] = '\0';
    cats[cat_count].budget = 0;
    return cat_count++;
}

void sync_categories(void) {
    for (int i = 0; i < count; i++)
        add_category(expenses[i].category);
}

int category_uses(int idx) {
    int n = 0;
    for (int i = 0; i < count; i++)
        if (same_name(expenses[i].category, cats[idx].name)) n++;
    return n;
}

double category_month_spent(int idx, const char *ym) {
    double sum = 0;
    for (int i = 0; i < count; i++)
        if (strncmp(expenses[i].date, ym, 7) == 0 &&
            same_name(expenses[i].category, cats[idx].name))
            sum += expenses[i].amount;
    return sum;
}

void category_status(int idx, const char *date) {
    if (cats[idx].budget <= 0) return;
    char ym[8];
    strncpy(ym, date, 7);
    ym[7] = '\0';

    double spent = category_month_spent(idx, ym);
    double limit = cats[idx].budget;
    printf("%s %s: spent %.2f of %.2f", cats[idx].name, ym, spent, limit);
    if (spent > limit)
        printf("  !! over category budget by %.2f\n", spent - limit);
    else if (spent >= 0.8 * limit)
        printf("  ! careful, only %.2f left\n", limit - spent);
    else
        printf("  (%.2f left)\n", limit - spent);
}
