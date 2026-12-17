# 🔡 0. Recursive Descent Parser

[한국어](./README.md) | **English**

***A character-by-character lexer and a hand-written recursive descent parser***

Reads integers, identifiers and lists from standard input and prints them as a LISP-style list structure. Both the lexer and the parser are written by hand without any tools.


## 🎮 Project Overview

- The lexer `yylex()` reads from standard input and **returns one character at a time as is**. The parser keeps the next character in the global variable `LA` and advances one character at a time, checking with `match()` that it is the expected character

- The parser uses **recursive descent** with one function per grammar rule. Functions such as `token()`, `integer()`, `synonym()` and `list()` look at `LA` to decide which rule to follow

- The values read are printed as a **LISP-style list structure**. Each value is built as a `Data` structure, and one line is printed each time a top-level token is read. Lists are built as pairs linked by `cons()` and printed in the form `(first element . rest)`


## ✨ Features

- **Grammar**

  Follows the EBNF below. Whitespace is skipped between top-level tokens and between list elements

  ```EBNF
  <input> ::= { <whitespace> | <token> } ;
  <token> ::= <integer> | <synonym> | '(' <list> ;
  <list> ::= { <whitespace> } ( ')' | <token> <list> ) ;

  <integer> ::= '0' | <non_zero> { <digit> } ;
  <non_zero> ::= '1' | '2' | '3' | '4' | '5' | '6' | '7' | '8' | '9' ;
  <digit> ::= '0' | <non_zero> ;

  <synonym> ::= <non_digit> { <non_digit> | <digit> } ;
  <non_digit> ::= <alphabet> | '_' ;
  <alphabet> ::= 'a' | ... | 'z' | 'A' | ... | 'Z' ;

  <whitespace> ::= ' ' | '\t' | '\n' ;
  ```

- **Integers and Identifiers**

  An integer is a digit string that is `0` or starts with a nonzero digit, and an identifier starts with a letter or `_`, followed by letters, digits and `_`. A digit string that starts with `0` is cut off after the `0`, so `007` becomes three integers (`0`, `0`, `7`)

  ```sh
  $ printf '%s\n' '42 foo_1' '007' | ./main
  (INT, 42)
  (SYM, foo_1)
  (INT, 0)
  (INT, 0)
  (INT, 7)
  ```

- **Lists**

  The tokens inside parentheses are linked in order into a list, and the empty list `()` is `NIL`. Lists can be nested inside lists

  ```sh
  $ printf '%s\n' '(1 (a b) ())' | ./main
  ((INT, 1) . (((SYM, a) . ((SYM, b) . NIL)) . (NIL . NIL)))
  ```

- **Error Handling**

  On a character that does not fit the grammar, or when the input ends before a list is closed, it prints `syntax error` and exits with status 1. On an integer or identifier longer than 127 characters, it prints `token too long` and exits with status 1

  ```sh
  $ printf '%s\n' '(1 2' | ./main
  syntax error
  ```


## 🧑‍💻 Work Details

### Lexer

- **Goal**

  Hands the input over one character at a time, so that the parser also splits tokens with grammar rules

- **Implementation**

  `yylex()` returns the result of `getchar()` as is. `match(c)` reads the next character if `LA` is `c`, `match_condition(begin, end)` reads the next character if `LA` is within the range, and both call `error()` when the character is not the expected one

- **Related Code**

  [`src/lex.yy.c`](./src/lex.yy.c), [`include/lex.yy.h`](./include/lex.yy.h)


### Recursive Descent Parser

- **Goal**

  Reads the input with one function per EBNF rule, and builds and prints the values read as `Data`

- **Implementation**

  `token()` looks at `LA` and picks one of `integer()`, `synonym()` and `list()`. `integer()` and `synonym()` collect the characters read in the token buffer and build values with `mkint()` and `mksym()`, checking the size each time they put a character in the token buffer. `list()` calls itself until it meets `)` and links the elements with `cons()`. `yyparse()` prints each top-level token as it is read and, if it was a list, frees its memory with `free_list()`

- **Limitations**

  Signs are not accepted, so `-1` is a syntax error. Integers are converted with `atoi()`, so values beyond the `int` range are not checked. The token buffer size (`MAX_BUF`, 128) is fixed, so tokens longer than 127 characters are not accepted

- **Related Code**

  [`src/y.tab.c`](./src/y.tab.c), [`include/y.tab.h`](./include/y.tab.h)


## 🛠️ Tech Stack

- **Language**: C11

- **Build**: GCC, make


## 🖥️ Architecture

```mermaid
flowchart TD
    input[Standard input] --> lexer[Read one character at a time]
    lexer --> token[Pick token type]
    token --> integer[Read integer]
    token --> synonym[Read identifier]
    token --> list[Read list]
    list -->|Element| token
    integer --> data[Data value]
    synonym --> data
    list --> data
    data --> result[Print list structure]
```


## 📁 Directory Structure

```
0-recursive-descent-parser/
├── include/
│   ├── lex.yy.h    // Lexer function and LA declarations
│   └── y.tab.h     // Parser function and token buffer declarations
├── src/
│   ├── lex.yy.c    // Character-by-character lexer
│   ├── main.c      // Calls yyparse()
│   └── y.tab.c     // Recursive descent parser
└── Makefile        // Build configuration
```


## ❓ Build and Run

### Building from Source

The course-provided source code needed for the build is not included in the repository, so this project cannot be built from the repository alone.


## ⚖️ License

This project's code is released under the MIT License. See [LICENSE](../LICENSE) for details.
