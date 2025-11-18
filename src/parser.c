#include "tine/parser.h"

struct Parser {
    Lexer* lexer;
};

Parser* parser_create(Lexer* lexer) {
    Parser* parser = ALLOC(Parser);
    parser->lexer = lexer;
    return parser;
}

ASTNode* parser_parse(Parser* parser) {
    UNUSED(parser);
    return NULL;
}

void parser_destroy(Parser* parser) {
    free(parser);
}
