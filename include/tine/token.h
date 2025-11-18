#ifndef TINE_TOKEN_H
#define TINE_TOKEN_H

#include "tine/common.h"

// Token types - will expand in Phase 1
typedef enum {
    TOKEN_EOF,
    TOKEN_ERROR,
    // More to come...
} TokenType;

typedef struct {
    TokenType type;
    const char* start;
    size_t length;
    int line;
    int column;
} Token;

// Stub functions
const char* token_type_name(TokenType type);

#endif // TINE_TOKEN_H
