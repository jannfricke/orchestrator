#include "hash_set.h"
#include "hash_table.h"
#include "shared.h"

void oecs_hash_set_init(HashSet *self, size_t key_size, OECS_Type type) {
  oecs_hash hash_func;
  oecs_eql eql_func;

  switch (type) {
  case OECS_STRING:
    hash_func = &oecs_str_hash;
    eql_func = &oecs_str_eql;
    break;
  default:
    // error
    return;
  }
  oecs_ht_init(&self->table, hash_func, eql_func);
  self->key_size = key_size;
}

void oecs_hash_set_destroy(HashSet *self) {
  oecs_ht_destroy(&self->table);
  self->key_size = 0;
}

void oecs_hash_set_append(HashSet *self, void *key) {
  oecs_ht_register(&self->table, NULL, 0, key, self->key_size);
}

void oecs_hash_set_remove(HashSet *self, void *key) {
  oecs_ht_unregister(&self->table, key);
}

int oecs_hash_set_contains(HashSet *self, void *key) {
  void **result = oecs_ht_look_up(&self->table, key);
  return result != NULL && *result != NULL;
}
