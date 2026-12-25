#pragma once

#include "lexer.h"
#include "ast_types.h"

#define IS_INSIDE_FUNCTION 1
#define NOT_INSIDE_FUNCTION 0
#define UNARY_PRECEDENCE 7
char* AST_Node_name(ASTNodeType type);
typedef struct ASTNode ASTNode;

typedef enum {
    PARSE_OK,
    PARSE_UNEXPECTED_TOKEN,
    PARSE_UNEXPECTED_EOF,
    PARSE_OUT_OF_MEMORY
} ParserError;

typedef enum {
    GOTO,
    CONTINUE,
    BREAK
} JumpType;

typedef struct {
	ParserError code;
    const Token* token;
    const char* message;
} ParserDiagnostic;

typedef struct {
    ASTNode** nodes;
    size_t count;
    size_t capacity;
} ASTNodeArray;

struct ASTNode {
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
            ASTNodeArray parameters;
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

        struct {
            ASTNode* return_val;
        } JumpNode; 

        struct {
            ASTNode* expression;
        } ExpressionStatement;
  } data;
};

typedef struct {
	Lexer* lexer;
	Token** buffer;
	int next;
	int buffer_size; // look ahead buffer
} Parser;

void print_node(const Parser* parser, const ASTNode* root, int depth);

// these can use parser
void parser_init(Parser* parser, Lexer* lexer);
ParserError parser_expect(Parser* parser, TokenType type, Token** token);
ParserError parser_consume(Parser* parser, TokenType type);
Token* parser_peek(Parser* parser, int next);
void parser_delete_front(Parser* parser);
Token* parser_advance(Parser* parser);
ParserError parser_advance_multiple(Parser* parser, int advance, Token*** tokens);

ParserDiagnostic make_ParserDiagnostic( ParserError error_type, Token* token, const char* message);
// these have to use the methods

ParserError add_node(ASTNodeArray* nodearray, ASTNode* node);

ParserDiagnostic parse_literal(Parser* parser, ASTNode** node);
ParserDiagnostic parse_identifier(Parser* parser, ASTNode** node);
ParserDiagnostic parse_expression(Parser* parser, int min_precedence, ASTNode** node);
ParserDiagnostic parse_assignment_expression(Parser* parser, int min_precedence, ASTNode** node);
ParserDiagnostic parse_unary_expression(Parser* parser,  ASTNode** node);
ParserDiagnostic parse_comma_expression(Parser* parser, int min_precedence, ASTNode** node);
ParserDiagnostic parse_postfix_expression(Parser* parser, int min_precedence, ASTNode** node);
ParserDiagnostic parse_conditional_expression(Parser* parser, int min_precedence, ASTNode** node);

ParserDiagnostic parse_statement(Parser* parser, ASTNode** node);  
ParserDiagnostic parse_expression_statement(Parser* parser, ASTNode** node);  

ParserDiagnostic parse_parameter(Parser* parser, ASTNodeArray* p_parameters);  
ParserDiagnostic parse_scope(Parser* parser, ASTNode** node);
ParserDiagnostic parse_function(Parser* parser, Token* return_type, Token* identifier, ASTNode** node);
ParserDiagnostic parse_declaration(Parser* parser, ASTNode** node, int is_inside_function);
ParserDiagnostic parse_module(Parser* parser, ASTNode** node);