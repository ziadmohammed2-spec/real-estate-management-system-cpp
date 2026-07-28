# Real Estate Management System in C++

A console-based real estate management system developed as an academic C++ project. It uses manually implemented singly linked lists and text-file persistence to manage users, properties, sales, rentals, and reports.

## Features

- Owner and administrator authentication
- Add, update, list, search, and delete users and properties
- Browse available properties using location, type, and price filters
- Property purchase and rental workflows
- Rental date-overlap validation
- Sales and rental history
- Property reports and date-range revenue statistics
- Persistent storage using CSV-style text files
- Cascading deletion of related sales and rental records

## Concepts Demonstrated

- Object-oriented programming
- Pointers and dynamic memory allocation
- Singly linked lists
- File input and output
- Searching and filtering
- Data validation and menu-driven application design

## Build and Run on Windows

### Visual Studio Developer Command Prompt

```bat
build.bat
run.bat
```

The program reads and writes `users.txt`, `properties.txt`, `sales.txt`, and `rentals.txt` from the repository root, so run it through `run.bat` or keep the working directory at the repository root.

### CMake

```bat
cmake -S . -B build
cmake --build build --config Release
```

When running a CMake-generated executable, set its working directory to the repository root so it can find the data files.

## Demo Login

| Role | User ID | Password |
|---|---:|---|
| Administrator | `2` | `admin` |
| Owner | `1` | `1234` |
| Owner | `3` | `2222` |

The credentials and phone numbers are fictional demonstration data.

## Data Files

- `users.txt`: users, credentials, contacts, and roles
- `properties.txt`: property type, location, price, status, and owner
- `sales.txt`: completed purchases
- `rentals.txt`: rental periods and tenants

## Current Limitations

- Passwords are stored as plain text because this is a local academic console project.
- Text parsing assumes valid comma-separated records.
- The source is currently kept in one file; a future refactor could separate users, properties, sales, rentals, and menus into dedicated classes and files.

## Suggested Improvements

- Hash passwords and separate authentication from domain logic
- Replace raw owning pointers with safer containers or smart pointers
- Add automated tests and stronger input validation
- Split the source into headers and implementation files
- Replace text files with SQLite or another relational database

## Author

Ziad Mohamed
