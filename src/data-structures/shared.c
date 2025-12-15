#include "shared.h"

#define OECS_HM_MAX_STRING 64

size_t oecs_str_hash(void *str) {
  unsigned long hash = 5381;
  int c;

  while ((c = *(unsigned char *)str++))
    hash = ((hash << 5) + hash) + c; /* hash * 33 + c */

  return hash;
}

int oecs_str_eql(void *a, void *b) {
  int max = OECS_HM_MAX_STRING;
  int length_a = strnlen(a, max);
  int length_b = strnlen(b, max);
  if (length_a != length_b)
    return 0;
  return strncmp((char *)a, (char *)b, length_a) == 0;
}
