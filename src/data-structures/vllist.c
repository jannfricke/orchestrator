#include "vllist.h"

#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define VLL_GET_PTR(self, index)                                               \
  ((char *)(self)->arr + (index) * (self)->element_size)

/**
 * Support custom allocation in the future.
 */
void *vll_alloc(size_t size) { return malloc(size); }

void *vll_realloc(void *curr, size_t size) { return realloc(curr, size); }

void vll_free(void *ptr) { free(ptr); };

/**
 * Doubles size of VLList, special case size = 0: size is set to 1.
 */
void vll_double(VLList *self) {
  size_t old_capacity = self->max_elements;
  size_t new_capacity = old_capacity ? old_capacity * 2 : 1;
  self->arr = vll_realloc(self->arr, new_capacity * self->element_size);
  assert(self->arr != NULL);
  self->max_elements = new_capacity;
}

/**
 * Initialize a variable length list.
 * @return Self is set to NULL if failed.
 */
void oecs_vll_init(VLList *self, size_t item_size) {
  assert(item_size > 0);
  self->num_elements = 0;
  self->max_elements = 0;
  self->element_size = item_size;

  self->arr = NULL;
}

void oecs_vll_destroy(VLList *self) {
  vll_free(self->arr);
  self->num_elements = 0;
  self->max_elements = 0;
  self->element_size = 0;
}

size_t oecs_vll_capacity(VLList *self) {
  return self->element_size * self->max_elements;
}

int oecs_vll_length(VLList *self) { return self->num_elements; }

void oecs_vll_reserve(VLList *self, int num_items) {
  assert(self != NULL);
  int max = self->max_elements;
  if (num_items <= max) {
    return;
  }

  if (max == 0) {
    max += 1;
  }

  while (num_items > max) {
    max *= 2;
    printf("%i", max);
  }

  self->arr = vll_realloc(self->arr, max * self->element_size);
  self->max_elements = max;
}

void oecs_vll_copy(VLList *dest, VLList *src) {
  assert(src != NULL);
  dest->element_size = src->element_size;
  oecs_vll_reserve(dest, src->max_elements);
  memcpy(dest->arr, src->arr, src->num_elements * src->element_size);
  dest->max_elements = src->max_elements;
  dest->num_elements = src->num_elements;
}

void oecs_vll_erase(VLList *self) { self->num_elements = 0; }

int oecs_vll_push(VLList *self, size_t data_size, void *data) {
  if (self == NULL || data_size != self->element_size) {
    return 1;
  }

  if (self->num_elements == self->max_elements) {
    vll_double(self);
  }

  memcpy(VLL_GET_PTR(self, self->num_elements), data, data_size);
  self->num_elements++;
  return 0;
}

int oecs_vll_push_i(VLList *self, int index, size_t data_size, void *data) {
  if (data_size != self->element_size || index < 0 ||
      index >= self->num_elements) {
    return 1;
  }
  memcpy(VLL_GET_PTR(self, index), data, data_size);
  return 0;
}

int oecs_vll_insert(VLList *self, size_t index, size_t data_size, void *data) {
  if (self == NULL || data_size != self->element_size || index < 0 ||
      index > self->num_elements + 1) {
    return 1;
  }
  size_t size = self->element_size;
  if (index == self->num_elements) {
    oecs_vll_push(self, size, data);
    return 0;
  }
  if (self->num_elements == self->max_elements) {
    vll_double(self);
  }

  if (index < self->num_elements) {
    memmove(VLL_GET_PTR(self, index + 1), VLL_GET_PTR(self, index),
            (self->num_elements - index) * self->element_size);
  }

  memcpy(VLL_GET_PTR(self, index), data, size);
  self->num_elements++;
  return 0;
}

void *oecs_vll_get(VLList *self, int index) {
  if (self == NULL || index < 0 || index >= self->num_elements) {
    return NULL;
  }

  return VLL_GET_PTR(self, index);
}
