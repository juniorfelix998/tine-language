#ifndef TINE_HASHMAP_H
#define TINE_HASHMAP_H

#include "tine/common.h"

// Simple string-keyed hash map
// Used for: symbol tables, keyword lookup

typedef struct HashMap HashMap;

HashMap* hashmap_create(void);
void hashmap_set(HashMap* map, const char* key, void* value);
void* hashmap_get(HashMap* map, const char* key);
bool hashmap_has(HashMap* map, const char* key);
void hashmap_destroy(HashMap* map);

#endif // TINE_HASHMAP_H
