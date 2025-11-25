#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "binary_tree.h"
#include "bst.h"
#include "hash_table.h"

// protótipos locais
Room* build_sample_mansion();

static char buffer[256];

void clear_input() { int c; while ((c = getchar()) != '\n' && c != EOF); }

int main() {
    Room *mansion = build_sample_mansion();
    Clue *clues = NULL;
    HashTable *links = ht_create(101);
    Room *current = mansion;

    printf("Detective Quest - versão simples (Aluno)\n\n");

    int opt = -1;
    while (1) {
        printf("Sala atual: %s\n", current->name);
        printf("1) Ver mapa\n2) Ir para cômodo\n3) Inserir pista\n4) Buscar pista\n5) Listar pistas\n6) Vincular pista->suspeito\n7) Ver suspeito pela pista\n8) Remover pista\n0) Sair\nEscolha: ");
        if (scanf("%d", &opt) != 1) { clear_input(); continue; }
        clear_input();
        if (opt == 0) break;

        if (opt == 1) {
            printf("Mapa da mansão:\n");
            room_print_preorder(mansion, 0);
        } else if (opt == 2) {
            printf("Nome do cômodo: ");
            if (!fgets(buffer, sizeof(buffer), stdin)) continue;
            buffer[strcspn(buffer, "\n")] = '\0';
            Room *r = room_find(mansion, buffer);
            if (r) current = r;
            else printf("Cômodo não encontrado.\n");
        } else if (opt == 3) {
            printf("Descreva a pista: ");
            if (!fgets(buffer, sizeof(buffer), stdin)) continue;
            buffer[strcspn(buffer, "\n")] = '\0';
            clues = clue_insert(clues, buffer);
            printf("Pista inserida.\n");
        } else if (opt == 4) {
            printf("Pista para buscar: ");
            if (!fgets(buffer, sizeof(buffer), stdin)) continue;
            buffer[strcspn(buffer, "\n")] = '\0';
            Clue *f = clue_search(clues, buffer);
            if (f) printf("Encontrada: %s\n", f->key);
            else printf("Não encontrada.\n");
        } else if (opt == 5) {
            printf("Pistas (ordenadas):\n");
            clue_inorder_print(clues);
        } else if (opt == 6) {
            printf("Pista: ");
            if (!fgets(buffer, sizeof(buffer), stdin)) continue;
            buffer[strcspn(buffer, "\n")] = '\0';
            printf("Suspeito: ");
            char suspect[128];
            if (!fgets(suspect, sizeof(suspect), stdin)) continue;
            suspect[strcspn(suspect, "\n")] = '\0';
            if (ht_insert(links, buffer, suspect)) printf("Vinculado.\n");
            else printf("Erro ao vincular.\n");
        } else if (opt == 7) {
            printf("Pista: ");
            if (!fgets(buffer, sizeof(buffer), stdin)) continue;
            buffer[strcspn(buffer, "\n")] = '\0';
            char *s = ht_get(links, buffer);
            if (s) printf("Suspeito: %s\n", s);
            else printf("Nenhum suspeito vinculado.\n");
        } else if (opt == 8) {
            printf("Pista a remover: ");
            if (!fgets(buffer, sizeof(buffer), stdin)) continue;
            buffer[strcspn(buffer, "\n")] = '\0';
            clues = clue_remove(clues, buffer);
            ht_remove(links, buffer);
            printf("Removido (se existia).\n");
        } else {
            printf("Opção inválida.\n");
        }
        printf("\n");
    }

    room_free(mansion);
    clue_free(clues);
    ht_free(links);
    printf("Saindo. Obrigado!\n");
    return 0;
}

Room* build_sample_mansion() {
    Room *hall = room_create("Hall");
    Room *lounge = room_create("Lounge");
    Room *dining = room_create("Dining Room");
    Room *library = room_create("Library");
    Room *kitchen = room_create("Kitchen");
    Room *study = room_create("Study");
    Room *conservatory = room_create("Conservatory");

    hall->left = lounge;
    hall->right = dining;

    lounge->left = library;
    lounge->right = kitchen;

    dining->left = study;
    dining->right = conservatory;

    return hall;
}
