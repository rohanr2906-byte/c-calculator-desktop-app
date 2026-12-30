
# C Calculator – Windows Desktop Application

## Project Overview

A C-based calculator application featuring both a Command-Line Interface (CLI) and a Graphical User Interface (GUI), developed using the Windows Win32 API.

The application demonstrates C programming fundamentals, modular programming, event-driven programming, input validation, error handling and functional testing through a practical desktop application.

## Features

- Addition, subtraction, multiplication and division
- Console-based and graphical interfaces
- Decimal number support
- Basic input validation
- Division-by-zero error handling
- Clear and backspace functionality
- Consecutive calculations
- Custom dark-themed graphical interface
- Modular and reusable calculation logic
- Graphical resource management

## Technologies Used

| Technology | Purpose |
|---|---|
| C Programming | Application development |
| Win32 API | Windows GUI development |
| GDI | Graphical rendering and custom button design |
| GCC | C compiler |
| MinGW-w64 | Windows development toolchain |
| MSYS2 | Compiler environment |
| Visual Studio Code | Development environment |
| Git and GitHub | Version control and project management |

## Project Architecture

```text
User Input
    |
    v
CLI / GUI Interface
    |
    v
Input Processing
    |
    v
Arithmetic Operations
    |
    v
Result Display / Error Handling
```

## Project Structure

```text
c-calculator-desktop-app/
|
|-- calculator.c
|-- calculator_gui.c
|-- screenshots/
|-- .gitignore
|-- README.md
```

## Application Preview

### Console Calculator

![Console Calculator](screenshots/01_console_calculator.png)

### Graphical Calculator

![GUI Calculator](screenshots/02_gui_calculator.png)

### Arithmetic Calculation

![Calculation Result](screenshots/03_gui_calculation.png)

### Error Handling

![Error Handling](screenshots/04_error_handling.png)

## Prerequisites

- Windows operating system
- GCC compiler with MinGW-w64
- MSYS2 development environment

## Build and Run

### Console Calculator

Compile the source code:

```bash
gcc -Wall -Wextra calculator.c -o calculator.exe
```

Run the application:

```powershell
.\calculator.exe
```

### Graphical Calculator

Compile the GUI source code:

```bash
gcc calculator_gui.c -o calculator_gui.exe -mwindows -lgdi32 -luser32
```

Run the application:

```powershell
.\calculator_gui.exe
```

## Functional Test Cases

| Test ID | Input | Expected Result |
|---|---|---|
| TC01 | 10 + 5 | 15 |
| TC02 | 10 - 5 | 5 |
| TC03 | 10 * 5 | 50 |
| TC04 | 10 / 5 | 2 |
| TC05 | 10 / 0 | Division-by-zero error |
| TC06 | 10 % 5 (CLI) | Invalid operator error |
| TC07 | 10.5 + 2.5 | 13 |
| TC08 | -10 + 5 (CLI) | -5 |
| TC09 | 5 / 2 | 2.5 |
| TC10 | Clear button | Display resets to zero |
| TC11 | Backspace button | Removes last entered digit |
| TC12 | 5 + 3 + 2 (GUI) | 10 |

## Testing Approach

- Functional testing
- Positive testing
- Negative testing
- Boundary condition testing
- User interface testing
- Regression testing

## Technical Concepts

- Variables and data types
- Arithmetic operators
- Conditional statements
- Switch-case statements
- Functions and modular programming
- Arrays and string manipulation
- Pointers
- Event-driven programming
- Windows message handling
- Graphical resource management
- Input validation and error handling

## Abbreviations

| Abbreviation | Full Form |
|---|---|
| CLI | Command-Line Interface |
| GUI | Graphical User Interface |
| API | Application Programming Interface |
| GDI | Graphics Device Interface |
| GCC | GNU Compiler Collection |
| IDE | Integrated Development Environment |

## Limitations

- The graphical application is designed for Windows.
- Consecutive GUI calculations are evaluated in the order entered, without mathematical operator precedence.
- The application supports basic arithmetic operations.
- Console input validation handles common invalid inputs but does not strictly validate every possible input format.

## Future Improvements

- Keyboard input support
- Calculation history
- Scientific calculator functions
- Percentage and square root operations
- Memory functions
- Automated unit testing
- Light and dark theme switching

## Author

**Rohan Rosario Ravikanth**

Electrical and Microsystems Engineering

[GitHub Profile](https://github.com/rohanr2906-byte)
