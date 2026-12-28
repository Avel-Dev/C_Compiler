# C Compiler — Parser TODO

Working checklist for completing the parser before semantic analysis.

**Current milestone:** The initial parser handles the demonstrated declarations, function definitions, control-flow statements, and core expressions. Remaining work is parser hardening, grammar coverage (including structs/unions), and regression testing before semantic analysis.

Legend:
- [x] Implemented and verified in the current code or previously completed.
- [ ] Not implemented, incomplete, or requires correction.

---

## Immediate parser hardening

**Definition of done:** Harden the already demonstrated parser paths, close the remaining Pratt/AST correctness gaps, and add reliable positive and negative regression tests.

### 1. Fix parser plumbing and diagnostics

- [x] Fix `parser_init()` to return `PARSE_OK` on successful initialization.
- [x] Fix `parser_expect()`:
  - [x] Allow its output-token parameter to be `NULL`.
  - [x] Pass the actual unexpected token to diagnostics, not the output parameter.
  - [x] Never dereference a NULL output pointer.
- [x] Fix dangling diagnostic messages in `parser_consume()`. Its current stack-allocated message becomes invalid after returning.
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
- [x] Verify expression statements such as `x;`, `x++;`, function calls, and binary expressions in the AST output.

### 3. Correct Pratt expression parsing

- [ ] Fix the associativity comparison in `parse_expression()`:
  - [x] Compare actual operator precedence against `min_precedence`.
  - [x] Use `get_next_min_precedence()` only when determining the recursive right-hand expression's minimum precedence.
- [x] Apply the minimum-precedence check to assignment operators as well as binary operators.
- [x] Verify left associativity: `a - b - c` → `(a - b) - c` (confirmed in AST output).
- [ ] Verify right associativity: `a = b = c` → `a = (b = c)`.
- [x] Ensure postfix operators bind more tightly than prefix operators (`-x++` → `-(x++)`, confirmed in AST output).

### 4. Correct unary/postfix/primary parsing

Target hierarchy:

`parse_expression` → `parse_unary_expression` → `parse_postfix_expression` → `parse_primary`

- [ ] Refactor the existing `parse_prefix()` into `parse_primary()` (the current `parse_prefix()` handles primary forms and dispatches unary operators):
  - Identifiers.
  - Literals.
  - Parenthesized expressions.
- [x] Keep unary parsing delegated from `parse_prefix()` to `parse_prefix_operator_expression()` (a future `parse_primary()` refactor is optional cleanup, not a missing feature).
- [x] Implement `parse_postfix_expression()` for postfix `++` and `--`.
- [x] Implement prefix unary parsing through `parse_prefix_operator_expression()` (the function is not named `parse_unary_expression()`).
- [ ] Parse unary operands recursively as unary expressions (currently the operand is parsed through `parse_expression(..., PREC_UNARY, ...)`; verify the full unary grammar).
- [ ] Refactor the primary/postfix entry path so primary expressions flow through postfix parsing; current `parse_expression()` starts with `parse_prefix()`.
- [ ] Refactor the Pratt parser entry to use an explicit unary-expression layer if retaining the planned hierarchy.
- [x] Ensure `-a++` produces `-(a++)`, not `(-a)++` (confirmed in AST output).
- [ ] Reconcile AST node fields and AST-printer fields for expression statements and unary/postfix nodes.

### 5. Fix expression termination and declarations

- [x] Recognize `TOKEN_RBRACKET` as an expression terminator for array subscripting.
- [x] Ensure parenthesized expressions consume exactly one closing parenthesis.
- [x] `parse_prefix()` does not treat an unexpected `)` as an empty expression.
- [x] Ensure initialized and uninitialized declarations consume exactly one terminating semicolon.
- [x] Declaration initializers are parsed before the declaration consumes its terminating semicolon; verify additional delimiter contexts with tests.

### 6. Regression tests

Positive tests:

- [x] `int main() { int x; }`
- [x] `int main() { int x = 10; x; }`
- [x] `int main() { int x = 10; x++; }`
- [x] `int main() { int x = 10; ++x; }`
- [x] `int main() { int x = 10; x + 10 * 2; }`
- [x] `int main() { int x = 10; (x + 2) * 3; }`
- [x] `int main() { int x = 10; -x; }`
- [x] `int main() { int x = 10; x - 2 - 3; }`
- [x] `int main() { int x = 10; -x++; }`

