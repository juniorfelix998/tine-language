#include "tine/lexer.h"

struct Lexer {
    const char* source;
    // More fields in Phase 1
};

Lexer* lexer_create(const char* source) {
    Lexer* lexer = ALLOC(Lexer);
    lexer->source = source;
    return lexer;
}

Token lexer_next_token(Lexer* lexer) {
    UNUSED(lexer);
    Token token = {TOKEN_EOF, "", 0, 1, 1};
    return token;
}

void lexer_destroy(Lexer* lexer) {
    free(lexer);
}
