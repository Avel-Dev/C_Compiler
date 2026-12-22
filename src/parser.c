#include "parser.h"

#include "lexer.h"

#include <inttypes.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void print_node(const ASTNode* root, int depth) {
    if (root == NULL)
        return;

    // Print indentation
    for (int i = 0; i < depth; i++) {
        printf("│   ");
    }

    printf("├── %s\n", AST_Node_name(root->type));

    switch (root->type) {	
		case AST_MODULE:
			for (int i = 0; i <= depth; i++)
                printf("│   ");
            printf("├── Module: ");
			for(int i = 0; i < root->data.ModuleNode.nodes.count; i++) {	
				print_node(root->data.ModuleNode.nodes.nodes[i], depth + 2);
			}
			break;
		case AST_SCOPE:
			for (int i = 0; i <= depth; i++)
                printf("│   ");
            printf("├── Scope: ");
			for(int i = 0; i < root->data.ModuleNode.nodes.count; i++) {	
				print_node(root->data.ModuleNode.nodes.nodes[i], depth + 2);
			}
			break;
        case AST_FUNCTION:
            for (int i = 0; i <= depth; i++)
                printf("│   ");
            printf("├── Identifier: ");
            print_token(root->data.FunctionNode.identifier);

            for (int i = 0; i <= depth; i++)
                printf("│   ");
            printf("├── Return Type: ");
            print_token(root->data.FunctionNode.returntype);

            for (int i = 0; i <= depth; i++)
                printf("│   ");
            printf("├── Parameters:\n");
            print_node(root->data.FunctionNode.parameters, depth + 2);

            for (int i = 0; i <= depth; i++)
                printf("│   ");
            printf("└── Body:\n");
			print_node(root->data.FunctionNode.body, depth + 2);
            break;

        case AST_IDENTIFIER:
            if (root->data.IdentifierNode.identifier) {
                for (int i = 0; i <= depth; i++)
                    printf("│   ");
                printf("├── Identifier: ");
                print_token(root->data.IdentifierNode.identifier);
            }
            break;
		
		case AST_DECLARATION:
		    if (root->data.IdentifierNode.identifier) {
                for (int i = 0; i <= depth; i++)
                    printf("│   ");
                printf("├── Identifier: ");
                print_token(root->data.IdentifierNode.identifier);
            }
			if (root->data.DeclarationNode.type) {
                for (int i = 0; i <= depth; i++)
                    printf("│   ");
                printf("├── Type: ");
                print_token(root->data.DeclarationNode.type);
            }
			if (root->data.DeclarationNode.initializer) {
                for (int i = 0; i <= depth; i++)
                    printf("│   ");
                printf("├── Initializer: ");
                print_node(root->data.DeclarationNode.initializer, depth + 2);
            }
			break;

	    case AST_UNARY_OPERATOR:
			if(root->data.UnaryOperatorNode.operator){	
            	for (int i = 0; i <= depth; i++)
                	printf("│   ");

            	printf("├── Operator: ");
            	print_token(root->data.UnaryOperatorNode.operator);
			}

            for (int i = 0; i <= depth; i++)
                printf("│   ");
            printf("├── Operand:\n");

            print_node(root->data.UnaryOperatorNode.operand, depth + 2);
            break;
	
        case AST_BINARY_OPERATOR:
			if(root->data.BinaryOperatorNode.operator) {
            	for (int i = 0; i <= depth; i++)
                	printf("│   ");

            	printf("├── operator: ");
            	print_token(root->data.BinaryOperatorNode.operator);
			}

            for (int i = 0; i <= depth; i++)
                printf("│   ");
            printf("├── Left:\n");

            print_node(root->data.BinaryOperatorNode.left, depth + 2);

            for (int i = 0; i <= depth; i++)
                printf("│   ");
            printf("├── Right:\n");

            print_node(root->data.BinaryOperatorNode.right, depth + 2);
            break;

		case AST_EXPRESSION:
            for (int i = 0; i <= depth; i++)
                printf("│   ");
            printf("├── Expression:\n");

            print_node(root->data.ExpressionNode.node, depth + 2);
			break;

		case AST_IFELSELADDER:	
            for (int i = 0; i <= depth; i++)
                printf("│   ");
            printf("├── IfElse:\n");

            print_node(root->data.ExpressionNode.node, depth + 2);
	
			break;
	
        case AST_WHILE:
            for (int i = 0; i <= depth; i++)
                printf("│   ");

            printf("├── Condition: ");
            print_node(root->data.WhileNode.condition, depth + 2);

            for (int i = 0; i <= depth; i++)
                printf("│   ");

            printf("├── body: ");
            print_node(root->data.WhileNode.body, depth + 2);

            break;
		
		case AST_LITERAL:
          	for (int i = 0; i <= depth; i++)
                printf("│   ");

            printf("├── Literal: ");
            print_node(root->data.LiteralNode.literal, depth + 2);
			break;	
    }
}

