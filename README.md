# Cold-Storage-Perishable-Stock-Monitor

# Cold Storage Perishable Stock Monitor

## Project Overview
The **Cold Storage Perishable Stock Monitor** is a console-based C++ application developed using Object-Oriented Programming (OOP).

The project is designed to manage perishable agricultural products stored in different cold-storage chambers. It helps users maintain product details, monitor shelf life, move crates between chambers, and remove expired products.
The system uses dynamic memory allocation to create crate arrays according to the capacity entered by the user at runtime.

## Problem Statement

Managing perishable agricultural products manually can lead to product wastage, expiry issues, and inefficient storage management.
This project provides a simple digital solution to manage cold-storage chambers, track product shelf life, and identify products that are nearing expiry or have already expired.

## Project Objectives

- Dynamically allocate crate arrays based on chamber capacity.
- Add and remove crates from chambers.
- Move products between different chambers.
- Track product temperature ranges and shelf life.
- Display warnings for products nearing expiry.
- Automatically identify and remove expired products.
- Demonstrate proper memory management using constructors and destructors.
- Handle chamber capacity overflow using exception handling.

## Technologies Used

- **Programming Language:** C++
- **Programming Paradigm:** Object-Oriented Programming
- **IDE:** Visual Studio Code
- **Compiler:** GCC (g++)

## OOP Concepts Implemented

| Concept |                           | Implementation |

1. Classes and Objects  :            Crate, Chamber, ColdStorage |
2. Dynamic Memory Allocation:        new[] and delete[] |
3. Constructors   :                  Default and parameterized constructors |
4. Destructors    :                  Automatic resource cleanup |
5. Array of Objects  :               Dynamic crate arrays |
7. Exception Handling  :             Chamber overflow and invalid input |
9. Encapsulation      :              Private data members |

## Project Classes

### 1. Crate
Stores:
- Product name
- Minimum temperature
- Maximum temperature
- Remaining shelf life

### 2. Chamber
Responsible for:
- Dynamic allocation of crate arrays
- Adding and removing crates
- Displaying stored products
- Checking expiry warnings
- Removing expired crates

### 3. ColdStorage
Responsible for:
- Managing multiple chambers
- Moving crates between chambers
- Displaying the overall stock
- Generating expiry reports

## Key Features

1. Dynamic Chamber Capacity
2. Add New Crates
3. Display All Stored Products
4. Move Crates Between Chambers
5. Remove Individual Crates
6. Expiry Warning System
7. Automatic Removal of Expired Products
8. Exception Handling for Capacity Overflow
9. Constructor and Destructor Tracing
10. Dynamic Memory Management

## Expected Output

The application displays:
- Cold-storage chamber details
- Product and temperature information
- Remaining shelf life
- Expiry warnings
- Expired product removal messages
- Constructor and destructor execution traces

## Conclusion

The Cold Storage Perishable Stock Monitor demonstrates the practical implementation of Object-Oriented Programming concepts in C++.

It provides an efficient way to manage perishable agricultural products while demonstrating dynamic memory allocation, constructors, destructors, and exception handling.

**Project Domain:** Agriculture Management  
**Project Type:** OOP Mini Project  
**Programming Language:** C++
