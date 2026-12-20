# Banking and Amazon Shopping System (C++)

A menu-driven **C++ console application** that combines a simulated banking system with an Amazon-style shopping cart and checkout process. The project demonstrates object-oriented programming, class relationships, encapsulation, friend classes, dynamic memory allocation, pointers, arrays of structures, validation and transaction workflows.

The application has three main objects:
- **PNB_bank** — maintains the customer's simulated account, balance and password.
- **HDFC_bank** — provides a second simulated account from which funds can be transferred to the PNB account.
- **amazon** — manages the product catalogue, shopping cart, stock quantities and checkout.

> **Important:** This is an educational simulation. It does not connect to real bank accounts, Amazon, payment gateways or external services. Account details, passwords, product data and balances exist only while the program is running.

---

## Table of Contents

- [Project Overview](#project-overview)
- [Objectives](#objectives)
- [Features](#features)
- [System Architecture](#system-architecture)
- [Class Diagram](#class-diagram)
- [Banking Module](#banking-module)
- [Shopping Module](#shopping-module)
- [Checkout and Fund Transfer](#checkout-and-fund-transfer)
- [Program Workflow](#program-workflow)
- [OOP Concepts Demonstrated](#oop-concepts-demonstrated)
- [Data Structures and Memory Management](#data-structures-and-memory-management)
- [Repository Structure](#repository-structure)
- [Source Code Explanation](#source-code-explanation)
- [Build and Run](#build-and-run)
- [Sample Menu](#sample-menu)
- [Testing Checklist](#testing-checklist)
- [Current Limitations](#current-limitations)
- [Future Enhancements](#future-enhancements)
- [Disclaimer](#disclaimer)

## Project Overview

This project brings two common application workflows into one console program.

### Banking workflow

The user creates or sets a password and can perform basic operations on a simulated PNB account:
- Set, verify and change the password.
- Deposit money after password verification.
- Withdraw money after password verification.
- View the current balance.
- Use the forgot-password flow to set a replacement password.

A separate HDFC account is initialized with a simulated balance. It can transfer funds to the PNB account after password verification.

### Shopping workflow

At startup, the user enters the product catalogue, including each product's name, price, available quantity and product ID. The shopping module lets the user:
- View available product names.
- Inspect an individual product's details.
- Add a selected product and quantity to the cart.
- View cart contents and total cost.
- Remove a cart item and return its quantity to stock.
- Pay using the PNB balance.
- Request an HDFC-to-PNB transfer when the PNB balance is insufficient.

## Objectives

- Build a menu-driven C++ application using multiple classes.
- Demonstrate encapsulation and controlled access to account data.
- Implement banking operations with password checks.
- Model a product catalogue and cart using structures, pointers and dynamic allocation.
- Track stock when products are added to or removed from the cart.
- Calculate cart totals and validate checkout against the available account balance.
- Demonstrate interaction between independent classes through references and friend-class access.

## Features

| Module | Feature | Implementation |
|---|---|---|
| PNB banking | Account initialization | Account number, name, PIN and starting balance are collected/initialized in the constructor. |
| PNB banking | Set/verify/change password | Password stored in the PNB object and compared during verification. |
| PNB banking | Deposit | Password-protected deposit with positive-amount validation and up to three verification attempts. |
| PNB banking | Withdraw | Password-protected withdrawal with amount and available-balance checks. |
| PNB banking | Balance enquiry | Displays the current simulated PNB balance. |
| PNB banking | Forgot password | Allows the user to enter and confirm a replacement password. |
| HDFC banking | Fund transfer | Transfers a valid amount from the HDFC simulated balance to PNB after password verification. |
| Shopping | Product catalogue | Product details are dynamically allocated and entered at runtime. |
| Shopping | Add to cart | Validates product index and quantity, updates cart quantity and reduces available stock. |
| Shopping | View cart | Displays each selected product, unit price, quantity, product ID and item total. |
| Shopping | Remove from cart | Removes a cart entry and restores its quantity to the product stock. |
| Shopping | Payment | Verifies the PNB password and checks whether the PNB balance can cover the cart total. |
| Checkout | Insufficient funds | Offers an HDFC-to-PNB transfer and rechecks the PNB balance before charging. |

## System Architecture

The main program creates one object for each module and routes the user's menu selection to the corresponding member function. The shopping object receives references to the banking objects during payment, allowing checkout to access the PNB balance and request an HDFC transfer.

```mermaid
flowchart TB
    U["User"] --> M["main.cpp - Main Menu"]
    M --> P["PNB_bank"]
    M --> H["HDFC_bank"]
    M --> A["amazon"]

    P --> PB["Password and Account Operations"]
    P --> BO["Deposit / Withdraw / Balance"]
    H --> FT["HDFC to PNB Fund Transfer"]
    A --> CAT["Product Catalogue"]
    A --> CART["Shopping Cart and Stock"]
    A --> PAY["Checkout and Payment"]

    PAY -->|"Verify password and debit"| P
    PAY -->|"If PNB balance is insufficient"| H
    H -->|"Transfer funds to PNB"| P
```

## Class Diagram

```mermaid
classDiagram
    class PNB_bank {
        -int accno
        -char name[100]
        -float balance
        -char pin[50]
        +PNB_bank()
        +deposit()
        +withdraw()
        +forget_password()
        +balance_enquiry()
        +set_password()
        +verify_password() int
        +change_password()
    }

    class HDFC_bank {
        -float amount
        +HDFC_bank()
        +fund_transfer(PNB_bank&)
    }

    class amazon {
        -int n
        -product* ptr
        -product* cart[100]
        -int cart_qty[100]
        -int cart_count
        -float total_cost
        +amazon()
        +~amazon()
        +display_product_name()
        +particular_product_details(int)
        +add_cart()
        +view_cart()
        +remove_cart()
        +payment(PNB_bank&, HDFC_bank&)
    }

    class product {
        +char product_name[100]
        +float product_cost
        +int product_quantity
        +int product_id
    }

    amazon *-- product
    amazon ..> PNB_bank : friend access / payment
    amazon ..> HDFC_bank : payment transfer
    HDFC_bank ..> PNB_bank : friend access / transfer
```

## Banking Module

### PNB account

The `PNB_bank` class stores:
- `accno` — account number.
- `name` — account holder's name.
- `balance` — current simulated balance.
- `pin` — password used for verification.

The constructor initializes the PNB balance to **1000.00** and asks the user for the account number, name and PIN.

| Function | Purpose |
|---|---|
| `set_password()` | Reads and sets the account password. |
| `verify_password()` | Compares the entered password with the stored password; returns 1 for a match and 0 otherwise. |
| `change_password()` | Checks the old password before storing a new one. |
| `forget_password()` | Reads a new password twice and updates it when both entries match. |
| `deposit()` | Verifies the password, validates a positive deposit amount and adds it to the balance. |
| `withdraw()` | Verifies the password, checks the amount and prevents withdrawal beyond the available balance. |
| `balance_enquiry()` | Displays the current PNB balance. |

### HDFC account

The `HDFC_bank` class represents a second simulated account. Its constructor initializes the HDFC balance to **5000**.

The `fund_transfer(PNB_bank &b)` function:
1. Requests the PNB account password.
2. Allows up to three verification attempts.
3. Displays the available HDFC balance.
4. Reads the transfer amount.
5. Rejects non-positive amounts or amounts greater than the HDFC balance.
6. Deducts the amount from HDFC and credits it to PNB.

The PNB and HDFC objects are simulations in the same running process. No real inter-bank transfer takes place.

## Shopping Module

The `amazon` class manages the product catalogue and shopping cart.

### Product catalogue

Each product is represented by a nested `product` structure:

| Member | Data type | Meaning |
|---|---|---|
| `product_name` | `char[100]` | Product name |
| `product_cost` | `float` | Unit price |
| `product_quantity` | `int` | Available stock |
| `product_id` | `int` | Product identifier |

During construction, the program asks how many products to create, allocates an array using `new product[n]`, and collects the details of each product.

### Add to cart

When the user selects a product:
1. The application displays the product list.
2. The selected index is checked against the catalogue size.
3. The product's details are displayed.
4. The requested quantity is checked to ensure it is positive and does not exceed available stock.
5. The product pointer and selected quantity are stored in the cart.
6. Available stock is reduced and the total cart cost is updated.

If the same product is selected again, its quantity is added to the existing cart entry rather than creating a duplicate entry.

### View cart

The cart view displays:
- Cart item number.
- Product name.
- Unit cost.
- Quantity selected.
- Product ID.
- Item total (unit cost × quantity).
- Overall cart total.

### Remove from cart

The user selects a cart item index. The program restores that item's quantity to the catalogue stock, subtracts its value from the cart total, shifts later entries to fill the removed position and decreases the cart count.

## Checkout and Fund Transfer

The `payment(PNB_bank &b, HDFC_bank &h)` function coordinates shopping checkout with both banking objects.

```mermaid
flowchart TD
    A["User selects Payment"] --> B{"Is cart empty?"}
    B -->|"Yes"| C["Display cart empty - return"]
    B -->|"No"| D["Display cart and total"]
    D --> E["Verify PNB password - up to 3 attempts"]
    E --> F{"Password verified?"}
    F -->|"No"| G["Cancel payment"]
    F -->|"Yes"| H{"PNB balance >= cart total?"}
    H -->|"Yes"| I["Deduct cart total from PNB"]
    H -->|"No"| J["Ask whether to transfer from HDFC"]
    J --> K{"User chooses transfer?"}
    K -->|"No"| L["Cancel payment"]
    K -->|"Yes"| M["Run HDFC-to-PNB transfer"]
    M --> N{"PNB balance now sufficient?"}
    N -->|"No"| L
    N -->|"Yes"| I
    I --> O["Display payment success and new balance"]
    O --> P["Clear cart and reset total"]
```

### Payment rules

- An empty cart cannot be paid.
- The PNB password must be verified; the checkout routine allows up to three attempts.
- If the PNB balance is sufficient, the cart total is deducted.
- If the PNB balance is insufficient, the user can decline the transfer or request an HDFC-to-PNB transfer.
- After a transfer, the PNB balance is checked again.
- The cart is cleared after successful payment.

If payment is cancelled, the cart remains available so the user can retry after arranging funds or changing the cart.

## Program Workflow

1. The program creates the PNB, HDFC and shopping objects.
2. The PNB constructor collects account details and initializes its starting balance.
3. The HDFC constructor initializes its simulated balance.
4. The shopping constructor asks for the product count and product details, then allocates the product array.
5. The main menu is displayed repeatedly.
6. The user chooses a banking operation or shopping operation.
7. For checkout, the shopping object interacts with the banking objects through references.
8. The program exits when the user selects `e`.

## OOP Concepts Demonstrated

| Concept | Where it appears |
|---|---|
| Classes and objects | `PNB_bank`, `HDFC_bank` and `amazon` classes; objects are created in `main()`. |
| Encapsulation | Account fields and cart-management fields are private by default (class members). |
| Member functions | Banking and shopping operations are implemented as class methods. |
| Constructors | Initialize account balances and collect initial account/product data. |
| Destructor | `amazon::~amazon()` releases the dynamically allocated product array. |
| Friend class | `amazon` and `HDFC_bank` are declared as friends of `PNB_bank` to access private banking data. |
| Forward declaration | `class PNB_bank;` allows `HDFC_bank` to declare a function taking a PNB reference before the full class definition. |
| References | Payment and fund-transfer functions accept bank objects by reference. |
| Dynamic memory allocation | The product catalogue is allocated using `new[]` and released using `delete[]`. |
| Pointers | The cart stores pointers to the original catalogue products. |

## Data Structures and Memory Management

The project uses a dynamically allocated product array and fixed-size cart arrays:

- `product *ptr` points to the dynamically allocated catalogue.
- `product *cart[100]` stores pointers to selected catalogue products.
- `int cart_qty[100]` stores the selected quantity for each cart entry.
- `cart_count` tracks the number of active cart entries.
- `total_cost` tracks the overall cart amount.

Storing pointers to the catalogue avoids making a second copy of each product in the cart. It also allows the cart to update and restore the stock quantity of the original product.

The `amazon` destructor calls `delete[] ptr` to release the allocated product array when the object is destroyed.

## Repository Structure

```text
Banking-and-Amazon-Shopping-System/
├── README.md
├── .gitignore
├── main.cpp
├── bank_class.h
├── bank_class.cpp
└── amazon_class.cpp
```

## Source Code Explanation

| File | Responsibility |
|---|---|
| `main.cpp` | Creates the three objects, displays the combined banking/shopping menu, reads the user's choice and dispatches to the selected operation. |
| `bank_class.h` | Declares the PNB, HDFC and amazon classes, the product structure, member functions, private members, friend relationships and forward declaration. |
| `bank_class.cpp` | Implements PNB account initialization, password operations, deposit, withdrawal, balance enquiry, forgot password, HDFC initialization and fund transfer. |
| `amazon_class.cpp` | Implements product entry, dynamic allocation, product display, cart addition, cart viewing, cart removal, checkout and cleanup. |

## Build and Run

### Linux / macOS

Open a terminal in the repository directory and compile all three implementation files:

```bash
g++ -std=c++11 -Wall -Wextra main.cpp bank_class.cpp amazon_class.cpp -o banking_shop
```

Run the program:

```bash
./banking_shop
```

### Windows (MinGW)

Compile:

```bash
g++ -std=c++11 -Wall -Wextra main.cpp bank_class.cpp amazon_class.cpp -o banking_shop.exe
```

Run:

```bash
./banking_shop.exe
```

The header file `bank_class.h` is included by the source files and should remain in the same directory unless the compiler include path is adjusted.

## Sample Menu

The application displays a combined menu similar to:

```text
BANK:
s - set_password
v - verify_password
c - change_password
d - deposit
w - withdraw
f - forget_password
b - balance enquiry

SHOP:
a - add_to_cart
m - my_cart
r - remove_from_cart
p - payment

e - exit
```

Both uppercase and lowercase choices are accepted by the main menu.

## Testing Checklist

### Banking tests
- [ ] PNB account details are collected during initialization.
- [ ] Correct password is accepted.
- [ ] Incorrect password is rejected.
- [ ] Password can be changed after verifying the old password.
- [ ] Forgot-password accepts matching new password entries.
- [ ] Deposit increases the PNB balance.
- [ ] Zero or negative deposit is rejected.
- [ ] Withdrawal decreases the balance when funds are sufficient.
- [ ] Withdrawal greater than the available balance is rejected.
- [ ] HDFC transfer validates the password and transfer amount.
- [ ] HDFC balance decreases and PNB balance increases after a successful transfer.

### Shopping tests
- [ ] Product catalogue accepts product details.
- [ ] Invalid product index is rejected.
- [ ] Valid quantity can be added to cart.
- [ ] Zero, negative or over-stock quantity is rejected.
- [ ] Adding the same product again updates its existing cart quantity.
- [ ] Cart view displays item totals and overall total.
- [ ] Removing a cart item restores product stock.
- [ ] Payment with sufficient PNB balance succeeds.
- [ ] Payment with insufficient funds offers the HDFC transfer option.
- [ ] Payment is cancelled when funds remain insufficient.
- [ ] Cart is cleared after successful payment.

## Current Limitations

- **In-memory data only:** Account information, passwords, balances, product catalogue, stock and cart are not saved to files or a database. They are lost when the program exits.
- **Educational authentication only:** Passwords are stored as plain character arrays and are not securely hashed or protected.
- **Simulated banking:** PNB and HDFC balances are local variables in C++ objects; there is no real bank integration.
- **Simulated shopping:** Product information is entered at runtime. There is no connection to Amazon or a real inventory service.
- **Fixed cart capacity:** The cart supports a maximum of 100 distinct entries.
- **Floating-point currency:** Monetary values use `float`; production financial software should use integer minor units or a suitable decimal representation.
- **Input handling needs hardening:** The current console input flow uses a mixture of formatted extraction and line input. Additional validation is needed for non-numeric input, oversized text and stream errors.
- **Password recovery is not identity-verified:** The forgot-password operation directly accepts a replacement password; it does not verify account ownership through a secure recovery mechanism.
- **No order history or receipt storage:** Completed payments clear the cart but do not create a persistent order record.

## Future Enhancements

- Add file handling or a database to persist account and product information.
- Store transaction history and generate purchase receipts.
- Add unique customer IDs and multiple account support.
- Replace plain-text passwords with secure password hashing and safer recovery.
- Use `double` or integer minor currency units with clear rounding rules.
- Replace fixed cart arrays with STL containers such as `std::vector`.
- Add stronger input validation and exception-safe memory management.
- Add product search, category filtering and stock updates.
- Add automated unit tests for banking, inventory and checkout operations.
- Separate the project into clearer modules and add a build system such as CMake.

## Disclaimer

This project is intended for **learning and demonstration of C++ object-oriented programming**. It is not a real banking application, payment processor or Amazon integration. Do not enter real banking credentials or use it to manage actual money.

---

**Language:** C++  
**Application type:** Menu-driven console application  
**Core topics:** OOP, classes, friend classes, pointers, dynamic memory allocation, banking simulation and shopping-cart management

**Author:** [Doranala Sathwik Sarma](https://github.com/Sarma-Doranala)