int get_precedence(TokenType type) {
	switch (type) {
	case TOKEN_STAR:
	case TOKEN_SLASH:
	case TOKEN_MOD:
		return 6;

	case TOKEN_ADD:
	case TOKEN_SUB:
		return 5;

	case TOKEN_LESS_THAN:
	case TOKEN_MORE_THAN:
	case TOKEN_LESS_EQUALS:
	case TOKEN_MORE_EQUALS:
		return 4;

	case TOKEN_EQUALS:
	case TOKEN_NOT_EQUALS:
		return 3;

	case TOKEN_AND:
		return 2;

	case TOKEN_OR:
		return 1;

	default:
		return -1;
	}
}

char* AST_Node_name(ASTNodeType type) {
	switch (type) {
	case AST_WHILE:
		return "AST_WHILE";
	case AST_MODULE:
		return "AST_MODULE";
	case AST_FUNCTION:
		return "AST_FUNCTION";
	case AST_UNARY_OPERATOR:
		return "AST_UNARY_OPERATOR";
	case AST_LITERAL:
		return "AST_LITERAL";
	case AST_IDENTIFIER:
		return "AST_IDENTIFIER";
	case AST_DECLARATION:
		return "AST_DECLARATION";
	case AST_BINARY_OPERATOR:
		return "AST_BINARY_OPERATOR";
	case AST_EXPRESSION:
		return "AST_EXPRESSION";
	case AST_IFELSELADDER:
		return "AST_IFELSELADDER";
	}

	return "NOT VALID TYPE";
}

char* string_concate(const char* null_terminated, const char* non_null_terminated, int len) {
	int literal_len = strlen(null_terminated);
	char* result = malloc(literal_len + len);
	memcpy(result, null_terminated, literal_len);
	memcpy(result + literal_len, non_null_terminated, len);
	result[literal_len + len] = '\0';
	return result;
}

void parser_init(Parser* parser, Lexer* lexer) {
	parser->lexer = lexer;
	parser->buffer_size = 3;
	parser->buffer = malloc(parser->buffer_size * sizeof(Token*));
	parser->next = 0;
	for (int i = 0; i< parser->buffer_size;i++) {
		parser->buffer[i] = lexer_next(lexer);
		print_token(parser->buffer[i]);
	}
}

Token* parser_expect(Parser* parser, TokenType type) {
	const Token* token = parser_peek(parser, 0);
	if (token && token->type == type) {
		return parser_advance(parser);
	}
	return NULL;
}

Token* parser_peek(Parser* parser, int advance) {
	advance = (parser->next + advance) % parser->buffer_size;
	return parser->buffer[advance];
}

void parser_delete_front(Parser* parser) {
	Token* token = parser_advance(parser);
	free(token);
}

Token* parser_advance(Parser* parser) {
	Token* temp = parser->buffer[parser->next];
	int last = parser->next;
	parser->next = (parser->next+1)%parser->buffer_size;
	parser->buffer[last] = lexer_next(parser->lexer);
	return temp;
}

Token** parser_advance_multiple(Parser* parser, int advance) {
	Token** tokens = malloc(sizeof(Token*) * advance);

	for(int i = 0 ; i < advance; i++) {
		Token* temp = parser->buffer[parser->next];
		int last = parser->next;
		parser->next = (parser->next+1)%parser->buffer_size;
		parser->buffer[last] = lexer_next(parser->lexer);
		tokens[i] = temp;
	}
	return tokens;
}


ASTNode* parse_function(Parser* parser);
ASTNode* parse_declaration(Parser* parser);
ASTNode* parse_module(Parser* parser);
ASTNode* parse_expression(Parser* parser, int min_precedence);