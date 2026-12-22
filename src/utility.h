#pragma once
#include "ast_types.h"

char* string_concate(const char* null_terminated, const char* non_null_terminated, int len);
void* new_ast_node(ASTNodeType type);