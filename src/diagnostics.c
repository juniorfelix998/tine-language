#include "tine/diagnostics.h"

static bool has_errors = false;

void diagnostics_init(void) {
    has_errors = false;
}

void diagnostics_error(int line, int column, const char* message) {
    fprintf(stderr, "[ERROR] Line %d, Col %d: %s\n", line, column, message);
    has_errors = true;
}

void diagnostics_warning(int line, int column, const char* message) {
    fprintf(stderr, "[WARNING] Line %d, Col %d: %s\n", line, column, message);
}

bool diagnostics_has_errors(void) {
    return has_errors;
}

void diagnostics_reset(void) {
    has_errors = false;
}
