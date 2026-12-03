#ifndef INPUT_H
#define INPUT_H

#include <stddef.h>

int    read_line(const char *prompt, char *buf, size_t size);  /* 0 on EOF */
double read_amount(const char *prompt);                        /* 0 on EOF */
int    valid_date(const char *d);
void   today(char *out);                                       /* out >= 11 bytes */

#endif
