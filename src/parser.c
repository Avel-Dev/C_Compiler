#include "parser.h"
#include "lexer.h"

#include "utility.h"

#include <stdio.h>
#include <stdlib.h>

static void print_indent(int depth) {
    for (int i = 0; i < depth; i++) {
        printf("│   ");
    }
}

static void print_child_label(int depth, const char* label) {
    print_indent(depth);
    printf("├── %s:\n", label);
}

static void print_token_wdepth(const char* source,const Token* token, int depth) {
    if (!token)
        return;

    print_indent(depth);

    printf("Token: %s Content: %.*s Offset: %zu Length: %zu\n",
           token_type_name(token->type),
           (int)token->length,
           source + token->offset,
           token->offset,
           token->length);
}

void print_node(const Parser* parser, const ASTNode* root, int depth) {
    if (root == NULL)
        return;

    print_indent(depth);
    printf("├── %s\n", AST_Node_name(root->type));

    switch (root->type) {

        case AST_MODULE:
        case AST_SCOPE: {
            print_child_label(depth + 1, "Nodes");

            for (int i = 0; i < root->data.ModuleNode.nodes.count; i++) {
                print_node(parser,
                           root->data.ModuleNode.nodes.nodes[i],
                           depth + 2);
            }
            break;
        }

        case AST_FUNCTION: {
            print_child_label(depth + 1, "Identifier");
            print_token_wdepth(parser->lexer->source,
                        root->data.FunctionNode.identifier,
                        depth + 2);

            print_child_label(depth + 1, "Return Type");
            print_token_wdepth(parser->lexer->source,
                        root->data.FunctionNode.returntype,
                        depth + 2);

            print_child_label(depth + 1, "Parameters");
            print_node(parser,
                       root->data.FunctionNode.parameters,
                       depth + 2);

            print_child_label(depth + 1, "Body");
            print_node(parser,
                       root->data.FunctionNode.body,
                       depth + 2);
            break;
        }

        case AST_IDENTIFIER: {
            if (root->data.IdentifierNode.identifier) {
                print_child_label(depth + 1, "Identifier");
                print_token_wdepth(parser->lexer->source,
                            root->data.IdentifierNode.identifier,
                            depth + 2);
            }
            break;
        }

        case AST_DECLARATION: {
            if (root->data.DeclarationNode.identifier) {
                print_child_label(depth + 1, "Identifier");
                print_token_wdepth(parser->lexer->source,
                            root->data.DeclarationNode.identifier,
                            depth + 2);
            }

            if (root->data.DeclarationNode.type) {
                print_child_label(depth + 1, "Type");
                print_token_wdepth(parser->lexer->source,
                            root->data.DeclarationNode.type,
                            depth + 2);
            }

            if (root->data.DeclarationNode.initializer) {
                print_child_label(depth + 1, "Initializer");
                print_node(parser,
                           root->data.DeclarationNode.initializer,
                           depth + 2);
            }
            break;
        }

        case AST_UNARY_OPERATOR: {
            if (root->data.UnaryOperatorNode.operator) {
                print_child_label(depth + 1, "Operator");
                print_token_wdepth(parser->lexer->source,
                            root->data.UnaryOperatorNode.operator,
                            depth + 2);
            }

            print_child_label(depth + 1, "Operand");
            print_node(parser,
                       root->data.UnaryOperatorNode.operand,
                       depth + 2);
            break;
        }

        case AST_BINARY_OPERATOR: {
            if (root->data.BinaryOperatorNode.operator) {
                print_child_label(depth + 1, "Operator");
                print_token_wdepth(parser->lexer->source,
                            root->data.BinaryOperatorNode.operator,
                            depth + 2);
            }

            print_child_label(depth + 1, "Left");
            print_node(parser,
                       root->data.BinaryOperatorNode.left,
                       depth + 2);

            print_child_label(depth + 1, "Right");
            print_node(parser,
                       root->data.BinaryOperatorNode.right,
                       depth + 2);
            break;
        }

        case AST_EXPRESSION: {
            print_child_label(depth + 1, "Expression");
            print_node(parser,
                       root->data.ExpressionNode.node,
                       depth + 2);
            break;
        }

        case AST_IFELSELADDER: {
            print_child_label(depth + 1, "IfElse");
            // Add IfElseNode members here.
            break;
        }

        case AST_WHILE: {
            print_child_label(depth + 1, "Condition");
            print_node(parser,
                       root->data.WhileNode.condition,
                       depth + 2);

            print_child_label(depth + 1, "Body");
            print_node(parser,
                       root->data.WhileNode.body,
                       depth + 2);
            break;
        }

        case AST_LITERAL: {
            print_child_label(depth + 1, "Literal");
            print_token_wdepth(parser->lexer->source,
                        root->data.LiteralNode.literal,
                        depth + 2);
            break;
        }

        default:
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

	if(!temp) 
		return PARSE_UNEXPECTED_EOF;
	if (temp->type != type)
	  	return PARSE_UNEXPECTED_TOKEN;

	*token = parser_advance(parser);
	return PARSE_OK;
}

ParserError parser_consume(Parser* parser, TokenType type) {
	Token* token = parser_peek(parser, 0);

	if(!token)
	 	return PARSE_UNEXPECTED_EOF;
	if(token->type != type) 
		return PARSE_UNEXPECTED_TOKEN;
	
	parser_delete_front(parser);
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

ParserDiagnostic make_ParserDiagnostic( ParserError error_type, Token* token, const char* message) {
	return (ParserDiagnostic) {
        .code = error_type,
        .token = token,
        .message = message
    };
}

ParserDiagnostic parse_function(Parser* parser, Token* return_type, Token* identifier, ASTNode** node) {
	// function starts with LPara ( i.e. start with the parameters identifier and return type is passed in arguments
	Token* token = NULL;
	ParserError error;
	error = parser_expect(parser, TOKEN_LPAREN, &token);
	if(error != PARSE_OK) {
		return make_ParserDiagnostic(error, make_token(0, "("), "LPara ( Not found");
	}
	return (ParserDiagnostic) {
        .code = PARSE_OK,
        .token = NULL,
        .message = NULL
    };
}



ParserDiagnostic parse_declaration(Parser* parser, ASTNode**  node) {

	Token* token = NULL;
	while((token = parser_peek(parser,0)) && token) {
		if(!isDataType(token->type)) {
			return make_ParserDiagnostic(PARSE_UNEXPECTED_TOKEN, token, "Unexpected token found");
		}

		Token* type = parser_advance(parser);
		ParserError result = parser_expect(parser, TOKEN_IDENTIFIER, &token);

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
			return make_ParserDiagnostic(PARSE_UNEXPECTED_EOF, token, "Unexpectedly file ended");
		}	
		
		if(token->type == TOKEN_LPAREN) {
			return parse_function(parser, type, identifier, node);
		}

		if(token->type == TOKEN_SEMICOLON) {
			parser_delete_front(parser);
			ASTNode* declaration = NEW(ASTNode);
			declaration->type = AST_DECLARATION;
			declaration->data.DeclarationNode.identifier = identifier;
			declaration->data.DeclarationNode.initializer = NULL;
			declaration->data.DeclarationNode.type = type;
			*node = declaration;
			return make_ParserDiagnostic(PARSE_OK, NULL, NULL);
		}
		if(token->type == TOKEN_ASSIGN) {
			parser_delete_front(parser);
			ASTNode* declaration = NEW(ASTNode);
			declaration->type = AST_DECLARATION;
			declaration->data.DeclarationNode.identifier = identifier;
			ASTNode** initializer = &declaration->data.DeclarationNode.initializer;
			ParserDiagnostic result = parse_expression(parser, 0, initializer);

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

ParserDiagnostic parse_primary(Parser* parser, ASTNode** node) {
	ASTNode* left = NULL;
	Token* token = parser_peek(parser, 0);		

	if(isLiteral(token->type)){
		left = NEW(ASTNode);
		left->type = AST_LITERAL;
		left->data.LiteralNode.literal = parser_advance(parser);	
	}
	else if(token->type == TOKEN_IDENTIFIER) {
		left = NEW(ASTNode);
		left->type = AST_IDENTIFIER;
		left->data.IdentifierNode.identifier = parser_advance(parser);
	} 
	else if(token->type == TOKEN_LPAREN) {
		parser_delete_front(parser);

		ParserDiagnostic diagnostic = parse_expression(parser, 0, &left);
		if(diagnostic.code != PARSE_OK){
			return diagnostic;
		}

		ParserError error = parser_consume(parser, TOKEN_RPAREN);
		if(error != PARSE_OK) {
			return make_ParserDiagnostic(error, make_token(0, ")"), "Left paranthesis not closed");
		}
	}
	else if(isUnaryOperator(token->type)) {
		left = NEW(ASTNode);
		left->type = AST_UNARY_OPERATOR;
		left->data.UnaryOperatorNode.operator = parser_advance(parser);
		ASTNode** operand = &left->data.UnaryOperatorNode.operand;

		ParserDiagnostic diagnostic = parse_expression(parser, UNARY_PRECEDENCE , operand);
		if(diagnostic.code != PARSE_OK){
			return diagnostic;
		}
	}
	else if(!token) {
		return make_ParserDiagnostic(PARSE_UNEXPECTED_EOF, NULL, "Expression not found");
	}
	else {
		return make_ParserDiagnostic(PARSE_UNEXPECTED_TOKEN, token, "Unexpected token found while parsing Expression");
	}

	*node = left;
	return make_ParserDiagnostic(PARSE_OK, NULL, NULL);
}

ParserDiagnostic parse_expression(Parser* parser, int min_precedence, ASTNode** node) {	
	ASTNode* left = NULL;
	ParserDiagnostic diagnostic = parse_primary(parser, &left);

	if(diagnostic.code != PARSE_OK) 
		return diagnostic;

	while(1)
	{
		Token* token = parser_peek(parser, 0);	
		if(!token) {
			return make_ParserDiagnostic(PARSE_UNEXPECTED_EOF, NULL, NULL);
		}
		if(token->type == TOKEN_RPAREN) {
			break;
		}
		if(token->type == TOKEN_SEMICOLON) {
			break;
		}
		if(!isBinaryOperator(token->type)) {
			return make_ParserDiagnostic(PARSE_UNEXPECTED_TOKEN, token, "Unexpected token where binary operator was expected");
		}	
		if(get_precedence(token->type) < min_precedence) {
			break;
		}

		Token* operator = parser_advance(parser);
		ASTNode* right = NULL;
		
		diagnostic = parse_expression(parser, get_precedence(operator->type) + 1, &right);

		if(diagnostic.code != PARSE_OK) {
			return diagnostic;
		}

		ASTNode* temp = NEW(ASTNode);
		temp->type = AST_BINARY_OPERATOR;
		temp->data.BinaryOperatorNode.left = left;
		temp->data.BinaryOperatorNode.right = right;
		temp->data.BinaryOperatorNode.operator = operator;

		left = temp;
	}
	
	*node = left;
	return make_ParserDiagnostic(PARSE_OK, NULL, NULL );
}

void add_node(ASTNodeArray* nodearray, ASTNode* node) {
	
	if(nodearray->count == nodearray->capacity) {
		if(nodearray->capacity == 0) nodearray->capacity = 1; 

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
		if(token->type == TOKEN_SEMICOLON) {
			parser_delete_front(parser);
		}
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