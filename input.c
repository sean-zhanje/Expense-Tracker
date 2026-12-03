#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include "input.h"

/* returns 0 on EOF, 1 otherwise. commas become spaces so the csv can't break */
int read_line(const char *prompt, char *buf, size_t size) {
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
double read_amount(const char *prompt) {
    char buf[64], *end;
    for (;;) {
        if (!read_line(prompt, buf, sizeof buf)) return 0;
        double v = strtod(buf, &end);
        if (end != buf && v > 0) return v;
        printf("not a valid amount, try again\n");
    }
}

int valid_date(const char *d) {
    if (strlen(d) != 10) return 0;
    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) { if (d[i] != '-') return 0; }
        else if (!isdigit((unsigned char)d[i])) return 0;
    }
    int m = atoi(d + 5), day = atoi(d + 8);
    return m >= 1 && m <= 12 && day >= 1 && day <= 31;
}

void today(char *out) {
    time_t t = time(NULL);
    strftime(out, 11, "%Y-%m-%d", localtime(&t));
}