Negative tests:

- [ ] Missing semicolon.
- [ ] Missing operand: `x + ;`
- [ ] Unexpected EOF inside an expression.
- [ ] Missing closing parenthesis.
- [ ] Invalid unary operand.

- [x] Inspect AST output, not just parser success.
- [x] Verify AST structure and operator associativity for the demonstrated expression cases.

### Stop condition for tomorrow

Stop when the supported tests pass and the AST has the expected shape.

Priority:

1. Parser initialization and diagnostic correctness.
2. Pratt precedence and associativity.
3. Unary/postfix/primary integration.
4. Expression termination and declaration correctness.
5. Regression tests and AST printer consistency.

**Defer until the core parser is hardened:** broader C grammar coverage such as compound assignments, complete declarators, structs/unions, and the remaining control-flow constructs. Basic `=`, calls, subscripting, and `return expression;` are already present in the demonstrated AST.

---

## Latest code-review update — 29 December 2026

The latest parser source review confirmed these implementation improvements:

- [x] `add_node()` grows its array using the new capacity.
- [x] `parse_parameter()` uses a stack temporary `ASTNodeArray`.
- [x] Failed `add_node()` calls clean up nodes that were not transferred into an AST array in the reviewed compound/module/function-argument paths.
- [x] `parse_function()` assigns its output node in the reviewed function-declaration path.
- [x] `parse_expression_statement()` frees its expression when the terminating semicolon is missing.
- [x] Parenthesized-expression parsing frees the expression when the closing `)` is missing.

### Current issues found in the latest source

- [ ] Check every `NEW(ASTNode)` / `return_empty()` allocation before dereferencing the result. Allocation failure handling remains incomplete.
- [ ] Check `parser_init()` for failures from `lexer_next()` while pre-filling its token buffer, and add `parser_destroy()` to release parser-owned resources.
- [ ] Check `add_node()` capacity multiplication and growth for `size_t` overflow.
- [ ] Audit ownership and cleanup across every parser error path, including whether `parse_expression()` retains or releases `left` consistently when a postfix parse fails.
- [ ] Define token/source-buffer ownership and ensure token offsets remain valid for the AST's lifetime.
- [ ] Review AST-printer coverage and labels, including the currently unimplemented `AST_FOR` node.
- [ ] Run malformed-input tests under AddressSanitizer and UndefinedBehaviorSanitizer; verify cleanup after both successful and failed parses.

The latest source now initializes the previously identified binary-right, prefix-operand, member-identifier, and subscript-expression pointers to `NULL`. It also fixes the previously identified declaration and parameter type-token cleanup paths. These items should not remain listed as outstanding fixes.

---

## Latest source update — 29 December 2026

The newly supplied parser source confirms additional completed implementation work:

- [x] Pratt loop compares operator precedence with `min_precedence`.
- [x] Recursive right-hand parsing uses `get_next_min_precedence()`, including right-associative assignment handling.
- [x] Assignment operators go through the precedence check.
- [x] `TOKEN_RBRACKET` terminates an expression, allowing the subscript parser to consume `]`.
- [x] Parenthesized expressions require and consume a closing `)`.
- [x] Prefix unary, postfix increment/decrement, member access, function calls, and array subscripting have parser paths.
- [x] `return;` is accepted and represented with an `AST_EMPTY` return value.
- [x] Empty function argument lists are accepted.
- [x] Function arguments and parameters are separated by commas.
- [x] `parse_if()` and `parse_while()` parse their bodies through `parse_statement()`, not only compound blocks.
- [x] The previously identified NULL initialization and declaration/parameter token-cleanup fixes are present.

Implementation is not the same as verification: keep regression-test items open unless the corresponding inputs have actually been run and the AST shape or diagnostic has been checked.

---

## Remaining parser roadmap

### A. Parser correctness and ownership

- [x] Fix `ASTNodeArray` growth:
  - [x] Use `sizeof(*nodearray->nodes)` in `realloc`.
  - [x] Store the `realloc` result in a temporary pointer.
