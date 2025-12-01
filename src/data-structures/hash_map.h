#ifndef HASH_MAP_H
#define HASH_MAP_H

#include "vllist.h"
#include <stddef.h>

struct hash_table {
  VLList data;
  int reg_items;
  int buckets;
};
typedef struct hash_table HMTable;

enum type { OECS_STRING, OECS_INT, OECS_FLOAT };
typedef enum type OECS_Type;

typedef size_t (*hash_func)(void *data);
typedef int (*hash_eq)(void *a, void *b);

struct key {
  hash_func hash;
  hash_eq equals;
  size_t size;
};
typedef struct key HMKey;

struct hash_map {
  HMTable table;
  HMKey key;
  size_t item_size;
};
typedef struct hash_map HashMap;

void oecs_hash_map_init(HashMap *self, size_t key_size, size_t item_size,
                        OECS_Type key_type);

void oecs_hash_map_destroy(HashMap *self);

void oecs_hash_map_register(HashMap *self, void *key, void *data);

void oecs_hash_map_unregister(HashMap *self, void *key);

void *oecs_hash_map_lookup(HashMap *self, void *key);

#endif
