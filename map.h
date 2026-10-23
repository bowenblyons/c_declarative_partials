#ifndef MAP_H
#define MAP_H

#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 50

typedef struct {
  char key[MAX_SIZE];
  char *value;
} Pair;

typedef struct {
  Pair node[MAX_SIZE];
  int size;
} Map;

int mapSetValue(Map *map, const char *key, const char *value);
int mapGetValue(Map *map, const char *key, char *out);

#endif // MAP_H
