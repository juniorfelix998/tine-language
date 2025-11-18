#include "tine/util/hashmap.h"

// Simple hash map stub - we'll implement properly in Phase 3
typedef struct Entry {
    char* key;
    void* value;
    struct Entry* next;
} Entry;

struct HashMap {
    Entry** buckets;
    size_t capacity;
    size_t count;
};

static uint32_t hash_string(const char* str) {
    uint32_t hash = 2166136261u;
    while (*str) {
        hash ^= (uint8_t)*str++;
        hash *= 16777619;
    }
    return hash;
}

HashMap* hashmap_create(void) {
    HashMap* map = ALLOC(HashMap);
    map->capacity = 16;
    map->count = 0;
    map->buckets = ALLOC_ARRAY(Entry*, map->capacity);
    memset(map->buckets, 0, sizeof(Entry*) * map->capacity);
    return map;
}

void hashmap_set(HashMap* map, const char* key, void* value) {
    uint32_t index = hash_string(key) % map->capacity;

    // Check if key exists
    for (Entry* e = map->buckets[index]; e; e = e->next) {
        if (strcmp(e->key, key) == 0) {
            e->value = value;
            return;
        }
    }

    // Add new entry
    Entry* entry = ALLOC(Entry);
    entry->key = strdup(key);
    entry->value = value;
    entry->next = map->buckets[index];
    map->buckets[index] = entry;
    map->count++;
}

void* hashmap_get(HashMap* map, const char* key) {
    uint32_t index = hash_string(key) % map->capacity;
    for (Entry* e = map->buckets[index]; e; e = e->next) {
        if (strcmp(e->key, key) == 0) {
            return e->value;
        }
    }
    return NULL;
}

bool hashmap_has(HashMap* map, const char* key) {
    return hashmap_get(map, key) != NULL;
}

void hashmap_destroy(HashMap* map) {
    if (!map) return;
    for (size_t i = 0; i < map->capacity; i++) {
        Entry* e = map->buckets[i];
        while (e) {
            Entry* next = e->next;
            free(e->key);
            free(e);
            e = next;
        }
    }
    free(map->buckets);
    free(map);
}
