#ifndef HASH_MAP_H
#define HASH_MAP_H

#include "hash_table.h"
#include "shared.h"
#include <stddef.h>

struct hash_map {
  HTable table;
  size_t key_size;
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
