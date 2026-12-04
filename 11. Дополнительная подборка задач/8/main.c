#include <stdio.h>
#include <stdlib.h>

int findFreeBlock(unsigned int num, unsigned char *bitBlocks);

int main(void)
{
    unsigned int num_blocks;
    unsigned int num;
    unsigned char *bitBlocks;
    size_t bytes_count;

    if (scanf("%u %u", &num_blocks, &num) != 2) {
        return 1;
    }
    bytes_count = ((size_t)num_blocks + 7) / 8;
    bitBlocks = calloc(bytes_count ? bytes_count : 1, sizeof(*bitBlocks));
    if (bitBlocks == NULL) {
        return 1;
    }
    for (size_t i = 0; i < bytes_count; ++i) {
        unsigned int byte;
        if (scanf("%x", &byte) != 1 || byte > 255) {
            free(bitBlocks);
            return 1;
        }
        bitBlocks[i] = (unsigned char)byte;
    }
    unsigned int tail_bits = num_blocks % 8;
    if (tail_bits != 0) {
        bitBlocks[num_blocks / 8] &= (unsigned char)(0xffU << (8 - tail_bits));
    }

    printf("%d\n", findFreeBlock(num, bitBlocks));
    free(bitBlocks);
    return 0;
}
