#include "../src/data-structures/vllist.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

void int_vll_print(VLList *self) {
  for (int i = 0; i < self->num_elements - 1; i++) {
    printf("index %i: %i\n", i, *(int *)oecs_vll_get(self, i));
  }
}

int main() {
  VLList list;
  int sample_size = 100;
  oecs_vll_init(&list, sizeof(int));
  assert(list.max_elements == 0);
  oecs_vll_reserve(&list, sample_size);
  assert(list.max_elements > sample_size);

  for (int i = 0; i < sample_size; i++) {
    oecs_vll_push(&list, sizeof(int), &i);
  }

  for (int i = 0; i < sample_size; i++) {
    int *value = (int *)oecs_vll_get(&list, i);
    assert(*value == i);
  }

  int test = 5;
  int index = 7;

  int_vll_print(&list);

  oecs_vll_insert(&list, index, sizeof(int), &test);
  assert(*(int *)oecs_vll_get(&list, index) == test);
  int_vll_print(&list);

  oecs_vll_push_i(&list, index, sizeof(int), &test);
  assert(oecs_vll_push_i(&list, list.num_elements + 1, sizeof(int), &test));

  int_vll_print(&list);
  VLList copy;
  oecs_vll_init(&copy, list.element_size);
  oecs_vll_copy(&copy, &list);
  oecs_vll_destroy(&list);

  int *result;
  result = oecs_vll_get(&copy, index);
  assert(result != NULL);
  assert(*result == test);
  oecs_vll_destroy(&copy);

  return EXIT_SUCCESS;
}
