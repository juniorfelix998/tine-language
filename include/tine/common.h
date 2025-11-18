#ifndef TINE_COMMON_H
#define TINE_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

// Version info
#define TINE_VERSION_MAJOR 0
#define TINE_VERSION_MINOR 1
#define TINE_VERSION_PATCH 0

// Useful macros
#define UNUSED(x) ((void)(x))

// Debug macros
#ifdef NDEBUG
    #define DEBUG_PRINT(...)
#else
    #define DEBUG_PRINT(...) fprintf(stderr, "[DEBUG] " __VA_ARGS__)
#endif

// Memory safety helpers
#define ALLOC(type) ((type*)malloc(sizeof(type)))
#define ALLOC_ARRAY(type, count) ((type*)malloc(sizeof(type) * (count)))
#define REALLOC_ARRAY(ptr, type, count) ((type*)realloc(ptr, sizeof(type) * (count)))

// Common result type for operations that can fail
typedef enum {
    RESULT_OK,
    RESULT_ERROR
} ResultStatus;

#endif // TINE_COMMON_H
