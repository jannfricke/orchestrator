#include "hash_map.h"

#include "hash_table.h"
#include "shared.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void oecs_hash_map_init(HashMap *self, size_t key_size, size_t item_size,
                        OECS_Type key_type) {
  oecs_hash func_hash;
  oecs_eql func_eqls;
  switch (key_type) {
  case OECS_STRING:
    func_hash = &oecs_str_hash;
    func_eqls = &oecs_str_eql;
    break;
  default:
    return;
  }
  self->key_size = key_size;
  self->item_size = item_size;
  oecs_ht_init(&self->table, func_hash, func_eqls);
}

void oecs_hash_map_destroy(HashMap *self) { oecs_ht_destroy(&self->table); }

void oecs_hash_map_register(HashMap *self, void *key, void *data) {
  oecs_ht_register(&self->table, data, self->item_size, key, self->key_size);
}

void oecs_hash_map_unregister(HashMap *self, void *key) {
  oecs_ht_unregister(&self->table, key);
}

void *oecs_hash_map_lookup(HashMap *self, void *key) {
  return oecs_ht_look_up(&self->table, key);
}
