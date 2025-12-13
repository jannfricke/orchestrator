#include "hash_table.h"
#include "vllist.h"

#include <assert.h>
#include <stdlib.h>
#include <string.h>

#define OECS_LL_FOREACH(head)                                                  \
  for (HTNode *curr = head, *next; curr != NULL; curr = next)

#define OECS_LL_APPEND(head, curr)                                             \
  if (head == NULL)                                                            \
    head = curr;                                                               \
  else {                                                                       \
    while (head->next != NULL)                                                 \
      head = head->next;                                                       \
    head->next = curr;                                                         \
  }

static HTNode *ht_node_new(void *key, size_t key_size, void *data,
                           size_t data_size) {
  HTNode *n = malloc(sizeof(HTNode));
  n->key = malloc(key_size);
  n->data = malloc(data_size);
  memcpy(n->key, key, key_size);
  memcpy(n->data, data, data_size);
  n->next = NULL;
  n->iter_next = NULL;
  n->iter_prev = NULL;
  return n;
}

static void ht_node_free(HTNode *self) {
  free(self->data);
  free(self->key);
  free(self);
}

void oecs_ht_init(HTable *self, oecs_hash hash, oecs_eql eql) {
  oecs_vll_init(&self->data, sizeof(HTNode *));
  HTNode *null_ptr = NULL;
  oecs_vll_push(&self->data, sizeof(HTNode *), &null_ptr);
  self->buckets = 1;
  self->items = 0;
  self->hash_func = hash;
  self->eql_func = eql;
}

void oecs_ht_free(HTable *self) {
  HTNode *curr, *next;

  OECS_LL_FOREACH(self->iter) {
    next = curr->iter_next;
    ht_node_free(curr);
  }
  self->iter = NULL;
  self->items = 0;
}

void oecs_ht_destroy(HTable *self) {
  oecs_ht_free(self);
  oecs_vll_destroy(&self->data);
}

void ht_insert(HTable *self, HTNode *data, size_t index) {
  HTNode **bucket = oecs_vll_get(&self->data, index);
  if (bucket == NULL)
    return; // error
  // append to iterator
  if (self->iter == NULL)
    self->iter = data;
  else if (self->iter->iter_next == NULL) {
    data->iter_prev = self->iter;
    self->iter->iter_next = data;
  } else {
    HTNode *head_itr = self->iter->iter_next;
    while (head_itr->iter_next != NULL)
      head_itr = head_itr->iter_next;
    data->iter_prev = head_itr;
    head_itr->iter_next = data;
  };

  HTNode *head = *bucket;
  // append to corresponding bucket
  if (head == NULL)
    *bucket = data;
  else {
    while (head->next != NULL)
      head = head->next;
    head->next = data;
  }

  self->items++;
}

void oecs_ht_register(HTable *self, void *data, size_t data_size, void *key,
                      size_t key_size) {
  if (oecs_ht_look_up(self, key) != NULL) {
    return;
  }
  if (self->items >= self->buckets) {
    oecs_ht_rehash(self, key_size, data_size);
  }

  HTNode *new = ht_node_new(key, key_size, data, data_size);
  size_t index = self->hash_func(key) % self->buckets;
  ht_insert(self, new, index);
}

void oecs_ht_unregister(HTable *self, void *key) {
  size_t index = self->hash_func(key) % self->buckets;
  HTNode **bucket = oecs_vll_get(&self->data, index);
  if (bucket == NULL)
    return; // error

  if (*bucket == NULL) // case no head
    return;            // error: no item at key
  HTNode *curr = *bucket, *prev = NULL;
  while (curr != NULL) {
    if (self->eql_func(key, curr->key) == 1) {
      /* unlink from bucket list */
      if (prev == NULL)
        *bucket = curr->next;
      else
        prev->next = curr->next;

      /* unlink from iterator list */
      if (curr->iter_prev != NULL)
        curr->iter_prev->iter_next = curr->iter_next;
      else
        self->iter = curr->iter_next;

      if (curr->iter_next != NULL)
        curr->iter_next->iter_prev = curr->iter_prev;

      ht_node_free(curr);
      self->items--;
      return; /* removed */
    }

    prev = curr;
    curr = curr->next;
  }

  // no error (not found)
}

void *oecs_ht_look_up(HTable *self, void *key) {
  if (self->items == 0)
    return NULL;
  int index = self->hash_func(key) % self->buckets;

  HTNode **result = oecs_vll_get(&self->data, index);
  if (result == NULL)
    return NULL;

  HTNode *curr = *result;
  while (curr != NULL) {
    if (self->eql_func(key, curr->key)) {
      return curr->data;
    }
    curr = curr->next;
  }
  return NULL;
}

void oecs_ht_rehash(HTable *self, size_t key_size, size_t data_size) {
  int old_buckets = self->buckets;
  int new_buckets = old_buckets == 0 ? 1 : 2 * old_buckets;
  oecs_vll_destroy(&self->data);
  oecs_vll_init(&self->data, sizeof(HTNode *));
  oecs_vll_reserve(&self->data, new_buckets);

  // initialize new buckets
  for (int i = 0; i < new_buckets; i++) {
    HTNode *null_ptr = NULL;
    oecs_vll_push(&self->data, sizeof(HTNode *), &null_ptr);
  }
  assert(self->data.num_elements == new_buckets);

  for (HTNode *curr = self->iter, *next; curr != NULL; curr = next) {
    int new_index = self->hash_func(curr->key) % new_buckets;
    HTNode **bucket = oecs_vll_get(&self->data, new_index);
    HTNode *head = *bucket;
    // append to corresponding bucket
    if (head == NULL)
      *bucket = curr;
    else {
      while (head->next != NULL)
        head = head->next;
      head->next = curr;
    }
    curr->next = NULL;

    next = curr->iter_next;
  }

  self->buckets = new_buckets;
}
