# Bank Account System (C++)

A console-based banking system built in C++ using Object-Oriented Programming. This is a beginner project to practice classes, objects, and file handling.

> 🚧 **Status:** Work in progress

## Features

- [x] Account class with deposit, withdraw, and balance check
- [x] Deposit and withdraw report success or failure to the caller
- [x] Validated amount input (rejects letters, zero, and negative numbers)
- [ ] User-driven deposit and withdraw in `main()` (next task)
- [ ] Transaction history for each account
- [ ] Bank class to manage multiple accounts
- [ ] Unique 12-digit account number generation
- [ ] Money transfer between accounts
- [ ] Menu-driven interface
- [ ] Save and load data from a file
- [ ] Input validation for names, account type, and menu choices

## Current Progress

- `Account` class is working with `deposit`, `withdraw`, and `check_bal`.
- `deposit` and `withdraw` return `true` or `false` and print nothing, so the caller decides what to show.
- `get_amount` helper keeps asking until the user enters a valid positive number, and it does not crash or loop forever on letters.

## Concepts Used

- Classes and objects
- Encapsulation (private data, public functions)
- Constructors
- Returning `bool` to report success or failure
- Input validation with `cin.fail()`, `cin.clear()`, and `cin.ignore()`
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

| Class / Function | Responsibility |
|---|---|
| `Account` | Stores holder name, account type, account number, and balance. Handles deposit and withdraw. |
| `get_amount` | Reads an amount from the user and repeats until it is a valid positive number. |
| `Transaction` (planned) | Records type, amount, date, and account number for the history. |
| `Bank` (planned) | Holds all accounts, creates them with unique numbers, handles transfers and file storage. |

## Rules

- Amounts must be positive.
- Withdrawals and transfers fail if funds are insufficient.
- Transfers
