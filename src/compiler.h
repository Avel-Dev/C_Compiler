#pragma once

typedef enum {
    LEXER_OK,
    LEXER_UNEXPECTED_TOKEN,
    LEXER_UNEXPECTED_EOF,
    PARSE_OK,
    PARSE_UNEXPECTED_TOKEN,
    PARSE_UNEXPECTED_EOF,
    OUT_OF_MEMORY,
    FAILED_TO_LOCATE_FILE,
    FAILED_TO_OPEN_FILE,
    FAILED_TO_READ_FILE,
    COMPILER_OK,
} CompilerError;

typedef struct token token;

typedef struct 
{
    CompilerError code;
    char message[256];
    Token* token;
} CompilerDiagnostic;

CompilerDiagnostic make_CompilerDiagnostic( CompilerError error_type, Token* token, const char* message);

CompilerDiagnostic compile(const char* path);