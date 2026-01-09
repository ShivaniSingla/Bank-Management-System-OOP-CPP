# Bank Management System (C++)

A basic console-based Bank Management System built using C++ to practice Object-Oriented Programming concepts.

## Features
- Admin and Customer roles
- Admin can register customers and view customer details
- Customers can:
  - Register and log in
  - Create a bank account (Savings / Checking)
  - Deposit and withdraw money
  - Transfer money to another account
  - View account balance
- Data persistence using text files

## Project Structure
<pre>
Bank-Management-System-OOP-CPP/
├── src/
│   └── main.cpp
├── data/       
├── README.md
├── .gitignore
</pre>

## OOP Concepts Used
- Classes and Objects
- Inheritance
- Polymorphism (virtual destructor)
- Encapsulation
- File handling (`fstream`)

## File Storage
The application stores data in the following files:
- `admin.txt` – Admin credentials
- `customers.txt` – Customer details
- `accounts.txt` – Account information
- `transactions.txt` – Transaction records

## How to Run
1. Compile the program:
   ```bash
   g++ main.cpp -o bank
