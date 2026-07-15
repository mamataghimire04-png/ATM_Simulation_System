#include <stdio.h>
#include <string.h>
#include "admin.h"
#include "file_io.h"
#include "utils.h"

static void view_all_accounts(Account accounts[], int count) {
    print_header("ALL ACCOUNTS");

    int found = 0;
    set_color(COLOR_CYAN);
    printf("  %-12s %-25s %-12s\n", "Account No.", "Name", "Balance");
    print_line('-', 50);
    reset_color();

    for (int i = 0; i < count; i++) {
        if (!accounts[i].active) continue;
        printf("  %-12s %-25s Rs. %-10.2f\n",
               accounts[i].acc_no,
               accounts[i].name,
               accounts[i].balance);
        found++;
    }

    if (!found) {
        printf("  No accounts found.\n");
    } else {
        set_color(COLOR_YELLOW);
        printf("\n  Total accounts: %d\n", found);
        reset_color();
    }

    press_enter();
}

static void add_account(Account accounts[], int *count) {
    print_header("ADD NEW ACCOUNT");

    if (*count >= MAX_ACCOUNTS) {
        set_color(COLOR_RED);
        printf("  Account limit reached (%d).\n", MAX_ACCOUNTS);
        reset_color();
        press_enter();
        return;
    }

    Account new_acc;
    memset(&new_acc, 0, sizeof(Account));

    printf("  Account Number (max 9 chars): ");
    scanf("%9s", new_acc.acc_no);
    while (getchar() != '\n');

    /* Check duplicate */
    if (find_account(accounts, *count, new_acc.acc_no) != -1) {
        set_color(COLOR_RED);
        printf("\n  Account number already exists.\n");
        reset_color();
        press_enter();
        return;
    }

    printf("  Account Holder Name          : ");
    fgets(new_acc.name, NAME_LEN, stdin);
    /* strip newline */
    new_acc.name[strcspn(new_acc.name, "\n")] = '\0';

    printf("  Initial Balance (Rs.)        : ");
    scanf("%f", &new_acc.balance);
    while (getchar() != '\n');

    if (new_acc.balance < 0) {
        set_color(COLOR_RED);
        printf("\n  Balance cannot be negative.\n");
        reset_color();
        press_enter();
        return;
    }

    printf("  Set PIN                      : ");
    read_pin(new_acc.pin, PIN_LEN);

    if (strlen(new_acc.pin) < 4) {
        set_color(COLOR_RED);
        printf("\n  PIN must be 4 digits.\n");
        reset_color();
        press_enter();
        return;
    }

    new_acc.active    = 1;
    new_acc.txn_count = 0;
    new_acc.txn_head  = 0;

    accounts[(*count)++] = new_acc;
    save_accounts(accounts, *count);

    set_color(COLOR_GREEN);
    printf("\n  Account created successfully!\n");
    printf("  Account No. : %s\n", new_acc.acc_no);
    printf("  Name        : %s\n", new_acc.name);
    printf("  Balance     : Rs. %.2f\n", new_acc.balance);
    reset_color();
    press_enter();
}

static void delete_account(Account accounts[], int count) {
    print_header("DELETE ACCOUNT");

    char acc_no[ACC_LEN];
    printf("  Enter Account Number to delete: ");
    scanf("%9s", acc_no);
    while (getchar() != '\n');

    int idx = find_account(accounts, count, acc_no);
    if (idx == -1) {
        set_color(COLOR_RED);
        printf("\n  Account not found.\n");
        reset_color();
        press_enter();
        return;
    }

    set_color(COLOR_YELLOW);
    printf("\n  Account : %s - %s\n", accounts[idx].acc_no, accounts[idx].name);
    printf("  Balance : Rs. %.2f\n", accounts[idx].balance);
    reset_color();

    if (!confirm("Are you sure you want to delete this account?")) {
        printf("\n  Deletion cancelled.\n");
        press_enter();
        return;
    }

    accounts[idx].active = 0;
    save_accounts(accounts, count);

    set_color(COLOR_GREEN);
    printf("\n  Account deleted successfully.\n");
    reset_color();
    press_enter();
}

void admin_menu(Account accounts[], int *count) {
    int choice;

    while (1) {
        print_header("ADMIN PANEL");
        printf("  [1] View All Accounts\n");
        printf("  [2] Add New Account\n");
        printf("  [3] Delete Account\n");
        printf("  [4] Logout\n\n");

        set_color(COLOR_YELLOW);
        printf("  Enter choice: ");
        reset_color();
        scanf("%d", &choice);
        while (getchar() != '\n');

        switch (choice) {
            case 1: view_all_accounts(accounts, *count);  break;
            case 2: add_account(accounts, count);         break;
            case 3: delete_account(accounts, *count);     break;
            case 4:
                set_color(COLOR_CYAN);
                printf("\n  Admin logged out.\n");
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
