#include <stdio.h>
#include <string.h>
#include "account.h"
#include "file_io.h"
#include "utils.h"

/* Add a transaction to circular history buffer */
void add_transaction(Account *acc, int type, float amount) {
    int slot;
    if (acc->txn_count < MAX_TRANSACTIONS) {
        slot = acc->txn_count;
        acc->txn_count++;
    } else {
        /* overwrite oldest */
        slot = acc->txn_head;
        acc->txn_head = (acc->txn_head + 1) % MAX_TRANSACTIONS;
    }
    acc->history[slot].type   = type;
    acc->history[slot].amount = amount;
}

void check_balance(Account *acc) {
    print_header("CHECK BALANCE");
    printf("  Account Holder : %s\n", acc->name);
    printf("  Account Number : %s\n", acc->acc_no);
    set_color(COLOR_GREEN);
    printf("  Current Balance: Rs. %.2f\n", acc->balance);
    reset_color();
    press_enter();
}

void deposit(Account *acc, Account accounts[], int count) {
    print_header("DEPOSIT");
    printf("  Account Holder : %s\n", acc->name);
    printf("  Current Balance: Rs. %.2f\n\n", acc->balance);

    float amount;
    printf("  Enter deposit amount: Rs. ");
    scanf("%f", &amount);
    while (getchar() != '\n');

    if (amount <= 0) {
        set_color(COLOR_RED);
        printf("\n  Invalid amount.\n");
        reset_color();
        press_enter();
        return;
    }

    acc->balance += amount;
    add_transaction(acc, TXN_DEPOSIT, amount);
    save_accounts(accounts, count);

    set_color(COLOR_GREEN);
    printf("\n  Rs. %.2f deposited successfully.\n", amount);
    printf("  New Balance    : Rs. %.2f\n", acc->balance);
    reset_color();
    press_enter();
}

void withdraw(Account *acc, Account accounts[], int count) {
    print_header("WITHDRAW");
    printf("  Account Holder : %s\n", acc->name);
    printf("  Current Balance: Rs. %.2f\n\n", acc->balance);

    float amount;
    printf("  Enter withdrawal amount: Rs. ");
    scanf("%f", &amount);
    while (getchar() != '\n');

    if (amount <= 0) {
        set_color(COLOR_RED);
        printf("\n  Invalid amount.\n");
        reset_color();
        press_enter();
        return;
    }

    if (amount > acc->balance) {
        set_color(COLOR_RED);
        printf("\n  Insufficient balance. You have Rs. %.2f\n", acc->balance);
        reset_color();
        press_enter();
        return;
    }

    acc->balance -= amount;
    add_transaction(acc, TXN_WITHDRAW, amount);
    save_accounts(accounts, count);

    set_color(COLOR_GREEN);
    printf("\n  Rs. %.2f withdrawn successfully.\n", amount);
    printf("  Remaining Balance: Rs. %.2f\n", acc->balance);
    reset_color();
    press_enter();
}

void change_pin(Account *acc, Account accounts[], int count) {
    print_header("CHANGE PIN");

    char old_pin[PIN_LEN];
    char new_pin[PIN_LEN];
    char confirm_pin[PIN_LEN];

    printf("  Enter current PIN  : ");
    read_pin(old_pin, PIN_LEN);

    if (strcmp(acc->pin, old_pin) != 0) {
        set_color(COLOR_RED);
        printf("\n  Incorrect current PIN.\n");
        reset_color();
        press_enter();
        return;
    }

    printf("  Enter new PIN      : ");
    read_pin(new_pin, PIN_LEN);

    if (strlen(new_pin) < 4) {
        set_color(COLOR_RED);
        printf("\n  PIN must be at least 4 digits.\n");
        reset_color();
        press_enter();
        return;
    }

    printf("  Confirm new PIN    : ");
    read_pin(confirm_pin, PIN_LEN);

    if (strcmp(new_pin, confirm_pin) != 0) {
        set_color(COLOR_RED);
        printf("\n  PINs do not match. PIN not changed.\n");
        reset_color();
        press_enter();
        return;
    }

    strcpy(acc->pin, new_pin);
    save_accounts(accounts, count);

    set_color(COLOR_GREEN);
    printf("\n  PIN changed successfully.\n");
    reset_color();
    press_enter();
}

void mini_statement(Account *acc) {
    print_header("MINI STATEMENT");
    printf("  Account Holder : %s\n", acc->name);
    printf("  Account Number : %s\n", acc->acc_no);
    printf("  Current Balance: Rs. %.2f\n", acc->balance);
    set_color(COLOR_CYAN);
    printf("\n  Last %d Transactions:\n", acc->txn_count);
    print_line('-', 40);
    reset_color();

    if (acc->txn_count == 0) {
        printf("  No transactions yet.\n");
    } else {
        /* Print from oldest to newest */
        int start = (acc->txn_count < MAX_TRANSACTIONS) ? 0 : acc->txn_head;
        for (int i = 0; i < acc->txn_count; i++) {
            int idx = (start + i) % MAX_TRANSACTIONS;
            Transaction *t = &acc->history[idx];
            if (t->type == TXN_DEPOSIT) {
                set_color(COLOR_GREEN);
                printf("  [+] Deposit    Rs. %.2f\n", t->amount);
            } else {
                set_color(COLOR_RED);
                printf("  [-] Withdrawal Rs. %.2f\n", t->amount);
            }
            reset_color();
        }
    }

    press_enter();
}

void user_menu(Account accounts[], int count, int idx) {
    Account *acc = &accounts[idx];
    int choice;

    while (1) {
        print_header("USER MENU");
        set_color(COLOR_WHITE);
        printf("  Account: %s  |  %s\n\n", acc->acc_no, acc->name);
        reset_color();

        printf("  [1] Check Balance\n");
        printf("  [2] Deposit\n");
        printf("  [3] Withdraw\n");
        printf("  [4] Change PIN\n");
        printf("  [5] Mini Statement\n");
        printf("  [6] Logout\n\n");

        set_color(COLOR_YELLOW);
        printf("  Enter choice: ");
        reset_color();
        scanf("%d", &choice);
        while (getchar() != '\n');

        switch (choice) {
            case 1: check_balance(acc);              break;
            case 2: deposit(acc, accounts, count);   break;
            case 3: withdraw(acc, accounts, count);  break;
            case 4: change_pin(acc, accounts, count);break;
            case 5: mini_statement(acc);             break;
            case 6:
                set_color(COLOR_CYAN);
                printf("\n  Logged out. Goodbye, %s!\n", acc->name);
                reset_color();
                press_enter();
                return;
            default:
                set_color(COLOR_RED);
                printf("\n  Invalid choice.\n");
                reset_color();
                press_enter();
        }
    }
}
