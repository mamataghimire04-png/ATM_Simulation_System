#include <stdio.h>
#include <string.h>
#include "types.h"
#include "utils.h"
#include "file_io.h"
#include "auth.h"
#include "account.h"
#include "admin.h"

/* Seed a couple of demo accounts on first run */
static void seed_accounts(Account accounts[], int *count) {
    Account a;

    memset(&a, 0, sizeof(Account));
    strcpy(a.acc_no,  "1001");
    strcpy(a.name,    "Mamata Ghimire");
    strcpy(a.pin,     "1234");
    a.balance   = 5000.00f;
    a.active    = 1;
    accounts[(*count)++] = a;

    memset(&a, 0, sizeof(Account));
    strcpy(a.acc_no,  "1002");
    strcpy(a.name,    "Pustika Yadav");
    strcpy(a.pin,     "4321");
    a.balance   = 3000.00f;
    a.active    = 1;
    accounts[(*count)++] = a;

    memset(&a, 0, sizeof(Account));
    strcpy(a.acc_no,  "1003");
    strcpy(a.name,    "Punnam Adhikari");
    strcpy(a.pin,     "0000");
    a.balance   = 1500.00f;
    a.active    = 1;
    accounts[(*count)++] = a;

    save_accounts(accounts, *count);
}

int main(void) {
    Account accounts[MAX_ACCOUNTS];
    int     count = 0;
    int     choice;

    /* Load or seed */
    if (!load_accounts(accounts, &count)) {
        seed_accounts(accounts, &count);
    }

    while (1) {
        print_header("ATM SIMULATION SYSTEM");

        set_color(COLOR_WHITE);
        printf("  Gomendra Multiple College\n");
        printf("  BCA 1st Semester Project\n\n");
        reset_color();

        set_color(COLOR_CYAN);
        print_line('-', 50);
        reset_color();

        printf("\n  [1] User Login\n");
        printf("  [2] Admin Login\n");
        printf("  [3] Exit\n\n");

        set_color(COLOR_YELLOW);
        printf("  Enter choice: ");
        reset_color();

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            continue;
        }
        while (getchar() != '\n');

        switch (choice) {
            case 1: {
                int idx = user_login(accounts, count);
                if (idx != -1)
                    user_menu(accounts, count, idx);
                break;
            }
            case 2: {
                if (admin_login())
                    admin_menu(accounts, &count);
                break;
            }
            case 3:
                if (confirm("Are you sure you want to exit?")) {
                    print_header("GOODBYE");
                    set_color(COLOR_CYAN);
                    printf("  Thank you for using ATM Simulation System.\n\n");
                    reset_color();
                    return 0;
                }
                break;
            default:
                set_color(COLOR_RED);
                printf("\n  Invalid choice. Enter 1, 2, or 3.\n");
                reset_color();
                press_enter();
        }
    }

    return 0;
}
