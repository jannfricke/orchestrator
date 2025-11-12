#ifndef ENTITY_H
#define ENTITY_H

#define OECS_MAX_ENTITIES 10000

typedef unsigned Entity;

struct entity_queue {
  Entity data[OECS_MAX_ENTITIES];
  int num_items;
};

#endif
