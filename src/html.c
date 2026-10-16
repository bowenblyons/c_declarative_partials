/* responsible for getting the html into memory and giving it to caller */
#include <stdio.h>
#include <stdlib.h>

char* load_file(const char* filename) {
    FILE* file = fopen(filename, "rb");
    if (!file) {
        perror("Unable to open file\n");
        return NULL;
    }

    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    fseek(file, 0, SEEK_SET);

    char* bytes = malloc(sizeof(file_size+1));
    if (!bytes) {
        fclose(file);
        return NULL;
    }

    size_t read_bytes = fread(bytes, 1, file_size, file);
    bytes[read_bytes] = '\0';
    fclose(file);
    return bytes;
}