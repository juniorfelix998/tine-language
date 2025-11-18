#ifndef TINE_VECTOR_H
#define TINE_VECTOR_H

#include "tine/common.h"

// Generic dynamic array (type-safe via macros)
// We'll use this for token lists, AST children, etc.

#define VECTOR_INITIAL_CAPACITY 8

typedef struct {
    void** data;
    size_t count;
    size_t capacity;
} Vector;

// Core operations
Vector* vector_create(void);
void vector_push(Vector* vec, void* item);
void* vector_get(Vector* vec, size_t index);
void vector_destroy(Vector* vec);

// Convenience macros for type safety
#define VECTOR_GET(vec, index, type) ((type*)vector_get(vec, index))

#endif // TINE_VECTOR_H
