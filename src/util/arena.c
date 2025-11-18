//
// Created by felix on 17/11/2025.
//

#include "tine/util/arena.h"

// Simple arena implementation - we'll complete this in Phase 1
struct Arena {
    char* buffer;
    size_t capacity;
    size_t used;
};

Arena* arena_create(size_t initial_capacity) {
    Arena* arena = ALLOC(Arena);
    arena->capacity = initial_capacity > 0 ? initial_capacity : 4096;
    arena->buffer = ALLOC_ARRAY(char, arena->capacity);
    arena->used = 0;
    return arena;
}

void* arena_alloc(Arena* arena, size_t size) {
    // Align to 8 bytes
    size = (size + 7) & ~7;

    if (arena->used + size > arena->capacity) {
        // Grow arena
        size_t new_capacity = arena->capacity * 2;
        while (new_capacity < arena->used + size) {
            new_capacity *= 2;
        }
        arena->buffer = REALLOC_ARRAY(arena->buffer, char, new_capacity);
        arena->capacity = new_capacity;
    }

    void* ptr = arena->buffer + arena->used;
    arena->used += size;
    return ptr;
}

void* arena_alloc_zero(Arena* arena, size_t size) {
    void* ptr = arena_alloc(arena, size);
    memset(ptr, 0, size);
    return ptr;
}

void arena_reset(Arena* arena) {
    arena->used = 0;
}

void arena_destroy(Arena* arena) {
    if (arena) {
        free(arena->buffer);
        free(arena);
    }
}
