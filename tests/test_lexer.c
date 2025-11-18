#include "test_framework.h"
#include "tine/lexer.h"

TEST(lexer_creates) {
    Lexer* lexer = lexer_create("test");
    ASSERT(lexer != NULL);
    lexer_destroy(lexer);
}

TEST(lexer_returns_eof) {
    Lexer* lexer = lexer_create("");
    Token token = lexer_next_token(lexer);
    ASSERT_EQ(token.type, TOKEN_EOF);
    lexer_destroy(lexer);
}

// Stub tests for remaining files
