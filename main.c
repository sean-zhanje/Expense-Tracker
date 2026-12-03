#include <stdio.h>
#include <stdlib.h>
#include "input.h"
#include "storage.h"
#include "category.h"
#include "modes.h"

int main(void) {
    load_expenses();
    load_budget();
    load_categories();
    sync_categories();      /* pick up categories from old expenses too */
    char choice[16];
    for (;;) {
        printf("\n1) add mode  2) view mode  3) budget mode  4) delete mode  5) category mode  6) quit\n");
        if (!read_line("> ", choice, sizeof choice)) return 0;
        switch (atoi(choice)) {
            case 1: add_mode();      break;
            case 2: view_mode();     break;
            case 3: budget_mode();   break;
            case 4: delete_mode();   break;
            case 5: category_mode(); break;
            case 6: return 0;
            default: printf("pick 1-6\n");
        }
    }
}
