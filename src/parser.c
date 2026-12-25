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
        case AST_SCOPE: {
            print_child_label(depth + 1, "Nodes");

            for (int i = 0; i < root->data.ScopeNode.nodes.count; i++) {
                print_node(parser,
                           root->data.ScopeNode.nodes.nodes[i],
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
				else if ( root->type == AST_SCOPE ){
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
	case AST_SCOPE:
		return "AST_SCOPE";
	case AST_FUNCTION:
		return "AST_FUNCTION";
	case AST_UNARY_OPERATOR:
		return "AST_UNARY_OPERATOR";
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

	return parse_expression_statement(parser, node);
}

ParserDiagnostic parse_expression_statement( Parser* parser, ASTNode** node) {
    Token* token = parser_peek(parser, 0);

    if (token && token->type == TOKEN_SEMICOLON) {
        parser_advance(parser);

        ASTNode* stmt = NEW(ASTNode);
        stmt->type = AST_EMPTY;

        *node = stmt;

        return make_ParserDiagnostic(PARSE_OK, NULL, NULL);
    }

    ASTNode* expression = NULL;
    ParserDiagnostic diagnostic =
        parse_expression(parser, 0, &expression);

    if (diagnostic.code != PARSE_OK) return diagnostic;

    ParserError error = parser_expect(parser, TOKEN_SEMICOLON, NULL);

    if (diagnostic.code != PARSE_OK) return diagnostic;

    ASTNode* stmt = NEW(ASTNode);
    stmt->type = AST_EXPRESSION_STATEMENT;
    stmt->data.ExpressionStatement.expression = expression;

    *node = stmt;

    return make_ParserDiagnostic(PARSE_OK, NULL, NULL);
}

ParserDiagnostic parse_parameter(Parser* parser, ASTNodeArray* p_parameters) {
	// function starts with LPara ( i.e. start with the parameters identifier and return type is passed in arguments
	ParserError error;
	error = parser_consume(parser, TOKEN_LPAREN);
	if(error != PARSE_OK) {
		return make_ParserDiagnostic(error, make_token(0, "("), "LPara ( Not found");
	}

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
		else if(!isDataType(token->type)){
			return make_ParserDiagnostic(PARSE_UNEXPECTED_TOKEN, token, "Parameter data type not specified");
		}
		
		Token* type = parser_advance(parser);
		
		error = parser_expect(parser, TOKEN_IDENTIFIER, &token);
		if(error != PARSE_OK) {
			return make_ParserDiagnostic(error, NULL, "parameter name required");
		}

		Token* id = token;
		ASTNode* parameter = NEW(ASTNode);
		parameter->type = AST_DECLARATION;
		parameter->data.DeclarationNode.identifier = id;
		parameter->data.DeclarationNode.type = type;
		parameter->data.DeclarationNode.initializer = NULL;	
		
		ParserError error = add_node(&parameters, parameter);
		if(error != PARSE_OK) {
			return make_ParserDiagnostic(error, NULL, "Input too large or the system is out of memory");
		}
	}

	*p_parameters = parameters;
	return make_ParserDiagnostic(PARSE_OK, NULL, NULL);
}

ParserDiagnostic parse_if(Parser* parser, ASTNode** node) {
	ParserError error = parser_consume(parser, TOKEN_IF);
	if(error != PARSE_OK) {
		return make_ParserDiagnostic(error, make_token(0, "if"), "expected a IF but not found one");
	}

	ASTNode* ifnode = NEW(ASTNode);
	ifnode->type = AST_IF;
	ifnode->data.IfElseNode.elsebody = NULL;
	ifnode->data.IfElseNode.condition = NULL;
	ifnode->data.IfElseNode.body = NULL;

	error = parser_consume(parser, TOKEN_LPAREN);
	if(error != PARSE_OK) {
		return make_ParserDiagnostic(error, make_token(0, "("), "expected a ( \"Opening paranthesis for condition\" but not found one");
	}

	ParserDiagnostic diagnostic = parse_expression(parser, 0, &ifnode->data.IfElseNode.condition);	
	if(diagnostic.code != PARSE_OK) return diagnostic;	

	error = parser_consume(parser, TOKEN_RPAREN);
	if(error != PARSE_OK) {
		return make_ParserDiagnostic(error, make_token(0, ")"), "expected a ) \"closing paranthesis for condition\" but not found one");
	}

	Token* token = parser_peek(parser, 0);
	if(!token) {
		return make_ParserDiagnostic(PARSE_UNEXPECTED_EOF, make_token(0, "{"), "LBrace { Not found file ended without a body for if block");
	}
	else if(token->type != TOKEN_LBRACE) {
		return make_ParserDiagnostic(PARSE_UNEXPECTED_TOKEN, token, "LBrace { Not found");
	}
	
	diagnostic = parse_scope(parser, &ifnode->data.IfElseNode.body);
	if(diagnostic.code != PARSE_OK) return diagnostic;
	
	if((token = parser_peek(parser, 0)) && token->type == TOKEN_ELSE) {
		parser_delete_front(parser);
		if((token = parser_peek(parser, 0)) && token->type == TOKEN_IF) {
			diagnostic = parse_if(parser,&ifnode->data.IfElseNode.elsebody);
			if(diagnostic.code != PARSE_OK) return diagnostic;
		}
		else {
			diagnostic = parse_scope(parser, &ifnode->data.IfElseNode.elsebody);
		}
	}

	*node = ifnode;
	return make_ParserDiagnostic(PARSE_OK, NULL, NULL);
}

ParserDiagnostic parse_while(Parser* parser, ASTNode** node) {
	ParserError error = parser_consume(parser, TOKEN_WHILE);
	if(error != PARSE_OK) {
		return make_ParserDiagnostic(error, make_token(0, "while"), "expected a while but not found one");
	}

	ASTNode* whilenode = NEW(ASTNode);
	whilenode->type = AST_WHILE;

	error = parser_consume(parser, TOKEN_LPAREN);
	if(error != PARSE_OK) {
		return make_ParserDiagnostic(error, make_token(0, "("), "expected a ( \"Opening paranthesis for condition\" but not found one");
	}

	ParserDiagnostic diagnostic = parse_expression(parser, 0, &whilenode->data.WhileNode.condition);	
	if(diagnostic.code != PARSE_OK) return diagnostic;	

	error = parser_consume(parser, TOKEN_RPAREN);
	if(error != PARSE_OK) {
		return make_ParserDiagnostic(error, make_token(0, ")"), "expected a ) \"closing paranthesis for condition\" but not found one");
	}

	Token* token = parser_peek(parser, 0);	
	if(!token) {
		return make_ParserDiagnostic(PARSE_UNEXPECTED_EOF, make_token(0, "{"), "LBrace { Not found file ended without a body for if block");
	}
	else if(token->type != TOKEN_LBRACE) {
		return make_ParserDiagnostic(PARSE_UNEXPECTED_TOKEN, token, "LBrace { Not found");
	}
	
	diagnostic = parse_scope(parser, &whilenode->data.WhileNode.body);
	if(diagnostic.code != PARSE_OK) return diagnostic;	

	*node = whilenode;
	return make_ParserDiagnostic(PARSE_OK, NULL, NULL);
}

ParserDiagnostic parse_for(Parser* parser, ASTNode** node) {
	return make_ParserDiagnostic(PARSE_UNEXPECTED_TOKEN, make_token(0, "for"), "For loop not implemented yet sorry (+_+)");
}

ParserDiagnostic parse_scope(Parser* parser, ASTNode** node) {	
	ParserError error;
	error = parser_consume(parser, TOKEN_LBRACE);
	if(error != PARSE_OK) {
		return make_ParserDiagnostic(error, make_token(0, "{"), "LBrace { Not found");
	}
	ASTNode* scope = NEW(ASTNode);
	scope->type = AST_SCOPE;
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

		ASTNode* node = NULL;
		ParserDiagnostic diagnostic;
		switch (token->type)
		{
		case TOKEN_IDENTIFIER:
			diagnostic = parse_declaration(parser, &node, IS_INSIDE_FUNCTION);
			break;
		case TOKEN_IF:
			diagnostic = parse_if(parser, &node);
			break;
		case TOKEN_WHILE:
			diagnostic = parse_while(parser, &node);
			break;
		case TOKEN_FOR:
			diagnostic = parse_for(parser, &node);
			break;
		default:
			if(isDataType(token->type)) {
				diagnostic = parse_declaration(parser, &node, IS_INSIDE_FUNCTION);
			}else {
				diagnostic = make_ParserDiagnostic(PARSE_UNEXPECTED_TOKEN, token, "what is this token IDK ");
			}
			break;
		}

		if(diagnostic.code != PARSE_OK) {
			return diagnostic;
		}

		add_node(&scope->data.ScopeNode.nodes, node);
	}

	*node = scope;

	return make_ParserDiagnostic(PARSE_OK, NULL, NULL); 
}

ParserDiagnostic parse_function(Parser* parser, Token* return_type, Token* identifier, ASTNode** node) {
	ASTNode* function = NEW(ASTNode);
	function->type = AST_FUNCTION;

	ParserDiagnostic diagnostic = parse_parameter(parser, &function->data.FunctionNode.parameters);
	if(diagnostic.code != PARSE_OK) {
		return diagnostic;
	}

	diagnostic = parse_scope(parser, &function->data.FunctionNode.body);
	if(diagnostic.code != PARSE_OK) {
		return diagnostic;
	}

	function->data.FunctionNode.identifier = identifier;
	function->data.FunctionNode.returntype = return_type;

	*node = function;

	return make_ParserDiagnostic(PARSE_OK, NULL, NULL); 
}

ParserDiagnostic parse_declaration(Parser* parser, ASTNode** node, int is_inside_function) {

	Token* token = parser_peek(parser, 0);

	if(!token) {
		return make_ParserDiagnostic(PARSE_UNEXPECTED_EOF, token, "Unexpectedly file ended");
	}

	Token* type = NULL;
	if(isDataType(token->type)) {
		type = parser_advance(parser);
	}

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
	token = parser_peek(parser, 0);

	if(!token) {	
		return make_ParserDiagnostic(PARSE_UNEXPECTED_EOF, token, "Unexpectedly file ended");
	}	
	
	if(token->type == TOKEN_LPAREN && !is_inside_function) {
		return parse_function(parser, type, identifier, node);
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
		ParserDiagnostic result = parse_expression(parser, 0, initializer);

		if(result.code != PARSE_OK) {
			return result;
		}

		declaration->data.DeclarationNode.type = type;
		*node = declaration;
		
		return make_ParserDiagnostic(PARSE_OK, NULL, NULL);
	} 

	return make_ParserDiagnostic(PARSE_UNEXPECTED_TOKEN, token, "Unexpected token found" );
}

ParserDiagnostic parse_unary_expression(Parser* parser, ASTNode** node) {
	Token* token = parser_peek(parser, 0);
	if(!token) {
		return make_ParserDiagnostic(PARSE_UNEXPECTED_EOF, NULL, "File ended will parsing unary expression");
	}	
	
	if(!isUnaryOperator(token->type)) {
		return make_ParserDiagnostic(PARSE_UNEXPECTED_TOKEN, token, "Unexpected token found while looking for a Unary Operator");
	}

	ASTNode* unary_operator = NEW(ASTNode);
	unary_operator->type = AST_UNARY_OPERATOR;
	unary_operator->data.UnaryOperatorNode.operator = parser_advance(parser);

	token = parser_peek(parser, 0);
	if(!token) {
		return make_ParserDiagnostic(PARSE_UNEXPECTED_EOF, NULL, "File ended where a Token next to unary operator was expected");
	}
	
	if(token->type == TOKEN_LPAREN) {
		parser_delete_front(parser);
		ParserDiagnostic diagnostic = parse_expression(parser, 0, 
			&unary_operator->data.UnaryOperatorNode.operand);	
		if(diagnostic.code != PARSE_OK) return diagnostic;

		ParserError error = parser_consume(parser, TOKEN_RPAREN);
		if(error != PARSE_OK) {
			return make_ParserDiagnostic(error, NULL, "Closing Para ) not found");
		}
	}
	else if(isLiteral(token->type)) {
		ParserDiagnostic diagnostic = parse_literal(parser, &unary_operator->data.UnaryOperatorNode.operand);
		if(diagnostic.code != PARSE_OK) return diagnostic;
	}
	else if(token->type == TOKEN_IDENTIFIER) {
		ParserDiagnostic diagnostic = parse_identifier(parser, &unary_operator->data.UnaryOperatorNode.operand);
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

ParserDiagnostic parse_primary(Parser* parser, ASTNode** node) {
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
		if(diagnostic.code != PARSE_OK){
			return diagnostic;
		}

		ParserError error = parser_consume(parser, TOKEN_RPAREN);
		if(error != PARSE_OK) {
			return make_ParserDiagnostic(error, make_token(0, ")"), "Left paranthesis not closed");
		}
		*node = left;
		return make_ParserDiagnostic(PARSE_OK, NULL, NULL);
	}
	else if(isUnaryOperator(token->type)) {
		return parse_unary_expression(parser, node);	
	}
	
	return make_ParserDiagnostic(PARSE_UNEXPECTED_TOKEN, token, "Unexpected token found while parsing Expression");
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
		if(token->type == TOKEN_RPAREN || token->type == TOKEN_SEMICOLON || token->type == TOKEN_COMMA) {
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

ParserError add_node(ASTNodeArray* nodearray, ASTNode* node) {
	if(nodearray->capacity == 0) {
		nodearray->capacity = 2;
		nodearray->nodes = malloc(nodearray->capacity * sizeof(ASTNode*));
	} 
	else if(nodearray->count == nodearray->capacity) {
		nodearray->capacity = nodearray->capacity * 2;
		ASTNode** temp = realloc(nodearray->nodes, nodearray->capacity * sizeof(ASTNode*));
		if(!temp) {
			return PARSE_OUT_OF_MEMORY; 
		}
		nodearray->nodes = temp;
	}
	nodearray->nodes[nodearray->count] = node; 
	nodearray->count++;

	return PARSE_OK;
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
		ParserDiagnostic diagnostic = parse_declaration(parser, &declaration, NOT_INSIDE_FUNCTION);

		if(diagnostic.code != PARSE_OK) {
			return diagnostic;
		}

		ParserError error = add_node(&module->data.ModuleNode.nodes, declaration);
		if(error != PARSE_OK) {
			return make_ParserDiagnostic(error, NULL, "Input too large or the system is out of memory");
		}
	}
	
	*root = module;
	return make_ParserDiagnostic(PARSE_OK, NULL, NULL );
}