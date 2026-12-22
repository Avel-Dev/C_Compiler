#pragma once

#include "lexer.h"

typedef enum {
	AST_MODULE,
	AST_SCOPE,
	AST_FUNCTION,	
	AST_IDENTIFIER,
	AST_DECLARATION,
	AST_UNARY_OPERATOR,
	AST_BINARY_OPERATOR,
	AST_EXPRESSION,
	AST_IFELSELADDER,
	AST_WHILE,
	AST_LITERAL,
} ASTNodeType;


char* AST_Node_name(ASTNodeType type);
typedef struct ASTNode ASTNode;

typedef struct {
    ASTNode** nodes;
    int count;
    int capacity;
} ASTNodeArray;

typedef struct {
    ASTNodeType type;

    union Data{
       struct {
            ASTNodeArray nodes;
        } ModuleNode; 

        struct {
            ASTNodeArray nodes;
        } ScopeNode; 
        
        struct {
            const Token* identifier;
            const Token* returntype;
            ASTNode* parameters;
            ASTNode* body;
        } FunctionNode;

        struct {
            const Token* identifier;
        } IdentifierNode; 

        struct {
            const Token* identifier;
            const Token* type;
            ASTNode* initializer;
        } DeclarationNode;

        struct {
            const Token* operator;
            ASTNode* operand;
        } UnaryOperatorNode;

        struct {
            const Token* operator;
            ASTNode* left;
            ASTNode* right;
        } BinaryOperatorNode;

        struct {
            ASTNode* node;  
        } ExpressionNode;

        struct {
            ASTNode* condition;
            ASTNode* body;
            ASTNode* elsebody;
        } IfElseNode;

        struct {
            ASTNode* condition;
            ASTNode* body;
        } WhileNode;

        struct {
            const Token* literal;
        } LiteralNode;
    } data;
} ASTNode;

typedef struct {
	Lexer* lexer;
	Token** buffer;
	int next;
	int buffer_size; // look ahead buffer
} Parser;

void print_token(const Token* token);

// these can use parser
void parser_init(Parser* parser, Lexer* lexer);
Token* parser_expect(Parser* parser, TokenType type);
Token* parser_peek(Parser* parser, int next);
void parser_delete_front(Parser* parser);
Token* parser_advance(Parser* parser);
Token** parser_advance_multiple(Parser* parser, int advance);

// these have to use the methods

ASTNode* parse_function(Parser* parser);
ASTNode* parse_declaration(Parser* parser);
ASTNode* parse_module(Parser* parser);
ASTNode* parse_expression(Parser* parser, int min_precedence);