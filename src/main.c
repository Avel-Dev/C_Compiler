#include "compiler.h"
#include "stdio.h"

int main() {
	CompilerDiagnostic diagnostic = compile("parser.unn");
	switch (diagnostic.code)
	{
	case COMPILER_OK:
		break;
	case PARSE_UNEXPECTED_TOKEN:
		printf("%s", diagnostic.message);
		break;	
	case PARSE_UNEXPECTED_EOF:
		printf("%s", diagnostic.message);
		break;
	default:
		break;
	}
	
	printf("\n");
	return 0;
}
