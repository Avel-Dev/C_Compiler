#pragma once

#include "lexer.h"
#include "ast_types.h"
#include "compiler.h"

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
    GOTO,
    CONTINUE,
    BREAK
} JumpType;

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
            Token* identifier;
            Token* returntype;
            ASTNodeArray parameters;
            ASTNode* body;
        } FunctionNode;

        struct {
            Token* identifier;
        } IdentifierNode; 

        struct {
            Token* identifier;
            Token* type;
            ASTNode* initializer;
        } DeclarationNode;

        struct {
            Token* operator;
            ASTNode* operand;
        } PrefixNode;

        struct {
            Token* operator;
            ASTNode* operand;
        } PostfixNode;

        struct {
            Token* operator;
            Token* accessed_id;
            ASTNode* left;
        } StructAccessNode;

        struct {
            Token* operator;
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
            Token* literal;
        } LiteralNode;

        struct {
            ASTNode* return_val;
        } ReturnNode;

        struct {
            Token* label; 
        } GotoNode;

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
CompilerDiagnostic parser_init(Parser* parser, Lexer* lexer);
CompilerDiagnostic parser_expect(Parser* parser, TokenType type, Token** token);
Token* parser_peek(Parser* parser, int next);
void parser_delete_front(Parser* parser);
Token* parser_advance(Parser* parser);
CompilerError parser_advance_multiple(Parser* parser, int advance, Token*** tokens);

// these have to use the methods
void free_ast_node(ASTNode* node);
void free_ast_node_array(ASTNodeArray* node_array);

CompilerDiagnostic add_node(ASTNodeArray* nodearray, ASTNode* node);

CompilerDiagnostic parse_literal(Parser* parser, ASTNode** node);
CompilerDiagnostic parse_identifier(Parser* parser, ASTNode** node);
CompilerDiagnostic parse_expression(Parser* parser, int min_precedence, ASTNode** node);
CompilerDiagnostic parse_prefix_operator_expression(Parser* parser,  ASTNode** node);
CompilerDiagnostic parse_postfix_expression(Parser* parser,ASTNode* left, ASTNode** node);

ASTNode* return_empty();
CompilerDiagnostic parse_statement(Parser* parser, ASTNode** node);  
CompilerDiagnostic parse_expression_statement(Parser* parser, ASTNode** node);  

CompilerDiagnostic parse_if(Parser* parser, ASTNode** node);  
CompilerDiagnostic parse_while(Parser* parser, ASTNode** node);  
CompilerDiagnostic parse_for(Parser* parser, ASTNode** node);  

CompilerDiagnostic parse_jump_statement(Parser* parser, ASTNode** node);
CompilerDiagnostic parse_struct(Parser* parser, ASTNode** node);

CompilerDiagnostic parse_parameter(Parser* parser, ASTNodeArray* p_parameters);  
CompilerDiagnostic parse_compound_statment(Parser* parser, ASTNode** node);
CompilerDiagnostic parse_function(Parser* parser, Token* return_type, Token* identifier, ASTNode** node , int is_inside_function);
CompilerDiagnostic parse_declaration(Parser* parser, ASTNode** node, int is_inside_function);
CompilerDiagnostic parse_module(Parser* parser, ASTNode** node);