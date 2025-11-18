#ifndef TINE_PARSER_H
#define TINE_PARSER_H

#include "tine/ast.h"
#include "tine/lexer.h"

typedef struct Parser Parser;

// Stub - Phase 2
Parser* parser_create(Lexer* lexer);
ASTNode* parser_parse(Parser* parser);
void parser_destroy(Parser* parser);

#endif // TINE_PARSER_H
