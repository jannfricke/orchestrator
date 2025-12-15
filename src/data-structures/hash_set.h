#ifndef HASH_SET_H
#define HASH_SET_H

#include "hash_table.h"
#include "shared.h"

struct hash_set {
  HTable table;
  size_t key_size;
};
typedef struct hash_set HashSet;

void oecs_hash_set_init(HashSet *self, size_t key_size, OECS_Type type);

void oecs_hash_set_destroy(HashSet *self);

void oecs_hash_set_append(HashSet *self, void *key);

void oecs_hash_set_remove(HashSet *self, void *key);

void oecs_hash_set_iterator(HashSet *self);

int oecs_hash_set_contains(HashSet *self, void *key);

#endif
