#ifndef FILE_H
#define FILE_H

#include "structs.h"

void saveRegistry(Vehicle registry[], int count, const char *filename);
int loadRegistry(Vehicle registry[], const char *filename);

#endif