# Structural Programming Language (CSE 1134)

This repository contains my C programming lab codes, assignment tasks, and projects for the Structured Programming Language course.

---

## Repository Structure

* **`W3Schools_C_ Tutorial/`**
  * Basic practice problems and lab tasks (Data types, Loops, GCD, LCM, Factorial, Fibonacci, etc.).
  * Assignment problem sets (`01.c` to `25.c` and `Assignment-1-cse-1134-sec.c`).

* **`Employee Assignment/`**
  * **Organisation Management System** (`main.c`).

* **`Snake Game Assignment/`**
  * **Snake Game for Windows** (`snake.c`).

---

## Organisation Management System

A menu-driven console program in C to keep track of organisations and their employees.

### Features
* **Organisation Info:** Store ID, name, location, category (IT, Healthcare, Education, etc.), established year, and contact email.
* **Employee Info:** Add employees to any organisation with ID, name, designation, monthly salary, and email.
* **Search:** Find organisations by name, location, or category, and employees by name or designation.
* **Stats:** View organisation rosters, payroll totals, average salary, top earner, and overall totals.
* **File Storage:** Saves data to `organisations.txt` so records stay between runs.

### How to Compile and Run

1. Open a terminal and go into the `Employee Assignment` folder:
   ```bash
   cd "Employee Assignment"
   ```

2. Compile with GCC:
   ```bash
   gcc main.c -o main
   ```

3. Run:
   ```bash
   ./main
   ```

---

## Snake Game (Windows Console)

A terminal Snake game in C for Windows (no GUI or extra libraries).

### Features
* Runs in Command Prompt, PowerShell, or Windows Terminal using `<windows.h>` and `<conio.h>`.
* Move with **WASD** or **Arrow keys**.
* Pause/resume (`P`), restart (`R`), and quit (`Q` / `Esc` / `Ctrl+C`).
* Speed goes up as your score increases.
* Saves the high score in `highscore.txt`.

### How to Compile and Run (Windows)

1. Open Command Prompt or PowerShell and go into the folder:
   ```bat
   cd "Snake Game Assignment"
   ```

2. Compile with GCC (MinGW):
   ```bat
   gcc snake.c -o snake.exe
   ```

3. Run:
   ```bat
   snake.exe
   ```

---

## Author
* **Name:** Shafikuzzaman ([@rafsansourov26-ux](https://github.com/rafsansourov26-ux))
* **Roll:** 60
* **Reg:** 2025331560
* **Batch:** CSE-19
* **Institute:** Sylhet Engineering College
