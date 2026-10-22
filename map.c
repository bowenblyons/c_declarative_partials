#include <stdlib.h>
#include <string.h>
#include <stdlin.h>

#define MAX_SIZE 50

typedef struct {
    char key[MAX_SIZE];
    char* value;
} Pair;

typedef struct {
    Pair node[MAX_SIZE];
    int size;
} Map;

int map_put(Map* map, const char* key, const char* value) {
    for (int i = 0; i < map->size; i++) {
        if (strcmp(map->node[i].key, key) == 0) {
            printf("\n\n%s\n\n", map->node[i].key);
            free(map->node[i].value);
            strcpy(map->node[i].value, value);
            return i;
        }
    }
    if (map->size < MAX_SIZE) {
        strcpy(map->node[map->size].key, key);
        strcpy(map->node[map->size].value, value);
        map->size++;
        return map->size;
    }
    return -1;
}

int map_get(Map* map, const char * key, char * out) {
    for (int i = 0; i < map->size; i++) {
        if (strcmp(map->node[i].key, key) == 0) {
            out = map->node[i].value;
            return i;
        }
    }
    return -1;
}
