#ifndef EXT_LIST_H
#define EXT_LIST_H
#include <stdlib.h>

struct Cons {
    void* car;
    struct Cons* cdr;
};

typedef struct Cons Cons;

static inline Cons* cons(void* car, Cons* cdr) {
    Cons* result = malloc(sizeof(Cons));
    if (result == NULL) return NULL;
    result->car = car;
    result->cdr = cdr;
    return result;
}


static inline void ListAppend(Cons** head_ptr, void* elem) {
    Cons* new_node = cons(elem, NULL);
    if (*head_ptr == NULL) {
        *head_ptr = new_node;
        return;
    }
    Cons* last = *head_ptr;
    while (last->cdr != NULL) {
        last = last->cdr;
    }
    last->cdr = new_node;
}

static inline void ListPrepend(Cons** head_ptr, void* elem) {
    Cons* new_node = cons(elem, NULL);
    if (*head_ptr == NULL) {
        *head_ptr = new_node;
        return;
    }
    new_node->car = elem;
    new_node->cdr = *head_ptr;
    *head_ptr = new_node;
}


static inline void* ListPopBack(Cons** head_ptr) {
    if (head_ptr == NULL || *head_ptr == NULL) {
        return NULL;
    }

    Cons* current = *head_ptr;
    void* data;

    if (current->cdr == NULL) {
        data = current->car;
        free(current);
        *head_ptr = NULL;
        return data;
    }

    while (current->cdr->cdr != NULL) {
        current = current->cdr;
    }
    Cons* last_node = current->cdr;
    data = last_node->car;
    current->cdr = NULL;
    free(last_node);
    return data;
}

static inline void ListDestroy(Cons* list, void (*free_func)(void*)) {
    Cons* current = list;
    while (current) {
        Cons* next = current->cdr;
        if (free_func != NULL && current->car != NULL) {
            free_func(current->car);
        }
        free(current);
        current = next;
    }
}

#endif //EXT_LIST_H