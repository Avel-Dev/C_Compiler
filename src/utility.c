#include "utility.h"
#include "ast_types.h"

#include <stdlib.h>
#include <string.h>

char* string_concate(const char* null_terminated, const char* non_null_terminated, int len) {
	int literal_len = strlen(null_terminated);
	char* result = malloc(literal_len + len);
	memcpy(result, null_terminated, literal_len);
	memcpy(result + literal_len, non_null_terminated, len);
	result[literal_len + len] = '\0';
	return result;
}


void* new_ast_node(ASTNodeType type) {
    return malloc(sizeof(type));
}