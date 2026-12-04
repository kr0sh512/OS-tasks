#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    unsigned Num;
    unsigned Max_Num;
    unsigned char *BitBlocks = NULL;
    size_t size = 0;
    size_t capacity = 0;
    unsigned value;

    if (scanf("%u %u", &Num, &Max_Num) != 2) {
        return 1;
    }

    while (scanf("%x", &value) == 1) {
        if (value > UCHAR_MAX) {
            free(BitBlocks);
            return 1;
        }
        if (size == capacity) {
            size_t new_capacity = capacity == 0 ? 16 : capacity * 2;
            unsigned char *new_blocks = realloc(BitBlocks, new_capacity);
            if (new_blocks == NULL) {
                free(BitBlocks);
                return 1;
            }
            BitBlocks = new_blocks;
            capacity = new_capacity;
        }
        BitBlocks[size++] = (unsigned char)value;
    }

    if (!feof(stdin)) {
        free(BitBlocks);
        return 1;
    }

    printf("%d\n", block_status(BitBlocks, Num, Max_Num));
    free(BitBlocks);
    return 0;
}
