# 🔢 Arbitrary Precision Calculator (APC)

## 📌 Description
This project implements an **Arbitrary Precision Calculator** using a **doubly linked list** in C.  
It performs arithmetic operations on very large integers that cannot be handled by standard data types.

---

## 🚀 Features
- Supports large integer operations:
  - Addition (+)
  - Subtraction (-)
  - Multiplication (x / X)
  - Division (/)
- Handles positive and negative numbers
- Uses doubly linked list for digit-wise storage
- Removes leading zeros in results

---

## 🧠 Data Structure Used
- **Doubly Linked List**
  - Each node stores one digit
  - Supports forward and backward traversal
  - Helps in performing arithmetic operations efficiently

---

## 🏗️ Project Structure

.
├── apc.h              # Header file with structure and function declarations
├── main.c             # Driver code
├── addition.c         # Addition logic
├── subtraction.c      # Subtraction logic
├── multiplication.c   # Multiplication logic
├── division.c         # Division logic
├── list.c             # Insert, delete, print functions
├── helper.c           # Compare, length, remove zeros
├── Makefile           # Build automation
└── README.md          # Project documentation

---

## ⚙️ Compilation

make

---

## ▶️ Execution

./apc <operand1> <operator> <operand2>

---

## ✅ Examples

./apc 123456 + 7890  
./apc 9999 - 1234  
./apc 123 x 45  
./apc 1000 / 25  

---

## ⚠️ Error Handling
- Invalid number of arguments  
- Invalid operands (non-numeric input)  
- Division by zero  
- Invalid operator  

---

## 🔄 Working Principle
1. Validate command line input  
2. Convert operands into linked lists  
3. Perform operation digit-by-digit  
4. Store result in a new list  
5. Remove leading zeros  
6. Print final result  

---

## 🎯 Key Functions
- create_list() → Converts string to linked list  
- addition() → Adds two numbers  
- subtraction() → Subtracts two numbers  
- multiplication() → Multiplies two numbers  
- division() → Divides two numbers  
- compare_list() → Compares two numbers  
- remove_pre_zeros() → Removes leading zeros  

---

## 🧪 Sample Output

Input:  ./apc 1234 + 56  
Output: 1290  

---

## 📚 Learning Outcomes
- Understanding of linked lists  
- Implementation of big integer arithmetic  
- Memory management in C  
- Command line argument handling 