#include <stdio.h>
#include <string.h>
#include "auth.h"
#include "file_io.h"
#include "utils.h"

#define MAX_ATTEMPTS 3

int user_login(Account accounts[], int count) {
    print_header("USER LOGIN");

    char acc_no[ACC_LEN];
    char pin[PIN_LEN];
    int  idx;

    printf("  Account Number : ");
    scanf("%9s", acc_no);
    while (getchar() != '\n');

    idx = find_account(accounts, count, acc_no);
    if (idx == -1) {
        set_color(COLOR_RED);
        printf("\n  Account not found.\n");
        reset_color();
        press_enter();
        return -1;
    }

    int attempts = 0;
    while (attempts < MAX_ATTEMPTS) {
        printf("  PIN            : ");
        read_pin(pin, PIN_LEN);

        if (strcmp(accounts[idx].pin, pin) == 0) {
            set_color(COLOR_GREEN);
            printf("\n  Login successful. Welcome, %s!\n", accounts[idx].name);
            reset_color();
            press_enter();
            return idx;
        }

        attempts++;
        set_color(COLOR_RED);
        printf("  Incorrect PIN. Attempts left: %d\n", MAX_ATTEMPTS - attempts);
        reset_color();
    }

    set_color(COLOR_RED);
    printf("\n  Too many failed attempts. Access denied.\n");
    reset_color();
    press_enter();
    return -1;
}

int admin_login(void) {
    print_header("ADMIN LOGIN");

    char pass[32];
    int  attempts = 0;

    while (attempts < MAX_ATTEMPTS) {
        printf("  Admin Password : ");
        read_pin(pass, sizeof(pass));

        if (strcmp(pass, ADMIN_PASSWORD) == 0) {
            set_color(COLOR_GREEN);
            printf("\n  Admin access granted.\n");
            reset_color();
            press_enter();
            return 1;
        }

        attempts++;
        set_color(COLOR_RED);
        printf("  Wrong password. Attempts left: %d\n", MAX_ATTEMPTS - attempts);
        reset_color();
    }

    set_color(COLOR_RED);
    printf("\n  Too many failed attempts.\n");
    reset_color();
    press_enter();
    return 0;
}
