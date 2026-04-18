#ifndef POORMAP_HASHMAP_H
#define POORMAP_HASHMAP_H

#include <stdbool.h>
#include <stddef.h>

typedef struct linked_list linked_list;

typedef struct hashmap {
    linked_list **storage;
    size_t capacity;
    size_t (*hash_func) (const char *buf);

    void (*set) (const struct hashmap *, const char *key, void *item, size_t item_size);
    bool (*get) (const struct hashmap *, void **dst, const char *key);
    bool (*in) (const struct hashmap *, const char *key);
    void (*delete) (const struct hashmap *, const char *key);
} hashmap;

hashmap *hashmap_make(size_t cap);
void hashmap_free(hashmap *hm);

#endif //POORMAP_HASHMAP_H