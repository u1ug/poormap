#include "hashmap.h"
#include "linked_list.h"
#include <stdlib.h>
#include <stdio.h>

size_t fnv1a(const char *buf) {
    size_t result = 2166136261;

    while (*buf) {
        const size_t prime = 16777619;
        result ^= *buf++;
        result *= prime;
    }

    return result;
}

linked_list *calc_bucket(const hashmap *hm, const char *key) {
    const size_t index = hm->hash_func(key) % hm->capacity;
    return hm->storage[index];
}

void hashmap_set(const hashmap *hm, const char *key, void *item, size_t item_size) {
    linked_list *bucket = calc_bucket(hm, key);
    if (bucket->in(bucket, key)) {
        bucket->delete(bucket, key);
    }
    bucket->push(bucket, key, item, item_size);
}

bool hashmap_get(const hashmap *hm, void **dst, const char *key) {
    const linked_list *bucket = calc_bucket(hm, key);
    return bucket->get(bucket, dst, key);
}

bool hashmap_in(const hashmap *hm, const char *key) {
    const linked_list *bucket = calc_bucket(hm, key);
    return bucket->in(bucket, key);
}

void hashmap_delete(const hashmap *hm, const char *key) {
    linked_list *bucket = calc_bucket(hm, key);
    bucket->delete(bucket, key);
}

hashmap *hashmap_make(const size_t cap) {
    hashmap *hm = calloc(1, sizeof(hashmap));
    if (hm == NULL) {
        perror("hm allocation failed");
        return NULL;
    }
    hm->capacity = cap;

    hm->storage = malloc(cap * sizeof(linked_list*));
    if (hm->storage == NULL) {
        perror("hm allocation failed");
        free(hm);
        return NULL;
    }
    for (size_t i=0; i < cap; i++) {
        hm->storage[i] = list_make();
    }

    hm->hash_func = fnv1a;
    hm->set = hashmap_set;
    hm->get = hashmap_get;
    hm->in = hashmap_in;
    hm->delete = hashmap_delete;
    return hm;
}

void hashmap_free(hashmap *hm) {
    for (size_t i=0; i < hm->capacity; i++) {
        list_free(hm->storage[i]);
    }
    free(hm->storage);
    free(hm);
}
