#ifndef ENTITY_MANAGER_H
#define ENTITY_MANAGER_H

#define OECS_MAX_COMPONENTS 64
#define OECS_MAX_INTERNAL_COMPONENTS 64
#define OECS_MAX_USER_COMPONENTS                                               \
  OECS_MAX_COMPONENTS - OECS_MAX_INTERNAL_COMPONENTS

struct comp_node {
  void *data;
  struct comp_node *next;
};

struct component_list {
  struct comp_node *data;
  hash_map_t id_entity_map;
  hash_map_t entity_id_map;
};

struct component_manager {
  struct component_list comp_data[OECS_MAX_COMPONENTS];
};

#endif
