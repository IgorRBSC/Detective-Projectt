#ifndef BINARY_TREE_H
#define BINARY_TREE_H

typedef struct Room {
    char *name;
    struct Room *left;
    struct Room *right;
} Room;

// cria um novo cômodo
Room* room_create(const char *name);
// libera memória da árvore
void room_free(Room *r);
// imprime pré-ordem (mapa)
void room_print_preorder(Room *r, int depth);
// busca por nome (recursiva, varre a árvore)
Room* room_find(Room *r, const char *name);

#endif // BINARY_TREE_H
