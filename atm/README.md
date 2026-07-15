# ATM Simulation System
### BCA 2nd Semester Project — Gomendra Multiple College
**Students:** Mamata Ghimiri, Pustika Yadav, Punnam Adhikari

---

## How to Compile

### Dev-C++ / Code::Blocks
1. Open the IDE
2. Create a new **C project** (not C++)
3. Add all `.c` files from the `src/` folder to the project
4. Build and run

### Command Line (MinGW GCC)
```
gcc -Wall -std=c11 src/main.c src/utils.c src/file_io.c src/auth.c src/account.c src/admin.c -o atm.exe
atm.exe
```

---

## Demo Accounts (created on first run)

| Account No. | Name             | PIN  | Balance    |
|-------------|------------------|------|------------|
| 1001        | Mamata Ghimire   | 1234 | Rs. 5000   |
| 1002        | Pustika Yadav    | 4321 | Rs. 3000   |
| 1003        | Punnam Adhikari  | 0000 | Rs. 1500   |

**Admin Password:** `admin123`

---

## Features
- User login with PIN (masked input, 3 attempts)
- Check balance
- Deposit & Withdraw (with balance validation)
- Change PIN (old PIN required)
- Mini statement (last 5 transactions)
- Admin panel — view all accounts, add account, delete account
- Binary file storage (`accounts.dat`) — data persists between runs

---

## File Structure
```
atm/
├── src/
│   ├── types.h       — shared structs and constants
│   ├── utils.h/c     — colors, screen, PIN masking
│   ├── file_io.h/c   — binary file read/write
│   ├── auth.h/c      — user and admin login
│   ├── account.h/c   — all use
│   ├── admin.h/c     — admin panel
│   └── main.c        — entry point
├── Makefile
└── README.md
```
