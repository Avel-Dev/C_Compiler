#pragma once

typedef enum {
    // Structural nodes
    AST_MODULE,
    AST_COMPOUND_STATEMENT,

    // Declaration nodes
    AST_FUNCTION,
    AST_DECLARATION,
    AST_STRUCT,
    AST_ENUM,
    AST_UNION,

    // Statement nodes
    AST_EXPRESSION_STATEMENT,
    AST_IF,
    AST_WHILE,
    AST_FOR,

    // Jump statements
    AST_RETURN,
    AST_BREAK,
    AST_CONTINUE,
    AST_GOTO,

    // Expression nodes
    AST_IDENTIFIER,
    AST_LITERAL,
    AST_PREFIX_OPERATOR,
    AST_POSTFIX_OPERATOR,
    AST_BINARY_OPERATOR,
    AST_STRUCT_ACCESS,

    AST_FUNCTION_CALL,
    AST_ARRAY_SUBSCRIPT,

    //empty
    AST_EMPTY
} ASTNodeType;