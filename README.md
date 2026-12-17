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
- `vector` (STL)
- File handling with `fstream` (planned)

## How to Compile and Run

Make sure you have a C++ compiler such as `g++` installed.

```bash
g++ main.cpp -o bank
./bank
```

On Windows:

```bash
g++ main.cpp -o bank.exe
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
- Account numbers are unique 12-digit numbers.

## Future Improvements

- PIN-protected accounts
- Savings and current account types (interest, overdraft)
- Admin mode

## Author

Anirudh Kale
