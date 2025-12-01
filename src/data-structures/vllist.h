#ifndef VLLIST_H
#define VLLIST_H

#include <stdlib.h>

#define VLL_GET_PTR(self, index)                                               \
  ((char *)(self)->arr + (index) * (self)->element_size)

/**
 * Variable length list struct.
 */
typedef struct variable_list {
  void *arr;
  int num_elements;
  int max_elements;
  size_t element_size;
} VLList;

void oecs_vll_init(VLList *self, size_t item_size);

void oecs_vll_destroy(VLList *self);

size_t oecs_vll_capacity(VLList *self);

int oecs_vll_length(VLList *self);

void oecs_vll_reserve(VLList *self, int num_items);

void oecs_vll_copy(VLList *dest, VLList *src);

/** Erases content of VLL but leaves memory allocated.
 */
void oecs_vll_erase(VLList *self);

/** Push element.
 */
int oecs_vll_push(VLList *self, size_t data_size, void *data);

/** Push element at index.
 */
int oecs_vll_push_i(VLList *self, int index, size_t data_size, void *data);

int oecs_vll_insert(VLList *self, size_t index, size_t data_size, void *data);

void *oecs_vll_pop(VLList *self);

void *oecs_vll_get(VLList *self, int index);

#endif
