# Bank Management System (C++ Console App)

A console-based banking system written in C++ with an object-oriented design. It manages bank clients, transactions, system users with permissions, and currency exchange. Data is stored in plain text files, so no database is needed.

## Features

**Clients**
- List, add, find, update and delete clients
- Each client has a name, email, phone, account number, PIN and balance

**Transactions**
- Deposit and withdraw
- Transfer between two accounts, with every transfer saved to a transfer log
- Total balances report

**Users and permissions**
- List, add, find, update and delete system users
- Permission flags per user (full access or any mix of: list, add, delete, update, find clients, transactions, manage users, login register)
- Menu options are blocked when the logged-in user lacks the permission

**Currency exchange**
- List all currencies with their rates
- Find a currency by code or country
- Update a currency rate
- Currency calculator to convert between any two currencies

**Login register**
- Every successful login is recorded with date, time, username and permissions
- Viewable from the main menu by users who have access

## Project structure

| File | Purpose |
|------|---------|
| `main.cpp` | Entry point, runs the login loop |
| `clsPerson.h`, `clsBankClient.h`, `clsUser.h`, `clsCurrency.h`, `clsTransfer.h`, `clsTransferLog.h` | Core business classes |
| `clsString.h`, `clsDate.h`, `clsUtil.h`, `clsInputValidate.h` | Helper libraries (strings, dates, utilities, input validation) |
| `clsScreen.h` | Base class for all screens (header and shared layout) |
| `cls*Screen.h` | One class per screen (login, main menu, clients, transactions, users, currency, login register) |
| `GlobalCurrentUser.h`, `InterfaceCommunication.h` | Current session user and shared interface helpers |
| `Clients.txt`, `Users.txt`, `Currencies.txt`, `TransferLog.txt`, `LoginRegister.txt` | Data files |

## Build and run

The code uses Microsoft-specific features (`__declspec(property)`), so it builds with **MSVC (Visual Studio)**. It is header-only apart from `main.cpp`.

**Visual Studio:** create an empty C++ Console App, add all `.h` files and `main.cpp`, then build and run (Ctrl+F5).

**Command line (Developer Command Prompt for VS):**

```bat
cl /EHsc /std:c++17 main.cpp /Fe:bank.exe
bank.exe
```

Run it from the project folder so it can find the `.txt` data files. Plain `g++` will not compile it because of the MSVC-only property syntax.

## Default login

| Username | Password |
|----------|----------|
| `Admin` | `123456` |

The Admin user has full permissions. Other sample users are listed in `Users.txt`.

## Sample data

All `.txt` files are **sample data** for demonstration only. Names, emails, phone numbers and passwords are made up. Delete or edit them to start fresh. Each record is one line with fields separated by `#//#`.
