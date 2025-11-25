#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hash_table.h"

static unsigned long hash_str(const char *s) {
    unsigned long h = 5381;
    int c;
    while ((c = *s++)) h = ((h << 5) + h) + c;
    return h;
}

static char* my_strdup(const char *s) {
    if (!s) return NULL;
    size_t n = strlen(s) + 1;
    char *d = malloc(n);
    if (d) memcpy(d, s, n);
    return d;
}

HashTable* ht_create(size_t size) {
    HashTable *ht = malloc(sizeof(HashTable));
    if (!ht) return NULL;
    ht->size = size;
    ht->buckets = calloc(size, sizeof(Pair*));
    if (!ht->buckets) { free(ht); return NULL; }
    return ht;
}

void ht_free(HashTable *ht) {
    if (!ht) return;
    for (size_t i = 0; i < ht->size; ++i) {
        Pair *p = ht->buckets[i];
        while (p) {
            Pair *nx = p->next;
            free(p->key);
            free(p->value);
            free(p);
            p = nx;
        }
    }
    free(ht->buckets);
    free(ht);
}

int ht_insert(HashTable *ht, const char *key, const char *value) {
    if (!ht || !key) return 0;
    unsigned long h = hash_str(key) % ht->size;
    Pair *p = ht->buckets[h];
    while (p) {
        if (strcmp(p->key, key) == 0) {
            free(p->value);
            p->value = my_strdup(value);
            return 1;
        }
        p = p->next;
    }
    Pair *np = malloc(sizeof(Pair));
    if (!np) return 0;
    np->key = my_strdup(key);
    np->value = my_strdup(value);
    np->next = ht->buckets[h];
    ht->buckets[h] = np;
    return 1;
}

char* ht_get(HashTable *ht, const char *key) {
    if (!ht || !key) return NULL;
    unsigned long h = hash_str(key) % ht->size;
    Pair *p = ht->buckets[h];
    while (p) {
        if (strcmp(p->key, key) == 0) return p->value;
        p = p->next;
    }
    return NULL;
}

int ht_remove(HashTable *ht, const char *key) {
    if (!ht || !key) return 0;
    unsigned long h = hash_str(key) % ht->size;
    Pair *p = ht->buckets[h];
    Pair *prev = NULL;
    while (p) {
        if (strcmp(p->key, key) == 0) {
            if (prev) prev->next = p->next; else ht->buckets[h] = p->next;
            free(p->key);
            free(p->value);
            free(p);
            return 1;
        }
        prev = p; p = p->next;
    }
    return 0;
}
