# C_Compiler

A simple C compiler written in C, developed from scratch to explore compiler design, parsing techniques, and the internal workings of a compiler.

## Current Features

- **Lexical Analysis:** Converts source code into tokens.
- **Parsing:** Parses tokens according to the language grammar.
- **Abstract Syntax Tree (AST):** Represents the syntactic structure of the source program.

## Project Structure

```text
C_Compiler/
├── build/              # Build directory
├── src/
│   ├── lexer.c
│   ├── lexer.h
│   ├── parser.c
│   ├── parser.h
│   └── main.c
├── tests/
├── CMakeLists.txt
├── README.md
└── .gitignore
```

## Requirements

- C Compiler (GCC or Clang)
- CMake

## Building

Clone the repository:

```bash
git clone https://github.com/Avel-Dev/C_Compiler.git
cd C_Compiler
```

Configure the project:

```bash
cmake -S . -B build
```

Build the compiler:

```bash
cmake --build build
```

## Running

```bash
./build/C_Compiler 
```

## Project Goals

The goal is to incrementally develop a compiler while understanding:

- Lexical analysis
- Parsing and grammar
- Abstract Syntax Trees
- Symbol tables and scope management
- Semantic analysis and type checking
- Intermediate representation
- Code generation

## License

MIT License