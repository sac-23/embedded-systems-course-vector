# Student Data Management Using Linked List Data Structure

> **Course:** Embedded Systems Course — Vector India  
> **Module:** C Programming — Mini Project  

A modular, menu-driven **Student Record Management System** developed in C using a **Singly Linked List**, dynamic memory allocation (`malloc`/`realloc`/`free`), searching, sorting, input validation, and persistent file storage (`student.dat`).

---

## Table of Contents
- [Features](#features)
- [Data Structure & Memory Design](#data-structure--memory-design)
- [Project Architecture](#project-architecture)
- [Compilation & Execution](#compilation--execution)
- [Sample Terminal Output](#sample-terminal-output)
- [Persistent Storage Format](#persistent-storage-format)

---

## Features

| Menu Option | Functionality | Implementation Highlights |
| :--- | :--- | :--- |
| **`a` / `A`** | **Add New Record** | Dynamically allocates a node using `malloc()` and assigns the **smallest unused positive roll number** (automatically filling gaps from deleted records). |
| **`d` / `D`** | **Delete a Record** | Supports deletion by **Roll Number (`R/r`)** or **Name (`N/n`)**. When duplicate names exist, displays all matching records and deletes by the user-selected roll number. |
| **`s` / `S`** | **Show the List** | Displays all active student records in a clean tabular format (`Rollno`, `Name`, `Percentage`). |
| **`m` / `M`** | **Modify a Record** | Searches by **Roll Number (`R/r`)**, **Name (`N/n`)**, or **Percentage (`P/p`)**, resolves duplicate matches by roll number, and updates Name and Percentage while keeping Roll Number unchanged. |
| **`v` / `V`** | **Save Records** | Writes all records in the linked list to `student.dat`. On startup, existing records in `student.dat` are automatically loaded into memory. |
| **`t` / `T`** | **Sort the List** | Sorts records alphabetically by **Name (`N/n`)** or in descending order by **Percentage (`P/p`)**. |
| **`l` / `L`** | **Delete All Records** | Frees all dynamically allocated nodes in memory and resets the head pointer to `NULL` without altering `student.dat` unless explicitly saved. |
| **`r` / `R`** | **Reverse the List** | Reverses the singly linked list **in-place** by re-linking `next` pointers (`prev`, `curr`, `next`) without allocating duplicate nodes. |
| **`e` / `E`** | **Exit** | Provides **Save and Exit (`S/s`)** and **Exit Without Saving (`E/e`)**, releasing all allocated heap memory prior to termination. |

### Input Validation
- **Roll Numbers:** Strictly positive integers (`> 0`) and guaranteed unique across all records.
- **Student Names:** Rejects empty or whitespace-only entries (`getValidName`).
- **Percentages:** Enforces numeric input strictly within `0.00` to `100.00` (`getValidPercentage`).

---

## Data Structure & Memory Design

Each student record is represented as a self-referential structure node:

```c
typedef struct student {
    int rollno;
    char name[50];
    float percentage;
    struct student *next;
} sll;
```

- **Dynamic Heap Allocation:** Every student record is allocated on the heap via `malloc(sizeof(sll))`.
- **Dynamic Match Buffers:** Duplicate name and percentage queries use `realloc()` to build temporary pointer arrays (`sll **`) for user disambiguation, followed by immediate cleanup with `free()`.
- **Zero Memory Leaks:** All nodes are freed upon individual deletion (`deletebyrollno`), full clear (`deleteRecordStorage`), or program exit (`exitProcess`).

---

## Project Architecture

```text
Student-Data-Management-Using-Linked-List/
├── README.md              # Project documentation
├── student.dat            # Persistent tab-separated student data file
└── sourcecode/            # Build script, header, and C source modules
    ├── Makefile           # Build automation script
    ├── student.h          # Struct definition, macro constants, and function prototypes
    ├── stud_main.c        # Entry point, startup file loading, and main menu loop
    ├── stud_add.c         # Dynamic node insertion and lowest-available roll number assignment
    ├── stud_del.c         # Deletion by roll number/name, full storage wipe, and exit cleanup
    ├── stud_show.c        # Formatted tabular output of the linked list
    ├── stud_mod.c         # Search and modification by roll number, name, or percentage
    ├── stud_file.c        # File I/O persistence (saveRecords & loadRecords)
    ├── stud_sort.c        # Sorting menu and dispatch (by Name / Percentage)
    ├── stud_reverse.c     # In-place pointer reversal of the singly linked list
    └── helper_funcs.c     # Input validators, roll-number verification, and sorting/update helpers
```

---

## Compilation & Execution

### Prerequisites
- GCC / `cc` C compiler (Linux/Unix environment)
- GNU `make`

### 1. Build the Project
Navigate into the `sourcecode/` directory and run `make` to compile all modules into the `student` executable:
```bash
cd C/Mini-Projects/Student-Data-Management-Using-Linked-List/sourcecode
make
```

### 2. Run the Application
```bash
./student
```

### 3. Clean Object Files
Remove compiled `.o` object files using:
```bash
make clear
```

---

## Sample Terminal Output

```text
******** STUDENT RECORD MENU ********
a/A : Add new record
d/D : Delete a record
s/S : Show the list
m/M : Modify a record
v/V : Save records
e/E : Exit
t/T : Sort the list
l/L : Delete all the records
r/R : Reverse the list

Enter your choice: s

------------------------------------------------------------
Rollno   Name    Percentage
------------------------------------------------------------
1        sachin  99.00
2        siva    95.00
3        ragul   85.00
4        mahesh  80.00
5        ragul   55.00
6        suban   78.00
------------------------------------------------------------
```

---

## Persistent Storage Format (`student.dat`)

Records are stored in `student.dat` using tab-separated values (`Rollno\tName\tPercentage`):

```text
1        sachin  99.00
2        siva    95.00
3        ragul   85.00
4        mahesh  80.00
5        ragul   55.00
6        suban   78.00
```

