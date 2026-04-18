#include <string.h>
#include <stdio.h>
#include "hashmap.h"

int main(void) {
    hashmap *hm = hashmap_make(8);
    hm->set(hm, "key1", "some value", strlen("some value")+1);
    hm->set(hm, "key2", "some other value", strlen("some other value")+1);

    void *val = NULL;
    if (hm->get(hm, &val, "key1")) {
        printf("key1: %s\n", (char* )val);
    }
    if (hm->get(hm, &val, "key2")) {
        printf("key2: %s\n", (char* )val);
    }

    hm->delete(hm, "key2");
    if (!hm->in(hm, "key2")) {
        puts("key2 is missing");
    }

    hm->set(hm, "key1", "updated key1 value", strlen("updated key1 value")+1);
    if (hm->get(hm, &val, "key1")) {
        printf("key1: %s\n", (char* )val);
    }

    hashmap_free(hm);
    return 0;
}