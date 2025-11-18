#include "tine/common.h"
#include "tine/lexer.h"
#include "tine/parser.h"
#include "tine/semantic.h"
#include "tine/interpreter.h"
#include "tine/codegen.h"
#include "tine/repl.h"
#include "tine/diagnostics.h"

static void print_usage(const char* program_name) {
    printf("Tine Programming Language v%d.%d.%d\n\n",
           TINE_VERSION_MAJOR, TINE_VERSION_MINOR, TINE_VERSION_PATCH);
    printf("Usage:\n");
    printf("  %s scan <file>       Tokenize and print tokens\n", program_name);
    printf("  %s parse <file>      Parse and print AST\n", program_name);
    printf("  %s check <file>      Run semantic analysis\n", program_name);
    printf("  %s run <file>        Interpret the program\n", program_name);
    printf("  %s compile <file>    Compile to C and create executable\n", program_name);
    printf("  %s repl              Start interactive REPL\n", program_name);
    printf("  %s help              Show this help message\n\n", program_name);
}

static char* read_file(const char* path) {
    FILE* file = fopen(path, "rb");
    if (!file) {
        fprintf(stderr, "Error: Could not open file '%s'\n", path);
        return NULL;
    }

    // Get file size
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    rewind(file);

    // Allocate buffer
    char* buffer = ALLOC_ARRAY(char, size + 1);
    if (!buffer) {
        fprintf(stderr, "Error: Not enough memory to read '%s'\n", path);
        fclose(file);
        return NULL;
    }

    // Read file
    size_t bytes_read = fread(buffer, 1, size, file);
    buffer[bytes_read] = '\0';

    fclose(file);
    return buffer;
}

static int cmd_scan(const char* filename) {
    char* source = read_file(filename);
    if (!source) return 1;

    printf("Scanning: %s\n", filename);
    printf("--- Tokens will appear here in Phase 1 ---\n");

    Lexer* lexer = lexer_create(source);
    lexer_destroy(lexer);
    free(source);

    return 0;
}

static int cmd_parse(const char* filename) {
    char* source = read_file(filename);
    if (!source) return 1;

    printf("Parsing: %s\n", filename);
    printf("--- AST will appear here in Phase 2 ---\n");

    Lexer* lexer = lexer_create(source);
    Parser* parser = parser_create(lexer);

    ASTNode* ast = parser_parse(parser);
    UNUSED(ast);

    parser_destroy(parser);
    lexer_destroy(lexer);
    free(source);

    return 0;
}

static int cmd_check(const char* filename) {
    char* source = read_file(filename);
    if (!source) return 1;

    printf("Type checking: %s\n", filename);
    printf("--- Semantic analysis will happen in Phase 3 ---\n");

    free(source);
    return 0;
}

static int cmd_run(const char* filename) {
    char* source = read_file(filename);
    if (!source) return 1;

    printf("Running: %s\n", filename);
    printf("--- Interpreter will execute in Phase 4 ---\n");

    free(source);
    return 0;
}

static int cmd_compile(const char* filename) {
    char* source = read_file(filename);
    if (!source) return 1;

    printf("Compiling: %s\n", filename);
    printf("--- Code generation will happen in Phase 8 ---\n");

    free(source);
    return 0;
}

static int cmd_repl(void) {
    printf("Starting REPL...\n");
    repl_start();
    return 0;
}

int main(int argc, char** argv) {
    if (argc < 2) {
        print_usage(argv[0]);
        return 1;
    }

    const char* command = argv[1];

    if (strcmp(command, "help") == 0) {
        print_usage(argv[0]);
        return 0;
    }

    if (strcmp(command, "repl") == 0) {
        return cmd_repl();
    }

    // Commands that require a file argument
    if (argc < 3) {
        fprintf(stderr, "Error: '%s' command requires a filename\n", command);
        print_usage(argv[0]);
        return 1;
    }

    const char* filename = argv[2];

    if (strcmp(command, "scan") == 0) {
        return cmd_scan(filename);
    } else if (strcmp(command, "parse") == 0) {
        return cmd_parse(filename);
    } else if (strcmp(command, "check") == 0) {
        return cmd_check(filename);
    } else if (strcmp(command, "run") == 0) {
        return cmd_run(filename);
    } else if (strcmp(command, "compile") == 0) {
        return cmd_compile(filename);
    } else {
        fprintf(stderr, "Error: Unknown command '%s'\n", command);
        print_usage(argv[0]);
        return 1;
    }
}