- [ ] Check capacity growth for integer overflow.
- [x] Fix `parse_prefix()` NULL-token check (previously `parse_primary()`).
- [x] Fix impossible NULL condition in `parse_declaration()`.
- [x] Audit `parse_if()` and `parse_while()` for NULL-token checks.
- [x] Route `TOKEN_FOR` to `parse_for()` without switch fallthrough.
- [ ] Implement the actual `for`-statement grammar; `parse_for()` is still a placeholder.
- [ ] Check every allocation in parser initialization and AST construction.
- [ ] Check all parser function results before using output values.
- [ ] Ensure parser functions leave the token stream in a defined position on success and failure.
- [ ] Define token/source-buffer ownership and ensure AST token references remain valid for the AST's lifetime.
- [ ] Add `parser_destroy()`; a recursive `free_ast_node()` routine now exists, but its partial-initialization safety still needs hardening.
- [ ] Test cleanup after successful parsing and parse failures.
- [ ] Consider introducing an arena allocator for AST nodes.

### B. Expressions

- [x] Basic binary operator precedence and associativity for the implemented operators (confirmed with AST tests).
- [x] Basic assignment expression parsing (`=`).
- [ ] Verify compound assignment operators (`+=`, `-=`, etc.) end-to-end; precedence entries exist, but parser classification and AST behavior need tests.
- [ ] Verify right-associative assignment: `a = b = 5` → `a = (b = 5)`.
- [ ] Complete binary-operator precedence for the chosen C subset.
- [ ] Conditional expression (`?:`).
- [x] Basic function-call postfix expressions.
- [x] Parse function arguments as comma-separated expressions using assignment-level minimum precedence; add tests for nested comma expressions and malformed lists.
- [x] Basic array-subscript syntax (`a[i]`) is constructed in the AST; nested-subscript regression tests remain.
- [ ] Verify delimiter handling and add regression tests for nested subscripts.
- [x] Parse member access (`a.b`, `a->b`) into `AST_STRUCT_ACCESS` nodes; chained access still needs regression tests.
- [x] Prefix and postfix increment/decrement (`++` and `--`) for demonstrated forms.
- [ ] Comma operator, distinct from commas separating arguments and declarations.
- [ ] Validate that assignment and increment/decrement operands are modifiable lvalues during semantic analysis.

### C. Commas and lists

- [x] Parse function arguments as comma-separated expressions with assignment-level precedence.
- [x] Parse parameter declarations as comma-separated declarations.
- [ ] Parse declaration lists such as `int a = 1, b = 2;`.
- [ ] Support comma expressions in full-expression contexts if included in the subset.
- [ ] Ensure `f((a, b), c)` and `f(a, b)` produce distinct, correct ASTs.
- [x] Handle empty function argument lists.
- [ ] Reject trailing and consecutive commas where the grammar does not permit them.

### D. Statements and scopes

- [x] Implement expression statements.
- [x] Implement empty statements.
- [x] Implement compound statements.
- [x] Implement `if` and `else if` / `else`.
- [x] Implement `while`.
- [x] Parse `return expression;` (shown in AST output).
- [x] Parse `return;` (currently represented using an `AST_EMPTY` return value); add a dedicated regression test.
- [ ] `break` and `continue`.
- [x] Verify nested `if`/`while` control-flow AST construction in the demonstrated test program.
- [ ] Add dedicated nested compound-statement regression tests.
- [x] Allow any statement supported by `parse_statement()` as the body of `if` and `while`.
- [ ] `for` statements.
- [ ] `do ... while`.
- [ ] `switch`, `case`, and `default` if included in the target subset.

### E. Declarations and functions

- [x] Basic uninitialized declarations (`int x;`).
- [x] Basic initialized declarations (`int x = 10;`).
- [x] Basic function parameter declarations.
- [x] Function declaration/definition parsing structure (prototypes and definitions are both accepted, but are currently represented by the same AST node kind).
- [ ] Separate function prototypes/declarations from function definitions in the AST.
- [ ] Support and distinguish `f(void)` and `f()` according to the chosen C version.
- [x] Parse comma-separated parameters and require the closing `)`; add negative tests for malformed separators.
- [ ] Remove C++-style default parameter initializers; standard C has no default arguments.
- [ ] Support multiple declarators, e.g. `int x, y = 2;`.
- [ ] Ensure function definitions are accepted only at file scope.
- [ ] Add pointer and array declarators.
- [ ] Add structs and unions (see the aggregate-types checklist below).
- [ ] Add enums, typedefs, qualifiers, and storage classes as required by the target subset.

