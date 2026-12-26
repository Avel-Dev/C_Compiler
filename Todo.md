# C Compiler — Parser TODO

Working checklist for completing the parser before semantic analysis.

**Current milestone:** Make the existing expression and statement parser correct, memory-safe, and testable before expanding the C grammar.

Legend:
- [x] Implemented and verified in the current code or previously completed.
- [ ] Not implemented, incomplete, or requires correction.

---

## Tomorrow — focused work session

**Definition of done:** A function body can contain declarations, identifier-based expression statements, unary/postfix expressions, and ordinary binary expressions. The parser produces the expected AST and handles malformed input without crashing or looping indefinitely.

### 1. Fix parser plumbing and diagnostics

- [ ] Fix `parser_init()` to return `PARSE_OK` on successful initialization.
- [ ] Fix `parser_expect()`:
  - Allow its output-token parameter to be `NULL`.
  - Pass the actual unexpected token to diagnostics, not the output parameter.
  - Never dereference a NULL output pointer.
- [ ] Fix dangling diagnostic messages in `parser_consume()`. Its current stack-allocated message becomes invalid after returning.
- [ ] Check allocation results when constructing AST nodes used by the paths below.
- [ ] Ensure parser functions do not dereference NULL tokens.
- [ ] Check every `parser_expect()`, `parser_consume()`, and `parser_advance()` result before using output values.
- [ ] Ensure failed parses cannot leave the parser in a state that causes an infinite loop.

### 2. Unify statement parsing

- [x] Implement `parse_statement()` as the common statement dispatcher.
- [x] Make compound statements call `parse_statement()` for each statement.
- [x] Let `parse_statement()` distinguish declarations, control-flow statements, compound statements, and expression statements.
- [x] Support empty statements through `parse_statement()`.
- [ ] Remove duplicate semicolon skipping from `parse_compound_statment()`.
- [ ] Check the result of appending each parsed statement to the compound statement's AST array.
- [ ] Verify that `x;`, `x++;`, `foo();`, and `x + 1;` are parsed as expression statements rather than declarations.

### 3. Correct Pratt expression parsing

- [ ] Fix the associativity comparison in `parse_expression()`:
  - Compare actual operator precedence against `min_precedence`.
  - Use `get_next_min_precedence()` only when determining the recursive right-hand expression's minimum precedence.
- [ ] Apply the minimum-precedence check to assignment operators as well as binary operators.
- [ ] Verify left associativity: `a - b - c` → `(a - b) - c`.
- [ ] Verify right associativity: `a = b = c` → `a = (b = c)`.
- [ ] Ensure postfix operators bind more tightly than prefix operators.

### 4. Correct unary/postfix/primary parsing

Target hierarchy:

`parse_expression` → `parse_unary_expression` → `parse_postfix_expression` → `parse_primary`

- [ ] Refactor the existing `parse_prefix()` into `parse_primary()`:
  - Identifiers.
  - Literals.
  - Parenthesized expressions.
- [ ] Remove unary-operator handling from primary parsing.
- [ ] Implement `parse_postfix_expression()` so it handles postfix `++` and `--`.
- [ ] Implement `parse_unary_expression()` for prefix unary operators.
- [ ] Parse unary operands recursively as unary expressions.
- [ ] When there is no prefix operator, delegate to postfix parsing.
- [ ] Make the binary-expression parser begin by parsing a unary expression.
- [ ] Ensure `-a++` produces `-(a++)`, not `(-a)++`.
- [ ] Reconcile AST node fields and AST-printer fields for expression statements and unary/postfix nodes.

### 5. Fix expression termination and declarations

- [ ] Recognize `TOKEN_RBRACKET` as an expression terminator for array subscripting.
- [ ] Ensure parenthesized expressions consume exactly one closing parenthesis.
- [ ] Remove the special handling that accepts an unexpected `)` as an empty expression.
- [ ] Ensure initialized and uninitialized declarations consume exactly one terminating semicolon.
- [ ] Check that declaration initializers do not accidentally consume delimiters belonging to their callers.

### 6. Regression tests

Positive tests:

- [ ] `int main() { int x; }`
- [ ] `int main() { int x = 10; x; }`
- [ ] `int main() { int x = 10; x++; }`
- [ ] `int main() { int x = 10; ++x; }`
- [ ] `int main() { int x = 10; x + 10 * 2; }`
- [ ] `int main() { int x = 10; (x + 2) * 3; }`
- [ ] `int main() { int x = 10; -x; }`
- [ ] `int main() { int x = 10; x - 2 - 3; }`
- [ ] `int main() { int x = 10; -x++; }`

Negative tests:

- [ ] Missing semicolon.
- [ ] Missing operand: `x + ;`
- [ ] Unexpected EOF inside an expression.
- [ ] Missing closing parenthesis.
- [ ] Invalid unary operand.

- [ ] Inspect AST output, not just parser success.
- [ ] Verify AST structure and operator associativity.

### Stop condition for tomorrow

Stop when the supported tests pass and the AST has the expected shape.

Priority:

1. Parser initialization and diagnostic correctness.
2. Pratt precedence and associativity.
3. Unary/postfix/primary integration.
4. Expression termination and declaration correctness.
5. Regression tests and AST printer consistency.

**Do not spend tomorrow implementing:** assignment expressions, function-call argument lists, arrays, structs, `for`, `return`, or error recovery.

---

## Remaining parser roadmap

### A. Parser correctness and ownership

- [x] Fix `ASTNodeArray` growth:
  - Use `sizeof(*nodearray->nodes)` in `realloc`.
  - Store the `realloc` result in a temporary pointer.
