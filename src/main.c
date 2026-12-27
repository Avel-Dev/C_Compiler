#include "lexer.h"
#include "parser.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
	int i = 0, c = 0;
	FILE* file = fopen("parser.unn", "r");
	Lexer* lexer = malloc(sizeof(Lexer));

	if (!file) {
		perror("parser.unn");
		return 1;
	}
	int count = 100;
	char* source = malloc(count * sizeof(char));
	while (source && (c = fgetc(file)) != EOF) {
		source[i++] = (char)c;
		if (i == count - 1) {
			count *= 2;
			source = realloc(source, count * sizeof(char));
		}
	}
	source[i++] = '\0';
	fclose(file);

	lexer_init(lexer, source);
/*
	Token* token = NULL;
	while ((token = lexer_next(lexer)) != NULL) {
		print_token(lexer->source, token);		
	}
*/
	Parser* parser = malloc(sizeof(Parser));
	ParserDiagnostic diagnostic = parser_init(parser, lexer);
	if(diagnostic.code != PARSE_OK) {
		return -1;
	}

	printf("Parsing...\n");
	ASTNode* module = NULL;
	ParserDiagnostic result = parse_module(parser, &module);
	switch (result.code)
	{
	case PARSE_OK:
		printf("Everything OK");
		break;
	case PARSE_UNEXPECTED_EOF:
	case PARSE_UNEXPECTED_TOKEN:
		printf("%s", result.message);	
		break;
	case PARSE_OUT_OF_MEMORY:
		printf("Out of memory");
	default:
	
		printf("%s", result.message);	
		break;
	}

	printf("\n");
	print_node(parser, module, 0);
	free(lexer);
	free(parser);

	return 0;
}
