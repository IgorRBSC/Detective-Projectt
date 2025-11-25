#ifndef HASH_TABLE_H
#define HASH_TABLE_H

typedef struct Pair {
    char *key;
    char *value;
    struct Pair *next;
} Pair;

typedef struct HashTable {
    size_t size;
    Pair **buckets;
} HashTable;

HashTable* ht_create(size_t size);
void ht_free(HashTable *ht);
int ht_insert(HashTable *ht, const char *key, const char *value);
char* ht_get(HashTable *ht, const char *key);
int ht_remove(HashTable *ht, const char *key);

#endif // HASH_TABLE_H
