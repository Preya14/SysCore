# SysCore – System Software Toolkit

A modular, menu-driven C application that demonstrates five fundamental System Software concepts through practical implementations.

SysCore brings together Lexical Analysis, Symbol Table Generation, Two-Pass Assembly, Macro Processing, and Recursive Descent Parsing in a single application. It allows users to explore each module using predefined sample inputs or their own inputs.

## Overview

SysCore is developed as part of the System Software course to provide a practical understanding of how different system software components work.

The application provides a common menu to select and execute individual modules. Each concept is implemented in a separate C source file, while shared utility files handle common input operations.

## Features

- **Menu-Driven Interface:** Access all five modules through a single menu.
- **Dual Input Modes:** Choose between predefined sample inputs and user-provided inputs.
- **Modular Architecture:** Each system software concept has a separate implementation.
- **Shared Utilities:** Common input-handling functions are maintained separately.
- **Interactive Execution:** View processing steps and results directly in the terminal.

## Modules Implemented

| Module | Description |
|---|---|
| Lexical Analyzer | Scans source code and classifies tokens such as keywords, identifiers, numbers, operators, and separators. |
| Symbol Table | Extracts identifier information from declarations and displays symbol-related details. |
| Two-Pass Assembler | Demonstrates Pass 1 and Pass 2, including symbol tables, literal tables, intermediate code, and machine code generation. |
| Macro Processor | Identifies macro definitions and expands supported macro calls through argument substitution. |
| Recursive Descent Parser | Processes grammar rules, performs left-recursion elimination, and validates expressions using recursive parsing. |

## Project Screenshots

<img width="1230" height="1278" alt="image" src="https://github.com/user-attachments/assets/8edb00f1-87a4-463a-9bf5-bcfe029b263f" />


## Technologies Used

- **Programming Language:** C
- **Compiler:** GCC
- **Libraries:** Standard C Libraries
- **Development Environment:** Visual Studio Code
- **Platform:** Windows / Linux

## Project Structure

```text
SysCore/
│
├── main.c
│
├── common.c
├── common.h
│
├── lexical_analyzer.c
├── lexical_analyzer.h
│
├── symbol_table.c
├── symbol_table.h
│
├── two_pass_assembler.c
├── two_pass_assembler.h
│
├── macro_processor.c
├── macro_processor.h
│
├── recursive_descent_parser.c
└── recursive_descent_parser.h
```

### File Description

- `main.c` – Handles the main menu, input-mode selection, and module execution.
- `common.c` – Implements shared input-handling utilities.
- `common.h` – Contains shared declarations, definitions, and header dependencies.
- `lexical_analyzer.c/.h` – Implements lexical analysis.
- `symbol_table.c/.h` – Implements symbol table generation.
- `two_pass_assembler.c/.h` – Implements the two-pass assembler.
- `macro_processor.c/.h` – Implements macro processing and expansion.
- `recursive_descent_parser.c/.h` – Implements grammar processing and recursive descent parsing.

## Getting Started

### Prerequisites

- GCC compiler installed and configured.
- Visual Studio Code or any C development environment.
- Basic knowledge of C programming.

### 1. Clone the Repository

```bash
git clone https://github.com/Preya14/SysCore.git
```

### 2. Navigate to the Project Directory

```bash
cd SysCore
```

### 3. Compile the Project

Compile all source files together using GCC:

```bash
gcc main.c common.c lexical_analyzer.c symbol_table.c two_pass_assembler.c macro_processor.c recursive_descent_parser.c -o toolkit.exe
```

### 4. Run the Application

**Windows (PowerShell):**

```powershell
.\toolkit.exe
```

**Linux:**

```bash
gcc main.c common.c lexical_analyzer.c symbol_table.c two_pass_assembler.c macro_processor.c recursive_descent_parser.c -o toolkit
./toolkit
```

## How to Use

1. Run the compiled application.
2. Select your preferred input mode:
   - `1` – Use Default Code
   - `2` – Enter Your Own Code
3. Select a module from the main menu.
4. Provide input if required.
5. View the processing information and output.
6. Return to the main menu to explore other modules.
7. Select Exit to close the application.

## Learning Outcomes

This project provides practical experience in:

- Understanding lexical analysis and token classification.
- Generating and managing symbol tables.
- Understanding the working of a two-pass assembler.
- Implementing macro definition recognition and expansion.
- Understanding grammar transformation and left-recursion elimination.
- Implementing recursive descent parsing.
- Applying modular programming concepts in C.

## Limitations

- The implementations demonstrate simplified versions of system software concepts.
- Supported input formats and grammar rules are limited to the implemented functionality.
- The project is intended for educational purposes and is not a production-ready compiler or assembler.

## Conclusion

SysCore brings five fundamental System Software concepts together in a single menu-driven C application. Its modular architecture and practical implementations provide an interactive way to understand source-code processing, assembly, macro expansion, symbol management, and syntax parsing.

---

