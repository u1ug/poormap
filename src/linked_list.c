#include "linked_list.h"
#include <stdlib.h>
#include <string.h>

void free_nn(void *data) {
    if (data != NULL)
        free(data);
}

void node_free(list_node *node) {
    free_nn(node->data);
    free_nn(node->key);
    free(node);
}

void list_push(linked_list *list, const char *key, void *item, size_t item_size) {
    // allocate a new node
    list_node *node = malloc(sizeof(list_node));
    node->data = malloc(item_size);
    memcpy(node->data, item, item_size);
    node->key = strdup(key);
    // prepend the new node
    node->next = list->head;
    list->head = node;
}

bool list_get(const linked_list *list, void **dst, const char *key) {
    const list_node *cursor = list->head;
    if (cursor == NULL)
        return false;
    while (cursor != NULL) {
        if (strcmp(key, cursor->key) == 0) {
            *dst = cursor->data;
            return true;
        }
        cursor = cursor->next;
    }
    return false;
}

bool list_in(const linked_list *list, const char *key) {
    const list_node *cursor = list->head;
    if (cursor == NULL)
        return false;
    while (cursor != NULL) {
        if (strcmp(key, cursor->key) == 0) {
            return true;
        }
        cursor = cursor->next;
    }
    return false;
}

void list_delete(linked_list *list, const char *key) {
    list_node *cur = list->head;

    if (cur == NULL) {
        return;
    }
    if (strcmp(key, cur->key) == 0) {
        list->head = list->head->next;
        node_free(cur);
        return;
    }
    list_node *prev = cur;
    cur = cur->next;

    while (cur != NULL) {
        if (strcmp(key, cur->key) == 0) {
            list_node *next_node = cur->next;
            prev->next = next_node;
            node_free(cur);
            return;
        }
        prev = cur;
        cur = cur->next;
    }
}

void list_free(linked_list *list) {
    list_node *cur = list->head;
    list_node *prev = NULL;
    while (cur != NULL) {
        prev = cur;
        cur = cur->next;
        node_free(prev);
    }
    free(list);
}

linked_list *list_make() {
    linked_list *list = calloc(1, sizeof(linked_list));
    list->push = list_push;
    list->get = list_get;
    list->in = list_in;
    list->delete = list_delete;
    list->free = list_free;
    return list;
}
