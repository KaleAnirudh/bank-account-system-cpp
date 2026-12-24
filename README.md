# Bank Account System (C++)

A console-based banking system built in C++ using Object-Oriented Programming. This is a beginner project to practice classes, objects, and file handling.

> ✅ **Status:** Core features complete

## Features

- [x] Account class with deposit, withdraw, and balance check
- [x] Deposit and withdraw report success or failure to the caller
- [x] Validated amount input (rejects letters, zero, and negative numbers)
- [x] User-driven deposit and withdraw
- [x] Account number input validated to the 12-digit range (900000000000 to 999999999999)
- [x] Transaction history for each account
- [x] Bank class with account search and random number generation
- [x] Bank creates accounts with unique 12-digit numbers
- [x] Deposit, withdraw, show balance, and show history through Bank
- [x] Money transfer between accounts
- [x] Menu-driven interface
- [x] Input validation for menu choices and account type
- [x] Input validation for account holder name (letters and spaces only)
- [x] Save all accounts to a file on exit
- [x] Load all accounts from the file on startup
- [x] Guard against damaged or empty lines in the data file

## Current Progress

- `Account` class works with `deposit`, `withdraw`, `check_bal`, and `ShowHistory`.
- `deposit` and `withdraw` return `true` or `false` and print nothing, so the caller decides what to show.
- `Transaction` class records the type, amount, and balance after each operation.
- Each account owns its history as a `vector<Transaction>`, starting with an "Opening deposit" line.
- Failed deposits and withdrawals are not recorded.
- `get_amount` and `get_acc_num` keep asking until the user enters a valid value, without crashing or looping forever on letters.
- `valid_name` accepts only letters and spaces, and requires at least one letter. Empty names, blank names, digits, and symbols are refused.
- `Bank` holds all accounts in a `vector<Account>` and finds an account by number with `findAccount` (returns the position, or -1).
- `Bank` generates random 12-digit account numbers with `generateNumber` and guarantees uniqueness in `createAcc` by generating again if a number already exists.
- `Bank` provides `deposit`, `withdraw`, `showBalance`, and `showHistory`. Each one finds the account by number and passes the work to it, and returns `false` if the account doesn't exist.
- `Bank::transfer` checks that both accounts exist, that they are different, and that the withdraw from the sender succeeds, and only then deposits into the receiver. A failed transfer changes nothing.
- A menu loop in `main()` shows seven options and repeats until the user chooses Exit.
- Invalid menu input such as letters or out-of-range numbers is discarded and the menu is shown again.
- Each option checks that the account exists before asking for an amount, and shows a clear message if it does not.
- Account type is chosen from a small menu (Saving or Current) instead of free text.
- On Exit, `Bank::saveFile` writes every account and its full history to `bank.txt`. Each class writes its own part: `Bank` opens the file, `Account` writes its block, and `Transaction` writes one history line.
- On startup, `Bank::loadFile` reads `bank.txt` and rebuilds every account with its history, before the menu appears. If the file does not exist yet, the bank starts empty.
- Loaded accounts are built with a second constructor that does not add a new "Opening deposit" record, and `AddRecord` restores the saved history.
- `loadFile` skips blank lines, malformed history lines, history lines that appear before any account, and lines whose numbers cannot be read, so a damaged file does not crash the program.

## Concepts Used

- Classes and objects
- Encapsulation (private data, public functions)
- Constructors and constructor overloading
- Returning `bool` to report success or failure
- Input validation with `cin.fail()`, `cin.clear()`, and `cin.ignore()`
- Handling leftover input between `cin >>` and `getline`
- Checking characters with `isalpha` from `<cctype>`
- `vector` (STL) for transaction history and account storage
- Range-based `for` loop with `const auto&`
- `const` member functions
- Linear search over a `vector`
- Random number generation with `<random>` (`mt19937_64`, `uniform_int_distribution`)
- Delegation: Bank finds the account, the Account does the work
- Check everything first, move money last (safe transfer order)
- Menu loop with `while` and `switch`
- File output with `ofstream` and file input with `ifstream`
- Reading a file line by line with `getline`
- Parsing text with `substr` and `find`, and converting with `stoll`
- Exception handling with `try` and `catch`

## Project Structure

```
bank-account-system-cpp/
├── Bank_Account_System.cpp
├── README.md
└── .gitignore
```

`bank.txt` is created by the program when you exit. It holds account data, so it is not stored in the repository.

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

Choose option 7 (Exit) to save your data. Closing the window without choosing Exit does not save.

## Menu

```
1. Create a New Account
2. Deposit Money
3. Withdraw Money
4. Transfer Money
5. Show balance in your account
6. Statement of your account
7. Exit from Bank
```

## Data File Format

Accounts are saved to `bank.txt`. Each account is a block that starts with a marker line:

```
===ACCOUNT===
Name: Anirudh Kale
Type: Saving
Number: 933636694511
Balance: 600
History:
Opening deposit|500|500
Deposit|200|700
Withdraw|100|600
```

Each history line is `type|amount|balance after`.

## Design

| Class / Function | Responsibility |
|---|---|
| `Transaction` | Records one history line: type, amount, and balance after. Prints itself and writes itself to the file. |
| `Account` | Stores holder name, account type, account number, balance, and its own history. Handles deposit, withdraw, history display, and writing its own block to the file. |
| `Bank` | Holds all accounts. Creates accounts with unique random numbers, finds accounts, handles deposit, withdraw, transfer, balance, and history by account number, and saves and loads the data file. |
| `get_amount` | Reads an amount and repeats until it is a valid positive number. |
| `get_acc_num` | Reads an account number and repeats until it is within the 12-digit range. |
| `valid_name` | Checks that a name has only letters and spaces, and at least one letter. |
| `main()` | Loads the data, runs the menu loop, calls the Bank functions, and saves on exit. |

## Rules

- Amounts must be positive.
- Withdrawals fail if funds are insufficient.
- Account numbers are 12-digit numbers (`long long`).
- Account numbers generated by Bank are unique, including against loaded accounts.
- Account holder names contain only letters and spaces.
- Operations on an account number that doesn't exist are refused with a message.
- Transfers fail if either account doesn't exist, if both are the same, or if the sender has insufficient balance.
- Invalid input must not crash the program.

## Known Limitations

- Data is saved only when you choose Exit. Closing the window loses any changes since the last save.
- Names such as `O'Brien` or `Mary-Ann` are rejected.
- A damaged `Number:` or `Balance:` line is skipped, so that account may load with a wrong value.
- There are no PINs, so anyone who knows an account number can use the account.
- Very large amounts could overflow `long long`.

## Future Improvements

- Save after every operation, not only on Exit
- Allow apostrophes and hyphens in names
- Date and time on each transaction
- Other account number and holder name on transfer lines
- PIN-protected accounts
- Savings and current account types (interest, overdraft)
- Admin mode to list or delete accounts

## Author

Anirudh Kale ([@KaleAnirudh](https://github.com/KaleAnirudh))
