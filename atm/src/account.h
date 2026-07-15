#ifndef ACCOUNT_H
#define ACCOUNT_H

#include "types.h"

void check_balance(Account *acc);
void deposit(Account *acc, Account accounts[], int count);
void withdraw(Account *acc, Account accounts[], int count);
void change_pin(Account *acc, Account accounts[], int count);
void mini_statement(Account *acc);
void user_menu(Account accounts[], int count, int idx);

/* internal helper */
void add_transaction(Account *acc, int type, float amount);

#endif
