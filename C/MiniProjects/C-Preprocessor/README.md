# Custom C Preprocessor (`mypreprocessor`)

> **Course:** Embedded Systems Course — Vector India  
> **Module:** C Programming — Mini Project  

A modular **C Preprocessor** developed in C that replicates the preprocessing phase of a compiler (`gcc -E`). It converts a raw `.c` source file into an expanded `.i` translation unit through a **three-pass pipeline**: File Inclusion, Comment Removal, and Macro Substitution, using temporary intermediate files, an in-memory macro symbol table, and a character-by-character state machine.

---

## Table of Contents
- [Features](#features)
- [Data Structure & Memory Design](#data-structure--memory-design)
- [Project Architecture](#project-architecture)
- [Compilation & Execution](#compilation--execution)
- [Sample Terminal Output](#sample-terminal-output)

---

## Features

| Pass | Functionality | Implementation Highlights |
| :--- | :--- | :--- |
| **Pass 1** | **File Inclusion** | Detects `#include "filename"` and `#include <filename>` directives (ignoring arbitrary whitespace around `#` and `include`), extracts the filename, opens the target file directly, and copies its contents into the output stream. `#include` text inside `printf(...)` strings is never matched. |
| **Pass 2** | **Comment Removal** | A state machine (`mflag`, `sflag`) strips single-line (`//`) and multi-line (`/* ... */`) comments across the main file **and** all included headers, while preserving string literals (`"..."`), character constants (`'...'`), escaped quotes (`\"`, `\'`), and the division operator (`/`). |
| **Pass 3** | **Macro Substitution** | Loads `#define` directives into a symbol table, then expands **object-like** macros (`#define PI 3.14159`) and **function-like** macros (`#define ADD(a, b, c) (a + b + c)`) on every non-directive line. |

### Macro Handling Details
- **Whole-word replacement:** Identifiers are tokenized first, so `PI` never corrupts `PI_COUNT`, and `sac` never corrupts `sachin`.
- **Parameterized macros:** Arguments are split using a **parenthesis-depth counter**, so calls like `ADD(10, (20 + 5), 30)` are parsed correctly.
- **Argument-count validation:** Calls with too many or too few arguments are rejected with a clear error message.
- **Literal protection:** Macro names inside string and character literals (e.g. inside `printf(...)`) are left untouched.
- **Multi-token values:** Macro bodies such as `( a +b+ c)` are captured fully up to the newline, with trailing spaces and tabs trimmed.

### Pipeline Order
Pass 1 runs before Pass 2 deliberately, so comments inside included headers (`math_utils.h`, `config.h`) are stripped automatically.

---

## Data Structure & Memory Design

Every `#define` is stored as an entry in a fixed-size symbol table:

```c
typedef struct macro {
    char name[32];
    char args[10][32];
    int  arg_count;
    char value[200];
} Macro;
```

- **Fixed Symbol Table:** Up to `MAX_MACROS` (100) macros, each with up to 10 parameters of 32 characters and a body of up to 200 characters.
- **Temporary File Pipeline:** Passes are chained through `temp1.txt` and `temp2.txt`; the final pass writes `<inputname>.i`.
- **Stream Lifecycle:** Every `FILE *` is closed with `fclose()` before being reopened in read mode, and both temporary files are deleted with `remove()` on completion.
- **Dynamic Output Name:** The output filename is built from the input filename using `strrchr()` (e.g. `test_case1.c` produces `test_case1.i`).

---

## Project Architecture

```text
C-Preprocessor/
├── README.md                # Project documentation
├── Source-code/             # Build script, header, and C source modules
│   ├── makefile             # Build automation script
│   ├── preprocessor.h       # Macro struct, MAX_MACROS constant, and function prototypes
│   ├── main.c               # Entry point, argument validation, and 3-pass pipeline
│   ├── file_inclusion.c     # #include directive parser and header expander
│   ├── comment_removal.c    # State-machine filter for // and /* */ comments
│   ├── macro_handler.c      # #define symbol-table loader and macro expander
│   └── helper_funcs.c       # Tokenizers, whitespace skipping, and macro argument helpers
└── tests/                   # Sample headers and test cases
    ├── math_utils.h
    ├── config.h
    ├── test_case1.c
    ├── test_case2.c
    └── test_case3.c
```

---

## Compilation & Execution

### Prerequisites
- GCC / `cc` C compiler (Linux/Unix environment)
- GNU `make`

### 1. Build the Project
Navigate into the `Source-code/` directory and run `make` to compile all modules into the `mypreprocessor` executable:
```bash
cd C/MiniProjects/C-Preprocessor/Source-code
make
```

### 2. Run the Preprocessor
The tool accepts exactly one argument, the input `.c` file:
```bash
./mypreprocessor inputfile.c
```
The expanded output is written to `inputfile.i`.

### 3. Run the Test Cases
```bash
cd ../tests
../Source-code/mypreprocessor test_case1.c
../Source-code/mypreprocessor test_case2.c
../Source-code/mypreprocessor test_case3.c
```

### 4. Clean Object Files
Remove compiled `.o` object files using:
```bash
make clear
```

---

## Sample Terminal Output

**Input (`test_case.c`):**
```text
#include "config.h"
#define PI 3.14159
#define ADD(a, b, c) (a + b + c)

/* area calculation */
int main() {
    float r = 2;          // radius
    float area = PI * r * r;
    int total = ADD(10, (20 + 5), 30);
    printf("PI is not replaced here\n");
    return 0;
}
```

**Output (`test_case.i`):**
```text
(contents of config.h, comments removed)

int main() {
    float r = 2;
    float area = 3.14159 * r * r;
    int total = (10 + (20 + 5) + 30);
    printf("PI is not replaced here\n");
    return 0;
}
```
