#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "binary_tree.h"

static char* my_strdup(const char *s) {
    if (!s) return NULL;
    size_t n = strlen(s) + 1;
    char *d = malloc(n);
    if (d) memcpy(d, s, n);
    return d;
}

Room* room_create(const char *name) {
    Room *r = malloc(sizeof(Room));
    if (!r) return NULL;
    r->name = my_strdup(name);
    r->left = r->right = NULL;
    return r;
}

void room_free(Room *r) {
    if (!r) return;
    room_free(r->left);
    room_free(r->right);
    free(r->name);
    free(r);
}

void room_print_preorder(Room *r, int depth) {
    if (!r) return;
    for (int i = 0; i < depth; ++i) putchar(' ');
    printf("- %s\n", r->name);
    room_print_preorder(r->left, depth + 2);
    room_print_preorder(r->right, depth + 2);
}

Room* room_find(Room *r, const char *name) {
    if (!r) return NULL;
    if (strcmp(r->name, name) == 0) return r;
    Room *f = room_find(r->left, name);
    if (f) return f;
    return room_find(r->right, name);
}
