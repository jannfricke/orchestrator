#include "hash_map.h"

#include "hash_table.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define OECS_HM_MAX_STRING 64

/*
 *
 * DEFAULT HASH FUNCTIONS
 *
 */

size_t str_hash_func(void *str) {
  unsigned long hash = 5381;
  int c;

  while ((c = *(unsigned char *)str++))
    hash = ((hash << 5) + hash) + c; /* hash * 33 + c */

  return hash;
}

int str_eq(void *a, void *b) {
  int max = OECS_HM_MAX_STRING;
  int length_a = strnlen(a, max);
  int length_b = strnlen(b, max);
  if (length_a != length_b)
    return 0;
  return strncmp((char *)a, (char *)b, length_a) == 0;
}

/*
 *
 * HASH MAP
 *
 */

void oecs_hash_map_init(HashMap *self, size_t key_size, size_t item_size,
                        OECS_Type key_type) {
  oecs_hash func_hash;
  oecs_eql func_eqls;
  switch (key_type) {
  case OECS_STRING:
    func_hash = &str_hash_func;
    func_eqls = &str_eq;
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
