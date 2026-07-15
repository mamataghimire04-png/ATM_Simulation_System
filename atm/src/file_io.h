#ifndef FILE_IO_H
#define FILE_IO_H

#include "types.h"

int   load_accounts(Account accounts[], int *count);
int   save_accounts(Account accounts[], int count);
int   find_account(Account accounts[], int count, const char *acc_no);

#endif
