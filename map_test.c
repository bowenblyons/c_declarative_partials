#include <stdio.h>

#include "map.h"

int main() {
  Map testmap = {.size = 0};
  char *keys[] = {"fname",   "lname", "email", "phone",
                  "address", "zip",   "city",  "state"};
  mapSetValue(&testmap, "fname", "bowen");
  mapSetValue(&testmap, "lname", "lyons");
  mapSetValue(&testmap, "email", "bowenblyons@gmail.com");
  mapSetValue(&testmap, "phone", "1233211234");
  mapSetValue(&testmap, "address", "0000 radler lane");
  mapSetValue(&testmap, "zip", "12343");
  mapSetValue(&testmap, "city", "mycity");
  mapSetValue(&testmap, "state", "Texas");
  for (int i = 0; i < testmap.size; i++) {
    char *v;
    mapGetValue(&testmap, testmap.node[i].key, v);
    printf("[%d] %s: %s\n", i, testmap.node[i].key, testmap.node[i].value);
  }
  mapSetValue(&testmap, "fname", "reggie");
  mapSetValue(&testmap, "lname", "watts");
  mapSetValue(&testmap, "email", "rw@gmail.com");
  mapSetValue(&testmap, "phone", "9999999999");
  mapSetValue(&testmap, "address", "999 punk park");
  mapSetValue(&testmap, "zip", "55555");
  mapSetValue(&testmap, "city", "moon");
  mapSetValue(&testmap, "state", "Montanna");
  for (int i = 0; i < testmap.size; i++) {
    char *v;
    mapGetValue(&testmap, testmap.node[i].key, v);
    printf("[%d] %s: %s\n", i, testmap.node[i].key, testmap.node[i].value);
  }
  for (int i = 0; i < testmap.size; i++) {
    free(testmap.node[i].value);
  }
}
