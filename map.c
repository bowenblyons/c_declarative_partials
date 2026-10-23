#include "map.h"

int mapSetValue(Map *map, const char *key, const char *value) {
  for (int i = 0; i < map->size; i++) {
    if (strcmp(map->node[i].key, key) == 0) {
      map->node[i].value = malloc(sizeof(value));
      strcpy(map->node[i].value, value);
      return i;
    }
  }
  if (map->size < MAX_SIZE) {
    map->node[map->size].value = malloc(sizeof(value));
    strcpy(map->node[map->size].key, key);
    strcpy(map->node[map->size].value, value);
    map->size++;
    return map->size;
  }
  return -1;
}

int mapGetValue(Map *map, const char *key, char *out) {
  for (int i = 0; i < map->size; i++) {
    if (strcmp(map->node[i].key, key) == 0) {
      out = malloc(sizeof(map->node[i].value));
      out = map->node[i].value;
      return i;
    }
  }
  return -1;
}
