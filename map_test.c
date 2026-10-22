#include "map.c"
#include <stdio.h>

int main() {
    Map testmap = { .size = 0 };
    map_put(&testmap, "fname", "bowen");
    map_put(&testmap, "lname", "lyons");
    map_put(&testmap, "email", "bowenblyons@gmail.com");
    map_put(&testmap, "phone", "1233211234");
    map_put(&testmap, "address", "0000 radler lane");
    map_put(&testmap, "zip", "12343");
    map_put(&testmap, "city", "mycity");
    map_put(&testmap, "state", "Texas");
    for (int i = 0; i < testmap.size; i++) {
        printf("%d: (%s, %s)", i, testmap.node[i].key, testmap.node[i].value);
    }
    map_put(&testmap, "fname", "reggie");
    map_put(&testmap, "lname", "watts");
    map_put(&testmap, "email", "rw@gmail.com");
    map_put(&testmap, "phone", "9999999999");
    map_put(&testmap, "address", "999 punk park");
    map_put(&testmap, "zip", "55555");
    map_put(&testmap, "city", "moon");
    map_put(&testmap, "state", "Montanna");
    for (int i = 0; i < testmap.size; i++) {
        printf("%d: (%s, %s)", i, testmap.node[i].key, testmap.node[i].value);
    }

    for (int i = 0; i < testmap.size; i++) {
        free(testmap.node[i].value);
        free(testmap.node[i].key);
    }
}