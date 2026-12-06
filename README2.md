# Product Return & Refund Validator

A C++ console application for the **E-commerce** domain that validates product return requests using **custom exception handling** and logs every outcome using **file handling**.

## Problem Statement

Create a return-processing module. A return request is valid only if:

1. The product category allows returns
2. The return window (a `const` member) has not expired
3. The product is unused

Invalid requests throw specific exceptions (`WindowExpiredException`, `NonReturnableException`, etc.). Approved refunds and rejection reasons are written to a file, which the program can later read and summarise.

## Objective

Use **exception handling** to enforce business rules and **file handling** to log outcomes.

## OOP Concepts Used

- **Classes & Objects**: `Product`, `Order`, `CategoryRule`, `ReturnProcessor`
- **Const members**: `returnWindowDays` and `returnable` in `CategoryRule`
- **Inheritance**: all custom exceptions derive from `ReturnException`, which derives from `std::exception`
- **Exception handling**: custom exceptions, multiple `catch` blocks, `throw`
- **File handling**: `ofstream` (append mode) to write logs, `ifstream` to read and summarise
- **Encapsulation**: private data members with getters

## Category Rules

| Category    | Returnable | Return Window |
|-------------|------------|---------------|
| Electronics | Yes        | 10 days       |
| Clothing    | Yes        | 30 days       |
| Books       | Yes        | 7 days        |
| Grocery     | No         | N/A           |
| Innerwear   | No         | N/A           |

## Custom Exceptions

| Exception                  | Thrown when                             |
|----------------------------|-----------------------------------------|
| `NonReturnableException`   | Category does not allow returns         |
| `WindowExpiredException`   | Days since purchase exceed the window   |
| `ProductUsedException`     | Product has been used                   |
| `OrderNotFoundException`   | Order ID does not exist                 |

## Project Structure

```
.
├── return_validator.cpp     # Source code
├── sample_returns_log.txt   # Example log output
├── README.md
└── .gitignore
```

`returns_log.txt` is generated automatically when you run the program.

## How to Compile and Run

**Requirements:** a C++ compiler with C++11 support (g++, clang, or MSVC).

```bash
g++ -std=c++11 return_validator.cpp -o return_validator
./return_validator          # Windows: return_validator.exe
```

## Usage

```
===== Product Return & Refund Validator =====
1. View orders
2. Request a return
3. View summary (from log file)
4. Exit
```

1. Choose **1** to see the sample orders (IDs 101 to 106).
2. Choose **2**, then enter an Order ID and the number of days since purchase.
3. Choose **3** to read `returns_log.txt` and print the summary.

## Sample Log (`returns_log.txt`)

```
APPROVED|101|Bluetooth Headphones|Electronics|2499.00|Refund issued
REJECTED|102|Cotton T-Shirt|Clothing|799.00|WindowExpired: Return window expired (45 days since purchase, allowed 30)
REJECTED|103|Basmati Rice 5kg|Grocery|650.00|NonReturnable: Category 'Grocery' does not allow returns
REJECTED|105|Smart Watch|Electronics|7999.00|ProductUsed: Product 'Smart Watch' has been used
APPROVED|104|C++ Programming Book|Books|550.00|Refund issued
```

## Sample Summary Report

```
========== RETURNS SUMMARY ==========
Total requests   : 5
Approved         : 2
Rejected         : 3
Total refunded   : Rs. 3049.00
Rejection reasons:
  - NonReturnable  : 1
  - ProductUsed    : 1
  - WindowExpired  : 1
=====================================
```

## Future Improvements

- Load products and orders from a file or database
- Partial refunds and restocking fees
- Date-based window checking using real purchase dates
- Unit tests for each exception path
- GUI or web front end

## Author

**Your Name**: replace with your name, college and year.

## License

This project is for educational purposes. Licensed under the MIT License.
