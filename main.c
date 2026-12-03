#include <stdio.h>
#include <stdlib.h>
#include "input.h"
#include "storage.h"
#include "modes.h"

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
