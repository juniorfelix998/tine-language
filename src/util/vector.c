#include "tine/util/vector.h"

Vector* vector_create(void) {
    Vector* vec = ALLOC(Vector);
    vec->capacity = VECTOR_INITIAL_CAPACITY;
    vec->count = 0;
    vec->data = ALLOC_ARRAY(void*, vec->capacity);
    return vec;
}

void vector_push(Vector* vec, void* item) {
    if (vec->count >= vec->capacity) {
        vec->capacity *= 2;
        vec->data = REALLOC_ARRAY(vec->data, void*, vec->capacity);
    }
    vec->data[vec->count++] = item;
}

void* vector_get(Vector* vec, size_t index) {
    if (index >= vec->count) {
        fprintf(stderr, "Vector index out of bounds: %zu >= %zu\n",
                index, vec->count);
        abort();
    }
    return vec->data[index];
}

void vector_destroy(Vector* vec) {
    if (vec) {
        free(vec->data);
        free(vec);
    }
}
