#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "file.h"

void saveRegistry(Vehicle registry[], int count, const char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        perror("Error saving file");
        return;
    }
    fwrite(&count, sizeof(int), 1, fp);
    fwrite(registry, sizeof(Vehicle), count, fp);
    fclose(fp);
}

int loadRegistry(Vehicle registry[], const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        return 0; // no file exists, empty registry
    }
    int count;
    fread(&count, sizeof(int), 1, fp);
    fread(registry, sizeof(Vehicle), count, fp);
    fclose(fp);
    return count;
}