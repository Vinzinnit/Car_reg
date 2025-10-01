#ifndef STRUCTS_H
#define STRUCTS_H

#define SIZE 10
#define STR_LEN 50

typedef struct {
    char name[STR_LEN];
    int age;
} Person;

typedef struct {
    char type[STR_LEN];
    char brand[STR_LEN];
    char license[STR_LEN];
    Person owner;
} Vehicle;

#endif