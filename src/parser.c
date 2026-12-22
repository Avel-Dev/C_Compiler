#include "parser.h"

#include "lexer.h"

#include "utility.h"

#include <stdio.h>
#include <stdlib.h>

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
            print_token(root->data.LiteralNode.literal);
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

void parser_init(Parser* parser, Lexer* lexer) {
	parser->lexer = lexer;
	parser->buffer_size = 3;
	parser->buffer = malloc(parser->buffer_size * sizeof(Token*));
	parser->next = 0;
	for (int i = 0; i< parser->buffer_size;i++) {
		parser->buffer[i] = lexer_next(lexer);
	}
}

ParserError parser_expect(Parser* parser, TokenType type, Token** token){
	Token* temp = parser_peek(parser, 0);
	*token = NULL;
	if(!temp) return PARSE_UNEXPECTED_EOF;
	if (temp->type != type)  return PARSE_UNEXPECTED_TOKEN;
	*token = parser_advance(parser);
	return PARSE_OK;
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

ParserDiagnostic parse_function(Parser* parser, Token* return_type, Token* identifier, ASTNode** node) {
	
	return (ParserDiagnostic) {
        .code = PARSE_OK,
        .token = NULL,
        .message = NULL
    };
}

ParserDiagnostic make_ParserDiagnostic( ParserError error_type, Token* token, const char* message) {
	return (ParserDiagnostic) {
        .code = error_type,
        .token = token,
        .message = message
    };
}

ParserDiagnostic parse_declaration(Parser* parser, ASTNode**  node) {

	Token* token = NULL;
	while((token = parser_peek(parser,0)) && token) {
		if(!isDataType(token->type)) {
			return make_ParserDiagnostic(PARSE_UNEXPECTED_TOKEN, token, "Unexpected token found");
		}

		Token* type = parser_advance(parser);
		ParserError result = parser_expect(parser, TOKEN_IDENTIFIER, token);

		if(result != PARSE_OK) {
			if(result == PARSE_UNEXPECTED_EOF)
				return make_ParserDiagnostic(result, token, "Unexpectedly file ended");
			if(result == PARSE_UNEXPECTED_TOKEN)
				return make_ParserDiagnostic(result, token, "Unexpected token found");
			if(result == PARSE_OUT_OF_MEMORY) 
				return make_ParserDiagnostic(result, token, "out of memory");	
		}

		Token* identifier = token;

		if((token = parser_peek(parser, 0)) && !token) {	
			return make_ParserDiagnostic(result, token, "Unexpectedly file ended");
		}	
		
		if(token == TOKEN_LPAREN) {
			return parse_function(parser, type, identifier, node);
		}

		if(token == TOKEN_SEMICOLON) {
			ASTNode* declaration = NEW(ASTNode);
			declaration->type = AST_DECLARATION;
			declaration->data.DeclarationNode.identifier = identifier;
			declaration->data.DeclarationNode.initializer = NULL;
			declaration->data.DeclarationNode.type = type;
			*node = declaration;
			return make_ParserDiagnostic(PARSE_OK, NULL, NULL);
		}
		if(token == TOKEN_EQUALS) {
			ASTNode* declaration = NEW(ASTNode);
			declaration->type = AST_DECLARATION;
			declaration->data.DeclarationNode.identifier = identifier;
			ASTNode* initializer = declaration->data.DeclarationNode.initializer;
			ParserDiagnostic result = parse_expression(parser, 0, &initializer);

			if(result.code != PARSE_OK) {
				return result;
			}

			declaration->data.DeclarationNode.type = type;
			*node = declaration;
			
			return make_ParserDiagnostic(PARSE_OK, NULL, NULL);
		}
	}

	return make_ParserDiagnostic(PARSE_OK, NULL, NULL );
}

ParserDiagnostic parse_expression(Parser* parser, int min_precedence, ASTNode** node) {	
	return make_ParserDiagnostic(PARSE_OK, NULL, NULL );
}

void add_node(ASTNodeArray* nodearray, ASTNode* node) {
	if(nodearray->count == nodearray->capacity){
		nodearray->capacity = nodearray->capacity * 2;
		nodearray->nodes = realloc(nodearray->nodes,
			 nodearray->capacity * sizeof(ASTNode));
	}
	nodearray->nodes[nodearray->count] = node; 
	nodearray->count++;
}

ParserDiagnostic parse_module(Parser* parser, ASTNode** root) {
	ASTNode* module = NEW(ASTNode);
	module->data.ModuleNode.nodes = (ASTNodeArray){NULL,0,0};
	module->type = AST_MODULE;

	Token* token = NULL;
	while((token = parser_peek(parser,0)) && token) {
		ASTNode* declaration = NULL;
		ParserDiagnostic diagnostic = parse_declaration(parser, &declaration);
		if(diagnostic.code != PARSE_OK) {
			return diagnostic;
		}

		add_node(&module->data.ModuleNode.nodes, declaration);
	}
	
	*root = module;
	return make_ParserDiagnostic(PARSE_OK, NULL, NULL );
}