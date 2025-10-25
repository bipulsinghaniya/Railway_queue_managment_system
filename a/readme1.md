# 🚆 Railway Waiting Queue Management System (C++)

A console-based **Railway Waiting Queue Management System** written in **C++** using **Object-Oriented Programming (OOP)** and **Standard Template Library (STL)**.  
It manages passenger bookings, cancellations, waiting lists, and allows exporting data to CSV files.

---

## 📘 Project Overview

### 🔹 Features
- Seat Booking and Automatic Waiting Queue
- Cancellation with Waiting Queue Promotion
- Search by Ticket Number or Name
- Edit Passenger Details
- Export Passenger List to CSV
- Input Validation using Regex
- Console Colors for Better UI

---

## 🧱 Core Concepts Used
- Classes and Objects  
- Encapsulation and Static Members  
- Operator Overloading  
- STL Containers (`vector`, `priority_queue`)  
- File Handling with `ofstream`  
- Input Validation using `regex`  
- Formatted Console Output using ANSI color codes  

---

## 🧩 Viva Questions and Answers

### 🎯 Basic and Conceptual Questions

1. **What is the purpose of this program?**  
   → To manage railway seat bookings, cancellations, and waiting lists.

2. **Which class represents passengers?**  
   → The `Passenger` class.

3. **What does the `RailwayQueueManager` class do?**  
   → Handles booking, cancellation, searching, editing, and CSV export.

4. **Why is `ticketCounter` declared as `static`?**  
   → To ensure unique ticket numbers across all passengers.

5. **What data structure is used for the waiting list?**  
   → A `priority_queue<Passenger>`.

6. **What data structure stores confirmed passengers?**  
   → A `vector<Passenger>`.

7. **Why use a `priority_queue` for waiting passengers?**  
   → It automatically prioritizes older passengers (based on age).

8. **How does operator overloading help here?**  
   → `<` is overloaded to compare passengers by age.

9. **What happens when all seats are full?**  
   → New passengers are added to the waiting list with “Waiting” status.

10. **What happens when a confirmed passenger cancels?**  
    → The top waiting passenger is promoted to confirmed.

---

### ⚙️ OOP and Class-Related Questions

11. **What is encapsulation?**  
    → Wrapping data and methods inside a class; used to protect passenger data.

12. **Purpose of Passenger constructor?**  
    → To initialize name, age, gender, contact, and ticket number.

13. **What does `toCSV()` do?**  
    → Converts passenger data into CSV format for export.

14. **What does `toString()` do?**  
    → Formats data neatly for console display.

15. **What does `bookSeat()` do?**  
    → Books a seat if available, otherwise adds to the waiting queue.

16. **Is function overloading used?**  
    → Not explicitly in this program.

17. **Where is operator overloading used?**  
    → In the `<` operator for comparing passengers.

18. **Why are getters and setters used?**  
    → To safely access and modify private class data.

19. **Why use `const` after getter functions?**  
    → Ensures they don’t modify class members.

20. **Access specifier of `ticketCounter`?**  
    → `private`.

---

### 🧠 STL and Data Structures

21. **What is a `priority_queue`?**  
    → A max-heap structure that always keeps the highest-priority element on top.

22. **Insertion time complexity of `priority_queue`?**  
    → **O(log n)**.

23. **Why include `<bits/stdc++.h>`?**  
    → It includes all standard C++ libraries.

24. **Why use `vector` for confirmed passengers?**  
    → For easy iteration and dynamic resizing.

25. **How are passengers compared in the waiting list?**  
    → By age (older passengers have higher priority).

26. **How is a passenger removed from the waiting list?**  
    → By copying all except the target passenger into a temporary queue.

27. **Which function adds an element to the priority queue?**  
    → `push()`.

28. **Which function removes the top element?**  
    → `pop()`.

29. **What does `top()` return?**  
    → The element with the highest priority.

30. **Why copy the waiting list when searching?**  
    → Because direct iteration on a `priority_queue` isn’t allowed.

---

### 💾 File Handling and I/O

31. **Purpose of `exportToCSV()`?**  
    → Saves all passenger data into a CSV file.

32. **Which library handles file operations?**  
    → `<fstream>`.

33. **Default file mode of `ofstream`?**  
    → Write mode (`ios::out`).

34. **How to write data to a file?**  
    → Using `file << "data";`.

35. **What is the CSV data format?**  
    → Comma-separated values, e.g.,  
    `Ticket,Name,Age,Gender,Contact,Seat,Status`.

---

### 🧾 Input, Validation, and Output

36. **Why use regex?**  
    → To validate user inputs like name and contact number.

37. **What does `regex_match(contact, regex("\\d{10}"))` check?**  
    → Ensures the contact number has exactly 10 digits.

38. **Why use `cin.ignore()`?**  
    → To clear newline characters before `getline()`.

39. **Purpose of ANSI color codes (like `\033[32m`)?**  
    → To print colored text in the console.

40. **How does the program handle invalid input?**  
    → It shows error messages and reprompts the user until valid input is entered.

---

## 🧾 Summary

| Concept | Description |
|----------|--------------|
| **OOP** | Classes, static members, operator overloading |
| **STL** | `vector`, `priority_queue` |
| **File Handling** | Exporting to CSV |
| **Regex Validation** | Validates name & contact number |
| **Console Colors** | ANSI escape codes for better UX |

---

## 💡 Example CSV Output



Ticket,Name,Age,Gender,Contact,Seat,Status
1001,John,45,M,9876543210,S1,Confirmed
1002,Alice,30,F,8765432109,-,Waiting


---

## 🧰 Compilation and Run

```bash
g++ railway.cpp -o railway
./railway

✍️ Author

Developed by: Your Name
Language: C++
Topic: OOP, STL, Priority Queue, File Handling