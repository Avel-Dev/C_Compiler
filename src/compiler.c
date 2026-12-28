#include "compiler.h"
#include "stdlib.h"
#include "stdio.h"
#include "lexer.h"
#include "parser.h"

CompilerDiagnostic make_CompilerDiagnostic( CompilerError error_type, Token* token, const char* message) {
	CompilerDiagnostic diagnostic = {
        .code = error_type,
    };

	snprintf(diagnostic.message, sizeof(diagnostic.message), "%s", message ? message : "");

	return diagnostic;
}

CompilerDiagnostic compile(const char* path) {
	FILE* file = fopen(path, "rb");

    if (!file) {
        perror("fopen");
        return make_CompilerDiagnostic(FAILED_TO_LOCATE_FILE, NULL, "file not found");
    }

    size_t count = 0;
    size_t capacity = 100;

    char* source = malloc(capacity);

    if (!source) {
        fclose(file);
        return make_CompilerDiagnostic(FAILED_TO_OPEN_FILE, NULL, "file cannot be opened");
    }

    int c;

    while ((c = fgetc(file)) != EOF) {

        if (count + 1 >= capacity) {
            capacity *= 2;

            char* temp = realloc(source, capacity);

            if (!temp) {
                free(source);
                fclose(file);
                return make_CompilerDiagnostic(FAILED_TO_READ_FILE, NULL, "failed while reading file");
            }

            source = temp;
        }

        source[count++] = (char)c;
    }

    source[count] = '\0';

    fclose(file);
	Lexer* lexer = malloc(sizeof(Lexer));

	lexer_init(lexer, source);
/*
	Token* token = NULL;
	while ((token = lexer_next(lexer)) != NULL) {
		print_token(lexer->source, token);		
	}
*/
	Parser* parser = malloc(sizeof(Parser));
	CompilerDiagnostic diagnostic = parser_init(parser, lexer);
	if(diagnostic.code != PARSE_OK) return diagnostic;

	printf("Parsing...\n");
	ASTNode* module = NULL;

	diagnostic = parse_module(parser, &module);
	if(diagnostic.code != PARSE_OK) return diagnostic;

	printf("\n");
	print_node(parser, module, 0);
	free(lexer);
	free(parser);

	return make_CompilerDiagnostic(COMPILER_OK, NULL, NULL);
}