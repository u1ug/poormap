#ifndef POORMAP_LINKED_LIST_H
#define POORMAP_LINKED_LIST_H
#include <stdbool.h>
#include <stddef.h>

typedef struct list_node {
    void *data;
    char *key;
    struct list_node *next;
} list_node;
typedef struct linked_list {
    list_node *head;

    void (*push) (struct linked_list *, const char *key, void *item, size_t item_size);
    bool (*get)(const struct linked_list *, void **dst, const char *key);
    bool (*in)(const struct linked_list *list, const char *key);
    void (*delete)(struct linked_list *, const char *key);
    void (*free)(struct linked_list *);
} linked_list;
void list_free(linked_list *list);
linked_list *list_make();

#endif //POORMAP_LINKED_LIST_H