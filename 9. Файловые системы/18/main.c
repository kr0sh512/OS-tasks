#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef N
#define N 24
#endif

enum { MAX_OBJECTS = 256, MAX_NAME = 32 };

typedef struct object {
    char name[MAX_NAME];
    void *address;
} object;

static object objects[MAX_OBJECTS];
static unsigned object_count;

static void *address_of(const char *name)
{
    if (strcmp(name, "NULL") == 0) {
        return NULL;
    }
    for (unsigned i = 0; i < object_count; ++i) {
        if (strcmp(objects[i].name, name) == 0) {
            return objects[i].address;
        }
    }
    if (object_count == MAX_OBJECTS) {
        return NULL;
    }
    void *address = calloc(1, N);
    if (address == NULL) {
        return NULL;
    }
    snprintf(objects[object_count].name, MAX_NAME, "%s", name);
    objects[object_count].address = address;
    ++object_count;
    return address;
}

static const char *name_of(const void *address)
{
    if (address == NULL) {
        return "NULL";
    }
    for (unsigned i = 0; i < object_count; ++i) {
        if (objects[i].address == address) {
            return objects[i].name;
        }
    }
    return "?";
}

int main(void)
{
    unsigned q;
    char head_name[MAX_NAME];
    unsigned heads_count;

    if (scanf("q %u head %31s heads %u", &q, head_name, &heads_count) != 3 ||
        q != N / sizeof(void *) || q < 2) {
        return 1;
    }

    void **head = address_of(head_name);
    for (unsigned i = 0; i < heads_count; ++i) {
        char name[MAX_NAME];
        if (scanf("%31s", name) != 1) {
            return 1;
        }
        void **block = address_of(name);
        if (block == NULL) {
            return 1;
        }
        for (unsigned slot = 0; slot < q; ++slot) {
            char slot_name[MAX_NAME];
            if (scanf("%31s", slot_name) != 1) {
                return 1;
            }
            block[slot] = address_of(slot_name);
        }
    }

    unsigned calls;
    if (scanf(" calls %u", &calls) != 1) {
        return 1;
    }
    for (unsigned i = 1; i <= calls; ++i) {
        void *result = give_free_block(&head);
        printf("%u return=%s head=%s\n", i, name_of(result), name_of(head));
    }

    for (unsigned i = 0; i < object_count; ++i) {
        free(objects[i].address);
    }
    return 0;
}
