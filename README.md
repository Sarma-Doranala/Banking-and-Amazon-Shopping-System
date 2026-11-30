# Banking & Amazon Shopping System (C++)

A menu-driven C++ console application combining basic banking operations with a shopping-cart and checkout workflow. It demonstrates object-oriented programming, dynamic memory allocation, class interactions, authentication checks, and transaction logic.

## Features

### Banking module (PNB simulation)
- Set, verify, and change a password
- Forgot-password workflow
- Deposit and withdrawal operations
- Balance enquiry
- Limited password-attempt checks for selected operations

### HDFC transfer simulation
- Simulated HDFC account balance
- Transfer funds to the PNB account
- Password verification before transfer
- Basic amount and balance validation

### Shopping module
- Dynamically allocated product list
- Display product list and individual product details
- Add products and quantities to a cart
- View cart and total bill
- Remove cart items and restore stock
- Checkout using simulated PNB balance
- Prompt for simulated HDFC-to-PNB transfer if funds are insufficient

## Concepts demonstrated
- Classes and objects
- Encapsulation and access control
- Friend classes
- Forward declaration
- Constructors and destructors
- Dynamic memory allocation (`new` and `delete[]`)
- Pointers and arrays of structures
- Interaction between classes
- Menu-driven programming

## Project structure

```text
.
├── README.md
├── .gitignore
├── main.cpp
├── bank_class.h
├── bank_class.cpp
└── amazon_class.cpp
```

## Build and run

Using g++:

```bash
g++ -std=c++11 main.cpp bank_class.cpp amazon_class.cpp -o banking_shop
./banking_shop
```

On Windows (MinGW):

```bash
g++ -std=c++11 main.cpp bank_class.cpp amazon_class.cpp -o banking_shop.exe
./banking_shop.exe
```

## Notes

This is an educational console project. Account balances and passwords are simulated in memory; it is not intended for real banking, secure authentication, or real payment processing.

## Possible future enhancements
- Persist account and product information using files
- Improve input validation and error handling
- Use secure authentication practices instead of plaintext password storage
- Add order history and receipt generation
- Refactor cart storage into STL containers
- Add unit tests

**Language:** C++ | **Project type:** Console application | **Focus:** OOP, banking simulation, shopping cart, and transaction flow