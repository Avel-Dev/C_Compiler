
#pragma once

#include "compiler.h"
#include <stddef.h>

typedef struct {
	const char* source;
	size_t position;
} Lexer;

const char* token_type_name(TokenType type);

void lexer_init(Lexer* lexer, const char* source);

TokenType keyword_type(const char* start, size_t length);

Token* make_token(size_t position, const char* source);
Token* createKeyword(size_t position, const char* source);
Token* createNumericLiteral(size_t position, const char* source);
Token* createCHARLiteral(size_t position, const char* source);
Token* createStringLiteral(size_t position, const char* source);
Token* createComment(size_t position, const char* source);
Token* createOperatorOrPunctuation(size_t position, const char* source);

Token* lexer_next(Lexer* lexer);

int isLiteral(TokenType type);

int isJumpOperator(TokenType type);
int isAssignmentOperator(TokenType type);
int isDataType(TokenType type);
int isUnaryOperator(TokenType type);
int isPostfixOperator(TokenType type);
int isBinaryOperator(TokenType type);
int isArithmeticOperator(TokenType type);

void print_token(const char* source,const Token* token);
