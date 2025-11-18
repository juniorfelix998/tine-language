#ifndef TINE_ARENA_H
#define TINE_ARENA_H

#include "tine/common.h"

// Arena allocator for temporary allocations (fast, free all at once)
// Useful for: AST nodes, tokens, temporary strings during parsing

typedef struct Arena Arena;

// Create a new arena with initial capacity
Arena* arena_create(size_t initial_capacity);

// Allocate memory from arena (never returns NULL, aborts on OOM)
void* arena_alloc(Arena* arena, size_t size);

// Allocate and zero-initialize
void* arena_alloc_zero(Arena* arena, size_t size);

// Free all memory in the arena (resets for reuse)
void arena_reset(Arena* arena);

// Destroy arena and free all memory
void arena_destroy(Arena* arena);

#endif // TINE_ARENA_H
