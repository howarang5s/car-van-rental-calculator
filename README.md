# Vehicle Rental Cost Calculator (C++)

## Purpose
This program calculates the total rental cost for a **Car** or a **Van** based on the number of rental days. It solves the exact same problem using two different coding approaches—**Object-Oriented Programming (OOP)** and **Functional Programming (FP)**—and confirms both give the same result:

- **Car (`C`):** $50/day + $5/day insurance (e.g., 3 days = **$165.00**)
- **Van (`V`):** $80/day + $15 one-time cleaning fee (e.g., 3 days = **$255.00**)

---

## How to Run the Code

### Option 1: Online Compiler (Easiest — No Installation Needed)
1. Open [OnlineGDB C++ Compiler](https://www.onlinegdb.com/online_c++_compiler).
2. Copy and paste the `.cpp` code into the editor.
3. Click the green **Run** button at the top.
4. Type your inputs in the console at the bottom when prompted.

### Option 2: Locally Using Terminal / Command Prompt
1. Open your terminal in the folder containing the `.cpp` file.
2. Compile the code:
   ```bash
   g++ -std=c++17 main.cpp -o rental_calc
