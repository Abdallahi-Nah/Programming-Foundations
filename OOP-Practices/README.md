# Bank System (OOP Practices)

A console bank management system written in C++ to practice object-oriented programming.

## Features

- **Clients:** list, add, delete, update, find
- **Transactions:** deposit, withdraw, transfer, total balances, transfer log
- **Users:** list, add, delete, update, find, with permissions
- **Login:** login screen and login register
- **Currency exchange:** list, find, update rate, currency calculator

## Requirements

- Linux
- `g++`
- `make`

## Build and run

Run these commands from the project root, because the program reads its files from `data/`.

| Command | Action |
|---|---|
| `make` | Build `build/bank` |
| `make run` | Build and run the program |
| `make test` | Run the input validation test (asks for keyboard input) |
| `make clean` | Delete `build/` |

## Project structure

```
.
├── main.cpp
├── Makefile
├── data/                  # data files (not in Git)
├── docs/                  # library reference (PDF)
├── tests/
└── libraries/
    ├── core/              # BankClient, User, Person, Currency, LoginRegister, Global
    ├── lib/               # Date, String, InputValidate, Util
    └── screens/           # main, login, logout and shared screens
        ├── client/
        ├── currencies/
        ├── transactions/
        └── user/
```

## Data files

`data/` is not tracked by Git. The program uses these files, with fields separated by `#//#`:

- `Clients.txt`
- `Users.txt`
- `Currencies.txt`
- `LoginRegister.txt`
- `TransferLog.txt`

After a fresh clone, copy your own `data/` folder into the project. You need at least one user in `Users.txt` to log in.

## Permissions

A user's permissions are the sum of these values. `-1` gives full access.

| Permission | Value |
|---|---|
| List clients | 1 |
| Add client | 2 |
| Delete client | 4 |
| Update client | 8 |
| Find client | 16 |
| Transactions | 32 |
| Manage users | 64 |
| Login register | 128 |
| Currency exchange | 256 |

## Security note

Passwords in `Users.txt` are encrypted with a simple character shift. This is for learning only and is not secure for real use.
