#pragma once
#include "stdlib.h"

typedef enum {
    LEXER_OK,
    LEXER_UNEXPECTED_TOKEN,
    LEXER_UNEXPECTED_EOF,
    PARSE_OK,
    PARSE_UNEXPECTED_TOKEN,
    PARSE_UNEXPECTED_EOF,
    OUT_OF_MEMORY,
    FAILED_TO_LOCATE_FILE,
    FAILED_TO_OPEN_FILE,
    FAILED_TO_READ_FILE,
    COMPILER_OK,
} CompilerError;

typedef enum {
	TOKEN_IDENTIFIER,

	// literals
	TOKEN_INT_LITERAL, 
	TOKEN_FLOAT_LITERAL, 
	TOKEN_STRING_LITERAL,
	TOKEN_CHAR_LITERAL,

	// Keywords
	TOKEN_INT,
	TOKEN_FLOAT,
	TOKEN_CHAR,
	TOKEN_VOID,
	TOKEN_IF,
	TOKEN_ELSE,
	TOKEN_WHILE,
	TOKEN_FOR,
	TOKEN_RETURN,
	TOKEN_STRUCT,
	TOKEN_CONST,

	// Arithmetic operators
	TOKEN_ADD,
	TOKEN_SUB,
	TOKEN_STAR,
	TOKEN_SLASH,
	TOKEN_MOD,
	TOKEN_INCREMENT,
	TOKEN_DECREMENT,

	// relational operators
	TOKEN_EQUALS,
	TOKEN_NOT_EQUALS,
	TOKEN_LESS_THAN,
	TOKEN_MORE_THAN,
	TOKEN_LESS_EQUALS,
	TOKEN_MORE_EQUALS,

	// Assignment
	TOKEN_ASSIGN,
	// Arithmetic Assignment
	TOKEN_ADD_ASSIGN,
	TOKEN_SUB_ASSIGN,
	TOKEN_SLASH_ASSIGN,
	TOKEN_MOD_ASSIGN,
	TOKEN_MUL_ASSIGN,
	// Bitwise Assignment
	TOKEN_AND_ASSIGN,
	TOKEN_OR_ASSIGN,
	TOKEN_XOR_ASSIGN,
	TOKEN_LSHIFT_ASSIGN,
	TOKEN_RSHIFT_ASSIGN,

	// Logical
	TOKEN_AND,
	TOKEN_OR,
	TOKEN_NOT,

	// BITWISE
	TOKEN_BIT_AND,
	TOKEN_BIT_OR,
	TOKEN_BIT_NOT,
	TOKEN_BIT_XOR,
	TOKEN_BIT_LSHIFT,
	TOKEN_BIT_RSHIFT,

	TOKEN_LPAREN,	// (
	TOKEN_RPAREN, 	// )
	TOKEN_LBRACE, 	// {
	TOKEN_RBRACE, 	// }
	TOKEN_LBRACKET, // [
	TOKEN_RBRACKET, // ]

	TOKEN_COMMA,
	TOKEN_DOT,
	TOKEN_COLON,
	TOKEN_QUESTION,
	TOKEN_ARROW,

	TOKEN_SEMICOLON,
	TOKEN_ERROR,

	TOKEN_COMMENT
} TokenType;

typedef struct {
	TokenType type;
	size_t offset;
	size_t length;
} Token;


typedef struct 
{
    CompilerError code;
    char message[256];
    Token* token;
} CompilerDiagnostic;



CompilerDiagnostic make_CompilerDiagnostic( CompilerError error_type, Token* token, const char* message);

CompilerDiagnostic compile(const char* path);