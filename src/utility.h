#pragma once
#include "ast_types.h"
#define NEW(type) ((type*)malloc(sizeof(type)))

char* string_concate(const char* null_terminated, const char* non_null_terminated, int len);