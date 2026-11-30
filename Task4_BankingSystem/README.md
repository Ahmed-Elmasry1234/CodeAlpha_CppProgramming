# Banking System

CodeAlpha C++ Programming internship, Task 4.

An object-oriented banking system with customers, accounts and transactions.

## Features
- `Customer`, `Account`, `Transaction` and `Bank` classes
- Create and rename customers; open and close accounts
- Deposits, withdrawals and transfers between accounts
- Transaction history with the 10 latest transactions
- Data saved after every change

## Build and run

You need `g++` (C++17).

**Windows** (MinGW-w64 `g++` on PATH):

```bat
build.bat
bank.exe
```

**Linux / macOS**:

```bash
make
./bank
make test
```

`build.bat` and `make test` also run the automated tests in `tests/`.

## Project layout
- `src/bank.cpp`, `src/bank.hpp`: classes and rules
- `src/money.cpp`: exact money handling
- `src/storage.cpp`: saving and loading
- `src/main.cpp`: menu
- `tests/test_bank.cpp`: tests

## Design notes
- A transfer checks both accounts before changing either one.
- Balances are rebuilt from the transaction history when loading, so they cannot disagree.
- Money is stored as whole cents. Errors are reported with a `BankError` exception.
- The data file is `bank.db`. Another path can be given as the first argument.

## Limitations
- A learning project: no login or encryption, and the data file is plain text.
- One user at a time.
