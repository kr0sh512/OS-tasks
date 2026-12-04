#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    unsigned pos;
    unsigned char *bytes = NULL;
    size_t size = 0;
    size_t capacity = 0;
    unsigned value;

    if (scanf("%u", &pos) != 1) {
        return 1;
    }

    while (scanf("%x", &value) == 1) {
        if (value > UCHAR_MAX) {
            free(bytes);
            return 1;
        }
        if (size == capacity) {
            size_t new_capacity = capacity == 0 ? 16 : capacity * 2;
            unsigned char *new_bytes = realloc(bytes, new_capacity);
            if (new_bytes == NULL) {
                free(bytes);
                return 1;
            }
            bytes = new_bytes;
            capacity = new_capacity;
        }
        bytes[size++] = (unsigned char)value;
    }

    if (!feof(stdin)) {
        free(bytes);
        return 1;
    }

    printf("%d\n", GetBit(bytes, pos));
    free(bytes);
    return 0;
}
