# C Compiler --- Parser Completion TODO

This checklist covers the fixes and parser features to complete before
moving on to the next compiler phase (semantic analysis).

## 1. Fix existing parser correctness bugs

-   [x] Fix `ASTNodeArray` growth:
    -   Use `sizeof(*nodearray->nodes)` in `realloc`, not
        `sizeof(ASTNode)`.
    -   Store the `realloc` result in a temporary pointer so the
        original allocation is not lost on failure.
    -   Check capacity growth for overflow.
-   [ ] Check every allocation in parser initialization and AST
    construction.
-   [x] Fix `parse_primary()` so it checks for a `NULL` token before
    reading `token->type`.
-   [x] Fix the impossible condition in `parse_declaration()`:
    -   Replace checks equivalent to
        `(token = parser_peek(...)) && !token` with a correct null
        check.
-   [x] Audit `parse_if()` and `parse_while()` for null-token checks
    before dereferencing tokens.
-   [ ] Ensure diagnostics report the actual parser error rather than an
    uninitialized or `PARSE_OK` error value.
-   [x] Add the missing `break` after `case TOKEN_FOR` in the statement
    dispatcher, or remove the case until `for` parsing is implemented.
-   [ ] Check every `parser_expect()`, `parser_consume()`, and
    `parser_advance()` result before using output values.
-   [ ] Ensure parser functions leave the token stream in a well-defined
    position on both success and failure.

## 2. Separate declarations from expression statements

This is the most visible functional bug in the current output.
Statements such as `a = 5;` are being represented as declarations.

-   [ ] Make the scope/statement parser distinguish declaration syntax
    from statement syntax.
-   [ ] Parse declarations only when the grammar indicates a declaration
    (initially, a supported type specifier is a practical
    discriminator).
-   [ ] Add an `AST_EXPRESSION_STATEMENT` node, or an equivalent
    representation.
-   [ ] Add an assignment-expression AST node.
-   [ ] Parse `a = 5;` as an assignment expression statement, not as a
    declaration.
-   [ ] Parse function-call statements such as `foo(a, b);`.
-   [ ] Support empty statements (`;`) if included in the intended
    subset.
-   [ ] Keep declarations and expressions distinct in the AST;
    assignment is an expression in C, not a declaration.

Expected conceptual shape:

``` text
AST_EXPRESSION_STATEMENT
└── AST_ASSIGNMENT
    ├── Left:  AST_IDENTIFIER(a)
    └── Right: AST_LITERAL(5)
```

## 3. Complete expression parsing

-   [ ] Add assignment operators: `=`, and later compound assignments
    such as `+=`, `-=`, `*=`, `/=`, `%=` and bitwise shift assignments.
-   [ ] Make assignment right-associative: `a = b = 5` should parse as
    `a = (b = 5)`.
-   [ ] Keep ordinary arithmetic, relational, equality, and logical
    binary operators at their correct precedence levels.
-   [ ] Add unary expressions: unary `+`, unary `-`, `!`, `~`,
    address-of `&`, and dereference `*`.
-   [ ] Add postfix expressions as needed: function call, indexing,
    member access, postfix `++` and `--`.
-   [ ] Add prefix `++` and `--`.
-   [ ] Support parenthesized expressions and ensure delimiters are
    consumed by the correct grammar layer.
-   [ ] Decide how to represent expression results and operator nodes
    consistently in the AST.
-   [ ] Add tests for precedence and associativity, including:
    -   `a + b * c`
    -   `(a + b) * c`
    -   `a - b - c`
    -   `a = b = c`
    -   `!a && b`
    -   `a < b == c < d`

## 4. Handle commas according to their grammar context

A comma can separate items or act as the comma operator. Do not treat
every comma identically.

-   [ ] Keep parameter-list parsing separate from expression parsing.
-   [ ] Parse function arguments as assignment-expressions separated by
    commas.
-   [ ] Parse parameter declarations as comma-separated parameter
    declarations.
-   [ ] Parse declaration lists such as `int a = 1, b = 2;` separately
    from expression lists.
-   [ ] Support the comma operator in full-expression contexts if it is
    part of the compiler's target subset.
-   [ ] Ensure parenthesized comma expressions work,
    e.g. `f((a, b), c)`.
-   [ ] Ensure `f(a, b)` is parsed as two arguments, not one comma
    expression.
-   [ ] Do not add C++-style default parameter values: standard C does
    not support them.

## 5. Complete statement parsing

-   [ ] Add expression statements.
-   [ ] Add `return` statements, including `return;` and
    `return expression;`.
-   [ ] Add `break` and `continue` statements.
-   [ ] Support nested compound statements/scopes.
-   [ ] Consider allowing any statement as the body of `if` and `while`,
    not only `{ ... }` compound scopes. Standard C permits a single
    statement body.
