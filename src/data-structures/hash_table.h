#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include "vllist.h"

typedef size_t (*oecs_hash)(void *key);
typedef int (*oecs_eql)(void *a, void *b);

struct hash_table_node {
  void *data;
  void *key;
  struct hash_table_node *next;
  struct hash_table_node *iter_next;
  struct hash_table_node *iter_prev;
};
typedef struct hash_table_node HTNode;

struct hash_table {
  VLList data;
  int items;
  int buckets;
  HTNode *iter;
  oecs_hash hash_func;
  oecs_eql eql_func;
};

typedef struct hash_table HTable;

void oecs_ht_init(HTable *self, oecs_hash hash, oecs_eql eqls);

void oecs_ht_destroy(HTable *self);

void oecs_ht_rehash(HTable *self, size_t data_size, size_t key_size);

void oecs_ht_register(HTable *self, void *data, size_t data_size, void *key,
                      size_t key_size);

void oecs_ht_unregister(HTable *self, void *key);

void *oecs_ht_look_up(HTable *self, void *key);

#endif
