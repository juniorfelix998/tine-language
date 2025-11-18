#ifndef TINE_LEXER_H
#define TINE_LEXER_H

#include "tine/token.h"

typedef struct Lexer Lexer;

// Stub - will implement in Phase 1
Lexer* lexer_create(const char* source);
Token lexer_next_token(Lexer* lexer);
void lexer_destroy(Lexer* lexer);

#endif // TINE_LEXER_H
