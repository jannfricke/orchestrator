#ifndef SHARED_H
#define SHARED_H

#include <stddef.h>
#include <string.h>

enum type { OECS_STRING, OECS_INT, OECS_FLOAT };
typedef enum type OECS_Type;

/*
 *
 * DEFAULT HASH FUNCTIONS
 *
 */

size_t oecs_str_hash(void *str);

int oecs_str_eql(void *a, void *b);

#endif
