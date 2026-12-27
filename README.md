# [CAU] Principles of Programming Language

This repository contains assignments for the **[22405] Principles of Programming Language** course at Chung-Ang University in Fall 2024. The assignment covers LL(1) parsing and recursive descent parsing.

## Course Information

| Field | Details |
|---|---|
| **Course Title** | **Principles of Programming Language**<br>프로그래밍언어론 |
| **Institution** | Chung-Ang University |
| **Department** | School of Computer Science and Engineering |
| **Semester** | Fall 2024 |
| **Grade** | A+ |

## Assignment Overview
A parser that determines whether the input program follows the LL(1) grammar presented below using the Recursive Descent Parsing technique, and output the result of the input program based on the parsed result.

### Grammar
```ebnf
<program> ::= <statements>
<statements> ::= <statement> | <statement><semi_colon><statements>
<statement> ::= <ident><assignment_op><expression>
<expression> ::= <term><term_tail>
<term_tail> ::= <add_op><term><term_tail> | ε
<term> ::= <factor><factor_tail>
<factor_tail> ::= <mult_op><factor><factor_tail> | ε
<factor> ::= <left_paren><expression><right_paren> | <ident> | <const>
<const> ::= ? any decimal numbers ?
<ident> ::= ? any names conforming to C identifier rules ?
<assignment_op> ::= ":="
<semi_colon> ::= ";"
<add_operator> ::= "+" | "-"
<mult_operator> ::= "*" | "/"
<left_paren> ::= "("
<right_paren> ::= ")"
```

### Implementation Details
- **Input**: A text file with an arbitrary name provided as a command line parameter.
- **Output**: The program analyzes the input file according to the given grammar. It outputs the parsing process as shown in the example below. If the parsing is successful without any syntax errors, it constructs a parse tree and outputs the final values of `<ident>`s using this tree.
  - **Output Format**:
  ```
  <Program line read>
  "ID: {count}; CONST: {count}; OP: {count};"
  "Parsing result (OK), (WARNING), (ERROR)"
  "Result ==> {variable1}: {final_value}; {variable2}: {final_value}; {variable3}: {result_value};"
  ```
- **Processing Conditions**:
  - After parsing each statement, output the number of identifiers (`<IDENT>`), constants (`<CONST>`), and operators (`<OP>`) contained in that statement.
  - If the parsed statement conforms to the grammar, output `<OK>`. If it does not conform, output an appropriate error `<ERROR>` message or warning `<WARNING>` message.
  - If errors are found, attempt to recover from them and continue parsing. For example, if `x = a + + b` is encountered, remove the extra `+` operator and output a warning message before continuing. If recovery is not possible, output an error message and continue parsing, marking the value of the corresponding identifier as `Unknown`.
  - All errors must be reported with appropriate messages. Attempt to recover from errors whenever possible; only output error messages when recovery is impossible. Each processed error will contribute additional points.
  - Even if some statements in the program do not conform to the grammar, the entire program should be parsed through error recovery.
  - After constructing the parse tree, all `<IDENT>` values should be printed. If an `<IDENT>` value is undefined, it should be displayed as `Unknown`.
  - A symbol table should be constructed to store the current values of `<IDENT>`.
  - Any ASCII code values below 32 in the input stream are considered white-space and should be ignored except for distinguishing tokens.
  - The lexical analyzer source code must include an integer variable `next_token`, a string variable `token_string`, and a function `lexical()`. The `lexical()` function analyzes the input stream to find a lexeme, storing its token type in `next_token` and its lexeme string in `token_string`. 

### Warnings and Errors
- **(Error) Undefined identifier: '<id>'.**: `<id>` is not defined. Unknown is assigned to it.
- **(Error) expected a '(', an identifier, or a constant.**: The right-hand side of the assignment operator is missing.
- **(Error) Unknown operator.**: An unknown operator is used. Unknown is returned.
- **(Error) Missing ';' between two statements.**: A semicolon is missing between two statements.
- **(Warning) Ignoring extra operator '<op>'.**: An extra operator is ignored when operators are duplicated.
- **(Warning) Missing operator. Ignoring extra term.**: When there is no operator, the following term is ignored.
- **(Warning) Use of '=' instead of ':='.**: When an incorrect assignment operator(`=`) is used, it is treated as `:=`.
- **(Warning) Division by zero. Ignoring operation.**: When division by zero is detected, the operation is ignored.
- **(Warning) Missing ')'. Assuming ')' at the end.**: When a closing parenthesis is missing, it is assumed to be at the end.

## Requirements

- GCC 13.0 or higher, supporting C++20 standard.
- make

## Getting Started

1. Clone the repository.
2. In the root directory of the repository, run `make` to compile the project.
  ```bash
  $ make
  ```
  - Alternatively, you can directly compile the source files using `g++`.
    ```bash
    $ g++ -std=c++20 -o parser src/* main.cpp -Iinclude
    ```
3. Run the compiled executable.
  ```bash
  $ ./parser INPUT_FILE
  ```

## Project Structure

```
.
├── include/
├── input/
├── src/
├── main.cpp
├── Makefile
└── README.md
```
- [`include/`](include/): Contains header files for the project.
- [`input/`](input/): Contains input files for testing the parser.(`*.t` files)
- [`src/`](src/): Contains the source code files for the project.
- [`main.cpp`](main.cpp): The main entry point of the application.
- [`Makefile`](Makefile): The build configuration file.
- [`README.md`](README.md): The documentation file for the project.
```