- [ ] Check capacity growth for integer overflow.
- [x] Fix `parse_prefix()` NULL-token check (previously `parse_primary()`).
- [x] Fix impossible NULL condition in `parse_declaration()`.
- [x] Audit `parse_if()` and `parse_while()` for NULL-token checks.
- [x] Handle `TOKEN_FOR` without switch fallthrough; currently it dispatches to the placeholder `parse_for()`.
- [ ] Check every allocation in parser initialization and AST construction.
- [ ] Check all parser function results before using output values.
- [ ] Ensure parser functions leave the token stream in a defined position on success and failure.
- [ ] Define token/source-buffer ownership and ensure AST token references remain valid for the AST's lifetime.
- [ ] Add `parser_destroy()` and a recursive AST destruction routine.
- [ ] Test cleanup after successful parsing and parse failures.
- [ ] Consider introducing an arena allocator for AST nodes.

### B. Expressions

- [ ] Correct binary operator precedence and associativity.
- [ ] Assignment expressions (`=`, then compound assignments).
- [ ] Right-associative assignment: `a = b = 5` → `a = (b = 5)`.
- [ ] Complete binary-operator precedence for the chosen C subset.
- [ ] Conditional expression (`?:`).
- [ ] Function-call postfix expressions.
- [ ] Array subscripting (`a[i]`).
- [ ] Member access (`a.b`, `a->b`).
- [ ] Prefix and postfix increment/decrement.
- [ ] Comma operator, distinct from commas separating arguments and declarations.
- [ ] Validate that assignment and increment/decrement operands are modifiable lvalues during semantic analysis.

### C. Commas and lists

- [ ] Parse function arguments as assignment-expressions separated by commas.
- [ ] Parse parameter declarations as comma-separated declarations.
- [ ] Parse declaration lists such as `int a = 1, b = 2;`.
- [ ] Support comma expressions in full-expression contexts if included in the subset.
- [ ] Ensure `f((a, b), c)` and `f(a, b)` produce distinct, correct ASTs.
- [ ] Handle empty function argument lists.
- [ ] Reject trailing and consecutive commas where the grammar does not permit them.

### D. Statements and scopes

- [x] Implement expression statements.
- [x] Implement empty statements.
- [x] Implement compound statements.
- [x] Implement `if` and `else if` / `else`.
- [x] Implement `while`.
- [ ] `return;` and `return expression;`.
- [ ] `break` and `continue`.
- [ ] Verify nested compound statements.
- [ ] Allow any supported statement as the body of `if` and `while`, not only a compound block.
- [ ] `for` statements.
- [ ] `do ... while`.
- [ ] `switch`, `case`, and `default` if included in the target subset.

### E. Declarations and functions

- [x] Basic uninitialized declarations (`int x;`).
- [x] Basic initialized declarations (`int x = 10;`).
- [x] Basic function parameter declarations.
- [x] Function declaration/definition parsing structure.
- [ ] Separate function prototypes/declarations from function definitions in the AST.
- [ ] Support and distinguish `f(void)` and `f()` according to the chosen C version.
- [ ] Validate parameter separators and closing parentheses.
- [ ] Remove C++-style default parameter initializers; standard C has no default arguments.
- [ ] Support multiple declarators, e.g. `int x, y = 2;`.
- [ ] Ensure function definitions are accepted only at file scope.
- [ ] Add pointer and array declarators.
- [ ] Add structs, unions, enums, typedefs, qualifiers, and storage classes as required by the target subset.

### F. Diagnostics and recovery

- [ ] Give each parser error a clear code and source location.
- [ ] Distinguish unexpected EOF from an unexpected token.
- [ ] Include expected token/category and actual token in diagnostics.
- [ ] Ensure diagnostics never refer to freed token memory.
- [ ] Choose an error-recovery strategy.
- [ ] Add synchronization points such as semicolons and closing braces.
- [ ] Free partially constructed AST nodes on parse failure.
- [ ] Test malformed input without crashes or infinite loops.

### G. Tests and AST printer

- [ ] Add one positive test per AST node kind.
- [ ] Test global declarations, initialized declarations, prototypes, definitions, parameters, nested scopes, and control-flow statements.
- [ ] Test expression precedence and associativity.
- [ ] Test commas in arguments, parameters, declarations, and comma expressions.
- [ ] Test malformed input: missing `;`, `)`, or `}`, missing operand, unexpected EOF, and invalid declaration.
- [ ] Verify AST structure as well as parse success/failure.
- [ ] Ensure every AST node kind is printed.
- [ ] Ensure child labels match the actual child nodes.
- [ ] Ensure the printer does not mutate the AST.
- [ ] Make AST output stable for regression tests.
- [ ] Run with compiler warnings, AddressSanitizer, and UndefinedBehaviorSanitizer.

### H. Define the supported C subset

- [ ] Specify supported types and type specifiers.
- [ ] Specify supported declaration forms, operators, and statements.
- [ ] Decide whether pointers, arrays, structs, enums, typedefs, casts, and variadic functions are in scope.
- [ ] Reject unsupported syntax with a diagnostic instead of silently misparsing it.

---

## Exit criteria — ready for semantic analysis

- [ ] The supported sample program parses without confusing expressions and declarations.
- [ ] AST node kinds accurately represent source constructs.
- [ ] Supported expressions have correct precedence and associativity.
- [ ] Function parameters and arguments use their distinct grammar rules.
- [ ] Nested control-flow constructs produce the expected tree.
- [ ] Parser errors are safe and useful; no crashes or infinite loops occur.
- [ ] Token and AST ownership is explicit, and cleanup works on success and failure.
- [ ] Automated positive and negative parser tests pass.

**Next compiler phase:** Semantic analysis — symbol tables, scope resolution, declaration checks, type checking, and control-flow validation.
