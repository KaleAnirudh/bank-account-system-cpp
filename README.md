# Bank Account System (C++)

A console-based banking system built in C++ using Object-Oriented Programming. This is a beginner project to practice classes, objects, and file handling.

> 🚧 **Status:** Work in progress

## Features

- [x] Account class with deposit, withdraw, and balance check
- [x] Deposit and withdraw report success or failure to the caller
- [x] Validated amount input (rejects letters, zero, and negative numbers)
- [x] User-driven deposit and withdraw in `main()`
- [x] Account number input validated to the 12-digit range (900000000000 to 999999999999)
- [x] Transaction history for each account
- [x] Bank class with account search and random number generation
- [x] Bank creates accounts and `main()` uses it
- [x] Unique 12-digit account number generation (by Bank)
- [x] Deposit, withdraw, show balance, and show history through Bank
- [ ] Money transfer between accounts
- [ ] Menu-driven interface
- [ ] Save and load data from a file# Bank Account System (C++)

A console-based banking system built in C++ using Object-Oriented Programming. This is a beginner project to practice classes, objects, and file handling.

> 🚧 **Status:** Work in progress

## Features

- [x] Account class with deposit, withdraw, and balance check
- [x] Deposit and withdraw report success or failure to the caller
- [x] Validated amount input (rejects letters, zero, and negative numbers)
- [x] User-driven deposit and withdraw in `main()`
- [x] Account number input validated to the 12-digit range (900000000000 to 999999999999)
- [x] Transaction history for each account
- [x] Bank class with account search and random number generation
- [x] Bank creates accounts and `main()` uses it
- [x] Unique 12-digit account number generation (by Bank)
- [x] Deposit, withdraw, show balance, and show history through Bank
- [x] Money transfer between accounts
- [ ] Menu-driven interface
- [ ] Save and load data from a file
- [ ] Input validation for names, account type, and menu choices

## Current Progress

- `Account` class works with `deposit`, `withdraw`, `check_bal`, and `ShowHistory`.
- `deposit` and `withdraw` return `true` or `false` and print nothing, so the caller decides what to show.
- `Transaction` class records the type, amount, and balance after each operation.
- Each account owns its history as a `vector<Transaction>`, starting with an "Opening deposit" line.
- Failed deposits and withdrawals are not recorded.
- `get_amount` and `get_acc_num` keep asking until the user enters a valid value, without crashing or looping forever on letters.
- `Bank` holds all accounts in a `vector<Account>` and finds an account by number with `findAccount` (returns the position, or -1).
- `Bank` generates random 12-digit account numbers with `generateNumber` and guarantees uniqueness in `createAcc` by generating again if a number already exists.
- `Bank` provides `deposit`, `withdraw`, `showBalance`, and `showHistory`. Each one finds the account by number and passes the work to it, and returns `false` if the account doesn't exist.
- `Bank::transfer` moves money from one account to another. It fails if either account doesn't exist, if both accounts are the same, or if the sender has insufficient funds. It reuses `withdraw` and `deposit`, so both accounts record the transfer in their history.
- `main()` currently tests transfers between two accounts, a transfer to the same account, and a transfer to an account that doesn't exist.

## Concepts Used

- Classes and objects
- Encapsulation (private data, public functions)
- Constructors
- Returning `bool` to report success or failure
- Input validation with `cin.fail()`, `cin.clear()`, and `cin.ignore()`
- `vector` (STL) for transaction history and account storage
- Range-based `for` loop with `const auto&`
- `const` member functions
- Linear search over a `vector`
- Random number generation with `<random>` (`mt19937_64`, `uniform_int_distribution`)
- Delegation: Bank finds the account, the Account does the work
- Reusing existing functions to build a bigger operation (transfer = withdraw + deposit)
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

## Design

