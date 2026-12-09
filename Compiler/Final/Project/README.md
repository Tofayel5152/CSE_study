# Advanced Calculator Using Flex and Bison

<p align="center">
  <img src="assets/calculator-demo.png"
       alt="Advanced Calculator running in VS Code"
       width="1100">
</p>

<p align="center">
  A command-line scientific calculator developed using C, Flex (Lex), and Bison (Yacc).
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Language-C-blue">
  <img src="https://img.shields.io/badge/Lexer-Flex-orange">
  <img src="https://img.shields.io/badge/Parser-Bison-green">
  <img src="https://img.shields.io/badge/Course-Compiler%20Lab-purple">
</p>

---

## 📌 Repository Information

| Information | Details |
|---|---|
| Repository | [CSE_study](https://github.com/Tofayel5152/CSE_study) |
| Project Directory | [Compiler / Final / Project](https://github.com/Tofayel5152/CSE_study/tree/main/Compiler/Final/Project) |
| Developer | [Tofayel Ahmmed](https://github.com/Tofayel5152) |
| Contributor | [Md Shahraj Mashrafe Mashfe](https://github.com/SMash003) |
| Course Code | CSE-3528 |
| Course Title | Compiler Lab |
| Department | Computer Science and Engineering |
| University | International Islamic University Chittagong |
| Submitted To | Nazmuz Sakib Mohammad Adil |

---

## 📖 Project Overview

Advanced Calculator is a command-line scientific calculator developed using **C, Flex (Lex), and Bison (Yacc)**.

The project demonstrates fundamental compiler construction concepts by implementing lexical analysis, syntax analysis, and syntax-directed translation.

Flex is responsible for recognizing mathematical tokens, while Bison processes those tokens according to predefined grammar rules and evaluates mathematical expressions through semantic actions.

The calculator supports basic arithmetic, scientific functions, logarithms, factorials, multiple number systems, and different output formats.

### Key Highlights

- Mathematical expression evaluation.
- Scientific and trigonometric functions.
- Operator precedence and associativity.
- Binary, octal, and hexadecimal support.
- Fraction and scientific notation conversion.
- Previous-answer memory using `ans`.
- Syntax and mathematical error detection.
- Error recovery without terminating the calculator.

---

## ✨ Features

### 1. Arithmetic Operations

| Operator | Description |
|---|---|
| `+` | Addition |
| `-` | Subtraction |
| `*` | Multiplication |
| `/` | Division |
| `%` | Modulo / Remainder |
| `^` | Exponentiation |
| `!` | Factorial |
| `( )` | Expression grouping |

### 2. Mathematical Functions

| Function | Description |
|---|---|
| `sin(x)` | Sine |
| `cos(x)` | Cosine |
| `tan(x)` | Tangent |
| `asin(x)` | Inverse sine |
| `acos(x)` | Inverse cosine |
| `atan(x)` | Inverse tangent |
| `log(x)` | Base-10 logarithm |
| `ln(x)` | Natural logarithm |
| `logN(x)` | Logarithm with base N |
| `sqrt(x)` | Square root |
| `abs(x)` | Absolute value |
| `max(a,b)` | Maximum value |
| `min(a,b)` | Minimum value |

**Note:** Trigonometric functions operate in degrees.

### 3. Constants

| Constant | Description |
|---|---|
| `pi` | Mathematical constant π |
| `e` | Euler's number |
| `ans` | Previous successful calculation result |

### 4. Number Systems

The calculator supports:

- Decimal
- Binary (`0b`)
- Octal (`0o`)
- Hexadecimal (`0x`)
- Scientific notation

### 5. Output Conversion

| Command | Description | Example |
|---|---|---|
| `frac` | Fraction format | `frac 0.75` → `3/4` |
| `sci` | Scientific notation | `sci 1500` → `1.5e3` |
| `dec` | Decimal format | `dec 1.5e3` → `1500` |
| `bin` | Binary conversion | `bin 10` → `0b1010` |
| `oct` | Octal conversion | `oct 64` → `0o100` |
| `hex` | Hexadecimal conversion | `hex 255` → `0xFF` |

---

## 🛠️ Technologies Used

| Technology | Purpose |
|---|---|
| C | Core programming language |
| Flex (Lex) | Lexical analysis |
| Bison (Yacc) | Syntax analysis and parsing |
| GCC | C compiler |
| Ubuntu Linux / WSL | Development environment |
| Visual Studio Code | Code editor |

---

## ⚙️ System Architecture

The calculator follows a compiler-based processing pipeline.

```text
       Mathematical Expression
                 |
                 v
        +------------------+
        |   FLEX (LEX)     |
        | Lexical Analysis |
        +------------------+
                 |
                 v
             Tokens
                 |
                 v
        +------------------+
        |  BISON (YACC)    |
        | Syntax Analysis  |
        +------------------+
                 |
                 v
        +------------------+
        | Semantic Actions |
        | Expression Eval. |
        +------------------+
                 |
                 v
        +------------------+
        |  Result Display  |
        +------------------+
```

### Processing Steps

1. The user enters a mathematical expression.
2. Flex scans the input and identifies the tokens.
3. Bison receives the tokens and checks them against the grammar.
4. Semantic actions evaluate the expression.
5. The calculator displays the result.
6. If an error occurs, the parser recovers at the end of the current line.

---

## 📂 Project Structure

```text
Project/
│
├── assets/
│   └── calculator-demo.png
│
├── advance_calc.l
│   # Flex lexical analyzer specification
│
├── advance_calc.y
│   # Bison grammar and semantic actions
│
└── README.md
    # Project documentation
```

### Generated Files

The following files are generated during compilation:

| File | Description |
|---|---|
| `lex.yy.c` | Generated Flex scanner |
| `y.tab.c` | Generated Bison parser |
| `y.tab.h` | Parser token definitions |
| `calc` | Compiled calculator executable |

---

## 🚀 Installation

### Prerequisites

- Ubuntu Linux or Windows Subsystem for Linux (WSL).
- GCC compiler.
- Flex.
- Bison.

### Install Dependencies

```bash
sudo apt update

sudo apt install flex bison build-essential -y
```

Verify the installations:

```bash
flex --version
bison --version
gcc --version
```

---

## ▶️ Build and Run

Navigate to the project directory:

```bash
cd Compiler/Final/Project
```

### Step 1: Generate the Parser

```bash
bison -y -d advance_calc.y
```

### Step 2: Generate the Lexer

```bash
flex advance_calc.l
```

### Step 3: Compile the Program

```bash
gcc y.tab.c lex.yy.c -lm -o calc
```

### Step 4: Execute

```bash
./calc
```

The calculator is now ready to accept mathematical expressions.

To exit the program:

```text
quit
```

You can also use `exit` or `Ctrl+D`.

---

## 🧮 Usage Examples

### Basic Calculations

| Input | Expected Output |
|---|---|
| `3+4*2` | `Answer = 11` |
| `-5+2` | `Answer = -3` |
| `10/4` | `Answer = 2.5` |
| `17%5` | `Answer = 2` |
| `-2^2` | `Answer = -4` |
| `5!` | `Answer = 120` |
| `2^3!` | `Answer = 64` |

### Scientific Calculations

| Input | Expected Output |
|---|---|
| `sin(30)` | `Answer = 0.5` |
| `asin(1)` | `Answer = 90` |
| `ln(e)` | `Answer = 1` |
| `log(1000)` | `Answer = 3` |
| `sqrt(144)` | `Answer = 12` |
| `max(3,7)` | `Answer = 7` |
| `log2(8)` | `Answer = 3` |
| `log5(25)` | `Answer = 2` |

### Conversion Examples

```text
frac 0.75
Answer = 3/4

sci 1500
Answer = 1.5e3

bin 10
Answer = 0b1010

oct 64
Answer = 0o100

hex 255
Answer = 0xFF
```

### Previous Answer

The calculator stores the previous successful result in `ans`.

```text
2*pi
Answer = 6.28319

ans*2
Answer = 12.5664
```

---

## ⚠️ Error Handling

The calculator detects invalid expressions and mathematical errors.

| Input | Error |
|---|---|
| `10/0` | Division by zero |
| `3+*2` | Syntax error |
| `sqrt(-4)` | Square root of a negative number |
| `asin(2)` | Value must be between -1 and 1 |
| `3.5!` | Invalid factorial input |
| `log1(5)` | Invalid logarithm base |

The parser uses an error-recovery rule to discard invalid input up to the end of the current line. This allows the user to continue using the calculator without restarting the program.

The previous successful answer remains available through `ans` after an error.

---

## ⚖️ Limitations

- All numerical values use the C `double` data type.
- Normal results are displayed with up to 6 significant digits.
- Trigonometric functions support degrees only.
- Variables and user-defined functions are not supported.
- Implicit multiplication is not supported (`2*pi` must be used instead of `2pi`).
- Factorial accepts whole numbers from 0 to 170.
- Logarithm bases must be whole numbers of at least 2.
- Fraction conversion searches for denominators up to 10,000.
- Binary, octal, and hexadecimal conversions accept whole numbers below `9e18`.
- Each expression must be entered on a separate line.

---

## 🔮 Future Improvements

Potential improvements include:

- Support for user-defined variables.
- Degree/radian mode switching.
- Additional mathematical functions.
- Support for implicit multiplication.
- Improved expression validation and handling.

---

## 🎓 Academic Context

This project was developed as part of the **Compiler Lab (CSE-3528)** course at the Department of Computer Science and Engineering, International Islamic University Chittagong.

It demonstrates the practical implementation of:

- Lexical Analysis
- Syntax Analysis
- Context-Free Grammars
- Operator Precedence and Associativity
- Syntax-Directed Translation
- Error Detection and Recovery

---

<p align="center">
  <b>Developed by Tofayel Ahmmed and Md Shahraj Mashrafe Mashfe</b>
  <br>
  <sub>International Islamic University Chittagong</sub>
</p>