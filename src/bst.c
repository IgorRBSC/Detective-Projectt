#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bst.h"

static char* my_strdup(const char *s) {
    if (!s) return NULL;
    size_t n = strlen(s) + 1;
    char *d = malloc(n);
    if (d) memcpy(d, s, n);
    return d;
}

Clue* clue_create(const char *key) {
    Clue *n = malloc(sizeof(Clue));
    if (!n) return NULL;
    n->key = my_strdup(key);
    n->left = n->right = NULL;
    return n;
}

void clue_free(Clue *c) {
    if (!c) return;
    clue_free(c->left);
    clue_free(c->right);
    free(c->key);
    free(c);
}

Clue* clue_insert(Clue *root, const char *key) {
    if (!root) return clue_create(key);
    int cmp = strcmp(key, root->key);
    if (cmp < 0) root->left = clue_insert(root->left, key);
    else if (cmp > 0) root->right = clue_insert(root->right, key);
    // se igual, ignora duplicata
    return root;
}

Clue* clue_search(Clue *root, const char *key) {
    if (!root) return NULL;
    int cmp = strcmp(key, root->key);
    if (cmp == 0) return root;
    if (cmp < 0) return clue_search(root->left, key);
    return clue_search(root->right, key);
}

void clue_inorder_print(Clue *root) {
    if (!root) return;
    clue_inorder_print(root->left);
    printf("- %s\n", root->key);
    clue_inorder_print(root->right);
}

static Clue* find_min(Clue *root) {
    while (root && root->left) root = root->left;
    return root;
}

Clue* clue_remove(Clue *root, const char *key) {
    if (!root) return NULL;
    int cmp = strcmp(key, root->key);
    if (cmp < 0) root->left = clue_remove(root->left, key);
    else if (cmp > 0) root->right = clue_remove(root->right, key);
    else {
        if (!root->left) {
            Clue *r = root->right;
            free(root->key);
            free(root);
            return r;
        } else if (!root->right) {
            Clue *l = root->left;
            free(root->key);
            free(root);
            return l;
        } else {
            Clue *min = find_min(root->right);
            free(root->key);
            root->key = my_strdup(min->key);
            root->right = clue_remove(root->right, min->key);
        }
    }
    return root;
}
