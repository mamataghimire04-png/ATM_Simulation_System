#include <stdio.h>
#include <string.h>
#include "file_io.h"

/* Load all active accounts from binary file.
   Returns 1 on success, 0 if file doesn't exist yet (first run). */
int load_accounts(Account accounts[], int *count) {
    FILE *fp = fopen(DATA_FILE, "rb");
    if (!fp) {
        *count = 0;
        return 0;
    }

    *count = 0;
    Account tmp;
    while (fread(&tmp, sizeof(Account), 1, fp) == 1) {
        if (*count < MAX_ACCOUNTS) {
            accounts[(*count)++] = tmp;
        }
    }
    fclose(fp);
    return 1;
}

/* Write all accounts (including inactive) back to file. */
int save_accounts(Account accounts[], int count) {
    FILE *fp = fopen(DATA_FILE, "wb");
    if (!fp) return 0;

    for (int i = 0; i < count; i++) {
        fwrite(&accounts[i], sizeof(Account), 1, fp);
    }
    fclose(fp);
    return 1;
}

/* Return index of account with matching acc_no, or -1 if not found. */
int find_account(Account accounts[], int count, const char *acc_no) {
    for (int i = 0; i < count; i++) {
        if (accounts[i].active && strcmp(accounts[i].acc_no, acc_no) == 0)
            return i;
    }
    return -1;
}
