#ifndef CATEGORY_H
#define CATEGORY_H

int    find_category(const char *name);        /* index, or -1 (ignores upper/lower case) */
int    add_category(const char *name);         /* index of new/existing one, -1 if list is full */
void   sync_categories(void);                  /* make sure every category used by an expense is in the list */
int    category_uses(int idx);                 /* how many expenses use this category */
double category_month_spent(int idx, const char *ym);   /* ym = "YYYY-MM" */
void   category_status(int idx, const char *date);      /* prints nothing if no budget set */

#endif