### F. Structs and unions (aggregate types)

- [ ] Parse structure and union specifiers:
  - [ ] `struct Tag { ... };` and `union Tag { ... };`
  - [ ] Tagged forward declarations: `struct Node;`
  - [ ] References to previously declared tags: `struct Node *next;`
  - [ ] Definitions with a tag and definitions without a tag (anonymous aggregates).
  - [ ] Nested struct/union member declarations.
- [ ] Parse member declaration lists and member declarators.
- [ ] Parse member access expressions:
  - [ ] `object.member`
  - [ ] `pointer->member`
  - [ ] Chained access, e.g. `node.next->value`.
- [ ] Represent struct/union specifiers and members explicitly in the AST.
- [ ] Preserve tag names separately from ordinary identifiers (C has a distinct tag namespace).
- [ ] Add parser tests for tagged, anonymous, nested, and forward-declared aggregates.
- [ ] Add negative tests for malformed member declarations and missing closing braces.
- [ ] Leave member existence, duplicate-member checks, completeness, type compatibility, and layout to semantic analysis/type layout where appropriate.

### G. Diagnostics and recovery

- [ ] Give each parser error a clear code and source location.
- [ ] Distinguish unexpected EOF from an unexpected token.
- [ ] Include expected token/category and actual token in diagnostics.
- [ ] Ensure diagnostics never refer to freed token memory.
- [ ] Choose an error-recovery strategy.
- [ ] Add synchronization points such as semicolons and closing braces.
- [ ] Free partially constructed AST nodes on parse failure.
- [ ] Test malformed input without crashes or infinite loops.

### H. Tests and AST printer

- [ ] Add one positive test per AST node kind.
- [ ] Test global declarations, initialized declarations, prototypes, definitions, parameters, nested scopes, control-flow statements, and aggregate declarations/member access.
- [x] Test the demonstrated expression precedence and associativity cases.
- [ ] Expand coverage to every supported operator and associativity rule.
- [ ] Test commas in arguments, parameters, declarations, and comma expressions. (Important: `f(a, b)` must produce two arguments, not one comma-expression.)
- [ ] Test malformed input: missing `;`, `)`, or `}`, missing operand, unexpected EOF, and invalid declaration.
- [ ] Verify AST structure as well as parse success/failure.
- [ ] Ensure every AST node kind is printed.
- [ ] Review and correct AST-printer labels; `AST_STRUCT_ACCESS` currently labels the operator as `Struct`, and array-subscript child indentation is inconsistent.
- [ ] Ensure the printer does not mutate the AST.
- [ ] Make AST output stable for regression tests.
- [ ] Run with compiler warnings, AddressSanitizer, and UndefinedBehaviorSanitizer.

### I. Define the supported C subset

- [ ] Specify supported types and type specifiers.
- [ ] Specify supported declaration forms, operators, and statements.
- [ ] Decide whether pointers, arrays, structs, unions, enums, typedefs, casts, and variadic functions are in scope.
- [ ] Reject unsupported syntax with a diagnostic instead of silently misparsing it.

---

## Exit criteria — ready for semantic analysis

- [ ] The supported sample program parses without confusing expressions and declarations; the demonstrated AST cases pass, but the full regression suite is not yet complete.
- [ ] AST node kinds accurately represent source constructs.
- [ ] All supported expressions have correct precedence and associativity; the demonstrated subset is verified, broader operator coverage remains.
- [ ] Function parameters and arguments use their distinct grammar rules.
- [ ] If structs/unions are in the supported subset, their declarations, definitions, tags, and member-access expressions produce the expected AST.
- [x] The demonstrated nested `if`/`while` constructs produce the expected tree.
- [ ] Expand nested control-flow regression coverage.
- [ ] Parser errors are safe and useful; no crashes or infinite loops occur.
- [ ] Token and AST ownership is explicit, and cleanup works on success and failure.
- [ ] Automated positive and negative parser tests pass.
**Next compiler phase:** Semantic analysis — symbol tables, scope resolution, declaration checks, type checking, and control-flow validation.