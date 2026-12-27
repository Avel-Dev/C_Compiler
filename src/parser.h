#pragma once

#include "lexer.h"
#include "ast_types.h"

#define IS_INSIDE_FUNCTION 1
#define NOT_INSIDE_FUNCTION 0
#define UNARY_PRECEDENCE 7
char* AST_Node_name(ASTNodeType type);
typedef struct ASTNode ASTNode;

typedef enum {
    PREC_NONE = 0,
    PREC_COMMA,
    PREC_ASSIGNMENT,
    PREC_CONDITIONAL,
    PREC_LOGICAL_OR,
    PREC_LOGICAL_AND,
    PREC_BITWISE_OR,
    PREC_BITWISE_XOR,
    PREC_BITWISE_AND,
    PREC_EQUALITY,
    PREC_RELATIONAL,
    PREC_SHIFT,
    PREC_ADDITIVE,
    PREC_MULTIPLICATIVE,
    PREC_CAST,
    PREC_UNARY,
    PREC_POSTFIX,
    PREC_PRIMARY
} Precedence;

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
    char message[256];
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
        } CompoundStmtNode; 
        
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
        } PrefixNode;

        struct {
            const Token* operator;
            ASTNode* operand;
        } PostfixNode;

        struct {
            const Token* operator;
            const Token* accessed_id;
            ASTNode* left;
        } StructAccessNode;

        struct {
            const Token* operator;
            ASTNode* left;
            ASTNode* right;
        } BinaryOperatorNode;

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
            const Token* jump;
        } JumpNode;

        struct {
            ASTNode* return_val;
        } ReturnNode;

        struct {
            ASTNode* expression;
        } ExpressionStatementNode;

        struct {
            ASTNode* identifier;
            ASTNodeArray arguments;
        } FunctionCall;

        struct {
            ASTNode* identifier;
            ASTNode* expression;
        } ArraySubscript;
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
ParserDiagnostic parser_init(Parser* parser, Lexer* lexer);
ParserDiagnostic parser_expect(Parser* parser, TokenType type, Token** token);
Token* parser_peek(Parser* parser, int next);
void parser_delete_front(Parser* parser);
Token* parser_advance(Parser* parser);
ParserError parser_advance_multiple(Parser* parser, int advance, Token*** tokens);

ParserDiagnostic make_ParserDiagnostic( ParserError error_type, Token* token, const char* message);
// these have to use the methods

ParserDiagnostic add_node(ASTNodeArray* nodearray, ASTNode* node);

ParserDiagnostic parse_literal(Parser* parser, ASTNode** node);
ParserDiagnostic parse_identifier(Parser* parser, ASTNode** node);
ParserDiagnostic parse_expression(Parser* parser, int min_precedence, ASTNode** node);
ParserDiagnostic parse_assignment_expression(Parser* parser, int min_precedence, ASTNode** node);
ParserDiagnostic parse_prefix_operator_expression(Parser* parser,  ASTNode** node);
ParserDiagnostic parse_comma_expression(Parser* parser, int min_precedence, ASTNode** node);
ParserDiagnostic parse_postfix_expression(Parser* parser,ASTNode* left, ASTNode** node);
ParserDiagnostic parse_conditional_expression(Parser* parser, int min_precedence, ASTNode** node);

ASTNode* return_empty();
ParserDiagnostic parse_statement(Parser* parser, ASTNode** node);  
ParserDiagnostic parse_expression_statement(Parser* parser, ASTNode** node);  

ParserDiagnostic parse_if(Parser* parser, ASTNode** node);  
ParserDiagnostic parse_while(Parser* parser, ASTNode** node);  
ParserDiagnostic parse_for(Parser* parser, ASTNode** node);  

ParserDiagnostic parse_parameter(Parser* parser, ASTNodeArray* p_parameters);  
ParserDiagnostic parse_compound_statment(Parser* parser, ASTNode** node);
ParserDiagnostic parse_function(Parser* parser, Token* return_type, Token* identifier, ASTNode** node , int is_inside_function);
ParserDiagnostic parse_declaration(Parser* parser, ASTNode** node, int is_inside_function);
ParserDiagnostic parse_module(Parser* parser, ASTNode** node);