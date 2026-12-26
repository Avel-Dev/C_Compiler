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
			print_child_label(depth + 1, "Nodes");

            for (int i = 0; i < root->data.ModuleNode.nodes.count; i++) {
                print_node(parser,
                           root->data.ModuleNode.nodes.nodes[i],
                           depth + 2);
            }
            break;
        case AST_COMPOUND_STATEMENT: {
            print_child_label(depth + 1, "Nodes");

            for (int i = 0; i < root->data.CompoundStmtNode.nodes.count; i++) {
                print_node(parser,
                           root->data.CompoundStmtNode.nodes.nodes[i],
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
            for (int i = 0; i < root->data.FunctionNode.parameters.count; i++) {
                print_node(parser,
                           root->data.FunctionNode.parameters.nodes[i],
                           depth + 2);
            }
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

        case AST_PREFIX_OPERATOR: {
            if (root->data.PrefixNode.operator) {
                print_child_label(depth + 1, "Operator");
                print_token_wdepth(parser->lexer->source,
                            root->data.PrefixNode.operator,
                            depth + 2);
            }

            print_child_label(depth + 1, "Operand");
            print_node(parser,
                       root->data.PrefixNode.operand,
                       depth + 2);
            break;
        }

		case AST_POSTFIX_OPERATOR: {
            if (root->data.PostfixNode.operator) {
                print_child_label(depth + 1, "Operator");
                print_token_wdepth(parser->lexer->source,
                            root->data.PostfixNode.operator,
                            depth + 2);
            }

            print_child_label(depth + 1, "Operand");
            print_node(parser,
                       root->data.PostfixNode.operand,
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

        case AST_EXPRESSION_STATEMENT: {
            print_child_label(depth + 1, "Expression");
            print_node(parser,
                       root->data.ExpressionNode.node,
                       depth + 2);
            break;
        }

        case AST_IF: {
            print_child_label(depth + 1, "IF");
			print_child_label(depth + 2, "Condition");
			print_node(parser, root->data.IfElseNode.condition, depth + 3);	
			print_child_label(depth + 2, "Body");
			print_node(parser, root->data.IfElseNode.body, depth + 3);	
			root = root->data.IfElseNode.elsebody;
			while(root){
				if(root->type == AST_IF && root->data.IfElseNode.condition) {
					print_child_label(depth+1, "ELSE IF");
					print_child_label(depth+2, "Condition");
					print_node(parser, root->data.IfElseNode.condition, depth + 3);
					print_child_label(depth+2, "Body");
					if(root->data.IfElseNode.body) {
						print_node(parser, root->data.IfElseNode.body, depth + 3);	
					}
				}
				else if ( root->type == AST_COMPOUND_STATEMENT ){
					print_child_label(depth+1, "ELSE");
					print_child_label(depth+2, "Body");
					print_node(parser, root, depth + 3);		
					break;
				}

				root = root->data.IfElseNode.elsebody;
			}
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

		case AST_STRUCT_ACCESS: {
			print_child_label(depth + 1, "Struct");
			print_token_wdepth(parser->lexer->source,
						root->data.StructAccessNode.operator,
						depth + 2);
			print_token_wdepth(parser->lexer->source,
						root->data.StructAccessNode.left,
						depth + 2);
			print_token_wdepth(parser->lexer->source,
						root->data.StructAccessNode.accessed_id,
						depth + 2);
			break;	
		}

		case AST_FUNCTION_CALL: {
			print_child_label(depth + 1, "Function call");
			print_node(parser->lexer->source,
						root->data.FunctionCall.identifier,
						depth + 2);
			print_node(parser->lexer->source,
						root->data.FunctionCall.arguments,
						depth + 2);	
		}
        default:
            break;
    }
}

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

Precedence get_precedence(TokenType type) {
    switch(type) {
        case TOKEN_COMMA:
            return PREC_COMMA;

        case TOKEN_ASSIGN:
        case TOKEN_ADD_ASSIGN:
        case TOKEN_SUB_ASSIGN:
        case TOKEN_MUL_ASSIGN:
        case TOKEN_SLASH_ASSIGN:
        case TOKEN_MOD_ASSIGN:
        case TOKEN_AND_ASSIGN:
        case TOKEN_OR_ASSIGN:
        case TOKEN_XOR_ASSIGN:
        case TOKEN_LSHIFT_ASSIGN:
        case TOKEN_RSHIFT_ASSIGN:
            return PREC_ASSIGNMENT;

        case TOKEN_OR:
            return PREC_LOGICAL_OR;

        case TOKEN_AND:
            return PREC_LOGICAL_AND;

        case TOKEN_BIT_OR:
            return PREC_BITWISE_OR;

        case TOKEN_BIT_XOR:
            return PREC_BITWISE_XOR;

        case TOKEN_BIT_AND:
            return PREC_BITWISE_AND;

        case TOKEN_EQUALS:
        case TOKEN_NOT_EQUALS:
            return PREC_EQUALITY;

        case TOKEN_LESS_THAN:
        case TOKEN_MORE_THAN:
        case TOKEN_LESS_EQUALS:
        case TOKEN_MORE_EQUALS:
            return PREC_RELATIONAL;

        case TOKEN_BIT_LSHIFT:
        case TOKEN_BIT_RSHIFT:
            return PREC_SHIFT;

        case TOKEN_ADD:
        case TOKEN_SUB:
            return PREC_ADDITIVE;

        case TOKEN_STAR:
        case TOKEN_SLASH:
        case TOKEN_MOD:
            return PREC_MULTIPLICATIVE;

        default:
            return PREC_NONE;
    }
}

int get_next_min_precedence(TokenType type) {
    int precedence = get_precedence(type);

    switch(type) {
        // Right-associative operators
        case TOKEN_ASSIGN:
        case TOKEN_ADD_ASSIGN:
        case TOKEN_SUB_ASSIGN:
        case TOKEN_MUL_ASSIGN:
        case TOKEN_SLASH_ASSIGN:
        case TOKEN_MOD_ASSIGN:
        case TOKEN_AND_ASSIGN:
        case TOKEN_OR_ASSIGN:
        case TOKEN_XOR_ASSIGN:
        case TOKEN_LSHIFT_ASSIGN:
        case TOKEN_RSHIFT_ASSIGN:
            return precedence;

        // Left-associative operators
        default:
            return precedence + 1;
    }
}

char* AST_Node_name(ASTNodeType type) {
	switch (type) {
	case AST_WHILE:
		return "AST_WHILE";
	case AST_MODULE:
		return "AST_MODULE"; 
	case AST_COMPOUND_STATEMENT:
		return "AST_COMPOUND_STATEMENT";
	case AST_FUNCTION:
		return "AST_FUNCTION";
	case AST_PREFIX_OPERATOR:
		return "AST_PREFIX_OPERATOR";
	case AST_POSTFIX_OPERATOR:
		return "AST_POSTFIX_OPERATOR";
	case AST_LITERAL:
		return "AST_LITERAL";
	case AST_DECLARATION:
		return "AST_DECLARATION";
	case AST_BINARY_OPERATOR:
		return "AST_BINARY_OPERATOR";
	case AST_EXPRESSION_STATEMENT:
		return "AST_EXPRESSION_STATEMENT";
	case AST_IF:
		return "AST_IF";
	}

	return "NOT VALID TYPE";
}

ParserDiagnostic parser_init(Parser* parser, Lexer* lexer) {
	parser->lexer = lexer;
	parser->buffer_size = 3;
	parser->buffer = malloc(parser->buffer_size * sizeof(Token*));
	if(!parser->buffer) {
		return make_ParserDiagnostic(PARSE_OUT_OF_MEMORY, NULL, "We out of memory buddy");
	}
	parser->next = 0;
	for (int i = 0; i< parser->buffer_size;i++) {
		parser->buffer[i] = lexer_next(lexer);
	}
}

ParserDiagnostic parser_expect(Parser* parser, TokenType type, Token** token){
	Token* temp = parser_peek(parser, 0);

	if(!temp) 
		return make_ParserDiagnostic(PARSE_UNEXPECTED_EOF, NULL, "file ended while trying to get a token");
	if (temp->type != type)
	  	return make_ParserDiagnostic(PARSE_UNEXPECTED_TOKEN, token, "found unexpected token where another token type was expected");

	*token = parser_advance(parser);
	return make_ParserDiagnostic(PARSE_OK, NULL, NULL);
}

ParserDiagnostic parser_consume(Parser* parser, TokenType type) {
	Token* token = parser_peek(parser, 0);

	char output_string[256];
	if(!token)
	{
		snprintf(output_string, sizeof(output_string),
         "File ended where %s was expected",
         token_type_name(type));

	 	return make_ParserDiagnostic(PARSE_UNEXPECTED_EOF, NULL,  output_string);	
	}
	if(token->type != type) 
	{
		snprintf(output_string, sizeof(output_string),
         "Unexpected token where %s was expected",
         token_type_name(type));

	 	return make_ParserDiagnostic(PARSE_UNEXPECTED_TOKEN, token,  output_string);	
	}
	
	parser_delete_front(parser);
	return make_ParserDiagnostic(PARSE_OK, NULL, NULL);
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

ParserDiagnostic parse_statement(Parser* parser, ASTNode** node) {
	Token* token = parser_peek(parser, 0);
	if(!token) {
		return make_ParserDiagnostic(PARSE_UNEXPECTED_EOF, NULL, "Yo file ended check why");
	}
	if(isDataType(token->type)) {
		return parse_declaration(parser, node, IS_INSIDE_FUNCTION);
	}
	if(token->type == TOKEN_IF) {
		return parse_if(parser, node);
	}
	if(token->type == TOKEN_WHILE) {
		return parse_while(parser, node);
	}
	if(token->type == TOKEN_FOR) {
		return parse_for(parser, node);
	}
	if(token->type == TOKEN_SEMICOLON) {
		parser_delete_front(parser);
		ASTNode* empty = NEW(ASTNode);
		empty->type = AST_EMPTY;
		*node = empty;
		
		return make_ParserDiagnostic(PARSE_OK, NULL, NULL);
	}
	if(token->type == TOKEN_LBRACE) {
		return parse_compound_statment(parser, node);
	}

	return parse_expression_statement(parser, node);
}

ParserDiagnostic parse_expression_statement( Parser* parser, ASTNode** node) {
    Token* token = parser_peek(parser, 0);

    if (!token) {
		return make_ParserDiagnostic(PARSE_UNEXPECTED_EOF, NULL, "No character found where a token was expected");
	}

	if(token->type == TOKEN_SEMICOLON) {
		parser_delete_front(parser);

        ASTNode* stmt = NEW(ASTNode);
        stmt->type = AST_EMPTY;

        *node = stmt;

        return make_ParserDiagnostic(PARSE_OK, NULL, NULL);
    }

    ASTNode* expression = NULL;
    ParserDiagnostic diagnostic =
        parse_expression(parser, 0, &expression);

    if (diagnostic.code != PARSE_OK) return diagnostic;

    diagnostic = parser_consume(parser, TOKEN_SEMICOLON);
	if(diagnostic.code != PARSE_OK) return diagnostic;

    ASTNode* stmt = NEW(ASTNode);
    stmt->type = AST_EXPRESSION_STATEMENT;
    stmt->data.ExpressionStatementNode.expression = expression;

    *node = stmt;

    return make_ParserDiagnostic(PARSE_OK, NULL, NULL);
}

ParserDiagnostic parse_parameter(Parser* parser, ASTNodeArray* p_parameters) {
	// function starts with LPara ( i.e. start with the parameters identifier and return type is passed in arguments
	ParserDiagnostic diagnostic;
	diagnostic = parser_consume(parser, TOKEN_LPAREN);
	if(diagnostic.code != PARSE_OK) return diagnostic;

	ASTNodeArray parameters = {0};

	while(1) {
		Token* token = parser_peek(parser, 0);
		if(!token) {
			return make_ParserDiagnostic(PARSE_UNEXPECTED_EOF, token, "Unexpectedly file ended");
		} 
		else if(token->type == TOKEN_RPAREN) {
			parser_delete_front(parser);
			break;
		}
		else if(token->type == TOKEN_COMMA) {
			parser_delete_front(parser);
			continue;
		}
		else if(!isDataType(token->type)) {
			return make_ParserDiagnostic(PARSE_UNEXPECTED_TOKEN, token, "Parameter data type not specified");
		}
		
		Token* type = parser_advance(parser);
		
		diagnostic = parser_expect(parser, TOKEN_IDENTIFIER, &token);
		if(diagnostic.code != PARSE_OK) {
			return diagnostic;
		}

		Token* id = token;
		ASTNode* parameter = NEW(ASTNode);
		parameter->type = AST_DECLARATION;
		parameter->data.DeclarationNode.identifier = id;
		parameter->data.DeclarationNode.type = type;
		parameter->data.DeclarationNode.initializer = NULL;	
		
		diagnostic = add_node(&parameters, parameter);
		if(diagnostic.code != PARSE_OK) {
			return diagnostic;
		}
	}

	*p_parameters = parameters;
	return make_ParserDiagnostic(PARSE_OK, NULL, NULL);
}

ParserDiagnostic parse_if(Parser* parser, ASTNode** node) {
	ParserDiagnostic diagnostic = parser_consume(parser, TOKEN_IF);
	if(diagnostic.code != PARSE_OK) {
		return diagnostic;
	}

	ASTNode* ifnode = NEW(ASTNode);
	ifnode->type = AST_IF;
	ifnode->data.IfElseNode.elsebody = NULL;
	ifnode->data.IfElseNode.condition = NULL;
	ifnode->data.IfElseNode.body = NULL;

	diagnostic = parser_consume(parser, TOKEN_LPAREN);
	if( diagnostic.code != PARSE_OK) return diagnostic;

	diagnostic = parse_expression(parser, 0, &ifnode->data.IfElseNode.condition);	
	if(diagnostic.code != PARSE_OK) return diagnostic;	

	diagnostic = parser_consume(parser, TOKEN_RPAREN);	
	if(diagnostic.code != PARSE_OK) return diagnostic;	
	
	diagnostic = parse_statement(parser, &ifnode->data.IfElseNode.body);
	if(diagnostic.code != PARSE_OK) return diagnostic;

	Token* token = parser_peek(parser, 0);

	if(token && token->type == TOKEN_ELSE) {
		parser_delete_front(parser);
		if((token = parser_peek(parser, 0)) && token->type == TOKEN_IF) {
			diagnostic = parse_if(parser,&ifnode->data.IfElseNode.elsebody);
			if(diagnostic.code != PARSE_OK) return diagnostic;
		}
		else {
			diagnostic = parse_statement(parser, &ifnode->data.IfElseNode.elsebody);
			if(diagnostic.code != PARSE_OK) return diagnostic;
		}
	}

	*node = ifnode;
	return make_ParserDiagnostic(PARSE_OK, NULL, NULL);
}

ParserDiagnostic parse_while(Parser* parser, ASTNode** node) {
	ParserDiagnostic diagnostic = parser_consume(parser, TOKEN_WHILE);
	if(diagnostic.code != PARSE_OK) return diagnostic;	

	ASTNode* whilenode = NEW(ASTNode);
	whilenode->type = AST_WHILE;
	whilenode->data.WhileNode.body = NULL;
	whilenode->data.WhileNode.condition = NULL;

	diagnostic = parser_consume(parser, TOKEN_LPAREN);
	if(diagnostic.code != PARSE_OK) return diagnostic;

	diagnostic = parse_expression(parser, 0, &whilenode->data.WhileNode.condition);	
	if(diagnostic.code != PARSE_OK) return diagnostic;	

	diagnostic = parser_consume(parser, TOKEN_RPAREN);
	if(diagnostic.code != PARSE_OK) return diagnostic;

	diagnostic = parse_statement(parser, &whilenode->data.WhileNode.body);
	if(diagnostic.code != PARSE_OK) return diagnostic;	

	*node = whilenode;
	return make_ParserDiagnostic(PARSE_OK, NULL, NULL);
}

ParserDiagnostic parse_for(Parser* parser, ASTNode** node) {
	return make_ParserDiagnostic(PARSE_UNEXPECTED_TOKEN, make_token(0, "for"), "For loop not implemented yet sorry (+_+)");
}

ParserDiagnostic parse_compound_statment(Parser* parser, ASTNode** node) {	

	ParserDiagnostic diagnostic = parser_consume(parser, TOKEN_LBRACE);
	if(diagnostic.code != PARSE_OK) return diagnostic;

	ASTNode* comp_stmt = NEW(ASTNode);
	comp_stmt->type = AST_COMPOUND_STATEMENT;
	while(1) {
		Token* token = parser_peek(parser, 0);
		if(!token) {
			return make_ParserDiagnostic(PARSE_UNEXPECTED_EOF, NULL, "Unexpected token found");
		}
		if(token->type == TOKEN_SEMICOLON) {
			parser_delete_front(parser);
			continue;
		}	
		if(token->type == TOKEN_RBRACE) {
			parser_delete_front(parser);
			break;
		}

		ASTNode* stmt = NULL;
		ParserDiagnostic diagnostic = parse_statement(parser, &stmt);

		if(diagnostic.code != PARSE_OK) {
			return diagnostic;
		}

		diagnostic = add_node(&comp_stmt->data.CompoundStmtNode.nodes, stmt);
		if(diagnostic.code != PARSE_OK) {
			return diagnostic;
		}
	}

	*node = comp_stmt;

	return make_ParserDiagnostic(PARSE_OK, NULL, NULL); 
}

ParserDiagnostic parse_function(Parser* parser, Token* return_type, Token* identifier, ASTNode** node, int is_inside_function) {
	ASTNode* function = NEW(ASTNode);
	function->type = AST_FUNCTION;
	function->data.FunctionNode.identifier = identifier;
	function->data.FunctionNode.returntype = return_type;

	ParserDiagnostic diagnostic = parse_parameter(parser, &function->data.FunctionNode.parameters);
	if(diagnostic.code != PARSE_OK) return diagnostic;	

	//to parse functin declarations inside function
	if(is_inside_function) {
		*node = function;
		return parser_consume(parser, TOKEN_SEMICOLON);
	}

	Token* token = parser_peek(parser, 0);
	if(!token) {
		return make_ParserDiagnostic(PARSE_UNEXPECTED_EOF, NULL, "File ended while parsing function");
	}
	if(token->type == TOKEN_SEMICOLON) {
		parser_delete_front(parser); 
		*node = function;
		return make_ParserDiagnostic(PARSE_OK, NULL, NULL); 
	}

	diagnostic = parse_compound_statment(parser, &function->data.FunctionNode.body);
	if(diagnostic.code != PARSE_OK)	return diagnostic;
	
	*node = function;
	return make_ParserDiagnostic(PARSE_OK, NULL, NULL); 
}

ParserDiagnostic parse_declaration(Parser* parser, ASTNode** node, int is_inside_function) {

	Token* token = parser_peek(parser, 0);

	if(!token) {
		return make_ParserDiagnostic(PARSE_UNEXPECTED_EOF, NULL, "Unexpected File ended where datatype of declaration was expected");
	}

	if(!isDataType(token->type)) {
		return make_ParserDiagnostic(PARSE_UNEXPECTED_TOKEN, token, "Unexpected token where datatype of declaration was expected");
	}

	Token* type = parser_advance(parser);
	ParserDiagnostic diagnostic = parser_expect(parser, TOKEN_IDENTIFIER, &token);
	if(diagnostic.code != PARSE_OK) return diagnostic;

	Token* identifier = token;

	token = parser_peek(parser, 0);
	if(!token) {	
		return make_ParserDiagnostic(PARSE_UNEXPECTED_EOF, token, "Unexpectedly file ended");
	}	
	
	if(token->type == TOKEN_LPAREN) {
		return parse_function(parser, type, identifier, node, is_inside_function);
	}
	else if(token->type == TOKEN_SEMICOLON) {
		parser_delete_front(parser);
		ASTNode* declaration = NEW(ASTNode);
		declaration->type = AST_DECLARATION;
		declaration->data.DeclarationNode.identifier = identifier;
		declaration->data.DeclarationNode.initializer = NULL;
		declaration->data.DeclarationNode.type = type;
		*node = declaration;
		return make_ParserDiagnostic(PARSE_OK, NULL, NULL);
	}
	else if(token->type == TOKEN_ASSIGN) {
		parser_delete_front(parser);
		ASTNode* declaration = NEW(ASTNode);
		declaration->type = AST_DECLARATION;
		declaration->data.DeclarationNode.identifier = identifier;
		ASTNode** initializer = &declaration->data.DeclarationNode.initializer;
		ParserDiagnostic diagnostic = parse_expression(parser, 0, initializer);

		if(diagnostic.code != PARSE_OK) {
			return diagnostic;
		}

		diagnostic = parser_consume(parser, TOKEN_SEMICOLON);
		if(diagnostic.code != PARSE_OK) return diagnostic;

		declaration->data.DeclarationNode.type = type;
		*node = declaration;
		
		return make_ParserDiagnostic(PARSE_OK, NULL, NULL);
	} 

	return make_ParserDiagnostic(PARSE_UNEXPECTED_TOKEN, token, "Unexpected token found" );
}

ParserDiagnostic parse_prefix_operator_expression(Parser* parser, ASTNode** node) {
	Token* token = parser_peek(parser, 0);
	if(!token) {
		return make_ParserDiagnostic(PARSE_UNEXPECTED_EOF, NULL, "File ended will parsing unary expression");
	}	
	
	if(!isUnaryOperator(token->type)) {
		return make_ParserDiagnostic(PARSE_UNEXPECTED_TOKEN, token, "Unexpected token found while looking for a Unary Operator");
	}

	ASTNode* unary_operator = NEW(ASTNode);
	unary_operator->type = AST_PREFIX_OPERATOR;
	unary_operator->data.PrefixNode.operator = parser_advance(parser);

	token = parser_peek(parser, 0);
	if(!token) {
		return make_ParserDiagnostic(PARSE_UNEXPECTED_EOF, NULL, "File ended where a Token next to unary operator was expected");
	}
	
	if(isUnaryOperator(token->type)) {
		ParserDiagnostic diagnostic = parse_prefix_operator_expression(parser,
			&unary_operator->data.PrefixNode.operand);	
		if(diagnostic.code != PARSE_OK) return diagnostic;
	}
	else if(token->type == TOKEN_LPAREN) {
		parser_delete_front(parser);
		ParserDiagnostic diagnostic = parse_expression(parser, 0, 
			&unary_operator->data.PrefixNode.operand);	
		if(diagnostic.code != PARSE_OK) return diagnostic;

		diagnostic = parser_consume(parser, TOKEN_RPAREN);
		if(diagnostic.code != PARSE_OK) return diagnostic;	
	}
	else if(isLiteral(token->type)) {
		ParserDiagnostic diagnostic = parse_literal(parser, &unary_operator->data.PrefixNode.operand);
		if(diagnostic.code != PARSE_OK) return diagnostic;
	}
	else if(token->type == TOKEN_IDENTIFIER) {
		ParserDiagnostic diagnostic = parse_identifier(parser, &unary_operator->data.PrefixNode.operand);
		if(diagnostic.code != PARSE_OK) return diagnostic;
	} else {
		return make_ParserDiagnostic(PARSE_UNEXPECTED_TOKEN, token , "Unexpected token next to unary operator");
	}

	*node = unary_operator;
	return make_ParserDiagnostic(PARSE_OK, NULL, NULL);
}

ParserDiagnostic parse_literal(Parser* parser, ASTNode** node) {
	Token* token = parser_peek(parser, 0);
	if(!token) {
		return make_ParserDiagnostic(PARSE_UNEXPECTED_EOF, NULL, "File ended where a literal was expected");
	}
	if(!isLiteral(token->type)) {
		return make_ParserDiagnostic(PARSE_UNEXPECTED_TOKEN, token, "Expected a literal but non found");
	}

	ASTNode* literal = NEW(ASTNode);
	literal->type = AST_LITERAL;
	literal->data.LiteralNode.literal = parser_advance(parser);
	*node = literal;

	return make_ParserDiagnostic(PARSE_OK, NULL, NULL);
}

ParserDiagnostic parse_identifier(Parser* parser, ASTNode** node) {
	Token* token = parser_peek(parser, 0);
	if(!token) {
		return make_ParserDiagnostic(PARSE_UNEXPECTED_EOF, NULL, "File ended where a literal was expected");
	}
	if(token->type != TOKEN_IDENTIFIER) {
		return make_ParserDiagnostic(PARSE_UNEXPECTED_TOKEN, token, "Expected a Identifier but non found");
	}

	ASTNode* identifier = NEW(ASTNode);
	identifier->type = AST_IDENTIFIER;
	identifier->data.IdentifierNode.identifier = parser_advance(parser);
	*node = identifier;

	return make_ParserDiagnostic(PARSE_OK, NULL, NULL);
}

ParserDiagnostic parse_prefix(Parser* parser, ASTNode** node) {
	Token* token = parser_peek(parser, 0);		
	if(!token) {
		return make_ParserDiagnostic(PARSE_UNEXPECTED_EOF, NULL, "File ended will parsing expression");
	}
	if(isLiteral(token->type)){
		return parse_literal(parser, node);
	}
	else if(token->type == TOKEN_IDENTIFIER) {
		return parse_identifier(parser, node);
	} 
	else if(token->type == TOKEN_LPAREN) {
		parser_delete_front(parser);
		ASTNode* left = NEW(ASTNode);
		ParserDiagnostic diagnostic = parse_expression(parser, 0, &left);
		if(diagnostic.code != PARSE_OK) return diagnostic;		

		diagnostic = parser_consume(parser, TOKEN_RPAREN);
		if(diagnostic.code != PARSE_OK) return diagnostic;

		*node = left;
		return make_ParserDiagnostic(PARSE_OK, NULL, NULL);
	}
	else if(token->type == TOKEN_RPAREN) {
		ASTNode* empty = NEW(ASTNode);
		empty->type = AST_EMPTY;
		*node = empty;
		return make_ParserDiagnostic(PARSE_OK, NULL, NULL);
	}
	else if(isUnaryOperator(token->type)) {
		return parse_prefix_operator_expression(parser, node);	
	} 	
	return make_ParserDiagnostic(PARSE_UNEXPECTED_TOKEN, token, "Unexpected token found while parsing Expression");
}

ParserDiagnostic parse_postfix_expression(Parser* parser,ASTNode* left, ASTNode** node) {
	Token* token = parser_peek(parser, 0);
	if(!token) {
		return make_ParserDiagnostic(PARSE_UNEXPECTED_EOF, NULL, "expected a postfix operator but file ended");
	}

	if(token->type == TOKEN_DOT || token->type == TOKEN_ARROW){
		ASTNode* struct_access = NEW(ASTNode);
		struct_access->type = AST_STRUCT_ACCESS;
		struct_access->data.StructAccessNode.operator = parser_advance(parser);
		struct_access->data.StructAccessNode.left = left;
		ParserDiagnostic diagonostic = parser_expect(parser, TOKEN_IDENTIFIER, 
			&struct_access->data.StructAccessNode.accessed_id);
		if(diagonostic.code != PARSE_OK) return diagonostic;

		*node = struct_access;
		return make_ParserDiagnostic(PARSE_OK, NULL, NULL);
	}

	if(token->type == TOKEN_LBRACKET) {
		parser_delete_front(parser);
		ASTNode* function_call = NEW(ASTNode);
		function_call->type = AST_ARRAY_SUBSCRIPT;	
		function_call->data.ArraySubscript.identifier = left;
		ParserDiagnostic diagnostic = parse_expression(parser, 0, &function_call->data.ArraySubscript.expression);
		if(diagnostic.code != PARSE_OK) return diagnostic;

		diagnostic = parser_consume(parser, TOKEN_RBRACKET);
		if(diagnostic.code != PARSE_OK) return diagnostic;

		*node = function_call;
		return make_ParserDiagnostic(PARSE_OK, NULL, NULL);
	} 
	if(token->type == TOKEN_LPAREN) {
		parser_delete_front(parser);
		ASTNode* function_call = NEW(ASTNode);
		function_call->type = AST_FUNCTION_CALL;	
		function_call->data.FunctionCall.identifier = left;
		ParserDiagnostic diagnostic = parse_expression(parser, 0, &function_call->data.FunctionCall.arguments);
		if(diagnostic.code != PARSE_OK) return diagnostic;

		diagnostic = parser_consume(parser, TOKEN_RPAREN);
		if(diagnostic.code != PARSE_OK) return diagnostic;

		*node = function_call;
		return make_ParserDiagnostic(PARSE_OK, NULL, NULL);
	}
 
	if(token->type == TOKEN_INCREMENT || token->type == TOKEN_DECREMENT) {
		ASTNode* temp = NEW(ASTNode);
		temp->type = AST_POSTFIX_OPERATOR;
		temp->data.PostfixNode.operator = parser_advance(parser);
		temp->data.PostfixNode.operand = left;

		*node = temp;
		return make_ParserDiagnostic(PARSE_OK, NULL, NULL);
	}

	return make_ParserDiagnostic(PARSE_UNEXPECTED_TOKEN, token, "expected a postfix operator");
}

ParserDiagnostic parse_expression(Parser* parser, int min_precedence, ASTNode** node) {	
	ASTNode* left = NULL;
	ParserDiagnostic diagnostic = parse_prefix(parser, &left);

	if(diagnostic.code != PARSE_OK) return diagnostic;

	while(1)
	{
		Token* token = parser_peek(parser, 0);	
		if(!token) {
			return make_ParserDiagnostic(PARSE_UNEXPECTED_EOF, NULL, NULL);
		}
		if(token->type == TOKEN_RPAREN || token->type == TOKEN_SEMICOLON ) {
			break;
		}
		else if(isBinaryOperator(token->type)) {
			if(get_next_min_precedence(token->type) < min_precedence) {
				break;
			}

			ASTNode* temp = NEW(ASTNode);
			temp->type = AST_BINARY_OPERATOR;
			temp->data.BinaryOperatorNode.left = left;
			temp->data.BinaryOperatorNode.operator = parser_advance(parser);
			ParserDiagnostic diagnostic = parse_expression(parser, get_next_min_precedence(token), &temp->data.BinaryOperatorNode.right );

			if(diagnostic.code != PARSE_OK) return diagnostic;
			left = temp;
		}	
		else if(isAssignmentOperator(token->type)) {
			ASTNode* temp = NEW(ASTNode);
			temp->type = AST_BINARY_OPERATOR;
			if(!is_modifiable(left)) {
				return make_ParserDiagnostic(PARSE_UNEXPECTED_TOKEN, token, "Cannot assign to not modifiable left ");
			}
			temp->data.BinaryOperatorNode.operator = parser_advance(parser);
			temp->data.BinaryOperatorNode.left = left;

			diagnostic = parse_expression(parser,get_next_min_precedence(token), &temp->data.BinaryOperatorNode.right);
			if(diagnostic.code != PARSE_OK) return diagnostic;

			left = temp;
		}
		else if(isPostfixOperator(token->type)) {
			diagnostic = parse_postfix_expression(parser, left, &left);
			if(diagnostic.code != PARSE_OK) return diagnostic;
		}
		else {
			return make_ParserDiagnostic(PARSE_UNEXPECTED_TOKEN, token, "Unexpected token where binary operator was expected");
		}
	}
	
	*node = left;
	return make_ParserDiagnostic(PARSE_OK, NULL, NULL );
}

ParserDiagnostic add_node(ASTNodeArray* nodearray, ASTNode* node) {
	if(nodearray->capacity == 0) {
		nodearray->capacity = 2;
		nodearray->nodes = malloc(nodearray->capacity * sizeof(ASTNode*));
		if(!nodearray->nodes) {
			return make_ParserDiagnostic(PARSE_OUT_OF_MEMORY, NULL, "Parser out of memory");
		}
	} 
	else if(nodearray->count == nodearray->capacity) {
		nodearray->capacity = nodearray->capacity * 2;
		ASTNode** temp = realloc(nodearray->nodes, nodearray->capacity * sizeof(ASTNode*));
		if(!temp) {
			return make_ParserDiagnostic(PARSE_OUT_OF_MEMORY, NULL, "Parser out of memory");
		}
		nodearray->nodes = temp;
	}
	nodearray->nodes[nodearray->count] = node; 
	nodearray->count++;

	return make_ParserDiagnostic(PARSE_OK, NULL, NULL);
}

ParserDiagnostic parse_module(Parser* parser, ASTNode** root) {
	ASTNode* module = NEW(ASTNode);
	module->data.ModuleNode.nodes = (ASTNodeArray){NULL,0,0};
	module->type = AST_MODULE;

	Token* token = NULL;
	while((token = parser_peek(parser,0)) && token) {
		if(token->type == TOKEN_SEMICOLON) {
			parser_delete_front(parser);
			continue;
		}
		ASTNode* declaration = NULL;
		ParserDiagnostic diagnostic = parse_declaration(parser, &declaration, NOT_INSIDE_FUNCTION);

		if(diagnostic.code != PARSE_OK) {
			return diagnostic;
		}

		diagnostic = add_node(&module->data.ModuleNode.nodes, declaration);
		if(diagnostic.code != PARSE_OK) {
			return diagnostic;
		}
	}
	
	*root = module;
	return make_ParserDiagnostic(PARSE_OK, NULL, NULL );
}