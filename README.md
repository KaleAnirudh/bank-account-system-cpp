# Bank Account System (C++)

A console-based banking system built in C++ using Object-Oriented Programming. This is a beginner project to practice classes, objects, and file handling.

> 🚧 **Status:** Work in progress

## Features

- [x] Account class with deposit, withdraw, and balance check
- [ ] Transaction history for each account
- [ ] Bank class to manage multiple accounts
- [ ] Unique 12-digit account number generation
- [ ] Money transfer between accounts
- [ ] Menu-driven interface
- [ ] Save and load data from a file
- [ ] Input validation

## Concepts Used

- Classes and objects
- Encapsulation (private data, public functions)
- Constructors
- `vector` (STL), planned for transaction history
- File handling with `fstream` (planned)

## Project Structure

```
bank-account-system-cpp/
├── Bank_Account_System.cpp
├── README.md
└── .gitignore
```

## How to Compile and Run

Make sure you have a C++ compiler such as `g++` installed.

**Linux / macOS**

```bash
g++ Bank_Account_System.cpp -o bank
./bank
```

**Windows**

```bash
g++ Bank_Account_System.cpp -o bank.exe
bank.exe
```

## Planned Design

| Class | Responsibility |
|---|---|
| `Account` | Stores holder name, account type, account number, and balance. Handles deposit and withdraw. |
| `Transaction` | Records type, amount, date, and account number for the history. |
| `Bank` | Holds all accounts, creates them with unique numbers, handles transfers and file storage. |

## Rules

- Amounts must be positive.
- Withdrawals and transfers fail if funds are insufficient.
- Transfers fail if either account doesn't exist or both are the same.
- Account numbers are unique 12-digit numbers (`long long`).
- Invalid input must not crash the program.

## Future Improvements

- PIN-protected accounts
- Savings and current account types (interest, overdraft)
- Timestamps on transactions
- Admin mode to list or delete accounts

## Author

Anirudh Kale ([@KaleAnirudh](https://github.com/KaleAnirudh))