-   [ ] Add `for` parsing when ready; do not leave a dispatcher branch
    that falls through.
-   [ ] Add `do ... while` later if it is in scope.
-   [ ] Define AST node shapes for each statement and keep them
    consistent.

## 6. Improve declaration and function parsing

-   [ ] Separate function declarations/prototypes from function
    definitions.
-   [ ] Support a function with no parameters, including the distinction
    between `f(void)` and `f()` if targeting standard C semantics.
-   [ ] Validate parameter-list separators and closing parentheses.
-   [ ] Remove default-value initializer parsing from function
    parameters; standard C parameters do not have default arguments.
-   [ ] Support multiple declarators in a declaration,
    e.g. `int x, y = 2;`, if included in the subset.
-   [ ] Ensure function definitions are accepted only in file scope.
-   [ ] Keep function prototypes/declarations distinct from function
    definitions.
-   [ ] Add explicit handling for `void` parameter lists.

## 7. Make diagnostics and error recovery reliable

-   [ ] Give each parser error a clear error code and source location.
-   [ ] Distinguish unexpected EOF from an unexpected token.
-   [ ] Include expected token/category and actual token in diagnostics.
-   [ ] Ensure error messages never refer to freed token memory.
-   [ ] Decide whether a failed parse aborts immediately or attempts
    recovery.
-   [ ] Add synchronization points (for example, semicolons and closing
    braces) before attempting recovery.
-   [ ] Ensure a failed parse cannot leave the parser in an infinite
    loop.
-   [ ] Ensure partially constructed AST nodes are freed on parse
    failure.

## 8. Build a parser test suite

-   [ ] Add one positive test per AST node kind.
-   [ ] Add tests for global declarations and initialized declarations.
-   [ ] Add tests for function prototypes, definitions, and parameter
    lists.
-   [ ] Add tests for nested scopes.
-   [ ] Add tests for `if`, `else`, nested `if`, and `while`.
-   [ ] Add tests for assignment statements and function-call
    statements.
-   [ ] Add tests for expression precedence and associativity.
-   [ ] Add tests for commas in arguments, parameters, declarations, and
    comma expressions.
-   [ ] Add malformed-input tests: missing semicolon, missing `)`,
    missing `}`, missing operand, unexpected EOF, and invalid
    declaration.
-   [ ] Verify both the parser's success/failure result and the
    resulting AST structure.
-   [ ] Run tests with compiler warnings enabled and, where available,
    AddressSanitizer and UndefinedBehaviorSanitizer.

## 9. AST printer and invariants

-   [ ] Ensure every AST node kind is printed, including assignment and
    expression-statement nodes.
-   [ ] Verify child labels match the actual child nodes.
-   [ ] Ensure the printer does not mutate the AST while traversing it.
-   [ ] Check null optional children explicitly (for example, absent
    `else` branch or absent initializer).
-   [ ] Make the output stable enough to use in regression tests.

## 10. Define the supported C subset

Before expanding the parser indefinitely, write down the subset this
compiler intends to accept.

-   [ ] Specify supported types and type specifiers.
-   [ ] Specify supported declaration forms.
-   [ ] Specify supported operators and their precedence.
-   [ ] Specify supported statements.
-   [ ] Specify whether pointers, arrays, structs, enums, typedefs,
    casts, and variadic functions are out of scope for this stage.
-   [ ] Reject unsupported syntax with a diagnostic rather than silently
    misparsing it.

## 11. Define token and AST ownership

-   [ ] Decide who owns token memory: lexer, token array, or parser.
-   [ ] Avoid freeing a token while an AST node or diagnostic still
    stores a pointer to it.
-   [ ] Prefer AST token references as source offsets/lengths or stable
    indices into an owned token/source buffer.
-   [ ] Add a `parser_destroy()` (or equivalent) that releases
    parser-owned resources.
-   [ ] Define one AST destruction routine that recursively frees nodes
    and node arrays.
-   [ ] Document whether AST nodes own child nodes and whether
    token/source storage outlives the AST.
-   [ ] Test cleanup after both successful parsing and errors.


## Exit criteria --- ready for semantic analysis

Do not move on until all of the following are true:

-   [ ] The sample program parses without confusing assignments with
    declarations.
-   [ ] AST node kinds accurately represent the source constructs.
-   [ ] Expressions have correct precedence and associativity for the
    supported operators.
-   [ ] Function parameters and function arguments are parsed using
    their distinct grammar rules.
-   [ ] Nested `if`/`else` and `while` constructs produce the expected
    tree.
-   [ ] Parser errors are safe, useful, and do not cause crashes or
    infinite loops.
-   [ ] AST and token ownership is explicit, and cleanup works on
    success and failure.
-   [ ] Automated positive and negative parser tests pass.

**Next compiler phase:** semantic analysis --- symbol tables, scope
resolution, declaration checks, type checking, and validation of
control-flow statements.