| Class / Function | Responsibility |
|---|---|
| `Transaction` | Records one history line: type, amount, and balance after. Prints itself with `print()`. |
| `Account` | Stores holder name, account type, account number, balance, and its own history. Handles deposit, withdraw, and history display. |
| `Bank` | Holds all accounts. Creates accounts with unique random numbers, finds accounts, and handles deposit, withdraw, balance, history, and transfer by account number. File storage is planned. |
| `get_amount` | Reads an amount and repeats until it is a valid positive number. |
| `get_acc_num` | Reads an account number and repeats until it is within the 12-digit range. |

## Rules

- Amounts must be positive.
- Withdrawals fail if funds are insufficient.
- Account numbers are 12-digit numbers (`long long`).
- Account numbers generated by Bank are unique.
- Operations on an account number that doesn't exist fail.
- Invalid input must not crash the program.
- Transfers fail if either account doesn't exist, both accounts are the same, or the sender has insufficient funds.

## Future Improvements

- Menu-driven interface
- Save and load accounts from a file
- Date and time on each transaction
- Other account number and holder name on transfer lines (so history shows "Transfer to / from ...", not just Withdraw / Deposit)
- PIN-protected accounts
- Savings and current account types (interest, overdraft)
- Admin mode to list or delete accounts

## Author

Anirudh Kale ([@KaleAnirudh](https://github.com/KaleAnirudh))
- [ ] Input validation for names, account type, and menu choices

## Current Progress

- `Account` class works with `deposit`, `withdraw`, `check_bal`, and `ShowHistory`.
- `deposit` and `withdraw` return `true` or `false` and print nothing, so the caller decides what to show.
- `Transaction` class records the type, amount, and balance after each operation.
- Each account owns its history as a `vector<Transaction>`, starting with an "Opening deposit" line.
- Failed deposits and withdrawals are not recorded.
- `get_amount` and `get_acc_num` keep asking until the user enters a valid value, without crashing or looping forever on letters.
- `Bank` holds all accounts in a `vector<Account>` and finds an account by number with `findAccount` (returns the position, or -1).
- `Bank` generates random 12-digit account numbers with `generateNumber` and guarantees uniqueness in `createAcc` by generating again if a number already exists.
- `Bank` provides `deposit`, `withdraw`, `showBalance`, and `showHistory`. Each one finds the account by number and passes the work to it, and returns `false` if the account doesn't exist.

## Concepts Used

- Classes and objects
- Encapsulation (private data, public functions)
- Constructors
- Returning `bool` to report success or failure
- Input validation with `cin.fail()`, `cin.clear()`, and `cin.ignore()`
- `vector` (STL) for transaction history and account storage
- Range-based `for` loop with `const auto&`
- `const` member functions
- Linear search over a `vector`
- Random number generation with `<random>` (`mt19937_64`, `uniform_int_distribution`)
- Delegation: Bank finds the account, the Account does the work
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

## Design

| Class / Function | Responsibility |
|---|---|
| `Transaction` | Records one history line: type, amount, and balance after. Prints itself with `print()`. |
| `Account` | Stores holder name, account type, account number, balance, and its own history. Handles deposit, withdraw, and history display. |
| `Bank` | Holds all accounts. Creates accounts with unique random numbers, finds accounts, and handles deposit, withdraw, balance, and history by account number. Transfers and file storage are planned. |
| `get_amount` | Reads an amount and repeats until it is a valid positive number. |
| `get_acc_num` | Reads an account number and repeats until it is within the 12-digit range. |

## Rules

- Amounts must be positive.
- Withdrawals fail if funds are insufficient.
- Account numbers are 12-digit numbers (`long long`).
- Account numbers generated by Bank are unique.
- Operations on an account number that doesn't exist fail.
- Invalid input must not crash the program.
- Transfers fail if either account doesn't exist or both are the same. *(planned)*

## Future Improvements

- Date and time on each transaction
- Other account number and holder name on transfer lines
- PIN-protected accounts
- Savings and current account types (interest, overdraft)
- Admin mode to list or delete accounts

## Author

Anirudh Kale ([@KaleAnirudh](https://github.com/KaleAnirudh))
