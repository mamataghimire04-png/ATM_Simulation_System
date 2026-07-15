#ifndef TYPES_H
#define TYPES_H

#define MAX_ACCOUNTS     50
#define MAX_TRANSACTIONS 5
#define NAME_LEN         50
#define PIN_LEN          5      /* 4-digit PIN + null */
#define ACC_LEN          10     /* account number string */
#define ADMIN_PASSWORD   "admin123"
#define DATA_FILE        "accounts.dat"

/* Transaction types */
#define TXN_DEPOSIT    1
#define TXN_WITHDRAW   2

typedef struct {
    int  type;          /* TXN_DEPOSIT or TXN_WITHDRAW */
    float amount;
} Transaction;

typedef struct {
    char  acc_no[ACC_LEN];
    char  name[NAME_LEN];
    char  pin[PIN_LEN];
    float balance;
    Transaction history[MAX_TRANSACTIONS];
    int   txn_count;    /* how many transactions recorded (0-5, circular) */
    int   txn_head;     /* index of oldest transaction */
    int   active;       /* 1 = active, 0 = deleted */
} Account;

#endif
