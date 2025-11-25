#ifndef BST_H
#define BST_H

typedef struct Clue {
    char *key;
    struct Clue *left;
    struct Clue *right;
} Clue;

Clue* clue_create(const char *key);
void clue_free(Clue *c);
Clue* clue_insert(Clue *root, const char *key);
Clue* clue_search(Clue *root, const char *key);
void clue_inorder_print(Clue *root);
Clue* clue_remove(Clue *root, const char *key);

#endif // BST_H
