#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "structs.h"
#include "file.h"

#define FILENAME "registry.dat"

// Safe input function
void readString(char *buffer, int size) {
    fgets(buffer, size, stdin);
    buffer[strcspn(buffer, "\n")] = '\0';
}

int readInt() {
    char buf[32];
    fgets(buf, sizeof(buf), stdin);
    return atoi(buf);
}

// Add a vehicle
int addVehicle(Vehicle registry[], int count) {
    if (count >= SIZE) {
        printf("Registry is full!\n");
        return count;
    }

    Vehicle v;
    printf("Enter vehicle type: ");
    readString(v.type, STR_LEN);
    printf("Enter brand: ");
    readString(v.brand, STR_LEN);
    printf("Enter license plate: ");
    readString(v.license, STR_LEN);
    printf("Enter owner name: ");
    readString(v.owner.name, STR_LEN);
    printf("Enter owner age: ");
    v.owner.age = readInt();

    registry[count] = v;
    return count + 1;
}

// Remove vehicle
int removeVehicle(Vehicle registry[], int count) {
    printf("Enter position to remove: ");
    int pos = readInt();
    if (pos < 0 || pos >= count) {
        printf("Invalid position!\n");
        return count;
    }
    for (int i = pos; i < count - 1; i++) {
        registry[i] = registry[i + 1];
    }
    return count - 1;
}

// Show one vehicle
void showVehicle(Vehicle registry[], int count) {
    printf("Enter position: ");
    int pos = readInt();
    if (pos < 0 || pos >= count) {
        printf("Invalid position!\n");
        return;
    }
    printf("Type: %s, Brand: %s, License: %s, Owner: %s, Age: %d\n",
           registry[pos].type, registry[pos].brand, registry[pos].license,
           registry[pos].owner.name, registry[pos].owner.age);
}

// Show all
void showAll(Vehicle registry[], int count) {
    for (int i = 0; i < count; i++) {
        printf("[%d] %s %s (%s), Owner: %s, Age: %d\n", i,
               registry[i].type, registry[i].brand, registry[i].license,
               registry[i].owner.name, registry[i].owner.age);
    }
}

// Sort by owner name
void sortRegistry(Vehicle registry[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (strcmp(registry[i].owner.name, registry[j].owner.name) > 0) {
                Vehicle temp = registry[i];
                registry[i] = registry[j];
                registry[j] = temp;
            }
        }
    }
    printf("Registry sorted by owner name.\n");
}

// Binary search for owner
void searchOwner(Vehicle registry[], int count) {
    char name[STR_LEN];
    printf("Enter owner substring: ");
    readString(name, STR_LEN);

    int left = 0, right = count - 1;
    while (left <= right) {
        int mid = (left + right) / 2;
        if (strstr(registry[mid].owner.name, name)) {
            printf("Found: %s %s (%s), Owner: %s, Age: %d\n",
                   registry[mid].type, registry[mid].brand, registry[mid].license,
                   registry[mid].owner.name, registry[mid].owner.age);
            return;
        }
        if (strcmp(name, registry[mid].owner.name) < 0)
            right = mid - 1;
        else
            left = mid + 1;
    }
    printf("Owner not found.\n");
}

// Add random vehicle
int addRandom(Vehicle registry[], int count) {
    if (count >= SIZE) {
        printf("Registry full!\n");
        return count;
    }
    char *types[] = {"Car", "Truck", "SUV", "Van", "Motorbike"};
    char *brands[] = {"Toyota", "Ford", "BMW", "Volvo", "Tesla"};
    char *names[] = {"Alice", "Bob", "Charlie", "Diana", "Ethan"};

    Vehicle v;
    strcpy(v.type, types[rand() % 5]);
    strcpy(v.brand, brands[rand() % 5]);
    sprintf(v.license, "XYZ%d", rand() % 1000);
    strcpy(v.owner.name, names[rand() % 5]);
    v.owner.age = 18 + rand() % 60;

    registry[count] = v;
    return count + 1;
}

int main() {
    srand(time(NULL));
    Vehicle registry[SIZE];
    int count = loadRegistry(registry, FILENAME);

    int choice;
    do {
        printf("\n1. Add Vehicle\n2. Remove Vehicle\n3. Sort Registry\n4. Show Vehicle\n5. Show All\n6. Add Random Vehicle\n7. Search Owner\n0. Exit\nChoice: ");
        choice = readInt();
        switch (choice) {
            case 1: count = addVehicle(registry, count); break;
            case 2: count = removeVehicle(registry, count); break;
            case 3: sortRegistry(registry, count); break;
            case 4: showVehicle(registry, count); break;
            case 5: showAll(registry, count); break;
            case 6: count = addRandom(registry, count); break;
            case 7: searchOwner(registry, count); break;
            case 0: saveRegistry(registry, count, FILENAME); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 0);

    return 0;
}