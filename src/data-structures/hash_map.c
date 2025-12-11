#include "hash_map.h"

#include "vllist.h"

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
 * NODES
 *
 */

struct hm_node {
  void *data;
  void *key;
  struct hm_node *next;
};

typedef struct hm_node HMNode;

static HMNode *hm_node_new(void *key, size_t key_size, void *data,
                           size_t data_size) {
  HMNode *n = malloc(sizeof(HMNode));
  n->key = malloc(key_size);
  n->data = malloc(data_size);
  memcpy(n->key, key, key_size);
  memcpy(n->data, data, data_size);
  n->next = NULL;
  return n;
}

static void hm_node_free(HMNode *self) {
  free(self->data);
  free(self->key);
  free(self);
}

/*
 *
 * HASH TABLE
 *
 */

void hash_table_init(HMTable *self, size_t node_size) {
  oecs_vll_init(&self->data, node_size);
  HMNode *null_ptr = NULL;
  oecs_vll_push(&self->data, node_size, &null_ptr); // initialize one bucket
  self->reg_items = 0;
  self->buckets = 1;
}

void hash_table_destroy(HMTable *self) {
  int length = self->data.num_elements;
  int deleted = 0;
  for (int i = 0; i < length; i++) { // for every entry in self
    HMNode **result = oecs_vll_get(&self->data, i);
    assert(result != NULL);

    HMNode *curr_ptr = *result;
    while (curr_ptr != NULL) { // free the nodes
      HMNode *next = curr_ptr->next;
      free(curr_ptr->key);
      free(curr_ptr->data);
      free(curr_ptr);
      curr_ptr = next;
      deleted++;
    }
  }
  assert(self->reg_items == deleted);
  oecs_vll_destroy(&self->data);
  self->buckets = 0;
}

void *hash_table_get_bucket(HMTable *self, size_t index) {
  return oecs_vll_get(&self->data, index);
}

void hash_table_insert(HMTable *self, int index, HMNode *node_ptr) {
  void **bucket_ptr = hash_table_get_bucket(self, index);
  if (bucket_ptr == NULL) {
    return;
  }
  // insert at head of bucket
  node_ptr->next = *bucket_ptr;
  *bucket_ptr = node_ptr;
  self->reg_items++;
}

/*
 *
 * HASH MAP
 *
 */

void oecs_hash_map_init(HashMap *self, size_t key_size, size_t item_size,
                        OECS_Type key_type) {
  switch (key_type) {
  case OECS_STRING:
    self->key.hash = &str_hash_func;
    self->key.equals = &str_eq;
    break;
  default:
    return;
  }
  self->key.size = key_size;
  hash_table_init(&self->table, sizeof(HMNode *));
  self->item_size = item_size;
}

void oecs_hash_map_destroy(HashMap *self) { hash_table_destroy(&self->table); }

void hash_map_rehash(HashMap *self) {
  VLList old;
  oecs_vll_init(&old, sizeof(HMNode *));
  oecs_vll_copy(&old, &self->table.data);

  int old_buckets = self->table.buckets;
  int new_buckets = old_buckets == 0 ? 1 : 2 * old_buckets;

  oecs_vll_reserve(&self->table.data, new_buckets);

  // initialize new buckets
  for (int i = old_buckets; i < new_buckets; i++) {
    HMNode *null_ptr = NULL;
    oecs_vll_push(&self->table.data, sizeof(HMNode *), &null_ptr);
  }
  assert(self->table.data.num_elements == new_buckets);

  for (int i = 0; i < old_buckets; i++) { // for every old bucket
    HMNode **bucket_ptr = oecs_vll_get(&old, i);
    assert(bucket_ptr != NULL);

    if (*bucket_ptr == NULL) { // no node in bucket
      continue;
    }
    HMNode *curr = *bucket_ptr;
    while (curr != NULL) {
      HMNode *next = curr->next;

      int old_index = i;
      int new_index = self->key.hash(curr->key) % new_buckets;

      if (old_index == new_index) {
        curr = curr->next;
        continue;
      }

      HMNode *new_node =
          hm_node_new(curr->key, self->key.size, curr->data, self->item_size);
      oecs_hash_map_unregister(self, curr->key);

      hash_table_insert(&self->table, new_index, new_node);
      curr = next;
    }
  }
  self->table.buckets = new_buckets;
  oecs_vll_destroy(&old);
}

void oecs_hash_map_register(HashMap *self, void *key, void *data) {
  if (oecs_hash_map_lookup(self, key) != NULL) {
    return;
  }
  if (self->table.reg_items >= self->table.buckets) {
    hash_map_rehash(self);
  }

  HMNode *new = hm_node_new(key, self->key.size, data, self->item_size);

  int index = self->key.hash(key) % self->table.buckets;

  hash_table_insert(&self->table, index, new);
}

void oecs_hash_map_unregister(HashMap *self, void *key) {
  int index = self->key.hash(key) % self->table.buckets;
  if (oecs_hash_map_lookup(self, key) == NULL) {
    return;
  }

  HMNode **result = hash_table_get_bucket(&self->table, index);
  if (result == NULL) {
    return;
  }

  HMNode *curr = *result;

  if (self->key.equals(key, curr->key)) { // case head
    HMNode *null_ptr = NULL;
    *result = curr->next == NULL ? null_ptr : curr->next;

    hm_node_free(curr);
    self->table.reg_items--;
    return;
  }

  HMNode *prev = curr;
  while (curr != NULL) {
    if (self->key.equals(key, curr->key)) {
      prev->next = curr->next;
      self->table.reg_items--;
      hm_node_free(curr);
      return;
    }
    prev = curr;
    curr = curr->next;
  } // didn't find node
}

void *oecs_hash_map_lookup(HashMap *self, void *key) {
  int index = self->key.hash(key) % self->table.buckets;

  HMNode **result = hash_table_get_bucket(&self->table, index);
  if (result == NULL)
    return NULL;

  HMNode *curr = *result;
  while (curr != NULL) {
    if (self->key.equals(key, curr->key)) {
      return curr->data;
    }
    curr = curr->next;
  }
  return NULL;
}
