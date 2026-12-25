#pragma once
#pragma once

typedef enum {
    // Structural nodes
    AST_MODULE,
    AST_SCOPE,

    // Declaration nodes
    AST_FUNCTION,
    AST_DECLARATION,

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
    AST_UNARY_OPERATOR,
    AST_BINARY_OPERATOR,

    //empty
    AST_EMPTY
} ASTNodeType;